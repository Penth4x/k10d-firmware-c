/* Target #200 Phase B: EventQueueMgr285 (cpu/src/common/event_queue_mgr_285.c) declarations.
 * 38 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_EVENT_QUEUE_MGR_285_H
#define K10D_EVENT_QUEUE_MGR_285_H

#include "frv_intrinsics.h"

#include "structs.h"

uint compute_and_dispatch_metering_zone(int param_1,int param_2,int param_3,int param_4,int param_5,short param_6,
                 short param_7);
void accumulate_three_virtual_offsets(uint32_t param_1,int *param_2,int param_3);
uint32_t evaluate_weighted_threshold(int param_1,void *param_2,int param_3);
void compute_centered_range_bounds(void *param_1,int param_2,int param_3,short *param_4,short *param_5);
uint call_helper_and_notify_result(void *param_1,int param_2,int param_3,uint32_t param_4,uint8_t param_5,
                 char param_6,byte param_7);
int compute_conditional_offset(void *param_1,int param_2,int param_3,int param_4,byte param_5,char param_6,
                char param_7);
uint32_t * cls_105f9a64_new(uint32_t *param_1);
void cls_105f9a64_delete(cls_105f9a64 *param_1,uint param_2);
uint32_t return_true_stub_10529d54(void);
uint32_t initialize_object_buffer_pointers(cls_105f9a64 *param_1);
void clamp_and_store_two_fields(void *param_1,int param_2,uint32_t param_3);
void store_clamped_value_at_offset(void *param_1,int param_2,uint32_t param_3);
void iterate_and_call_handler_for_entries(int param_1,uint32_t param_2);
void iterate_and_dispatch_param_records(int param_1,uint32_t param_2);
void copy_eight_words_and_set_flag(void *param_1);
void copy_struct_fields_to_buffer_1052a012(int param_1);
uint32_t check_four_pixel_flags(int param_1);
uint read_packed_pixel_value(int param_1,uint param_2,int param_3);
void write_nibble_to_packed_buffer(int param_1,uint param_2,int param_3,uint param_4);
void apply_directional_pixel_filter(uint32_t param_1,uint param_2,uint param_3,uint32_t param_4,ushort param_5,
                 char param_6);
uint32_t get_ui_root_object(void);
int * allocate_and_init_ui_event(uint32_t param_1,uint32_t param_2);
bool build_key_event_queue(int param_1,int *param_2);
void pop_stack_frame_and_swap(void *param_1,int param_2);
int update_or_add_entry_in_table(void *table,int key,uint value);
void remove_entry_from_array_1052b11c(void *state_block,int match_key);
uint32_t process_two_entry_state_array(void *state_block);
int upsert_key_value_pair(int param_1,int param_2,int param_3);
uint32_t clear_pair_array(int param_1);
void cls_105f9ab0_new(cls_105f9ab0 *self);
void free_object_if_flag_set_1052b496(int param_1,uint param_2);
cls_105b40c4 * cls_105f9ac8_new(cls_105f9ac8 *param_1);
void cls_105f9ac8_delete(cls_105f9ac8 *param_1,uint param_2);
uint32_t get_or_init_sram_object_1052b524(void);
uint32_t signal_sem_if_flag_set(cls_105f9bb0 *param_1,int param_2,int *param_3);
void FUN_10529e56(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
int FUN_1052affe(int *param_1,int param_2,int param_3,int param_4);
uint32_t empty_stub_10529e54(uint32_t param_1);

#endif /* K10D_EVENT_QUEUE_MGR_285_H */
