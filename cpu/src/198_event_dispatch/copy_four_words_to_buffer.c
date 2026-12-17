/* @k10d copy_four_words_to_buffer @ 0x10493c50
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after copy_stack_bytes_to_buffer 0x10493c26)
 * purpose:
 *   Reached from the candidate only through 19 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void copy_four_words_to_buffer(int param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  uintptr_t sp;
  /* stock frame offsets 0x3c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_3c[12];
    uint32_t uStack_30;
    uint8_t auStack_2c[32];
    uint8_t tail_[4];
  } frame_;
  iVar1 = *(int *)(*param_2 + 0x20);
  (((vtbl_entry*)(iVar1))[3].fn)(frame_.auStack_3c,*param_2 + (int)((vtbl_entry*)(iVar1))[3].adj);
  copy_struct_via_stack(frame_.auStack_2c,frame_.auStack_3c);
  destroy_text_widget(frame_.auStack_3c,2);
  iVar1 = 8;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)(iVar2 + param_1) = *(uint32_t *)((int)&frame_.uStack_30 + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  return;
}
