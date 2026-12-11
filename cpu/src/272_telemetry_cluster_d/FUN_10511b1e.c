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
int FUN_10511b1e(int param_1)

{
  uintptr_t sp;
  int tbr;
  /* stock frame offsets 0xc..0x4: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_c[4];
    uint uStack_8;
  } frame_;
  (*(code *)(tbr + 0x2fc))(frame_.auStack_c);
  return ((frame_.uStack_8 >> 4) - *(int *)(param_1 + 0x6b4)) * 0x10;
}
