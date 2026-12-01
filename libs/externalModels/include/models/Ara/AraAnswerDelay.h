#pragma once
// Ara's answer latency to CVA6 (A_DISP -> commit). See rtl/ara/TIMING.md.
#include <algorithm>
#include <cstdint>

#include "PerformanceModel.h"
#include "models/Ara/AraCommon.h"

namespace Ara {

class AraAnswerDelay : public ResourceModel {
public:
  AraAnswerDelay(PerformanceModel *parent_) : ResourceModel("AraAnswerDelay", parent_) {}
  uint64_t *araAns_ptr, *vtype_ptr, *vl_ptr, *lsWidth_ptr;

  int getDelay() {
    auto i = getInstrIndex();
    uint64_t vl = vl_ptr[i];
    switch (araAns_ptr[i]) {
    case ANS_VSET:   return 4;
    case ANS_LOAD:   return 6;
    case ANS_STORE:  return 5 + ceilDiv(opBytes(vl, vtype_ptr[i], lsWidth_ptr[i]), 8);
    case ANS_ELEM:   return 4 + (3 * vl) / 2;
    case ANS_SCALAR: return 3;
    case ANS_CSR:    return 3;
    default:         return 1;
    }
  }
};

} // namespace Ara
