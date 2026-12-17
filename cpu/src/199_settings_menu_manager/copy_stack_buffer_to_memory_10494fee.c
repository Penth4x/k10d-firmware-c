/* @k10d copy_stack_buffer_to_memory_10494fee @ 0x10494fee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 199_settings_menu_manager (address-natural: after copy_two_blocks_into_object 0x10494f30)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void copy_stack_buffer_to_memory_10494fee(int param_1,int param_2)

{
  int iVar1;
  uintptr_t sp;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_18;
    uint8_t auStack_14[8];
    uint8_t tail_[4];
  } frame_;
  int iVar2;
  
  FUN_1045c290((int)(frame_.auStack_14), (int)(param_2 + 0x80));
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((int)&frame_.uStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
