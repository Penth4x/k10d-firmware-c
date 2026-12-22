/* @k10d process_short_value_change @ 0x1036513a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * purpose:
 *   Detects changes in a short value from a data source and triggers state updates or
 *   virtual callbacks.
 * summary:
 *   Reads a short value from a data structure via helper functions. If the value has
 *   changed or is new, it updates internal state at offset 0x87 and calls a processing
 *   function. If the value is unchanged, it adjusts a counter at offset 0x21e based on the
 *   result of a check function. Depending on a mode flag at offset 0x81, it either invokes
 *   a virtual method or updates a sub-structure at offset 0x6d.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"
#include "cluster_map.h"
#include "cluster_map2.h"
#include "ui_screen_base.h"

uint32_t process_short_value_change(int *obj)

{
  uint src_byte_u;
  short new_value;
  short *value_ptr;
  int ret_val;
  int tbl_result;
  uint sub_value;
  cls_105aae94 *sub_obj;
  int *sub_obj_ptr;
  int *src_ptr;
  byte src_byte;
  byte buf_byte;

  src_ptr = obj + 7;
  src_byte = read_byte_at_offset_five_1051e50e((int)src_ptr);
  src_byte_u = (uint)src_byte;
  value_ptr = (short *)read_array_element_at_offset((int)src_ptr, src_byte_u);
  new_value = *value_ptr;
  ret_val = read_array_element_at_offset((int)src_ptr, src_byte_u);
  sub_value = (uint)*(ushort *)(ret_val + 2);
  if (*(short *)((int)obj + 0x21e) == 0) {
    *(short *)((int)obj + 0x21c) = new_value;
    sub_obj = (cls_105aae94 *)((int)obj + 0x224);
    cluster_map2_clear((ClusterMap2 *)(uintptr_t)(sub_obj));
    cluster_map_set_cursor((ClusterMap *)(uintptr_t)(sub_obj), 1);
    ret_val = process_event_and_return_field_1036bc82(obj, (uint)*(ushort *)((int)obj + 0x21c), sub_obj);
    if (ret_val != 1) {
      return 0;
    }
  }
  if (new_value == *(short *)((int)obj + 0x21c)) {
    sub_obj_ptr = (int *)((int)obj + 0x224);
    ret_val = cluster_map2_get_a((ClusterMap2 *)(uintptr_t)(sub_obj_ptr), sub_value);
    if (ret_val == 0) {
      ret_val = read_array_element_at_offset((int)src_ptr, src_byte_u);
      if (*(char *)(ret_val + 4) != '\0') {
        return 1;
      }
      cluster_map2_set_a((ClusterMap2 *)(uintptr_t)(sub_obj_ptr), sub_value, 1);
      new_value = *(short *)((int)obj + 0x21e) + 1;
    }
    else {
      cluster_map2_set_a((ClusterMap2 *)(uintptr_t)(sub_obj_ptr), sub_value, 0);
      new_value = *(short *)((int)obj + 0x21e) + -1;
    }
    *(short *)((int)obj + 0x21e) = new_value;
    if (*(int *)((int)obj + 0x204) == 0) {
      *(int *)((int)obj + 0x208) = 0;
      (((vtbl_entry *)(*obj))[8].fn)((int)((vtbl_entry *)(*obj))[8].adj + (int)obj);
      ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)(char *)*(int *)((int)obj + 0x70));
    }
    else if (*(int *)((int)obj + 0x204) == 2) {
      ret_val = read_array_element_at_offset((int)src_ptr, src_byte_u);
      src_byte = *(byte *)(ret_val + 4);
      buf_byte = cluster_map_get((ClusterMap *)(uintptr_t)(sub_obj_ptr), sub_value);
      ret_val = 0;
      if (buf_byte != '\0') {
        tbl_result = cluster_map2_get_a((ClusterMap2 *)(uintptr_t)(sub_obj_ptr), sub_value);
        if (tbl_result == 1) {
          ret_val = 1;
        }
      }
      set_menu_item_flags((char *)((int)obj + 0x1b4), (uint)src_byte, ret_val);
      ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)(char *)((int)obj + 0x1b4));
    }
  }
  return 1;
}
