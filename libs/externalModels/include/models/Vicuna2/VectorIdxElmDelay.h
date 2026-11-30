#pragma once

#include <cstdint>
#include <cstdlib>
#include <string>

#include "PerformanceModel.h"

namespace Vicuna2 {

// Unpack delay of one data register of an indexed load/store.
// Indexed accesses are processed element-wise; the data EEW is SEW (the index
// EEW only sizes the index operand), so the element count per register is
// VLEN / SEW.
// Cycles per element measured against the RTL (32 bit vector memory port,
// load_idx_store pattern): e8 2.5, e16 2, e32 1.
class VectorIdxElmDelay : public ResourceModel {
public:
  VectorIdxElmDelay(PerformanceModel *parent_)
      : ResourceModel("VectorIdxElmDelay", parent_) {
    vlen_ = std::stoi(std::getenv("VLEN"));
  };

  uint64_t *vtype_ptr;

  int getDelay(void) {
    auto const sew = getSew();
    // The RTL processes VLMAX elements: with fractional LMUL only a fraction
    // of the register (mf2: 1/2, mf4: 1/4, mf8: 1/8)
    auto const nElms = (vlen_ / sew) >> getFracLmulShift();
    switch (sew) {
    case 8:
      return nElms * 5 / 2;
    case 16:
      return nElms * 2;
    default:
      return nElms;
    }
  }

private:
  uint64_t vlen_;
  auto getSew() -> uint64_t {
    uint64_t const vtype = vtype_ptr[getInstrIndex()];
    uint64_t const vsew = (vtype >> 3) & 0b11;
    // SEW can be calculated by shifting 8 left by the register value (vsew)
    return 8 << vsew;
  }
  // vlmul encoding: mf8 = 0b101, mf4 = 0b110, mf2 = 0b111 -> shift 3, 2, 1
  auto getFracLmulShift() -> uint64_t {
    uint64_t const vlmul = vtype_ptr[getInstrIndex()] & 0b111;
    return (vlmul & 0b100) ? 4 - (vlmul & 0b11) : 0;
  }
};

} // namespace Vicuna2
