/* @k10d initialize_object_with_timer @ 0x10363770
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 002_settings_context (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cluster_map2.h"

/* WARNING: Type propagation algorithm not settling */

cls_105575b0 * initialize_object_with_timer(cls_105575b0 *self)

{
  int state_result;
  uint32_t tmp;
  cls_105575b0 *result_obj;
  int flag_pair[2];

  self->field_0x70 = 0;
  self->field_0x14 = 0;
  self->field_0x15 = 0;
  self->field_0x204 = 0;
  self->field_0x20c = 0;
  flag_pair[0] = 5;
  state_result = query_state_and_flag_range(&self->base_10557c88, flag_pair);
  if (state_result == 0) {
    if (flag_pair[0] == 1) {
      init_object_field_and_call_helpers_103650b8((void *)(uint32_t)self);
      return self;
    }
    flag_pair[1] = 0;
    state_result = dispatch_event_and_return_offset(&self->base_10557c88, flag_pair + 1, 0xffffffff);
    if (state_result == 1) {
      state_result = cluster_map2_alloc((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)&self->field_0x224), 0, 10000);
      if (state_result != 0) {
        cluster_map2_clear((ClusterMap2 *)(uintptr_t)((cls_105aae94 *)&self->field_0x224));
        dispatch_event_with_buffer_lock(self, 0, &self->field_0x1c);
        *(uint16_t*)&self->field_0x21c = 0; /* B-12s: sth halfword store, zeroes 0x21c-0x21d */
        *(uint16_t*)&self->field_0x21e = 0; /* B-12s: sth halfword store, zeroes 0x21e-0x21f */
        tmp = get_setting_0x71_with_refresh((int *)0x800158d4/*SDRAM*/);
        self->field_0x6c = (char)tmp;
        state_result = check_field_mismatch_or_empty(self);
        if (state_result == 0) {
          iterate_and_dispatch_buffer_entries(self);
        }
        else {
          state_result = query_object_state_at_offset_28((void *)(uint32_t)self);
          if (state_result == 0) {
            tmp = get_or_create_singleton_object_1036c796();
            tmp = read_array_element_bounded((uint32_t *)tmp, 1);
            self->field_0x18 = tmp;
            (((vtbl_entry *)(self->field_0x0))[10].fn)
              ((int)&self->field_0x18 + (int)((vtbl_entry *)(self->field_0x0))[10].adj);
            return (cls_105575b0 *)self->field_0x18;
          }
        }
        if (self->field_0x204 == 0) {
          if (self->field_0x15 == '\0') {
            return self;
          }
          tmp = get_or_create_singleton_object_1036c796();
          tmp = read_array_element_bounded((uint32_t *)tmp, 3);
          self->field_0x18 = tmp;
          (((vtbl_entry *)(self->field_0x0))[10].fn)
            ((int)&self->field_0x18 + (int)((vtbl_entry *)(self->field_0x0))[10].adj);
          return (cls_105575b0 *)self->field_0x18;
        }
        self->field_0x14 = 0;
        self->field_0x15 = 0;
        return self;
      }
    }
  }
  tmp = get_or_create_singleton_object_1036c796();
  result_obj = (cls_105575b0 *)read_array_element_bounded((uint32_t *)tmp, 1);
  return result_obj;
}
