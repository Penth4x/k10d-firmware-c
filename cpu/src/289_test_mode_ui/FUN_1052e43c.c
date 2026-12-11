/* @k10d FUN_1052e43c @ 0x1052e43c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 289_test_mode_ui (address-natural: after free_heap_if_flagged_1052e424 0x1052e424)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1052e43c(uint32_t param_1,uint32_t param_2,int param_3,uint32_t param_4,int param_5,
                 int param_6)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = *(ushort *)(param_3 * 2 + 0x105fa04a/*ROM*/);
  uVar2 = *(ushort *)(param_5 * 2 + 0x105fa086/*ROM*/);
  *(short *)(param_6 + 8) =
       (short)(((uint)*(ushort *)(param_3 * 2 + 0x105fa02c/*ROM*/) *
                (uint)*(ushort *)(param_5 * 2 + 0x105fa068/*ROM*/) >> 0xd & 0xffff) *
               (uint)*(ushort *)(param_6 + 8) >> 0xd);
  *(short *)(param_6 + 0xe) =
       (short)(((uint)uVar1 * (uint)uVar2 >> 0xd & 0xffff) * (uint)*(ushort *)(param_6 + 0xe) >> 0xd
              );
  return;
}
