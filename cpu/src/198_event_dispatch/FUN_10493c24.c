/* @k10d FUN_10493c24 @ 0x10493c24
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after call_helper_and_set_flag_10493c08 0x10493c08)
 * purpose:
 *   Reached from the candidate only through 16 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10493c24(int param_1,uint32_t *param_2)

{
  int iVar1;
  uintptr_t sp;
  /* stock frame offsets 0x18..0xc: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_18;
    uint8_t auStack_14[8];
  } frame_;
  int iVar2;
  
  FUN_1048cbd4((int)(frame_.auStack_14), (ushort *)(*param_2));
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((int)&frame_.uStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
