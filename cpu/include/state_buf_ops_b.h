#ifndef K10D_STATE_BUF_OPS_B_H
#define K10D_STATE_BUF_OPS_B_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * StateBufOpsB (56 state/buffer object helpers from 252_, VA 0x104e452e..0x104e5dd0)
 * Consolidated from 252_factory_diagnostic_screen (56 functions).
 * VA range: 0x104e452e..0x104e5dd0.
 */

bool init_buffer_pool_context(int *param_1);
uint32_t init_fixed_size_queue(int param_1);
int allocate_and_zero_buffer(int param_1);
bool allocate_buffer_from_pool(int param_1);
void release_pool_block_if_present(int param_1,void *param_2);
void release_pointer_at_offset_0x2c(int param_1);
void release_struct_resources(int param_1);
void release_object_buffer(int param_1);
uint32_t get_shared_sram_buffer(void);
uint32_t dispatch_by_two_state_flags(int param_1,uint32_t *param_2,uint32_t *param_3,void *param_4);
uint32_t dispatch_param_by_index_104e48a8(int param_1,uint32_t param_2,uint32_t param_3,void *param_4);
uint32_t select_and_run_mode_handler(int param_1,int param_2,int *param_3);
uint32_t dereference_and_call_pointer(int param_1,uint32_t param_2,uint32_t param_3,int param_4);
void call_on_array_element(int param_1,uint32_t param_2,int param_3);
uint32_t indirect_call_via_table(int param_1,void *param_2,void *param_3,int param_4);
uint32_t search_string_in_object_list(int param_1,char *param_2);
uint32_t iterate_object_array_virtual(int param_1,uint32_t param_2,uint32_t param_3,int *param_4);
uint32_t FUN_104e4b88(int param_1);
int FUN_104e4b8e(int param_1,int param_2);
int FUN_104e4bb6(int param_1);
uint32_t FUN_104e4bc4(int param_1);
int iterate_object_array_until_match(int param_1,int param_2);
int iterate_object_array_for_nonzero_result(int param_1);
uint32_t invoke_virtual_slot_10_104e4ca6(int param_1);
uint32_t lookup_and_call_entry(int param_1,uint param_2,void *param_3);
uint32_t dispatch_param_by_index_104e4d00(int param_1,uint param_2,uint32_t param_3);
uint32_t query_object_array_for_value(int param_1,int param_2,uint param_3,uint32_t *param_4,int param_5);
uint32_t extract_bitfield_from_word(int param_1,uint *param_2);
uint32_t dispatch_buffer_copy_by_index(int param_1,uint param_2,int param_3,int param_4,int param_5);
uint32_t dispatch_via_table_entry(int param_1,int param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5);
void init_object_with_heap_buffer_104e4f44(void *param_1);
void call_single_helper_104e4ffa(uint32_t param_x0);
uint32_t init_struct_with_flag_and_callback(char *param_1);
uint32_t iterate_vtable_entries_104e506e(int param_1,int param_2,uint32_t param_3,int param_4);
int invoke_dynamic_handler_and_decrement_counters(int param_1,uint param_2);
uint32_t call_slot_handler_if_index_valid(int param_1,uint param_2,uint32_t param_3);
uint8_t * allocate_and_init_0x84_struct(uint8_t *param_1);
void free_heap_if_flag_set_104e51e4(int param_1,uint param_2);
int * allocate_and_link_entry(int param_1,int param_2,int param_3);
int * insert_node_into_array(int param_1,int param_2,int param_3);
uint32_t check_two_struct_fields_nonzero(int param_1);
void increment_field_at_offset_0x18(int param_1);
void increment_field_at_offset_0x14(int param_1);
void increment_field_at_offset_0x10(int param_1);
int process_object_state_update(void *param_1);
void clear_struct_and_call_four_helpers(char *param_1);
bool process_two_event_objects(int param_1,int *param_2,int *param_3);
uint allocate_queue_slot(int param_1);
uint32_t process_file_path_entry(int param_1);
uint32_t allocate_and_link_buffer_chain(int param_1);
uint32_t chain_two_helper_calls_104e58d4(uint32_t param_1,void *param_2,void *param_3);
uint32_t call_two_step_helper(void *param_1,void *param_2,void *param_3);
uint32_t recursively_traverse_directory_tree(int param_1,char *param_2,int param_3,int *param_4,int *param_5);
uint32_t scan_directory_for_files(void *param_1,int param_2,int *param_3);
int process_buffered_items(void *param_1,int *param_2,int *param_3);
void insert_sorted_list_entry(void *param_1,uint param_2,int param_3,int *param_4);
void move_array_elements_and_update_refs(int param_1,uint param_2,uint param_3,int param_4);

#endif /* K10D_STATE_BUF_OPS_B_H */
