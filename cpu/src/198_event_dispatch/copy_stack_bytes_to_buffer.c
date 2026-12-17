/* @k10d copy_stack_bytes_to_buffer @ 0x10493c24
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after call_helper_and_set_flag_10493c08 0x10493c08)
 * purpose:
 *   Reached from the candidate only through 16 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void copy_stack_bytes_to_buffer(int param_1,uint32_t *param_2)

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
  
  copy_two_words_to_buffer((int)(frame_.auStack_14), (ushort *)(*param_2));
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((int)&frame_.uStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
