/* @k10d FUN_10511b1e @ 0x10511b1e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 56 bytes)
 * unit: 272_telemetry_cluster_d (address-natural: after compare_two_short_pairs_10511af8 0x10511af8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"
int FUN_10511b1e(int param_1)

{
  uintptr_t sp;
  /* stock frame offsets 0xc..0x4: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_c[4];
    uint uStack_8;
  } frame_;
  uint32_t w0, x;
  __trap_call_kernel_service_with_param(frame_.auStack_c);     /* stock: int #0x40, r12 = 0x1000e9d8; fills fp-8..fp-1 */
  /* stock 0x10511b32..: the 64-bit (w0:w1) - (+0x6b0:+0x6b4), shifted right 4 then left 4 -- the low word of it */
  w0 = *(uint32_t *)frame_.auStack_c;
  x = (((w0 - *(uint32_t *)(param_1 + 0x6b0)) & 0xf) << 28) | (frame_.uStack_8 >> 4);
  return (int)((x - *(uint32_t *)(param_1 + 0x6b4)) << 4);
}
