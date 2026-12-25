#ifndef K10D_AE_METERING_PIPE_OPS_H
#define K10D_AE_METERING_PIPE_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * AeMeteringPipeOps (50 AE metering pipeline helpers from 270_/271_)
 * Consolidated from 270_test_mode_screen, 271_test_mode_manager (50 functions).
 * VA range: 0x1050d244..0x105119dc.
 */

uint32_t * cls_105d5584_new(uint32_t *obj);
void cls_105d5584_delete(cls_105d5584 *param_1,uint param_2);
uint32_t ae_pipe_noop_return_arg0(uint32_t param_x0, uint32_t param_x1);
void ae_pipe_alloc_zero_12b(uint32_t *param_1);
void ae_pipe_free_if_flagged(int param_1,uint param_2);
cls_1059e4d0 * cls_1059e4d0_new(cls_1059e4d0 *param_1);
void destroy_ui_screen_object(int param_1,uint param_2);
void test_mode_state_init(uint32_t *param_1);
void set_object_field_0x20(int param_1,void *param_2);
uint32_t find_index_in_ushort_array(void *param_1,uint param_2);
void dispatch_state_change_virtual(int param_1,uint32_t param_2);
void ae_pipe_set_field_0x38(int param_1,uint32_t param_2);
void update_three_offsets_from_base(int param_1,int param_2);
void init_struct_offsets_with_helper(int param_1,uint32_t param_2);
void store_two_fields_in_struct(int param_1,uint32_t param_2);
void update_three_offset_fields(int param_1,int param_2);
void store_param_and_call_virtual_slot(int param_1,uint32_t param_2);
void ae_pipe_set_field_0x50_and_vcall51(int param_1,int param_2);
void ae_pipe_set_field_0x54_and_vcall52(int param_1,int param_2);
void ae_pipe_init_plane_desc_0x758(int param_1,uint32_t param_2);
void ae_pipe_set_field_0x5c(int param_1,uint32_t param_2);
void init_buffer_struct_with_offsets(int param_1,uint32_t *param_2);
void test_item_dispatch_capture(int param_1,uint32_t param_2, uint32_t);
void init_exposure_config_block(int param_1);
void test_mode_capture_direct(int param_1);
void populate_exposure_params_and_log(int param_1);
void ae_pipe_reset_stats_and_timestamp(int param_1);
void populate_viewfinder_overlay_struct(int param_1,int param_2);
void ae_pipe_dispatch_two_vcall_flags(int param_1,int param_2);
void ae_pipe_step_strip_window_0x7ec(int param_1,int param_2);
void populate_struct_from_params_and_table(int param_1);
void fill_descriptor_with_scaled_values(int param_1,int param_2);
void populate_exposure_event_struct(int param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4);
void ae_pipe_config_subobj_0x7f8_from_0xa8(int param_1);
uint32_t ae_pipe_noop_stub_b(uint32_t param_1);
void ae_pipe_init_desc_0x830(int param_1);
void ae_pipe_init_desc_0x834(int param_1,uint32_t param_2);
void init_subobject_with_pointers(int param_1,uint8_t param_2);
void ae_pipe_bind_eight_slots_0x800(int param_1);
void ae_pipe_accumulate_totals_0x69c_0x6a0(int param_1);
void build_event_record_and_dispatch(int param_1,int param_2,int param_3,int param_4,char param_5);
void populate_struct_from_source_offsets(int param_1,uint *param_2);
void ae_pipe_scale_total_0x69c_to_0x698(int param_1);
void populate_mode_config_struct(int param_1,int *param_2);
void ae_pipe_reset_0x6a0_and_select_0x698(int param_1);
void ae_pipe_dispatch_case_to_0x818(int param_1,void *param_2,uint32_t param_3,void *param_4);
void ae_pipe_config_0x828_mode0(int param_1);
void ae_pipe_commit_0x828_and_sum_0x6a0(int param_1);
void ae_pipe_config_0x828_mode1(int param_1);
void ae_pipe_init_desc_0x83c(int param_1);

#endif /* K10D_AE_METERING_PIPE_OPS_H */
