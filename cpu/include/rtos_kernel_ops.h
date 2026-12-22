#ifndef K10D_RTOS_KERNEL_OPS_H
#define K10D_RTOS_KERNEL_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * RTOSKernelOps (97 flat C RTOS kernel helpers).
 * Consolidated from cpu/src/000_rtos_kernel/. Clears the entire directory.
 */

void rtos_FUN_1000d486(uint32_t *param_1,uint32_t *param_2);
uint32_t rtos_FUN_100119d4(uint32_t param_1);
void rtos_act_tsk_framewrite(int param_1,uint32_t param_2);
uint32_t rtos_activate_timeout_queue_entry(int entry_index);
void rtos_adjust_task_priority(int caller_tcb_index, uint32_t caller_priority);
uint32_t rtos_allocate_kernel_memory_block(uint requested_bytes, uint32_t *out_block_ptr);
uint32_t rtos_call_kernel_service_at_0x1000d3ce(void);
uint32_t rtos_call_kernel_service_at_0x1000d3e8(void);
uint64_t rtos_call_kernel_service_with_args_1000d4f4(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
uint64_t rtos_call_kernel_service_with_args_1000d50a(uint32_t param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
uint32_t rtos_call_kernel_service_with_param(void *service_arg);
uint32_t rtos_cancel_timeout_queue_entry(int entry_index);
int rtos_switchD_1000fe8c__caseD_2(short param_1);
int rtos_switchD_1000fe8c__caseD_3(short param_1);
int rtos_switchD_1000fe8c__caseD_6(int param_1);
int rtos_switchD_1000fe8c__caseD_7(short param_1);
bool rtos_check_kernel_flag_zero(void);
uint32_t rtos_check_task_state_and_activate(int task_id, uint32_t stacd);
void rtos_clear_flag_and_call_empty(void);
uint32_t rtos_clear_task_flag_bits(int param_1,uint param_2);
int rtos_compute_tcb_array_offset(int task_id, uint32_t field_sel);
void rtos_copy_0x28c3_bytes_to_low_memory(void);
void rtos_copy_564_bytes_to_sram(void);
void rtos_copy_rodata_to_sram_10008114(void);
void rtos_cre_tsk(short param_1);
uint32_t rtos_dequeue_timeout_queue_entry(int slot_index, int *out_entry_ptr);
void rtos_dispatch_kernel_service_1000e6e0(short service_index);
uint32_t rtos_dispatch_kernel_service_10010b10(void *service_arg);
void rtos_dispatch_kernel_service_100119d8(int service_index);
void rtos_empty_kernel_stub_1000e77a(void);
void rtos_empty_stub_1000d3ca(void);
void rtos_ena_dsp(void);
uint32_t rtos_get_task_state_by_id(int param_1,short *param_2);
uint32_t rtos_get_task_timeout_value(int task_id, short *timeout_out);
uint32_t rtos_get_timeout_queue_entry(int index, short *out_entry);
uint32_t rtos_heap_pool_free_block(int param_1,int *param_2);
void rtos_hw_init_runner(void);
void rtos_increment_timeout_counter(int *param_1);
void rtos_initialize_queue_node(short param_1,uint16_t *param_2);
void rtos_initialize_timeout_queue_node_1000f778(int param_1,uint16_t *param_2);
uint32_t rtos_initialize_timeout_queue_node_10010304(uint16_t *node);
void rtos_insert_into_priority_queue(short param_1,short *param_2);
void rtos_insert_into_timeout_queue_1000e780(int param_1);
void rtos_insert_into_timeout_queue_1000f6b4(short param_1,ushort *param_2);
void rtos_insert_into_timeout_queue_1000fc34(int *node, uint priority);
void rtos_insert_into_timeout_queue_1000fc60(short param_1,short param_2);
uint32_t rtos_insert_into_timeout_queue_10010c18(int param_1,int *param_2);
void rtos_insert_into_timeout_queue_10011644(int *node);
void rtos_insert_timeout_queue_node(short param_1,ushort *param_2);
void rtos_iterate_virtual_callback_table(uint32_t callback_arg1, uint32_t callback_arg2);
void rtos_iterate_virtual_object_array(void);
void rtos_kernel_cyclic_tick_isr(void);
void rtos_kernel_panic(uint32_t error_code, uint32_t error_detail);
void rtos_kernel_sched_setup(void);
uint32_t rtos_kernel_sig_sem(int sem_index);
uint32_t rtos_kernel_stub_noop(uint32_t param_1);
void rtos_link_node_into_list(int *node_pair);
bool rtos_query_kernel_state_flag(void);
void rtos_ready_list_insert_spin(void);
void rtos_remove_node_from_queue(int tcb_array_base, uint32_t tcb_index, int requeue_flag);
uint32_t rtos_remove_node_from_timeout_queue_1000e46c(int node_index);
void rtos_remove_task_from_timeout_queue_100115c4(uint32_t task_index, uint32_t queue_slot);
void rtos_reschedule_raise_dicr(void);
uint32_t rtos_return_constant_0x10(void);
uint32_t rtos_return_constant_0x100(void);
uint32_t rtos_return_constant_0x20(void);
uint32_t rtos_return_constant_0x200(void);
uint32_t rtos_return_constant_0x2000(void);
uint32_t rtos_return_constant_0x40(void);
uint32_t rtos_return_constant_0x4000(void);
uint32_t rtos_return_constant_0x80(void);
uint32_t rtos_return_constant_eight_100119ec(void);
uint32_t rtos_return_constant_four(void);
uint32_t rtos_return_constant_two(void);
uint32_t rtos_return_one_constant_100119e4(void);
uint32_t rtos_return_zero_stub_10011a1c(void);
bool rtos_rtos_can_dispatch(void);
void rtos_set_byte_at_offset_0x2f(void);
void rtos_setup_task_stack(int param_1,uint32_t param_2);
uint32_t rtos_store_value_in_kernel_table_slot(int entry_index, uint32_t value_to_store);
void rtos_store_word_to_pointer_1000d41a(uint32_t *param_1,uint32_t param_2);
void rtos_svc_raise_dicr_thunk(void);
void rtos_task_exit_stub(void);
void rtos_task_frame_init(uint32_t param_1,uint32_t *param_2,uint32_t param_3);
void rtos_terminate_task_chain(short param_1);
void rtos_terminate_task_if_flag_set(short task_id);
void rtos_update_timeout_queue_entry(short param_1,short param_2);
uint32_t rtos_validate_and_dispatch_event(int param_1,ushort *param_2);
uint32_t rtos_validate_and_dispatch_task_request(int task_index, ushort *req);
uint32_t rtos_validate_and_lock_task_slot(int task_index);
uint32_t rtos_validate_and_store_task_param(int task_index, ushort *flags_and_value);
uint32_t rtos_validate_task_id_and_flag(int param_1,ushort *param_2);
uint32_t rtos_validate_task_request(int task_id, ushort *req_flags);
void rtos_write_task_control_block_entry(short param_1,uint16_t *param_2);
void rtos_write_timeout_queue_node(short param_1,uint16_t *param_2);
uint32_t rtos_zero_if_flag_set(uint32_t param_1);
void rtos_zero_two_word_struct(uint32_t *param_1);
void rtos_empty_kernel_stub_1000e6a6(void);
bool rtos_check_flag_or_global_1000e762(int param_1);

#endif /* K10D_RTOS_KERNEL_OPS_H */