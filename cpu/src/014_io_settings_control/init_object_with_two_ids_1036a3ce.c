/* @k10d init_object_with_two_ids_1036a3ce @ 0x1036a3ce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling a helper on a sub-structure at offset 0x14 and setting
 *   two fields to 0x80.
 * summary:
 *   The function first calls call_helper_on_struct_field_1036c46c with no arguments. It
 *   then computes a pointer to the sub-structure at offset 0x14 of param_1. It calls
 *   call_helper_on_struct_field_1036c41a with param_1, this sub-structure pointer, and the
 *   value 1. It subsequently calls ui_screen_upsert_table_entry twice on the sub-
 *   structure pointer, setting fields at indices 6 and 0x12 to the value 0x80. Finally, it
 *   calls ui_screen_request_sync_code4 on the sub-structure pointer. The specific roles of the
 *   callees and the object are not determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void init_object_with_two_ids_1036a3ce(cls_10557b38 *obj)

{
  uint32_t *sub_obj;

  call_helper_on_struct_field_1036c46c();
  sub_obj = &obj->field_0x14;
  call_helper_on_struct_field_1036c41a(obj, sub_obj, 1);
  ui_screen_upsert_table_entry(sub_obj, 6, 0x80);
  ui_screen_upsert_table_entry(sub_obj, 0x12, 0x80);
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)sub_obj);
  return;
}
