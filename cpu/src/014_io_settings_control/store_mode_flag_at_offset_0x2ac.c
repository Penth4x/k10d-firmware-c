/* @k10d store_mode_flag_at_offset_0x2ac @ 0x1036a702
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Calls two helpers and stores a boolean (result==3) into the object at offset 0x2ac.
 * summary:
 *   The function calls get_or_create_singleton_object_1036c796 and passes its result to
 *   read_array_element_bounded with argument 2. It then calls an unknown function at
 *   0x1036e97c and writes a 1-bit flag (true if the return value equals 3) into the memory
 *   location param_1 + 0x2ac. The specific subsystem is not identifiable from the provided
 *   callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void store_mode_flag_at_offset_0x2ac(cls_10557b38 *obj)

{
  uint32_t singleton_handle;
  int mode_query_result;

  singleton_handle = get_or_create_singleton_object_1036c796();
  read_array_element_bounded((uint32_t *)singleton_handle, 2);
  mode_query_result = ((uint32_t (*)())FUN_1036e97c)();
  obj->field_0x2ac = (uint)(mode_query_result == 3);
  return;
}
