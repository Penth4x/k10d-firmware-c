/* @k10d build_and_send_buffered_message @ 0x1039ce00
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a message buffer from object fields and a count, then dispatches it via a
 *   virtual call.
 * summary:
 *   The function retrieves two sub-objects from param_2 via virtual calls (slots at offsets
 *   0x1c and 0x2c). It calculates a size based on param_4 and param_3 using a 0x18-byte
 *   stride, passing the result to store_word_to_pointer_1045bd48. It then copies 8 bytes
 *   from a local stack area to auStack_30 and invokes a virtual method on param_2 (slot at
 *   offset 0x14) with this buffer. Finally, it calls cleanup functions
 *   free_heap_block_if_flagged_1045bc54 and free_heap_if_flagged_1045c402 on the local
 *   buffers.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"

/* WARNING: Type propagation algorithm not settling */

void build_and_send_buffered_message(uint32_t param_1,int param_2,int param_3,int param_4)

{
  short sVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  /* stock frame offsets 0x34..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int iStack_34;
    uint8_t auStack_30[8];
    uint32_t auStack_28[2];
    uint8_t auStack_20[24];
  } frame_;
  frame_.iStack_34 = param_4;
  (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[5].fn)
            (&frame_.auStack_28[0],((vtbl_entry*)(*(int *)(param_2 + 0xc)))[5].adj + param_2);
  (((vtbl_entry*)(*(int *)(param_2 + 0xc)))[3].fn)
            (frame_.auStack_20,((vtbl_entry*)(*(int *)(param_2 + 0xc)))[3].adj + param_2);
  uVar3 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(&frame_.auStack_28[0]));
  if (((frame_.iStack_34 + -1) * 0x18 + 0x20U & 0xffff) < uVar3) {
    param_3 = param_3 + frame_.iStack_34;
    iVar4 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(&frame_.auStack_28[0]));
    uVar3 = ((param_3 + -1) * 0x18 + 0x20U & 0xffff) - iVar4;
  }
  else {
    uVar3 = (param_3 + -1) * 0x18 + 0x20U & 0xffff;
  }
  gui_point_set_x((GuiPoint *)(void *)frame_.auStack_20, uVar3);
  iVar2 = *(int *)(param_2 + 0xc);
  sVar1 = *(short *)(iVar2 + 0x10);
  iVar4 = 8;
  do {
    iVar5 = iVar4 + -4;
    *(uint32_t *)(frame_.auStack_30 + iVar4 + -4) = *(uint32_t *)((int)&frame_.auStack_28[1] + iVar4);
    iVar4 = iVar5;
  } while (iVar5 != 0);
  (((vtbl_entry*)(iVar2))[2].fn)(sVar1 + param_2,frame_.auStack_30);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_30, 2);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_20, 2);
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(&frame_.auStack_28[0]), 2);
  return;
}
