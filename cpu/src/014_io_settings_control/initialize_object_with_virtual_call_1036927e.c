/* @k10d initialize_object_with_virtual_call_1036927e @ 0x1036927e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling a sequence of setup functions and a virtual method, or
 *   allocates a new instance if initialization fails.
 * summary:
 *   The function first calls query_state_and_flag_range with the object pointer and a null
 *   pointer. If this returns 0, it executes a series of initialization steps: calling four
 *   unnamed functions, invoking a virtual method at offset 0x44 (slot 8), calling two more
 *   functions, and finally passing the result of check_setting_0x72_enabled(0x800158d4) to
 *   dispatch_state_update. If the initial check fails, it calls
 *   get_or_create_singleton_object_1036c796 and read_array_element_bounded to allocate or
 *   retrieve a new object pointer, which is then returned. The pattern suggests a
 *   constructor or initialization routine with a fallback allocation path.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

cls_10557b38 * initialize_object_with_virtual_call_1036927e(cls_10557b38 *obj)

{
  int query_result;
  uint32_t singleton_base;

  query_result = query_state_and_flag_range(&obj->base_10557c88, (uint32_t *)0x0);
  if (query_result == 0) {
    FUN_1036a736((int)(obj));
    store_mode_flag_at_offset_0x2ac(obj);
    update_viewfinder_overlay_params(obj);
    init_object_state_from_ram_flags(obj);
    ((vtbl_entry *)obj->field_0x0)[8].fn(
        (int)obj + (int)((vtbl_entry *)obj->field_0x0)[8].adj);
    init_object_with_two_ids_1036a3ce(obj);
    ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&obj->field_0x14);
    query_result = check_setting_0x72_enabled((int *)(0x800158d4/*SDRAM*/));
    dispatch_state_update(obj, query_result);
  }
  else {
    singleton_base = get_or_create_singleton_object_1036c796();
    obj = (cls_10557b38 *)read_array_element_bounded((void *)singleton_base, 1);
  }
  return obj;
}
