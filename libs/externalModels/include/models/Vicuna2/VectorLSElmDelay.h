#pragma once

#include <cstdint>
#include <cstdlib>

#include "PerformanceModel.h"

namespace Vicuna2 {

class VectorLSElmDelay : public ResourceModel {
public:
  VectorLSElmDelay(PerformanceModel *parent_)
      : ResourceModel("VectorLSElmDelay", parent_) {
    vlen_ = std::stoi(std::getenv("VLEN"));
  };

  uint64_t *vtype_ptr;
  uint64_t *lsWidth_ptr;

  int getDelay(void) { return 2 * vlen_ / lsWidth_ptr[getInstrIndex()]; }

private:
  uint64_t vlen_;
};

} // namespace Vicuna2
