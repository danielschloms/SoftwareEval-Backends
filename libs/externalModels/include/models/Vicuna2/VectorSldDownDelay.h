#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <string>

#include "PerformanceModel.h"
#include "models/Vicuna2/VectorConfig.h"

namespace Vicuna2 {

// Slide unit delay of down slides (vslidedown, vslide1down), per register
// (batch).
//
// Down slides need one extra register read phase (2 cycles per batch). Before
// the first result word, the slide unit additionally skips the 32 bit words
// the slide offset (amount * SEW / 8 bytes) starts into, at most all but one
// word of the register group. Measured against the RTL (load_sld_store):
//   offset 1..3 bytes: +0, 4..7: +1, 10: +2, 12: +3 (m1: at most +3)
class VectorSldDownDelay : public ResourceModel {
public:
  VectorSldDownDelay(PerformanceModel *parent_)
      : ResourceModel("VectorSldDownDelay", parent_) {
    vlen_ = std::stoi(std::getenv("VLEN"));
  };

  uint64_t *vtype_ptr;
  uint64_t *sldOffset_ptr;

  int getDelay(void) { return getDelay(0, 1); }

  int getDelay(uint64_t batch, uint64_t /*nBatches*/) {
    return baseDelay + (batch == 0 ? getSkippedWords() : 0);
  }

private:
  static constexpr uint64_t baseDelay = 2;
  uint64_t vlen_;

  auto getSkippedWords() -> uint64_t {
    auto const i = getInstrIndex();
    uint64_t const vtype = vtype_ptr[i];
    uint64_t const sewBytes = 1 << ((vtype >> 3) & 0b11);
    uint64_t const vlmul = vtype & 0b111;
    uint64_t const regs = (vlmul & 0b100) ? 1 : (1 << vlmul);
    uint64_t const groupWords = regs * vlen_ / VectorConfig::vMemWidth;
    // Offsets beyond the register group behave like the largest one
    uint64_t const offset = std::min<uint64_t>(sldOffset_ptr[i], vlen_ * regs);
    return std::min<uint64_t>(offset * sewBytes / 4, groupWords - 1);
  }
};

} // namespace Vicuna2
