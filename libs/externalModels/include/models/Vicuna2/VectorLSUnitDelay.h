#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <string>

#include "PerformanceModel.h"
#include "models/Vicuna2/VectorConfig.h"

namespace Vicuna2 {

// Unpack delay of unit-stride loads/stores (vle*, vse*), per register (batch).
//
// The Vicuna2 VLSU accesses a register as VLEN / vMemWidth consecutive memory
// words. A request whose address is not word aligned is split into two memory
// transactions and blocks the port until both are sent. For unit-stride
// accesses either all requests are aligned or none is (rs1 & 3). Measured
// against the RTL (32 bit vector memory port), like the element-wise accesses
// in VectorLSElmDelay:
//   word aligned:  1 cycle per word
//   unaligned:     3 cycles per word (1 cycle less for the last word)
// vle/vse with EEW < SEW have a fractional EMUL = EEW / SEW * LMUL and only
// access EMUL * VLEN bits (at least one word); measured: EMUL 1/2 -> 2 words,
// EMUL 1/4 -> 1 word at VLEN 128. Whole-register accesses (lsWhole) always
// access a full register per batch.
class VectorLSUnitDelay : public ResourceModel {
public:
  VectorLSUnitDelay(PerformanceModel *parent_)
      : ResourceModel("VectorLSUnitDelay", parent_) {
    vlen_ = std::stoi(std::getenv("VLEN"));
  };

  uint64_t *rs1_data_ptr;
  uint64_t *vtype_ptr;
  uint64_t *lsWidth_ptr;
  uint64_t *lsWhole_ptr;

  // Delay of a single-register access
  int getDelay(void) { return getDelay(0, 1); }

  // Delay of register `batch` of an access spanning nBatches registers
  int getDelay(uint64_t batch, uint64_t nBatches) {
    auto const words = getWords();
    if (!isUnaligned()) {
      return words;
    }
    auto const isLast = batch + 1 == nBatches;
    return 3 * words - (isLast ? 1 : 0);
  }

private:
  uint64_t vlen_;

  // Memory words per batch (register)
  auto getWords() -> uint64_t {
    auto const fullWords = vlen_ / VectorConfig::vMemWidth;
    auto const i = getInstrIndex();
    if (lsWhole_ptr[i]) {
      return fullWords;
    }
    uint64_t const vtype = vtype_ptr[i];
    uint64_t const sew = 8 << ((vtype >> 3) & 0b11);
    uint64_t const vlmul = vtype & 0b111;
    // EMUL * VLEN bits = VLEN * EEW / SEW * LMUL, capped at one register
    // (EMUL >= 1 is split into one batch per register)
    uint64_t bits = vlen_ * lsWidth_ptr[i] / sew;
    bits = (vlmul & 0b100) ? bits >> (8 - vlmul) : bits << vlmul;
    auto const words = bits / VectorConfig::vMemWidth;
    return std::max<uint64_t>(1, std::min<uint64_t>(words, fullWords));
  }

  auto isUnaligned() -> bool {
    return (rs1_data_ptr[getInstrIndex()] & (VectorConfig::vMemWidth / 8 - 1)) != 0;
  }
};

} // namespace Vicuna2
