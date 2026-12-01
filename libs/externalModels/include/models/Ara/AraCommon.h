#pragma once
// Constants and helpers shared by the Ara models (2 lanes, VLEN 2048). See rtl/ara/TIMING.md.
#include <array>
#include <cstdint>

namespace Ara {

// Units with their instruction queue depths (ara_pkg.sv).
enum Unit : uint8_t { VALU = 0, VMFPU, VLDU, VSTU, SLDU, MASKU, NONE, NR_UNITS };
inline constexpr std::array<unsigned, NR_UNITS> QueueDepth = {4, 4, 4, 4, 2, 1, 1};
inline constexpr unsigned NrVInsn = 8;
inline constexpr unsigned NrLanes = 2;
inline constexpr unsigned VLENB = 256;

// vtype helpers
inline unsigned sewBytes(uint64_t vtype) { return 1u << ((vtype >> 3) & 7); }
// Number of registers in a group (fractional LMUL -> 1).
inline unsigned groupRegs(uint64_t vtype) {
  unsigned lmul = vtype & 7;
  return lmul < 4 ? 1u << lmul : 1u;
}

// Answer classes: how long CVA6 waits for Ara's response (A_DISP -> commit).
enum AnswerClass : uint8_t {
  ANS_ARITH = 0,  // 1 cycle
  ANS_VSET,       // vl returned to rd
  ANS_LOAD,       // unit-stride load: address/exception check
  ANS_STORE,      // unit-stride store: data sent at 8 B/cycle
  ANS_ELEM,       // strided / indexed / segment: one AXI request per element
  ANS_SCALAR,     // scalar result (vmv.x.s, vcpop, vfirst)
  ANS_CSR         // vector CSR access (Ara idle)
};

inline uint64_t vlElems(uint64_t vl) { return vl; }
inline uint64_t ceilDiv(uint64_t a, uint64_t b) { return (a + b - 1) / b; }

// Bytes touched by the instruction: vl elements of EEW (memory) or SEW.
inline uint64_t opBytes(uint64_t vl, uint64_t vtype, uint64_t lsWidth) {
  uint64_t eew = lsWidth ? lsWidth / 8 : sewBytes(vtype);
  return vl * eew;
}

} // namespace Ara
