/* @k10d process_event_and_update_state_103652c6 @ 0x103652c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"
#include "cluster_map.h"
#include "cluster_map2.h"
#include "ae_register_writer_ops.h"

uint32_t process_event_and_update_state_103652c6(int *obj)

{
  ushort elem_value;
  byte elem_index;
  ushort *elem_ptr;
  int event_result;
  uint32_t return_code;
  uint16_t slot_result;
  cls_105aae94 *sub_obj;

  *(uint16_t *)(obj + 0x87) = 0;
  *(uint16_t *)((int)obj + 0x21e) = 0;
  elem_index = read_byte_at_offset_five_1051e50e((int)(obj + 7));
  elem_ptr = (ushort *)read_array_element_at_offset((int)(obj + 7),(uint)elem_index);
  elem_value = *elem_ptr;
  sub_obj = (cls_105aae94 *)(obj + 0x89);
  cluster_map2_clear((ClusterMap2 *)(uintptr_t)(sub_obj));
  cluster_map_set_cursor((ClusterMap *)(uintptr_t)(sub_obj), 1);
  event_result = process_event_and_return_field_1036bc82(obj,(uint)elem_value,sub_obj);
  if (event_result == 1) {
    if (*(char *)(obj + 0x88) != '\0') {
      cluster_map2_fill_a((ClusterMap2 *)(uintptr_t)((int *)sub_obj), 1);
      *(ushort *)(obj + 0x87) = elem_value;
      slot_result = cluster_map_count_set((ClusterMap *)(uintptr_t)((int *)(sub_obj)));
      *(uint16_t *)((int)obj + 0x21e) = slot_result;
    }
    init_object_and_call_virtual_slot_10364b70((cls_105aae94 *)obj);
    return_code = 1;
  }
  else {
    return_code = 0;
  }
  return return_code;
}
