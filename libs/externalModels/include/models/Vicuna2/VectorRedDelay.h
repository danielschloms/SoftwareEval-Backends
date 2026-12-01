#pragma once

#include <cstdint>

#include "PerformanceModel.h"

namespace Vicuna2 {

// Reduction unit delay (vredsum, vredmin/max), per register (batch).
//
// One cycle per batch; after the last one the partial results within a 32 bit
// word are reduced in log2(32 / SEW) further steps. Measured against the RTL
// (load_red_store, calib_deplat): +2 at e8, +1 at e16, +0 at e32.
class VectorRedDelay : public ResourceModel {
public:
  VectorRedDelay(PerformanceModel *parent_)
      : ResourceModel("VectorRedDelay", parent_){};

  uint64_t *vtype_ptr;

  int getDelay(void) { return getDelay(0, 1); }

  int getDelay(uint64_t batch, uint64_t nBatches) {
    auto const isLast = batch + 1 >= nBatches;
    return 1 + (isLast ? wordReductionSteps() : 0);
  }

private:
  auto wordReductionSteps() -> int {
    // vsew: 0 -> e8 (2 steps), 1 -> e16 (1 step), 2 -> e32 (0 steps)
    auto const vsew = (vtype_ptr[getInstrIndex()] >> 3) & 0b11;
    return vsew >= 2 ? 0 : 2 - static_cast<int>(vsew);
  }
};

} // namespace Vicuna2
