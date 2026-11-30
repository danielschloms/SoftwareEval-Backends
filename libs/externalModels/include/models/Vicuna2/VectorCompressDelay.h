#pragma once

#include <cstdint>
#include <cstdlib>
#include <string>

#include "PerformanceModel.h"

namespace Vicuna2 {

// Unpack delay of vcompress.vm (VELEM unit).
// Measured against the RTL: 1 cycle per element (VLMAX elements, like
// vrgather) plus 1 cycle per inactive element of the selection mask vs1.
// The number of inactive mask bits within VLMAX is computed in the ISS and
// traced as vcInactive.
class VectorCompressDelay : public ResourceModel {
public:
  VectorCompressDelay(PerformanceModel *parent_)
      : ResourceModel("VectorCompressDelay", parent_) {
    vlen_ = std::stoi(std::getenv("VLEN"));
  };

  uint64_t *vtype_ptr;
  uint64_t *vcInactive_ptr;

  // Delay of the whole instruction (single batch)
  int getDelay(void) { return getTotalDelay(); }

  // Delay of one of nBatches batches: the total is split evenly, the
  // remainder goes to the first batches
  int getDelay(uint64_t batch, uint64_t nBatches) {
    if (nBatches == 0) {
      return getTotalDelay();
    }
    auto const total = getTotalDelay();
    return total / nBatches + (batch < total % nBatches ? 1 : 0);
  }

private:
  uint64_t vlen_;

  auto getTotalDelay() -> uint64_t {
    return getVlmax() + vcInactive_ptr[getInstrIndex()];
  }

  auto getVlmax() -> uint64_t {
    uint64_t const vtype = vtype_ptr[getInstrIndex()];
    uint64_t const sew = 8 << ((vtype >> 3) & 0b11);
    uint64_t const vlmul = vtype & 0b111;
    auto const elmsPerReg = vlen_ / sew;
    // vlmul: 0..3 -> LMUL 1..8, 5..7 -> LMUL 1/8..1/2
    return (vlmul & 0b100) ? elmsPerReg >> (8 - vlmul) : elmsPerReg << vlmul;
  }
};

} // namespace Vicuna2
