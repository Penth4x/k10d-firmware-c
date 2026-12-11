/* @k10d FUN_104599ac @ 0x104599ac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 48 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after mbx_receive_message_1045994c 0x1045994c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104599ac(uint32_t *param_1)

{
  uint32_t uVar1;
  int iVar2;
  uintptr_t sp;
  int tbr;
  /* stock frame offsets 0xc..0x4: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_c;
    int iStack_8;
  } frame_;
  frame_.uStack_c = 0;
  frame_.iStack_8 = 0;
  iVar2 = (*(code *)(tbr + 0x2fc))((int)(short)*param_1,&frame_.uStack_c);
  uVar1 = 0;
  if ((iVar2 == 0) && (frame_.iStack_8 != 0)) {
    uVar1 = 1;
  }
  return uVar1;
}
