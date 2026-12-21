/* @k10d register_menu_item_with_status_104cf4e6 @ 0x104cf4e6
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 240_menu_event_system (unit names are model-proposed)
 * purpose:
 *   Constructs a two-byte command from a local state buffer and dispatches it to a
 *   companion object.
 * summary:
 *   The function initializes a local state structure via heap_alloc_one_byte_1045926e, then
 *   reads two 16-bit values (or a 32-bit value split into bytes) using
 *   return_global_word_104592ce and return_global_word_104592d8. It formats these values
 *   into a buffer using format_string_to_buffer_10545140 with a base address in ROM
 *   (0x105b97e4 or 0x105b9800). It then retrieves an object pointer from param_1+0x38 via
 *   menu_item_register, sends the formatted buffer to it using gui_glyph_text_draw, and finally
 *   invokes a virtual method (slot 2) on that object with an argument of 1. The function
 *   cleans up the local state with heap_free_if_flagged.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"
#include "ui_screen_base.h"
#include "gui_glyph_text.h"

void register_menu_item_with_status_104cf4e6(int param_1,int param_2)

{
  ushort uVar4;
  ushort uVar5;
  int iVar1;
  uint uVar2;
  void *pvVar3;
  char *pcVar6;
  /* stock frame offsets 0x80..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_80[8];
    uint8_t pad_0_[28];
    byte abStack_5c[83];
    uint8_t uStack_9;
  } frame_;
  camera_model_info_new((int)&frame_.uStack_9);
  if (param_2 == 0) {
    uVar4 = camera_model_info_get_fw_major();
    uVar5 = camera_model_info_get_fw_major();
    pcVar6 = (char *)0x105b9800/*ROM*/;
    format_string_to_buffer_10545140(frame_.abStack_5c,pcVar6,(int)(uint)uVar4 >> 8,(int)(uVar5 & 0xff));
  }
  else {
    uVar4 = camera_model_info_get_fw_major();
    uVar5 = camera_model_info_get_fw_major();
    iVar1 = camera_model_info_get_fw_minor((uint32_t)(&frame_.uStack_9));
    uVar2 = camera_model_info_get_fw_minor((uint32_t)(&frame_.uStack_9));
    pcVar6 = (char *)0x105b97e4/*ROM*/;
    format_string_to_buffer_10545140(frame_.abStack_5c,pcVar6,(int)(uint)uVar4 >> 8,(int)(uVar5 & 0xff),iVar1 >> 8,(int)(uVar2 & 0xff));
  }
  pvVar3 = (void *)menu_item_register(*(int *)(param_1 + 0x38),0x4000001);
  gui_glyph_text_draw(pvVar3,frame_.abStack_5c);
  (((vtbl_entry*)(*(int *)((int)pvVar3 + 0xc)))[1].fn)
            ((int)pvVar3 + (int)*(short *)(*(int *)((int)pvVar3 + 0xc) + 8),1);
  camera_model_info_delete(&frame_.uStack_9,2);
  return;
}
