/* @k10d copy_struct_with_two_subobjects_1048d3e6 @ 0x1048d3e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 189_settings_manager (address-natural: after dispatch_virtual_slot_if_flags_clear 0x1048d3a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void copy_struct_with_two_subobjects_1048d3e6(int param_1,uint16_t *param_2)

{
  int iVar1;
  int iVar2;
  uintptr_t sp;
  /* stock frame offsets 0x40..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t* apuStack_40[5];
    uint32_t auStack_2c[2];
    uint32_t auStack_24[4];
    uint32_t auStack_14[1];
    uint32_t uStack_10;
    uint8_t tail_[4];
  } frame_;
  /* stk_frame (stack0xfffffff4, entry SP - 0xc) is a position in the same stock frame as frame_ (entry SP - 0x40), not a separate buffer */
  uint8_t *const stk_frame = (uint8_t *)&frame_ + 0x34;
  alloc_and_zero_two_words_1045bc0e(frame_.auStack_2c);
  store_two_words_to_memory(frame_.auStack_2c,*param_2,param_2[1]);
  frame_.apuStack_40[0] = (uint8_t *)0xffffffe8;
  allocate_and_init_widget(frame_.auStack_24);
  copy_eight_bytes_1045bf68(frame_.auStack_24,frame_.auStack_2c);
  alloc_and_zero_two_words_1045c3bc(frame_.auStack_14);
  write_two_words_to_memory(frame_.auStack_14,param_2[0x13],param_2[0x14]);
  copy_four_words(frame_.auStack_24,frame_.auStack_14);
  frame_.apuStack_40[0] = ((uint8_t *)stk_frame + 0x0) + (int)frame_.apuStack_40[0];
  iVar2 = 0x10;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)((int)frame_.apuStack_40 + iVar2) = *(uint32_t *)(frame_.apuStack_40[0] + iVar1);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  free_heap_if_flagged_1045c402(frame_.auStack_14,2);
  destroy_text_widget(frame_.auStack_24,2);
  free_heap_block_if_flagged_1045bc54(frame_.auStack_2c,2);
  iVar2 = 0x10;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((int)frame_.apuStack_40 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
