/* @k10d release_object_at_offset_0x2c_1036f2b4 @ 0x1036f2b4
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 027_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Calls an init helper, then conditionally releases and frees the pointer stored at
 *   offset 0x2c of the input object.
 * summary:
 *   First calls call_helper_on_struct_field_1036c46c unconditionally. If the pointer at
 *   param_1+0x2c is non-null, it calls call_helper_on_struct_field_1036c41a with that
 *   pointer and a flag of 1, then calls ui_screen_remove_table_entry twice with values
 *   0x10 and 0xf, and finally calls ui_screen_request_sync_code4 on the pointer. The sequence
 *   suggests a teardown or cleanup operation on a sub-object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void release_object_at_offset_0x2c_1036f2b4(void *param_1)

{
  call_helper_on_struct_field_1036c46c();
  if (*(void **)((int)param_1 + 0x2c) != 0) {
    call_helper_on_struct_field_1036c41a(param_1,*(void **)((int)param_1 + 0x2c),1);
    ui_screen_remove_table_entry(*(void **)((int)param_1 + 0x2c),0x10);
    ui_screen_remove_table_entry(*(void **)((int)param_1 + 0x2c),0xf);
    ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)*(void **)((int)param_1 + 0x2c));
  }
  return;
}
