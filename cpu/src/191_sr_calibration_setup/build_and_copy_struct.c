/* @k10d build_and_copy_struct @ 0x1048d85c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after call_helper_if_two_fields_set 0x1048d844)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void build_and_copy_struct(int param_1,uint16_t *param_2)

{
  int iVar1;
  int iVar2;
  uintptr_t sp;
  /* stock frame offsets 0x40..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t* apuStack_40[5];
    uint32_t auStack_2c[1];
    uint32_t auStack_28[5];
    uint32_t auStack_14[2];
    uint8_t tail_[4];
  } frame_;
  alloc_and_zero_two_words_1045bc0e(frame_.auStack_2c);
  store_two_words_to_memory(frame_.auStack_2c,*param_2,param_2[1]);
  frame_.apuStack_40[0] = frame_.auStack_28 + 1;
  allocate_and_init_widget(frame_.apuStack_40[0]);
  copy_eight_bytes_1045bf68(frame_.apuStack_40[0],frame_.auStack_2c);
  alloc_and_zero_two_words_1045c3bc(frame_.auStack_14);
  iVar1 = *(int *)(param_2 + 0x12);
  if (iVar1 != 0) {
    write_two_words_to_memory(frame_.auStack_14,*(uint16_t *)(iVar1 + 0xc),*(uint16_t *)(iVar1 + 0xe));
  }
  copy_four_words(frame_.apuStack_40[0],frame_.auStack_14);
  iVar1 = 0x10;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)((int)frame_.apuStack_40 + iVar1) = *(uint32_t *)((int)frame_.auStack_28 + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  free_heap_if_flagged_1045c402(frame_.auStack_14,2);
  destroy_text_widget(frame_.apuStack_40[0],2);
  free_heap_block_if_flagged_1045bc54(frame_.auStack_2c,2);
  iVar1 = 0x10;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)(iVar2 + param_1) = *(uint32_t *)((int)frame_.apuStack_40 + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  return;
}
