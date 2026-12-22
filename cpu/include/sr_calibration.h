/* Target #205 Phase B: SrCalibration (cpu/src/common/sr_calibration.c) declarations.
 * 33 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_SR_CALIBRATION_H
#define K10D_SR_CALIBRATION_H

#include "frv_intrinsics.h"

#include "structs.h"

uint32_t initialize_twai_semaphore(int param_1);
uint32_t * cls_105f9bb0_new(uint32_t *param_1);
void cls_105f9bb0_delete(cls_105f9bb0 *param_1,uint param_2);
uint32_t get_or_init_sram_block_1052b652(void);
ushort lookup_table_entry_by_key(uint32_t param_1,int param_2,int param_3,uint param_4);
void alloc_one_byte_if_null_1052b6d0(int param_1);
void free_heap_if_flag_set_1052b6e4(int param_1,uint param_2);
uint32_t get_or_init_sram_block_1052b6fc(void);
uint32_t call_three_helpers_on_struct_1052b72e(uint32_t *param_1,uint32_t param_2,uint32_t param_3);
uint32_t dispatch_event_with_two_helpers(uint32_t *param_1,uint32_t param_2,uint32_t param_3);
uint32_t init_object_with_three_calls_1052b7a2(uint32_t *param_1);
uint32_t apply_selected_language(uint32_t param_1,uint32_t param_2);
void call_three_helpers_on_struct_1052b7f2(uint32_t *param_1,uint32_t param_2);
void init_object_with_two_ids_1052b824(void *obj, uint32_t *id_ptr);
void call_three_helpers_on_struct_1052b8d6(uint32_t *param_1);
void display_on_locked(uint32_t *param_1);
void display_off_locked(uint32_t *param_1);
void run_sr_state_machine(int *param_1,uint32_t param_2,uint32_t param_3);
void call_three_helpers_on_struct_1052b9b2(uint32_t *param_1,uint32_t param_2);
void call_three_helpers_on_struct_1052b9e4(int *param_1, uint32_t param_x1);
void transfer_sr_calibration_data(uint32_t *param_1,uint32_t param_2,uint32_t param_3);
uint8_t call_single_helper_on_param(uint32_t *param_1);
uint32_t call_virtual_method_on_object_1052ba5c(uint32_t *param_1);
uint32_t * allocate_and_init_object_1052ba8e(uint32_t *obj_buf);
void free_object_if_flag_set_1052bade(int param_1,uint param_2);
int cls_105f9e98_new(cls_105f9e98 *param_1);
void cls_105f9e98_delete(cls_105f9e98 *param_1,uint param_2);
uint32_t dispatch_event_by_type_1052bb7c(cls_105f9e98 *param_1);
int build_string_from_rodata_segments(int param_1);
int cls_105f9f74_new(void *param_1);
void cls_105f9f74_delete(void *param_1,uint param_2);
void FUN_1052bdd2(int param_1,uint8_t param_2);
void FUN_1052bdda(int param_1,uint16_t param_2,uint16_t param_3);

#endif /* K10D_SR_CALIBRATION_H */
