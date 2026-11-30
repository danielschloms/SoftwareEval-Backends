#pragma once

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
class VectorLSUnitDelay : public ResourceModel {
public:
  VectorLSUnitDelay(PerformanceModel *parent_)
      : ResourceModel("VectorLSUnitDelay", parent_) {
    vlen_ = std::stoi(std::getenv("VLEN"));
  };

  uint64_t *rs1_data_ptr;

  // Delay of a single-register access
  int getDelay(void) { return getDelay(0, 1); }

  // Delay of register `batch` of an access spanning nBatches registers
  int getDelay(uint64_t batch, uint64_t nBatches) {
    auto const words = vlen_ / VectorConfig::vMemWidth;
    if (!isUnaligned()) {
      return words;
    }
    auto const isLast = batch + 1 == nBatches;
    return 3 * words - (isLast ? 1 : 0);
  }

private:
  uint64_t vlen_;

  auto isUnaligned() -> bool {
    return (rs1_data_ptr[getInstrIndex()] & (VectorConfig::vMemWidth / 8 - 1)) != 0;
  }
};

} // namespace Vicuna2
