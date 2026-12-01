/*
 * Copyright 2022 Chair of EDA, Technical University of Munich
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *	 http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <set>
#include <string>

#include "PerformanceModel.h"
#include "models/Vicuna2/VectorConfig.h"

#define PRINT_REG_COMMITS

#ifdef PRINT_REG_COMMITS
#define CPRINT(...) std::printf(__VA_ARGS__)
#else
#define CPRINT(...)
#endif

namespace Vicuna2 {

class VectorBatchHandModel : public ConnectorModel {
private:
  // Vector register timestamps
  // std::array<uint64_t, 32> vectorRegisterReads{0};
  // Time from which a register can be read (RAW dependencies)
  std::array<uint64_t, 32> vectorRegisterWrites{0};
  // Time from which a register can be written again (WAW dependencies,
  // checked by the dispatcher). Later than vectorRegisterWrites for results of
  // the V2 pipeline: the dispatcher only releases an instruction whose
  // destination has a pending write once that write has fully retired.
  std::array<uint64_t, 32> vectorRegisterWawReady{0};
  // Cycles in which the single vector register write port is taken
  std::set<uint64_t> writePortBusy;

  // Vector signal timestamps
  uint64_t vsetSignal = 0;
  uint64_t vcsrSignal = 0;
  uint64_t wbFreeSignal = 0;
  uint64_t memArbiterSignal = 0;
  uint64_t commitSignal = 0;

  // Dispatch OK times
  uint64_t dispatch_1_ready = 0;
  uint64_t dispatch_2_ready = 0;

  auto getVs1Index() -> uint64_t { return vs1_ptr[getInstrIndex()]; }

  auto getVs2Index() -> uint64_t { return vs2_ptr[getInstrIndex()]; }

  auto getVs3Index() -> uint64_t { return vs3_ptr[getInstrIndex()]; }

  auto getVdIndex() -> uint64_t { return vd_ptr[getInstrIndex()]; }

  static constexpr uint64_t nVRegs = VectorConfig::nVectorRegisters;

  // Bounds-safe register timestamp access. Out-of-range register indices can
  // only come from illegal or mis-traced instructions: they read as 0 (no
  // dependency) and are not written.
  auto regTime(uint64_t reg) -> uint64_t {
    return reg < nVRegs ? vectorRegisterWrites[reg] : 0;
  }
  auto setRegTime(uint64_t reg, uint64_t timestamp, uint64_t wawDelay = 0)
      -> void {
    if (reg < nVRegs) {
      vectorRegisterWrites[reg] = timestamp;
      vectorRegisterWawReady[reg] = timestamp + wawDelay;
    }
  }
  // Max. timestamp of registers [base, base + count), clamped to v31
  static auto maxTime(std::array<uint64_t, 32> const &times, uint64_t base,
                      uint64_t count) -> uint64_t {
    if (base >= nVRegs) {
      return 0;
    }
    auto const end = std::max(std::min(base + count, nVRegs), base + 1);
    return *std::max_element(times.begin() + base, times.begin() + end);
  }
  // Read (RAW) readiness of a register group
  auto maxRegTime(uint64_t base, uint64_t count) -> uint64_t {
    return maxTime(vectorRegisterWrites, base, count);
  }
  // Write (WAW) readiness of a destination register group
  auto maxWawTime(uint64_t base, uint64_t count) -> uint64_t {
    return maxTime(vectorRegisterWawReady, base, count);
  }

  // vstart, vxsat, vxrm, vcsr, vl, vtype, vlenb
  static auto isVectorCsr(uint64_t csr) -> bool {
    return (csr >= 0x008 && csr <= 0x00A) || csr == 0x00F ||
           (csr >= 0xC20 && csr <= 0xC22);
  }

  auto getSew() -> uint64_t {
    uint64_t const vtype = vtype_ptr[getInstrIndex()];
    uint64_t const vsew = (vtype >> 3) & 0b11;
    // SEW can be calculated by shifting 8 left by the register value (vsew)
    return 8 << vsew;
  }

  auto log2(uint64_t value) -> uint64_t {
    auto result = 0;
    value >>= 1;
    while (value) {
      result++;
      value >>= 1;
    }
    return result;
  }

  auto decodeMultiplicativeLmul(uint64_t const encodedLmul) -> uint64_t {
    static constexpr auto lmulValueBitmask = 0b11;
    return 1 << (encodedLmul & lmulValueBitmask);
  }

  auto getEncodedLmul() -> uint64_t {
    uint64_t const vtype = vtype_ptr[getInstrIndex()];
    static constexpr auto vlmulBitmask = 0b111;
    return vtype & vlmulBitmask;
  }

  auto lmulIsFractional(uint64_t const lmul) -> bool {
    static constexpr auto fractionalLmulBitmask = 0b100;
    return (lmul & fractionalLmulBitmask) != 0;
  }

  auto lmulIsFractional() -> bool {
    uint64_t const vtype = vtype_ptr[getInstrIndex()];
    static constexpr auto fractionalLmulBitmask = 0b100;
    auto const isFractionalLmul = vtype & fractionalLmulBitmask;
    return isFractionalLmul != 0;
  }

  // VLMAX = VLEN * LMUL / SEW elements (vlmul 0..3: LMUL 1..8,
  // vlmul 5..7: LMUL 1/8..1/2)
  auto getVlmax() -> uint64_t {
    auto const elmsPerReg = vlen_ / getSew();
    auto const vlmul = getEncodedLmul();
    return lmulIsFractional(vlmul) ? elmsPerReg >> (8 - vlmul)
                                   : elmsPerReg << vlmul;
  }

  uint64_t vlen_ = 0;

public:
  VectorBatchHandModel(PerformanceModel *parent_)
      : ConnectorModel("VectorBatchHandModel", parent_) {
    vlen_ = std::stoi(std::getenv("VLEN"));
    // vlane_width_ = std::stoi(std::getenv("VLANE_WIDTH"));
    // if (vlane_width_ * 2 >= vlen_) {
    //   unpack_2_depth--;
    // }
    // if (VectorConfig::vMemWidth * 2 >= vlen_) {
    //   unpack_1_depth--;
    // }
  };

  uint64_t *vs1_ptr;
  uint64_t *vs2_ptr;
  uint64_t *vs3_ptr;
  uint64_t *vd_ptr;
  uint64_t *vm_ptr;
  uint64_t *vtype_ptr;
  uint64_t *rs1_data_ptr;
  // CSR address of CSR instructions
  uint64_t *csrAddr_ptr;

  // Loads
  uint64_t *lsWidth_ptr;

  // Whole register loads
  uint64_t *nf_ptr;
  // Whole register moves
  uint64_t *simm5_ptr;

  auto getLmul() -> uint64_t {
    uint64_t const vtype = vtype_ptr[getInstrIndex()];
    static constexpr auto fractionalLmulBitmask = 0b100;
    auto const isFractionalLmul = vtype & fractionalLmulBitmask;
    auto lmul = 1;

    if (!isFractionalLmul && ((vtype & 0b11) != 0)) {
      static constexpr auto lmulValueBitmask = 0b11;
      lmul = 1 << (vtype & lmulValueBitmask);
    }

    return lmul;
  }

  constexpr auto one() -> uint64_t { return 1; }

  auto redsumDelay() -> uint64_t { return 16 / getSew(); }

  auto getLoadStoreEmul() -> uint64_t {
    auto const loadWidth = lsWidth_ptr[getInstrIndex()];
    auto const sew = getSew();

    // EMUL = LMUL >= m1 if loadWidth == sew
    auto emul = getLmul();

    if (loadWidth > sew) {
      // EMUL = multiple of LMUL
      // Calculate by adding log2(loadWidth / sew) to vlmul
      // If the fractional bit is still 1, EMUL = 1
      // otherwise just the decoded multiplicative LMUL of that new value.
      // m8 overflowing should result in an illegal instruction anyway, so it is
      // not checked. See spec.
      auto const encodedEmul = getEncodedLmul() + log2(loadWidth / sew);
      emul = lmulIsFractional(encodedEmul)
                 ? 1
                 : decodeMultiplicativeLmul(encodedEmul);
    } else if (loadWidth < sew) {
      // EMUL = fraction of LMUL
      // If LMUL fractional, or log2(loadWidth / sew) >= vlmul, EMUL = 1
      // otherwise subtract log2(loadWidth / sew) from vlmul and decode.
      // See spec.
      auto const vlmul = getEncodedLmul();
      auto const decrement = log2(sew / loadWidth);
      if (lmulIsFractional() || decrement > vlmul) {
        emul = 1;
      } else {
        emul = decodeMultiplicativeLmul(vlmul - decrement);
      }
    }
    return emul;
  }

  // NF = encodedNF + 1
  auto getNf() -> uint64_t { return nf_ptr[getInstrIndex()] + 1; }
  auto getNfSimm5() -> uint64_t { return simm5_ptr[getInstrIndex()] + 1; }

  // Segment loads/stores: each of the NF fields occupies an EMUL register group
  // (fractional EMUL rounds up to one register), so NF * EMUL registers total.
  auto getLoadStoreEmulNf() -> uint64_t { return getNf() * getLoadStoreEmul(); }

  // Indexed loads/stores (incl. segment): the data EEW is SEW, so the data EMUL
  // is LMUL (lsWidth is the index EEW and only sizes the index operand).
  // Non-segment indexed instructions trace nf = 0.
  auto getIndexedEmulNf() -> uint64_t { return getNf() * getLmul(); }

  // Ready time of the index registers (vs2) batch `batch` of an indexed
  // (segment) load/store depends on. The batches walk the NF * LMUL data
  // registers field by field, and every field re-reads the same index group
  // (the RTL repeats the index operand NF times). Data register r of a field
  // holds elements [r * VLEN/SEW, (r+1) * VLEN/SEW) (capped at VLMAX for
  // fractional LMUL); their indices (EEW = lsWidth) can span several index
  // registers (index EEW > SEW) or share one with neighbouring data registers
  // (index EEW < SEW).
  auto getIndexVs2(uint64_t batch) -> uint64_t {
    auto const reg = batch % getLmul();
    auto const elmsPerReg = vlen_ / getSew();
    auto const firstElm = reg * elmsPerReg;
    auto const endElm = std::min(firstElm + elmsPerReg, getVlmax());
    if (endElm <= firstElm) {
      // Only reachable for reserved vtype settings
      return regTime(getVs2Index());
    }
    auto const indexBytes = lsWidth_ptr[getInstrIndex()] / 8;
    auto const vlenb = vlen_ / 8;
    auto const firstIndexReg = firstElm * indexBytes / vlenb;
    auto const lastIndexReg = (endElm * indexBytes - 1) / vlenb;
    return maxRegTime(getVs2Index() + firstIndexReg,
                      lastIndexReg - firstIndexReg + 1);
  }

  auto getVs1() -> uint64_t { return regTime(getVs1Index()); }
  auto getVs2() -> uint64_t { return regTime(getVs2Index()); }
  auto getVs3() -> uint64_t { return regTime(getVs3Index()); }
  auto getVs1(unsigned lmulIndex) -> uint64_t {
    return regTime(getVs1Index() + lmulIndex);
  }
  auto getVs2(unsigned lmulIndex) -> uint64_t {
    return regTime(getVs2Index() + lmulIndex);
  }
  auto getVs3(unsigned lmulIndex) -> uint64_t {
    return regTime(getVs3Index() + lmulIndex);
  }

  auto setVdFinal(uint64_t timestamp) { setRegTime(getVdIndex(), timestamp); }
  auto setVd(uint64_t timestamp) { setRegTime(getVdIndex(), timestamp); }
  // Result register lmulIndex of vd is written at `timestamp`: readable one
  // cycle later, writable again wawDelay cycles after that.
  auto setVd(unsigned lmulIndex, uint64_t timestamp, uint64_t wawDelay = 0) {
    setRegTime(getVdIndex() + lmulIndex, timestamp + 1, wawDelay);
  }

  auto getWbFreeSignal(void) -> uint64_t { return wbFreeSignal; }
  auto setWbFreeSignal(uint64_t timestamp) -> void {
    wbFreeSignal = timestamp + 1;
  }

  void setVsetSignal(uint64_t timestamp) { vsetSignal = timestamp + 1; }

  // CSR instructions on vector CSRs are executed by the vector unit; the next
  // instruction offloaded to it is issued one cycle later than usual (RTL:
  // csr_access_stall in vproc_core). `timestamp` is the CSR instruction's ID
  // time; the next vector instruction can leave ID one cycle after it.
  void setVCsrSignal(uint64_t timestamp) {
    if (isVectorCsr(csrAddr_ptr[getInstrIndex()])) {
      vcsrSignal = timestamp + 2;
    }
  }
  auto getVCsrSignal() -> uint64_t { return vcsrSignal; }
  auto getVsetSignal() -> uint64_t { return vsetSignal; };

  auto setMemArbiterSignal(uint64_t timestamp) -> void {
    memArbiterSignal = timestamp;
  }
  auto getMemArbiterSignal() -> uint64_t { return memArbiterSignal; };

  auto setCommitSignal(uint64_t timestamp) -> void { commitSignal = timestamp; }
  auto getCommitSignal() -> uint64_t { return commitSignal; }

  auto setDispatch1Ready(uint64_t timestamp) -> void {
    dispatch_1_ready = timestamp;
  }

  auto setDispatch2Ready(uint64_t timestamp) -> void {
    dispatch_2_ready = timestamp;
  }

  // Get the max. timestamp for a target register group
  uint64_t getMaxVdGroup(void) { return maxWawTime(getVdIndex(), getLmul()); }
  // Reductions mark only vd itself as pending (vproc_pending_wr.sv).
  uint64_t getMaxVdReg(void) { return maxWawTime(getVdIndex(), 1); }

  uint64_t getMaxVdGroupWide(void) {
    return maxWawTime(getVdIndex(), 2 * getLmul());
  }

  uint64_t getMaxVdGroupNarrow(void) {
    return maxWawTime(getVdIndex(), getLmul());
  }

  // Get the max. timestamp for a register group based on nf
  // (whole-register and mask loads)
  uint64_t getMaxVdGroupNf(void) {
    return std::max(maxWawTime(getVdIndex(), getNf()), dispatch_1_ready);
  }

  // Get the max. timestamp for the register groups of a segment load:
  // NF fields, each occupying an EMUL register group -> NF * EMUL registers
  uint64_t getMaxVdGroupSeg(void) {
    return std::max(maxWawTime(getVdIndex(), getLoadStoreEmulNf()),
                    dispatch_1_ready);
  }

  // Same for indexed (segment) loads, where the data EMUL is LMUL
  uint64_t getMaxVdGroupIndexed(void) {
    return std::max(maxWawTime(getVdIndex(), getIndexedEmulNf()),
                    dispatch_1_ready);
  }

  uint64_t getDispatch1Ready(void) { return dispatch_1_ready; }

  // Register writes of both pipelines share one write port (RTL:
  // VPORT_WR_CNT = 1, the oldest instruction wins). Instructions are
  // scheduled in program order, so an older one has always claimed its cycles
  // already. Returns the first free cycle at or after `cycle` and takes it.
  uint64_t claimWritePort(uint64_t cycle) {
    while (writePortBusy.count(cycle)) {
      ++cycle;
    }
    writePortBusy.insert(cycle);
    // Forget cycles far behind; nothing is scheduled that far back
    constexpr uint64_t horizon = 4096;
    if (cycle > horizon) {
      writePortBusy.erase(writePortBusy.begin(),
                          writePortBusy.lower_bound(cycle - horizon));
    }
    return cycle;
  }

  uint64_t getDispatch2Ready(void) { return dispatch_2_ready; }

  // Get the max. timestamp for a register group for load instructions
  uint64_t getMaxVdGroupLoad(void) {
    return std::max(maxWawTime(getVdIndex(), getLoadStoreEmul()),
                    dispatch_1_ready);
  }

  // auto getWaitTime(uint64_t emul) -> uint64_t {
  //   return emul * (vlen_ / vlane_width_);
  // }

  // auto getWaitTimeLsu(uint64_t emul) -> uint64_t {
  //   return emul * (vlen_ / VectorConfig::vMemWidth);
  // }
};

} // namespace Vicuna2