/* @k10d populate_ui_text_fields @ 0x1051c312
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 275_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies three variable-length strings into a UI object and formats a version number into
 *   the third field.
 * summary:
 *   The function initializes a local buffer (heap_alloc_one_byte_1045926e), then copies
 *   three variable-length strings from a source object (via return_pentax_corp_string_ptr,
 *   return_pentax_k10d_string_104592f4, and a virtual call at 0x10459346) into offsets
 *   0x18, 0x2c, and 0x40 of param_1, null-terminating each. It formats a numeric value from
 *   camera_model_info_get_fw_major() into a 'Ver . ' template and appends it to the third
 *   field. Finally, it calls heap_free_if_flagged to finalize the buffer and returns 1. The
 *   caller is a virtual method slot 2 of a UI class, suggesting this populates a status or
 *   info panel.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"
#include "rom_product_info.h"

uint32_t populate_ui_text_fields(cls_105d6ce0 *param_1)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  ushort uVar4;
  uint8_t *puVar5;
  /* stock frame offsets 0x16..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t pad_0_[2];
    char acStack_16[13];
    uint8_t uStack_9;
  } frame_;
  camera_model_info_new((int)&frame_.uStack_9);
  fill_byte_array(&param_1->field_0x18,0x20,0x14);
  iVar1 = (uintptr_t)(camera_model_info_get_maker_corp((uint32_t)(&frame_.uStack_9)));
  pcVar2 = (char *)camera_model_info_get_maker_corp((uint32_t)(&frame_.uStack_9));
  iVar3 = count_string_bytes(pcVar2);
  while (iVar3 != 0) {
    iVar3 = iVar3 + -1;
    ((uint8_t *)&param_1->field_0x18)[iVar3] = *(uint8_t *)(iVar3 + iVar1);
  }
  param_1->field_0x2b = 0;
  fill_byte_array(&param_1->field_0x2c,0x20,0x14);
  iVar1 = (uintptr_t)(camera_model_info_get_model_name((uint32_t)(&frame_.uStack_9)));
  pcVar2 = (char *)camera_model_info_get_model_name((uint32_t)(&frame_.uStack_9));
  iVar3 = count_string_bytes(pcVar2);
  while (iVar3 != 0) {
    iVar3 = iVar3 + -1;
    ((uint8_t *)&param_1->field_0x2c)[iVar3] = *(uint8_t *)(iVar3 + iVar1);
  }
  param_1->field_0x3f = 0;
  builtin_strncpy(frame_.acStack_16 + 1,"Ver  .  ",9);
  uVar4 = camera_model_info_get_fw_major();
  frame_.acStack_16[7] = (char)((uVar4 & 0xff) / 10);
  frame_.acStack_16[5] = (char)(uVar4 >> 8) + '0';
  frame_.acStack_16[8] = (char)uVar4 + frame_.acStack_16[7] * -10 + '0';
  frame_.acStack_16[7] = frame_.acStack_16[7] + '0';
  puVar5 = &param_1->field_0x40;
  fill_byte_array(puVar5,0x20,0x18);
  iVar1 = rom_info_get_model_name(&frame_.uStack_9);
  pcVar2 = (char *)rom_info_get_model_name(&frame_.uStack_9);
  iVar3 = count_string_bytes(pcVar2);
  while (iVar3 != 0) {
    iVar3 = iVar3 + -1;
    puVar5[iVar3] = *(uint8_t *)(iVar3 + iVar1);
  }
  pcVar2 = (char *)rom_info_get_model_name(&frame_.uStack_9);
  iVar1 = count_string_bytes(pcVar2);
  iVar3 = count_string_bytes(frame_.acStack_16 + 1);
  while (iVar3 != 0) {
    puVar5[iVar3 + -1 + iVar1 + 1] = frame_.acStack_16[iVar3];
    iVar3 = iVar3 + -1;
  }
  param_1->field_0x57 = 0;
  camera_model_info_delete(&frame_.uStack_9,2);
  return 1;
}
