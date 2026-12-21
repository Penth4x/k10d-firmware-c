#ifndef K10D_MODE_STATE_OPS_H
#define K10D_MODE_STATE_OPS_H

#include <stdbool.h>
#include <stdint.h>

/*
 * ModeStateOps (12 flat C mode state init/select/message/write helpers).
 * Consolidated from cpu/src/123_menu_state_init/. Clears the entire directory.
 * Zero vtables, zero inheritance, zero cpu/gen refs.
 */

uint32_t mso_clamp_index_to_range_10434fca(uint32_t param_1,int param_2);
uint32_t mso_get_mode_specific_data_ptr(uint32_t param_1,int param_2);
uint32_t mso_init_and_set_value_10434ee8(uint32_t param_1,void *param_2,int param_3);
uint32_t mso_return_zero_stub_10435066(uint32_t param_x0, uint32_t param_x1);
uint32_t mso_select_global_by_index(uint32_t param_1,int param_2);
uint32_t mso_select_pointer_by_index(uint32_t param_1,int param_2);
uint32_t mso_select_value_by_two_indices(int param_1,int param_2);
uint32_t mso_send_message_with_optional_payload(uint32_t param_1,void *param_2,int param_3);
uint32_t mso_send_message_with_payload(uint32_t param_1,void *param_2,int param_3);
uint32_t mso_set_field_at_offset_0x14_1043506a(uint32_t param_1,int param_2,int param_3);
uint32_t mso_write_param_to_buffer(uint32_t param_1,void *param_2,int param_3);
uint32_t mso_write_struct_field_with_optional_value(uint32_t param_1,void *param_2,int param_3);

#endif /* K10D_MODE_STATE_OPS_H */