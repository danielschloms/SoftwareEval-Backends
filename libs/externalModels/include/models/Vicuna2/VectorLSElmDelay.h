#pragma once

#include <cstdint>
#include <cstdlib>
#include <string>

#include "PerformanceModel.h"

namespace Vicuna2 {

// Unpack delay of element-wise memory accesses (strided, segment and indexed
// loads/stores, incl. their segment variants).
//
// The Vicuna2 VLSU processes these one element per memory access, always for
// VLMAX elements per field (independent of vl and the mask). Measured against
// the RTL (32 bit vector memory port), the cost of an element depends only on
// the alignment of its address:
//   word aligned:  1 cycle
//   unaligned:     3 cycles (1 cycle less if it is the last element)
// The number of unaligned element addresses is computed from the actual
// addresses in the ISS and traced as lsUnaligned = (count << 1) | lastFlag.
class VectorLSElmDelay : public ResourceModel {
public:
  VectorLSElmDelay(PerformanceModel *parent_)
      : ResourceModel("VectorLSElmDelay", parent_) {
    vlen_ = std::stoi(std::getenv("VLEN"));
  };

  uint64_t *vtype_ptr;
  uint64_t *nf_ptr;
  uint64_t *lsUnaligned_ptr;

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
    auto const traced = lsUnaligned_ptr[getInstrIndex()];
    auto const nUnaligned = traced >> 1;
    auto const lastUnaligned = traced & 1;
    auto const nElements = (nf_ptr[getInstrIndex()] + 1) * getVlmax();
    return nElements + 2 * nUnaligned - lastUnaligned;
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
