/* @k10d camera_settings_store_apply_brand_overrides @ 0x10484836
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Sends change notifications for specific settings fields when the working copy is
 *   active.
 * summary:
 *   Checks if the object's field at offset 4 is 1. If so, it calls field_setter six times
 *   with specific IDs (0x54, 0x164, 0xb0) for both the working copy (offset 0x14) and the
 *   master copy (offset 0xc). The caller settings_refresh_working_copy suggests this is
 *   part of a settings update workflow.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void camera_settings_store_apply_brand_overrides(cls_105ab904 *obj)

{
  uint32_t *words = (uint32_t *)obj;

  if (words[1] == 1) {
    int working_copy_addr = (int)obj + 0x14;
    field_setter(working_copy_addr, 0x54, 1);
    field_setter(words[3], 0x54, 1);
    field_setter(working_copy_addr, 0x164, 1);
    field_setter(words[3], 0x164, 1);
    field_setter(working_copy_addr, 0xb0, 1);
    field_setter(words[3], 0xb0, 1);
  }
  return;
}
