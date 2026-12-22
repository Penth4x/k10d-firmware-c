#ifndef K10D_APEX_MODE_CTRL_H
#define K10D_APEX_MODE_CTRL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"
#include "rtos_event_flag.h"

/* ApexModeCtrl (cls_1059be70, 0x288 bytes): exposure/shutter/APEX hardware controller */
typedef struct ApexModeCtrl {
    IrqSourceDriverBase base;        /* +0x00..+0x0f: vtables 0x1059be70 / 0x1059bfe8 */
    uint32_t            field_0x10;  /* +0x10: init 1 */
    uint8_t             field_0x14;  /* +0x14 */
    uint8_t             field_0x15;
    uint8_t             field_0x16;
    uint8_t             field_0x17;
    uint8_t             field_0x18;
    uint8_t             field_0x19;
    uint8_t             field_0x1a;
    uint8_t             field_0x1b;
    uint8_t             field_0x1c;
    uint8_t             field_0x1d;
    uint8_t             field_0x1e;
    uint8_t             field_0x1f;
    uint8_t             field_0x20;
    uint8_t             field_0x21;
    uint8_t             field_0x22;
    uint8_t             _pad_23;
    uint32_t            sub_24[3];   /* +0x24..+0x2f (0xc B) */
    uint32_t            field_0x30;
    uint32_t            field_0x34;
    uint32_t            field_0x38;
    uint32_t            field_0x3c;
    uint32_t            field_0x40;
    uint32_t            field_0x44;
    uint32_t            field_0x48;
    uint32_t            field_0x4c;
    uint32_t            field_0x50;
    uint32_t            field_0x54;
    uint32_t            field_0x58;
    uint32_t            field_0x5c;
    uint32_t            field_0x60;
    uint32_t            field_0x64;
    uint32_t            field_0x68;
    uint32_t            field_0x6c;
    uint32_t            field_0x70;
    RtosEventFlag       event_flag;  /* +0x74..+0x7b */
    uint8_t             field_0x7c;
    uint8_t             field_0x7d;
    uint16_t            field_0x7e;  /* +0x7e: init 0xc2b */
    uint16_t            field_0x80;  /* +0x80: init 0xa3 */
    uint16_t            field_0x82;  /* +0x82: init 0x8c2 */
    uint16_t            field_0x84;  /* +0x84: init 0x9eb */
    uint16_t            field_0x86;  /* +0x86: init 0x77c */
    uint16_t            field_0x88;  /* +0x88: init 0xf1d */
    uint16_t            field_0x8a;  /* +0x8a: init 0x906 */
    uint16_t            field_0x8c;  /* +0x8c: init 0x946 */
    uint16_t            field_0x8e;
    uint16_t            field_0x90;  /* +0x90: init 0x946 */
    uint16_t            field_0x92;  /* +0x92: init 0x9c7 */
    uint16_t            field_0x94;
    uint16_t            field_0x96;  /* +0x96: init 0x6a5 */
    uint16_t            field_0x98;  /* +0x98: init 0x6a5 */
    uint16_t            field_0x9a;  /* +0x9a: init 0x17f */
    uint16_t            field_0x9c;  /* +0x9c: init 0x17f */
    uint8_t             field_0x9e;
    uint8_t             field_0x9f;
    uint32_t            field_0xa0;
    uint32_t            field_0xa4;
    uint16_t            field_0xa8;
    uint16_t            field_0xaa;
    uint32_t            field_0xac;
    uint32_t            field_0xb0;
    uint32_t            field_0xb4;
    uint32_t            field_0xb8;
    uint8_t             field_0xbc;
    uint8_t             field_0xbd;
    uint8_t             field_0xbe;
    uint8_t             field_0xbf;
    uint8_t             field_0xc0;
    uint8_t             field_0xc1;
    uint8_t             field_0xc2;
    uint8_t             field_0xc3;  /* init 1 */
    uint8_t             field_0xc4;
    uint8_t             field_0xc5;  /* init 1 */
    uint8_t             field_0xc6;
    uint8_t             field_0xc7;
    uint16_t            field_0xc8;  /* init 0x30 */
    uint16_t            field_0xca;  /* init 0x3100 */
    uint16_t            field_0xcc;  /* init 8 */
    uint8_t             field_0xce;
    uint8_t             _pad_cf;
    uint32_t            table_d0[110]; /* +0xd0..+0x287 (22 x 5 words = 0x1b8 B) */
} ApexModeCtrl;

_Static_assert(sizeof(ApexModeCtrl) == 0x288, "ApexModeCtrl size");
_Static_assert(offsetof(ApexModeCtrl, field_0x10) == 0x010, "field_0x10");
_Static_assert(offsetof(ApexModeCtrl, sub_24)     == 0x024, "sub_24");
_Static_assert(offsetof(ApexModeCtrl, field_0x30) == 0x030, "field_0x30");
_Static_assert(offsetof(ApexModeCtrl, event_flag) == 0x074, "event_flag");
_Static_assert(offsetof(ApexModeCtrl, field_0x7e) == 0x07e, "field_0x7e");
_Static_assert(offsetof(ApexModeCtrl, field_0xa0) == 0x0a0, "field_0xa0");
_Static_assert(offsetof(ApexModeCtrl, field_0xbc) == 0x0bc, "field_0xbc");
_Static_assert(offsetof(ApexModeCtrl, field_0xc8) == 0x0c8, "field_0xc8");
_Static_assert(offsetof(ApexModeCtrl, table_d0)   == 0x0d0, "table_d0");

ApexModeCtrl *apex_mode_ctrl_new(ApexModeCtrl *self); /* 0x1040f6f6 */
void apex_mode_ctrl_delete(ApexModeCtrl *self, uint32_t flags); /* 0x1040f944 */
uint32_t apex_mode_ctrl_init(ApexModeCtrl *param_1); /* 0x1040f9b0 */
uint32_t apex_call_two_helpers_and_return_one_1040fb82(ApexModeCtrl *param_1); /* 0x1040fb82 */
void apex_invoke_virtual_slot_4_on_nested_object_1040fba2(ApexModeCtrl *param_1); /* 0x1040fba2 */
uint32_t apex_handle_event_0x2e(ApexModeCtrl *param_1,int param_2); /* 0x1040fbc8 */
void apex_toggle_subobject_by_flag_1040fce6(ApexModeCtrl *param_1,int param_2); /* 0x1040fce6 */
void apex_toggle_subobject_by_flag_1040fd08(ApexModeCtrl *param_1,int param_2); /* 0x1040fd08 */
void apex_apply_mode_parameter_set(ApexModeCtrl *param_1,int param_2); /* 0x1040fd2a */
void apex_write_object_fields_by_mode(ApexModeCtrl *param_1,int param_2); /* 0x1040fe8c */
void apex_set_flag_with_constant_id(ApexModeCtrl *param_1,int param_2); /* 0x104100ea */
void apex_dispatch_virtual_event_if_idle(ApexModeCtrl *param_1); /* 0x10410106 */
void apex_call_helper_with_fixed_params_10410168(ApexModeCtrl *param_1); /* 0x10410168 */
void apex_call_helper_with_fixed_params_1041017e(uint32_t param_1); /* 0x1041017e */
void apex_reset_object_state_flags(ApexModeCtrl *param_1); /* 0x10410194 */
void apex_loop_until_flag_clear(ApexModeCtrl *param_1); /* 0x104101d4 */
void apex_invoke_virtual_slot_twelve(ApexModeCtrl *param_1); /* 0x1041032e */
void apex_FUN_10410360(int param_1,uint32_t param_2,uint32_t param_3); /* 0x10410360 */
void apex_set_mode_config_flags(ApexModeCtrl *param_1,int param_2); /* 0x10410460 */
void apex_manage_object_state_transition(ApexModeCtrl *param_1,int param_2); /* 0x1041054a */
void apex_store_six_values_and_notify(ApexModeCtrl *param_1,uint16_t param_2,uint16_t param_3,uint16_t param_4, uint16_t param_5,uint16_t param_6,uint16_t param_7); /* 0x104105ac */
void apex_store_and_notify_seven_values(ApexModeCtrl *param_1,uint32_t param_2,uint16_t param_3,uint16_t param_4, uint16_t param_5,uint16_t param_6,uint16_t param_7,uint16_t param_8, uint16_t param_9); /* 0x10410616 */
uint16_t apex_FUN_104106d0(int param_1,int param_2); /* 0x104106d0 */
uint16_t apex_FUN_104106dc(int param_1,int param_2); /* 0x104106dc */
uint16_t apex_FUN_104106e8(int param_1,int param_2); /* 0x104106e8 */
uint16_t apex_FUN_104106f4(int param_1,int param_2); /* 0x104106f4 */
uint16_t apex_FUN_10410700(int param_1,int param_2); /* 0x10410700 */
uint16_t apex_FUN_1041070c(int param_1,int param_2); /* 0x1041070c */
void apex_FUN_10410718(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4, uint32_t param_5); /* 0x10410718 */
void apex_read_four_values_via_helper_10410730(ApexModeCtrl *param_1,uint16_t *param_2,uint16_t *param_3,uint16_t *param_4, uint16_t *param_5,uint8_t param_6); /* 0x10410730 */
void apex_read_four_values_via_helper_104107e2(ApexModeCtrl *param_1,uint16_t *param_2,uint16_t *param_3,uint16_t *param_4, uint16_t *param_5,uint8_t param_6); /* 0x104107e2 */
void apex_FUN_10410894(int param_1,uint8_t *param_2); /* 0x10410894 */
void apex_measure_and_calibrate_sensor_timing(ApexModeCtrl *param_1); /* 0x104108c2 */
void apex_FUN_10410bb0(int param_1,uint8_t param_2); /* 0x10410bb0 */
uint8_t apex_FUN_10410bb6(int param_1); /* 0x10410bb6 */
uint32_t apex_FUN_10410bbc(int param_1,int param_2); /* 0x10410bbc */
void apex_write_low_nibble_and_call_helper(ApexModeCtrl *param_1,ushort param_2); /* 0x10410bc8 */
uint16_t apex_FUN_10410bec(int param_1); /* 0x10410bec */
uint8_t apex_FUN_10410bf2(int param_1); /* 0x10410bf2 */
uint8_t apex_FUN_10410bf8(int param_1); /* 0x10410bf8 */
uint8_t apex_FUN_10410bfe(int param_1); /* 0x10410bfe */
uint8_t apex_FUN_10410c04(int param_1); /* 0x10410c04 */
uint32_t apex_return_0x3a_stub_10410c0a(void); /* 0x10410c0a */
void apex_dispatch_object_state_change_10410c0e(ApexModeCtrl *param_1,int param_2); /* 0x10410c0e */
uint32_t apex_empty_stub_10410c56(uint32_t param_1); /* 0x10410c56 */
uint16_t apex_call_helper_and_read_offset_30(ApexModeCtrl *param_1,uint32_t param_2); /* 0x10410c58 */
void apex_toggle_object_subsystem_state(ApexModeCtrl *param_1,int param_2); /* 0x10410c8a */
int apex_FUN_10410d3c(int param_1); /* 0x10410d3c */
void apex_configure_mode_parameter_table(int param_1,int param_2); /* 0x10410d44 */
uint32_t apex_ch2_buffer_xfer(int param_1,void *param_2,uint32_t param_3); /* 0x104115ec */
void apex_clear_struct_field_at_offset_0x24(int param_1); /* 0x10411712 */
void apex_toggle_state_machine(void *param_1,int param_2); /* 0x10411734 */
uint32_t apex_send_two_byte_pairs_over_ch2(int param_1,uint32_t param_2,int param_3,int param_4); /* 0x104119ce */
uint32_t apex_send_two_word_pair_over_ch2(int param_1,uint32_t param_2,uint32_t param_3,int param_4); /* 0x10411b70 */
uint32_t apex_write_two_byte_pair_to_ch2(int param_1,uint32_t param_2,int param_3); /* 0x10411c1e */
void apex_init_sensor_readout_params(int param_1); /* 0x10411ccc */
void apex_call_helper_with_fixed_params_10412270(uint32_t param_1); /* 0x10412270 */
void apex_write_pattern_values_to_object(int param_1); /* 0x10412280 */
void apex_write_two_register_values(uint32_t param_1,int param_2); /* 0x104124be */
void apex_write_three_mmio_registers_10412506(int param_1,int param_2); /* 0x10412506 */
void apex_send_eight_param_updates(int param_1); /* 0x10412564 */
void apex_set_four_equal_values_and_one_fixed(int param_1,uint32_t param_2); /* 0x1041260e */
void apex_set_two_config_values(uint32_t param_1,int param_2); /* 0x1041269c */
void apex_send_nine_param_updates(int param_1,uint32_t param_2,uint32_t param_3); /* 0x104126bc */
void apex_release_subobject_triplets(void *param_1); /* 0x10412796 */
void apex_invoke_fourteen_helpers_on_subobject(void *param_1); /* 0x10412980 */
uint32_t apex_return_0_stub_10412a38(void); /* 0x10412a38 */
uint32_t apex_empty_stub_10412a3c(uint32_t param_1); /* 0x10412a3c */
uint32_t apex_empty_stub_10412a3e(uint32_t param_1); /* 0x10412a3e */
uint32_t apex_empty_stub_10412a40(uint32_t param_1); /* 0x10412a40 */
uint32_t apex_empty_stub_10412a42(uint32_t param_1); /* 0x10412a42 */
uint32_t apex_empty_stub_10412a44(uint32_t param_1); /* 0x10412a44 */

#endif /* K10D_APEX_MODE_CTRL_H */
