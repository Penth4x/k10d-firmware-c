#ifndef K10D_AE_METERING_PIPE_OPS_H
#define K10D_AE_METERING_PIPE_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * AeMeteringPipeOps (50 AE metering pipeline helpers from 270_/271_)
 * Consolidated from 270_test_mode_screen, 271_test_mode_manager (50 functions).
 * VA range: 0x1050d244..0x105119dc.
 */

/*
 * AeMeteringPipeState — main state/pipeline object (param_1 in ae_metering_pipe_ops.c).
 * Offsets verified against raw cast-soup expressions; fields are neutral field_0xNNN.
 */
typedef struct AeMeteringPipeState {
  uint8_t  _pad_0x0[0x624];
  uint16_t field_0x624;
  uint16_t field_0x626;
  uint16_t field_0x628;
  uint16_t field_0x62a;
  uint8_t  _pad_0x62c[2];
  uint8_t  field_0x62e;
  uint8_t  _pad_0x62f[0x1d];
  int      field_0x64c;
  uint32_t field_0x650;
  uint8_t  field_0x654;
  uint8_t  _pad_0x655[0x13];
  uint     field_0x668;
  uint32_t field_0x66c;
  uint32_t field_0x670;
  uint8_t  _pad_0x674[4];
  uint16_t field_0x678;
  uint16_t field_0x67a;
  uint8_t  _pad_0x67c[0x14];
  int16_t  field_0x690;
  uint16_t field_0x692;
  uint8_t  field_0x694;
  uint8_t  field_0x695;
  uint8_t  _pad_0x696[2];
  int      field_0x698;
  int      field_0x69c;
  int      field_0x6a0;
  uint8_t  field_0x6a4;
  uint8_t  field_0x6a5;
  uint16_t field_0x6a6;
  uint16_t field_0x6a8;
  uint16_t field_0x6aa;
  uint16_t field_0x6ac;
  uint8_t  _pad_0x6ae[2];
  uint32_t field_0x6b0;
  uint32_t field_0x6b4;
  uint8_t  field_0x6b8;
  uint8_t  field_0x6b9;
  uint8_t  _pad_0x6ba[2];
  uint32_t field_0x6bc;
  uint32_t field_0x6c0;
  uint32_t field_0x6c4;
  uint32_t field_0x6c8;
  uint8_t  _pad_0x6cc[0x8c];
  uint32_t field_0x758;
  uint32_t field_0x75c;
  uint     field_0x760;
  uint     field_0x764;
  uint16_t field_0x768;
  uint16_t field_0x76a;
  uint16_t field_0x76c;
  uint16_t field_0x76e;
  uint16_t field_0x770;
  uint8_t  _pad_0x772[0xe];
  uint32_t field_0x780;
  uint8_t  _pad_0x784[0x18];
  uint32_t field_0x79c;
  uint8_t  _pad_0x7a0[0x18];
  uint32_t field_0x7b8;
  uint8_t  _pad_0x7bc[0x18];
  uint32_t field_0x7d4;
  uint8_t  _pad_0x7d8[0xc];
  int      field_0x7e4;
  int      field_0x7e8;
  int      field_0x7ec;
  int      field_0x7f0;
  int      field_0x7f4;
  int      field_0x7f8;
  int      field_0x7fc;
  int      field_0x800;
  int      field_0x804;
  int      field_0x808;
  int      field_0x80c;
  int      field_0x810;
  int      field_0x814;
  uint8_t *field_0x818;
  int      field_0x81c;
  int      field_0x820;
  int      field_0x824;
  int      field_0x828;
  int      field_0x82c;
  int      field_0x830;
  int      field_0x834;
  int      field_0x838;
  int      field_0x83c;
  uint16_t field_0x840;
  uint16_t field_0x842;
  uint16_t field_0x844;
  uint16_t field_0x846;
  uint16_t field_0x848;
  uint16_t field_0x84a;
  uint16_t field_0x84c;
  uint16_t field_0x84e;
  uint16_t field_0x850;
  uint16_t field_0x852;
  uint8_t  _pad_0x854[4];
  int      field_0x858;
  int      field_0x85c;
  int      field_0x860;
  int      field_0x864;
  int      field_0x868;
  int      field_0x86c;
  int      field_0x870;
  int      field_0x874;
  int      field_0x878;
  int      field_0x87c;
  uint8_t  field_0x880[0x44];
  uint8_t  field_0x8c4;
  uint8_t  field_0x8c5;
  uint8_t  _pad_0x8c6[6];
  uint16_t field_0x8cc;
  uint16_t field_0x8ce;
  uint16_t field_0x8d0;
  uint16_t field_0x8d2;
  int      field_0x8d4;
} AeMeteringPipeState;

_Static_assert(offsetof(AeMeteringPipeState, field_0x624) == 0x624, "AeMeteringPipeState.field_0x624");
_Static_assert(offsetof(AeMeteringPipeState, field_0x62e) == 0x62e, "AeMeteringPipeState.field_0x62e");
_Static_assert(offsetof(AeMeteringPipeState, field_0x64c) == 0x64c, "AeMeteringPipeState.field_0x64c");
_Static_assert(offsetof(AeMeteringPipeState, field_0x654) == 0x654, "AeMeteringPipeState.field_0x654");
_Static_assert(offsetof(AeMeteringPipeState, field_0x668) == 0x668, "AeMeteringPipeState.field_0x668");
_Static_assert(offsetof(AeMeteringPipeState, field_0x678) == 0x678, "AeMeteringPipeState.field_0x678");
_Static_assert(offsetof(AeMeteringPipeState, field_0x690) == 0x690, "AeMeteringPipeState.field_0x690");
_Static_assert(offsetof(AeMeteringPipeState, field_0x698) == 0x698, "AeMeteringPipeState.field_0x698");
_Static_assert(offsetof(AeMeteringPipeState, field_0x6a4) == 0x6a4, "AeMeteringPipeState.field_0x6a4");
_Static_assert(offsetof(AeMeteringPipeState, field_0x6b0) == 0x6b0, "AeMeteringPipeState.field_0x6b0");
_Static_assert(offsetof(AeMeteringPipeState, field_0x6bc) == 0x6bc, "AeMeteringPipeState.field_0x6bc");
_Static_assert(offsetof(AeMeteringPipeState, field_0x758) == 0x758, "AeMeteringPipeState.field_0x758");
_Static_assert(offsetof(AeMeteringPipeState, field_0x780) == 0x780, "AeMeteringPipeState.field_0x780");
_Static_assert(offsetof(AeMeteringPipeState, field_0x79c) == 0x79c, "AeMeteringPipeState.field_0x79c");
_Static_assert(offsetof(AeMeteringPipeState, field_0x7b8) == 0x7b8, "AeMeteringPipeState.field_0x7b8");
_Static_assert(offsetof(AeMeteringPipeState, field_0x7d4) == 0x7d4, "AeMeteringPipeState.field_0x7d4");
_Static_assert(offsetof(AeMeteringPipeState, field_0x7e4) == 0x7e4, "AeMeteringPipeState.field_0x7e4");
_Static_assert(offsetof(AeMeteringPipeState, field_0x7e8) == 0x7e8, "AeMeteringPipeState.field_0x7e8");
_Static_assert(offsetof(AeMeteringPipeState, field_0x7ec) == 0x7ec, "AeMeteringPipeState.field_0x7ec");
_Static_assert(offsetof(AeMeteringPipeState, field_0x7f0) == 0x7f0, "AeMeteringPipeState.field_0x7f0");
_Static_assert(offsetof(AeMeteringPipeState, field_0x7f4) == 0x7f4, "AeMeteringPipeState.field_0x7f4");
_Static_assert(offsetof(AeMeteringPipeState, field_0x7f8) == 0x7f8, "AeMeteringPipeState.field_0x7f8");
_Static_assert(offsetof(AeMeteringPipeState, field_0x7fc) == 0x7fc, "AeMeteringPipeState.field_0x7fc");
_Static_assert(offsetof(AeMeteringPipeState, field_0x800) == 0x800, "AeMeteringPipeState.field_0x800");
_Static_assert(offsetof(AeMeteringPipeState, field_0x804) == 0x804, "AeMeteringPipeState.field_0x804");
_Static_assert(offsetof(AeMeteringPipeState, field_0x808) == 0x808, "AeMeteringPipeState.field_0x808");
_Static_assert(offsetof(AeMeteringPipeState, field_0x80c) == 0x80c, "AeMeteringPipeState.field_0x80c");
_Static_assert(offsetof(AeMeteringPipeState, field_0x810) == 0x810, "AeMeteringPipeState.field_0x810");
_Static_assert(offsetof(AeMeteringPipeState, field_0x814) == 0x814, "AeMeteringPipeState.field_0x814");
_Static_assert(offsetof(AeMeteringPipeState, field_0x818) == 0x818, "AeMeteringPipeState.field_0x818");
_Static_assert(offsetof(AeMeteringPipeState, field_0x81c) == 0x81c, "AeMeteringPipeState.field_0x81c");
_Static_assert(offsetof(AeMeteringPipeState, field_0x820) == 0x820, "AeMeteringPipeState.field_0x820");
_Static_assert(offsetof(AeMeteringPipeState, field_0x824) == 0x824, "AeMeteringPipeState.field_0x824");
_Static_assert(offsetof(AeMeteringPipeState, field_0x828) == 0x828, "AeMeteringPipeState.field_0x828");
_Static_assert(offsetof(AeMeteringPipeState, field_0x82c) == 0x82c, "AeMeteringPipeState.field_0x82c");
_Static_assert(offsetof(AeMeteringPipeState, field_0x830) == 0x830, "AeMeteringPipeState.field_0x830");
_Static_assert(offsetof(AeMeteringPipeState, field_0x834) == 0x834, "AeMeteringPipeState.field_0x834");
_Static_assert(offsetof(AeMeteringPipeState, field_0x838) == 0x838, "AeMeteringPipeState.field_0x838");
_Static_assert(offsetof(AeMeteringPipeState, field_0x83c) == 0x83c, "AeMeteringPipeState.field_0x83c");
_Static_assert(offsetof(AeMeteringPipeState, field_0x840) == 0x840, "AeMeteringPipeState.field_0x840");
_Static_assert(offsetof(AeMeteringPipeState, field_0x850) == 0x850, "AeMeteringPipeState.field_0x850");
_Static_assert(offsetof(AeMeteringPipeState, field_0x858) == 0x858, "AeMeteringPipeState.field_0x858");
_Static_assert(offsetof(AeMeteringPipeState, field_0x87c) == 0x87c, "AeMeteringPipeState.field_0x87c");
_Static_assert(offsetof(AeMeteringPipeState, field_0x880) == 0x880, "AeMeteringPipeState.field_0x880");
_Static_assert(offsetof(AeMeteringPipeState, field_0x8c4) == 0x8c4, "AeMeteringPipeState.field_0x8c4");
_Static_assert(offsetof(AeMeteringPipeState, field_0x8cc) == 0x8cc, "AeMeteringPipeState.field_0x8cc");
_Static_assert(offsetof(AeMeteringPipeState, field_0x8d2) == 0x8d2, "AeMeteringPipeState.field_0x8d2");
_Static_assert(offsetof(AeMeteringPipeState, field_0x8d4) == 0x8d4, "AeMeteringPipeState.field_0x8d4");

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
