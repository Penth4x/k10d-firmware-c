/* @k10d copy_stack_buffer_to_memory_104e77d6 @ 0x104e77d6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 253_factory_screen_manager (address-natural: after update_three_object_fields 0x104e7688)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void copy_stack_buffer_to_memory_104e77d6(int param_1,int param_2)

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
  
  (((vtbl_entry*)(*(int *)(param_2 + 0x1c)))[3].fn)
            (frame_.auStack_14,param_2 + 0x10 + (int)((vtbl_entry*)(*(int *)(param_2 + 0x1c)))[3].adj);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((int)&frame_.uStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
