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
uint32_t empty_noop_stub_1050d3b0(uint32_t param_x0, uint32_t param_x1);
void alloc_and_zero_twelve_bytes_1050d3b2(uint32_t *param_1);
void free_heap_if_flag_set_1050d3d8(int param_1,uint param_2);
cls_1059e4d0 * cls_1059e4d0_new(cls_1059e4d0 *param_1);
void destroy_ui_screen_object(int param_1,uint param_2);
void test_mode_state_init(uint32_t *param_1);
void set_object_field_0x20(int param_1,void *param_2);
uint32_t find_index_in_ushort_array(void *param_1,uint param_2);
void dispatch_state_change_virtual(int param_1,uint32_t param_2);
void FUN_1050e9e0(int param_1,uint32_t param_2);
void update_three_offsets_from_base(int param_1,int param_2);
void init_struct_offsets_with_helper(int param_1,uint32_t param_2);
void store_two_fields_in_struct(int param_1,uint32_t param_2);
void update_three_offset_fields(int param_1,int param_2);
void store_param_and_call_virtual_slot(int param_1,uint32_t param_2);
void set_field_and_invoke_virtual_1050eb28(int param_1,int param_2);
void set_field_and_invoke_virtual_1050eb50(int param_1,int param_2);
void FUN_1050eb78(int param_1,uint32_t param_2);
void FUN_1050ebde(int param_1,uint32_t param_2);
void init_buffer_struct_with_offsets(int param_1,uint32_t *param_2);
void test_item_dispatch_capture(int param_1,uint32_t param_2, uint32_t);
void init_exposure_config_block(int param_1);
void test_mode_capture_direct(int param_1);
void populate_exposure_params_and_log(int param_1);
void FUN_1050f814(int param_1);
void populate_viewfinder_overlay_struct(int param_1,int param_2);
void dispatch_two_virtual_flags_1050fac2(int param_1,int param_2);
void FUN_1050fb46(int param_1,int param_2);
void populate_struct_from_params_and_table(int param_1);
void fill_descriptor_with_scaled_values(int param_1,int param_2);
void populate_exposure_event_struct(int param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4);
void FUN_10510ad2(int param_1);
uint32_t empty_stub_10510ba8(uint32_t param_1);
void FUN_10510baa(int param_1);
void FUN_10510c54(int param_1,uint32_t param_2);
void init_subobject_with_pointers(int param_1,uint8_t param_2);
void FUN_10510d86(int param_1);
void FUN_10510e34(int param_1);
void build_event_record_and_dispatch(int param_1,int param_2,int param_3,int param_4,char param_5);
void populate_struct_from_source_offsets(int param_1,uint *param_2);
void FUN_105113d6(int param_1);
void populate_mode_config_struct(int param_1,int *param_2);
void FUN_10511686(int param_1);
void dispatch_event_by_type_105116a8(int param_1,void *param_2,uint32_t param_3,void *param_4);
void FUN_10511880(int param_1);
void FUN_105118d8(int param_1);
void FUN_10511984(int param_1);
void FUN_105119dc(int param_1);

#endif /* K10D_AE_METERING_PIPE_OPS_H */
