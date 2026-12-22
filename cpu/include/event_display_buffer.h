/* Target #199 Phase B: EventDisplayBuffer (cpu/src/common/event_display_buffer.c) declarations.
 * 27 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_EVENT_DISPLAY_BUFFER_H
#define K10D_EVENT_DISPLAY_BUFFER_H

#include "frv_intrinsics.h"

#include "structs.h"

void cls_105f9250_delete(cls_105f9250 *param_1,uint param_2);
int sum_loop_over_struct_array(cls_105f9250 *param_1);
int sum_call_results_over_array(cls_105f9250 *param_1);
int sum_pointer_table_entries(cls_105f9250 *param_1);
int sum_pointer_array_entries(cls_105f9250 *param_1);
int sum_virtual_method_results(cls_105f9250 *param_1);
uint compute_weighted_virtual_sum(cls_105f9250 *param_1);
int accumulate_virtual_call_results_10527e56(cls_105f9250 *param_1);
int accumulate_virtual_call_results_10527eb8(cls_105f9250 *param_1);
 void append_to_bounded_array(void *container, int value);
void store_vtable_and_free_if_flagged_10527f40(uint32_t *param_1,uint param_2);
void calculate_white_balance_gains(int param_1,void *param_2,uint16_t *param_3);
cls_105f91c0 * cls_105f91c0_new(cls_105f91c0 *param_1);
void cls_105f91c0_delete_6(int param_1,uint param_2);
void alloc_and_zero_16_bytes_10528678(uint32_t *param_1);
void free_heap_if_flag_set_105286a2(int param_1,uint param_2);
void alloc_and_zero_16_bytes_105286ba(uint32_t *param_1);
void free_heap_if_flag_set_105286e2(int param_1,uint param_2);
uint32_t * initialize_seven_subobject_container(uint32_t *param_1);
void cls_105f9a44_delete(uint32_t *param_1,uint param_2);
void compute_awb_gain_and_status(int param_1,int *param_2,void *param_3);
uint32_t invoke_virtual_method_on_indexed_object_10529454(int param_1,int param_2);
uint32_t invoke_virtual_method_on_indexed_object_10529494(int param_1,int param_2);
void invoke_virtual_slot2_on_four_objects_105294d2(int param_1);
uint32_t return_zero_stub_105295be(uint32_t param_x0);
bool compare_two_offsets(int param_1);
bool check_value_above_threshold(int param_1);

#endif /* K10D_EVENT_DISPLAY_BUFFER_H */
