#ifndef K10D_EVENT_STATE_ROUTER_H
#define K10D_EVENT_STATE_ROUTER_H

#include <stdbool.h>
#include <stdint.h>

/*
 * #217 EventStateRouter (20 mode/event state router helpers from 124_/113_): clean Phase-A consolidation
 * Consolidated from 124_ui_state_router, 113_screen_element_registry (20 functions).
 * VA range: 0x1042f67c..0x10435436.
 */

bool link_first_entry_in_list(void *param_1,int *param_2);
bool register_first_entry_in_slot(void *param_1,int *param_2);
int alloc_and_init_event_node(int param_1,uint32_t *param_2);
uint32_t dispatch_param_two_recursive(uint32_t param_1,int param_2);
uint32_t get_setting_0x99_as_bool(int param_1);
uint32_t initialize_object_field_with_value(uint32_t param_1,uint32_t *param_2,int param_3);
uint32_t get_value_if_flag_one(uint32_t param_1,int param_2);
uint32_t dispatch_mode_change_request_10435152(uint32_t param_1,void *param_2,int param_3);
uint32_t write_value_to_struct_offset_104351c2(uint32_t param_1,void *param_2,int param_3);
uint32_t return_zero_stub_104351ec(uint32_t param_x0, uint32_t param_x1);
void set_flag_and_call_helper_104351f0(void *param_1,int param_2);
void write_field_at_offset_0x5c(int param_1,int param_2);
void set_flag_and_call_helper_10435224(int param_1,int param_2);
uint32_t call_helper_with_offset_5c_10435244(int param_1);
uint32_t check_object_state_and_invoke_slot(uint32_t param_1,int *param_2);
uint32_t query_object_state_and_set_flag(int param_1,int *param_2);
uint32_t clear_pointer_at_offset_0x44(int param_1,int param_2);
void set_two_flags_on_object_10435344(int param_1,int param_2,int param_3);
void dispatch_event_with_timeout_10435380(int param_1,int param_2,int param_3);
void invoke_virtual_method_with_zero(uint32_t param_x0);

#endif /* K10D_EVENT_STATE_ROUTER_H */
