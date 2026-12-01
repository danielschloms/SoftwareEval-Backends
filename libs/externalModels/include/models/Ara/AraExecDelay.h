#pragma once
// Busy time of the executing Ara unit. See rtl/ara/TIMING.md.
#include <algorithm>
#include <cstdint>

#include "PerformanceModel.h"
#include "models/Ara/AraCommon.h"

namespace Ara {

// Busy time of the executing unit (start -> last result written).
class AraExecDelay : public ResourceModel {
public:
  AraExecDelay(PerformanceModel *parent_) : ResourceModel("AraExecDelay", parent_) {}
  uint64_t *araUnit_ptr, *araExec_ptr, *vtype_ptr, *vl_ptr, *lsWidth_ptr, *sldOffset_ptr;

  // Execution kinds beyond the plain unit throughput.
  enum Kind : uint8_t { PLAIN = 0, NARROW, WIDE, DIV, RED, SLIDE, MASK, ELEM_MEM, GATHER };

  // Start-up from the sequencer to the first result.
  static constexpr int Startup = 5;
  static constexpr int LaneBytes = 8 * NrLanes; // 16 B/cycle
  static constexpr int MemBytes = 8;            // 64-bit AXI
  static constexpr int ReductionTail = 170;     // measured vredsum e8/m1 ~190 total

  int getDelay() {
    auto i = getInstrIndex();
    uint64_t vl = vl_ptr[i], vtype = vtype_ptr[i];
    uint64_t bytes = opBytes(vl, vtype, lsWidth_ptr[i]);
    uint64_t lanePass = ceilDiv(bytes, LaneBytes);
    switch (araExec_ptr[i]) {
    case NARROW: return Startup + 2 * lanePass;
    case WIDE:   return Startup + 2 * lanePass;
    case DIV:    return Startup + ceilDiv(vl, NrLanes) * (8 * sewBytes(vtype) + 2);
    case RED:    return Startup + lanePass + ReductionTail;
    case SLIDE: {
      // power-of-two amounts in one pass, others in popcount(amount) passes
      unsigned passes = std::max(1, __builtin_popcountll(sldOffset_ptr[i]));
      return Startup + passes * lanePass;
    }
    case MASK:     return Startup + ceilDiv(VLENB * 8, 64 * NrLanes);
    case ELEM_MEM: return Startup + (3 * vl) / 2;
    case GATHER:   return Startup + 2 * vl / NrLanes;
    default:
      if (araUnit_ptr[i] == VLDU || araUnit_ptr[i] == VSTU)
        return Startup + ceilDiv(bytes, MemBytes);
      return Startup + lanePass;
    }
  }
};

} // namespace Ara
