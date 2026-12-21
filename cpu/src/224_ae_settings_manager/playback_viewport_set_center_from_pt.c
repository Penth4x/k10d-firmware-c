/* @k10d playback_viewport_set_center_from_pt @ 0x104bbe6e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 196 bytes)
 * unit: 224_ae_settings_manager (address-natural: after playback_viewport_get_view_offset 0x104bbd3a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void playback_viewport_set_center_from_pt(int param_1,uint32_t *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint32_t **ppuVar5;
  /* stock frame offsets 0x40..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t* apuStack_40[5];
    uint32_t uStack_2c;
    uint32_t auStack_28[7];
    uint8_t tail_[4];
  } frame_;
  playback_viewport_get_pan_offset(frame_.apuStack_40 + 3,(int)param_2);
  playback_viewport_get_view_offset(&frame_.uStack_2c,param_2);
  iVar1 = read_first_word_1045bd4c(&frame_.uStack_2c);
  ppuVar5 = frame_.apuStack_40 + 3;
  iVar2 = return_first_word_1045c514(ppuVar5);
  iVar3 = get_second_word_of_struct(&frame_.uStack_2c);
  iVar4 = read_struct_field_at_offset_4(ppuVar5);
  frame_.apuStack_40[0] = frame_.auStack_28 + 1;
  alloc_two_word_pair_1045bc2e(frame_.apuStack_40[0],iVar1 + (iVar2 - 1U >> 1),iVar3 + (iVar4 - 1U >> 1));
  iVar1 = 8;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)((int)frame_.apuStack_40 + iVar1) = *(uint32_t *)((int)frame_.auStack_28 + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  free_heap_block_if_flagged_1045bc54(frame_.apuStack_40[0],2);
  free_heap_block_if_flagged_1045bc54(&frame_.uStack_2c,2);
  free_heap_if_flagged_1045c402(ppuVar5,2);
  iVar1 = 8;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)(iVar2 + param_1) = *(uint32_t *)((int)frame_.apuStack_40 + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  return;
}
