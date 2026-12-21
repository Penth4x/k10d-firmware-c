/* @k10d process_sensor_readout_buffer_104cb0b2 @ 0x104cb0b2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 236_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes and processes a sensor data buffer, performing validation and
 *   transformation steps before finalizing the result.
 * summary:
 *   The function allocates three local objects via cls_105b9458_new and retrieves pointers
 *   from param_1 (offsets 0x60 and 0x64), falling back to the local objects if null. It
 *   calls propagate_state_to_three_objects and process_sensor_readout_request_104c50e4 to
 *   process the data, then uses set_object_state_and_notify to check status codes (0xc0001)
 *   at steps 6, 7, 8, and 9. It manipulates 16-bit values from
 *   return_first_word_1045c514/1045c51e and passes them to playback_viewport_init,
 *   suggesting a data conversion or scaling operation. On failure, it sets error flags at
 *   param_1+0x210/0x214 and calls compare_two_structs_by_mode. Finally, it cleans up the
 *   local objects.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "playback_viewport.h"

/* WARNING: Type propagation algorithm not settling */

void process_sensor_readout_buffer_104cb0b2(int param_1)

{
  cls_105b9458 *pcVar1;
  int iVar2;
  uint32_t uVar3;
  uint uVar4;
  uint uVar5;
  cls_105b9458 *pcVar6;
  int iVar7;
  int *piVar8;
  uint32_t auStack_704[2];
  struct {   /* stock frame layout: SP-0x6c4 .. SP-0x18 (0x6ac bytes: auStack_74 is 0x5c bytes) */
    uint uStack_6c4;  /* +0x00 */
    uint32_t auStack_6c0[1];  /* +0x04 */
    uint32_t uStack_6bc;  /* +0x08 */
    uint8_t auStack_6b8[8];  /* +0x0c */
    cls_105b9458 cStack_6b0;  /* +0x14 */
    cls_105b9458 cStack_49c;  /* +0x228 */
    cls_105b9458 cStack_288;  /* +0x43c */
    uint32_t auStack_74[11];  /* +0x650 */
    int iStack_48;  /* +0x67c */
    uint8_t _pad_680[44];  /* +0x680..+0x6ab: tail of 0x5c-byte struct at auStack_74 */
  } _cfg_6c4;
  struct {   /* stock frame layout: SP-0x1c .. SP-0x8 (0x14 bytes, merged) */
    uint32_t uStack_1c;  /* +0x00 */
    uint8_t auStack_18[4];  /* +0x04 */
    uint32_t uStack_14;  /* +0x08 */
    uint8_t auStack_10[8];  /* +0x0c */
  } _cfg_1c;
  
  piVar8 = (int *)auStack_704;
  cls_105b9458_new(&_cfg_6c4.cStack_6b0);
  cls_105b9458_new(&_cfg_6c4.cStack_49c);
  cls_105b9458_new(&_cfg_6c4.cStack_288);
  pcVar1 = *(cls_105b9458 **)(param_1 + 100);
  if (pcVar1 == (cls_105b9458 *)0x0) {
    pcVar1 = &_cfg_6c4.cStack_6b0;
  }
  pcVar6 = *(cls_105b9458 **)(param_1 + 0x60);
  if (pcVar6 == (cls_105b9458 *)0x0) {
    pcVar6 = &_cfg_6c4.cStack_49c;
  }
  propagate_state_to_three_objects(param_1,pcVar1,pcVar6,*(int *)(param_1 + 0x5c));
  iVar2 = process_sensor_readout_request_104c50e4(param_1,pcVar1);
  iVar2 = set_object_state_and_notify(param_1,iVar2,0xc0001,6);
  if (iVar2 == 0) goto code_r0x104cb3be;
  uVar3 = dispatch_param_based_on_flag(param_1,pcVar1,pcVar6);
  iVar2 = set_object_state_and_notify(param_1,uVar3,0xc0001,7);
  if (iVar2 == 0) goto code_r0x104cb3be;
  playback_viewport_new((PlaybackViewport *)(uintptr_t)(_cfg_6c4.auStack_74));
  uVar4 = gui_size_get_width((const GuiSize *)(const void *)(param_1 + 0x54));
  uVar5 = gui_size_get_height((const GuiSize *)(const void *)(param_1 + 0x54));
  copy_two_words_from_param2((int)_cfg_1c.auStack_18,(int)pcVar6);
  iVar2 = 8;
  do {
    iVar7 = iVar2 + -4;
    *(uint32_t *)((int)&_cfg_6c4.uStack_6c4 + iVar2) = *(uint32_t *)((int)&_cfg_1c.uStack_1c + iVar2);
    iVar2 = iVar7;
  } while (iVar7 != 0);
  _cfg_6c4.uStack_6c4 = gui_size_get_width((const GuiSize *)(const void *)_cfg_6c4.auStack_6c0);
  _cfg_6c4.uStack_6c4 = _cfg_6c4.uStack_6c4 & 0xffff;
  copy_two_words_from_param2((int)_cfg_1c.auStack_10,(int)pcVar6);
  iVar2 = 8;
  do {
    iVar7 = iVar2 + -4;
    *(uint32_t *)(_cfg_6c4.auStack_6b8 + iVar2 + -4) = *(uint32_t *)((int)&_cfg_1c.uStack_14 + iVar2);
    iVar2 = iVar7;
  } while (iVar7 != 0);
  uVar3 = gui_size_get_height((const GuiSize *)(const void *)_cfg_6c4.auStack_6b8);
  *(short *)((int)piVar8 + 2) = (short)uVar3;
  *(uint16_t *)((int)piVar8 + 6) = 100;
  playback_viewport_init((PlaybackViewport *)(uintptr_t)(_cfg_6c4.auStack_74),uVar4 & 0xffff,uVar5 & 0xffff,_cfg_6c4.uStack_6c4,*(uint16_t *)((int)piVar8 + 2),
               *(uint16_t *)((int)piVar8 + 6));
  gui_size_delete((GuiSize *)(void *)_cfg_6c4.auStack_6b8, 2);
  gui_size_delete((GuiSize *)(void *)_cfg_6c4.auStack_6c0, 2);
  if (*(char *)(param_1 + 0x6c) == '\0') {
    uVar3 = 5;
  }
  else {
    uVar3 = read_struct_field_at_index_104c2890(&pcVar6->field_0x34,0);
  }
  playback_viewport_set_exif_orientation((PlaybackViewport *)(uintptr_t)(_cfg_6c4.auStack_74),uVar3);
  playback_viewport_get_origin((void *)(uintptr_t)(_cfg_6c4.auStack_6b8),(PlaybackViewport *)(uintptr_t)(_cfg_6c4.auStack_74));
  copy_two_words_from_param2((int)_cfg_6c4.auStack_6c0,(int)pcVar6);
  iVar2 = gui_size_equals((const GuiSize *)(const void *)_cfg_6c4.auStack_6b8, (const GuiSize *)(const void *)_cfg_6c4.auStack_6c0);
  gui_size_delete((GuiSize *)(void *)_cfg_6c4.auStack_6c0, 2);
  gui_size_delete((GuiSize *)(void *)_cfg_6c4.auStack_6b8, 2);
  if (iVar2 == 0) {
    *piVar8 = *(uint32_t *)(param_1 + 0x68);
    iVar2 = dispatch_exposure_mode_handler(param_1,_cfg_6c4.auStack_74,(int)pcVar6,(int)&_cfg_6c4.cStack_288,*piVar8);
    iVar2 = set_object_state_and_notify(param_1,iVar2,0xc0001,8);
    if (iVar2 != 0) {
      pcVar6 = &_cfg_6c4.cStack_288;
      goto LAB_104cb384;
    }
  }
  else {
LAB_104cb384:
    iVar2 = compare_two_structs_by_mode(param_1,_cfg_6c4.iStack_48,pcVar6,*(void **)(param_1 + 0x5c));
    iVar2 = set_object_state_and_notify(param_1,iVar2,0xc0001,9);
    if (iVar2 != 0) {
      *(uint32_t *)(param_1 + 0x214) = 1;
      *(uint32_t *)(param_1 + 0x210) = 0xc0001;
    }
  }
  playback_viewport_delete((PlaybackViewport *)(uintptr_t)(_cfg_6c4.auStack_74),2);
code_r0x104cb3be:
  cls_105b9458_delete(&_cfg_6c4.cStack_288,2);
  cls_105b9458_delete(&_cfg_6c4.cStack_49c,2);
  cls_105b9458_delete(&_cfg_6c4.cStack_6b0,2);
  return;
}
