#pragma once
// Ara (CVA6 + Ara) back-end state shared across vector instructions.
// See rtl/ara/TIMING.md for the timing behaviour this models.
//
// Connectors
//   AraSlot   (out) earliest cycle Ara can accept the instruction: free slot in the
//                   target unit's queue and among the NrVInsn in-flight instructions,
//                   plus the cost of reshuffling source/destination registers whose
//                   byte layout (EEW) differs from the instruction's
//   VsReady   (out) earliest start: one cycle after every producer of a source
//                   started (element-level chaining)
//   VsDone    (out) cycle all producers of the sources finished (a chained
//                   consumer cannot finish earlier; scalar results wait for it)
//   VdStart   (in)  start of this instruction (written to its destination regs)
//   ComSig    (in)  an instruction committed; ComReady (out) last commit
//   VdDone    (in)  end of this instruction (destination regs, unit queue,
//                   in-flight list, EEW of the destination)
#include <algorithm>
#include <array>
#include <cstdint>
#include <deque>

#include "PerformanceModel.h"
#include "models/Ara/AraCommon.h"

namespace Ara {

class AraModel : public ConnectorModel {
public:
  AraModel(PerformanceModel *parent_) : ConnectorModel("AraModel", parent_) {}

  uint64_t *vs1_ptr, *vs2_ptr, *vs3_ptr, *vd_ptr;
  uint64_t *vmasked_ptr, *vtype_ptr, *araUnit_ptr, *araOps_ptr, *lsWidth_ptr;

  // Reshuffle: one SLDU pass per stale register, about this many cycles each
  // (measured: 3 m8 groups e8->e16 = 263 cycles; one m1 register ~14).
  static constexpr uint64_t ReshufflePerReg = 11;
  static constexpr uint64_t ReshuffleBase = 3;

  uint64_t getAraSlot() {
    unsigned unit = std::min<uint64_t>(araUnit_ptr[getInstrIndex()], NONE);
    uint64_t t = 0;
    auto &q = unitQueue_[unit];
    if (q.size() >= QueueDepth[unit])
      t = std::max(t, q[q.size() - QueueDepth[unit]]);
    if (inflight_.size() >= NrVInsn)
      t = std::max(t, inflight_[inflight_.size() - NrVInsn]);
    return t + reshuffleCost();
  }

  uint64_t getVsReady() {
    uint64_t t = 0;
    forEachSource([&](unsigned r) { t = std::max(t, start_[r] + 1); });
    return t;
  }

  uint64_t getVsDone() {
    uint64_t t = 0;
    forEachSource([&](unsigned r) { t = std::max(t, done_[r]); });
    return t;
  }

  // CVA6 commits (all instructions): a vector instruction is sent to Ara from
  // the commit point, i.e. after the previous instruction committed.
  void setComSig(uint64_t t) { lastCommit_ = std::max(lastCommit_, t); }
  uint64_t getComReady() { return lastCommit_; }

  void setVdStart(uint64_t t) {
    forEachDest([&](unsigned r) { start_[r] = t; });
  }

  void setVdDone(uint64_t t) {
    unsigned unit = std::min<uint64_t>(araUnit_ptr[getInstrIndex()], NONE);
    unitQueue_[unit].push_back(t);
    if (unitQueue_[unit].size() > 16)
      unitQueue_[unit].pop_front();
    inflight_.push_back(t);
    if (inflight_.size() > 16)
      inflight_.pop_front();
    unsigned eew = destEew();
    forEachDest([&](unsigned r) {
      done_[r] = t;
      eew_[r] = eew;
    });
  }

private:
  // araOps bit mask: 1 = vs1, 2 = vs2, 4 = vs3 (store data / vmacc vd), 8 = vd,
  // 16 = vd is a mask (single register), 32 = sources are masks (single register)
  unsigned ops() { return araOps_ptr[getInstrIndex()]; }

  template <class F> void forGroup(uint64_t base, unsigned n, F f) {
    for (unsigned i = 0; i < n && base + i < 32; i++)
      f(static_cast<unsigned>(base + i));
  }

  template <class F> void forEachSource(F f) {
    auto i = getInstrIndex();
    unsigned n = (ops() & 32) ? 1 : groupRegs(vtype_ptr[i]);
    if (ops() & 1) forGroup(vs1_ptr[i], n, f);
    if (ops() & 2) forGroup(vs2_ptr[i], n, f);
    if (ops() & 4) forGroup(vs3_ptr[i], groupRegs(vtype_ptr[i]), f);
    if (vmasked_ptr[i]) f(0); // mask operand v0
  }

  template <class F> void forEachDest(F f) {
    auto i = getInstrIndex();
    if (!(ops() & 8)) return;
    forGroup(vd_ptr[i], (ops() & 16) ? 1 : groupRegs(vtype_ptr[i]), f);
  }

  // Byte layout the destination gets: memory ops use their EEW.
  unsigned destEew() {
    auto i = getInstrIndex();
    return lsWidth_ptr[i] ? lsWidth_ptr[i] / 8 : sewBytes(vtype_ptr[i]);
  }

  // Registers read with a different EEW than they were written with.
  uint64_t reshuffleCost() {
    auto i = getInstrIndex();
    if (ops() & 32) return 0; // mask operands are not reshuffled
    unsigned sew = sewBytes(vtype_ptr[i]);
    unsigned stale = 0;
    auto check = [&](unsigned r) { stale += eew_[r] != 0 && eew_[r] != sew; };
    unsigned n = groupRegs(vtype_ptr[i]);
    if (ops() & 1) forGroup(vs1_ptr[i], n, check);
    if (ops() & 2) forGroup(vs2_ptr[i], n, check);
    if (ops() & 8 && !(ops() & 16) && !lsWidth_ptr[i]) forGroup(vd_ptr[i], n, check);
    return stale ? ReshuffleBase + ReshufflePerReg * stale : 0;
  }

  std::array<uint64_t, 32> start_{}, done_{};
  std::array<unsigned, 32> eew_{};
  std::array<std::deque<uint64_t>, NR_UNITS> unitQueue_;
  std::deque<uint64_t> inflight_;
  uint64_t lastCommit_ = 0;
};

} // namespace Ara
