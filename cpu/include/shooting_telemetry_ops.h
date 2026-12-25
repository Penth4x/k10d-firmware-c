#ifndef K10D_SHOOTING_TELEMETRY_OPS_H
#define K10D_SHOOTING_TELEMETRY_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

/*
 * ShootingTelemetryOps (33 shooting telemetry/state helpers from 267_/281_)
 * Consolidated from 267_test_mode_state, 281_test_mode_telemetry (33 functions).
 * VA range: 0x10506452..0x10525d56.
 */

/*
 * ShootingTelemetryState — the 0x530-byte cls_105a6d8c composite object.
 * param_1 in most functions points to this struct.
 *
 * IMPORTANT: Offsets depend on how param_1 is TYPED in each function:
 *   - When param_1 is int*, 'param_1 + N' means byte offset N*4 (C pointer arithmetic).
 *   - When param_1 is void*, 'param_1 + N' means byte offset N.
 *   - '(int)param_1 + N' always means byte offset N (integer arithmetic).
 *
 * Offsets verified against raw cast-soup expressions in shooting_telemetry_ops.c:
 *   update_entry_and_dispatch (param_1 is int*):
 *     - param_1 + 9 = byte 0x24: uint16_t (char write at low byte + ushort read)
 *     - (int)param_1 + 0x25 = byte 0x25: char
 *     - param_1[10] = byte 0x28: int
 *     - param_1[0xb] = byte 0x2c: uint
 *   reset_test_mode_state (param_1 is void*):
 *     - (int)param_1 + 0x4a8 = byte 0x4a8: char buffer (RTC time)
 *     - (int)param_1 + 0x4b0 = byte 0x4b0: char buffer (battery info)
 *     - (int)param_1 + 0x4d0 = byte 0x4d0: int (config block)
 *     - (int)param_1 + 0x4d4 = byte 0x4d4: uint32_t (hw rev)
 *     - (int)param_1 + 0x4d8 = byte 0x4d8: uint16_t (fw major)
 *     - (int)param_1 + 0x4da = byte 0x4da: uint16_t (fw minor)
 *     - (int)param_1 + 0x500 = byte 0x500: uint32_t (zeroed)
 *     - (int)param_1 + 0x504 = byte 0x504: uint32_t (zeroed)
 *
 * NOTE: Field names are neutral (field_0xNNN) — domain meanings (RTC, battery,
 * hw_rev, etc.) are not proven by callers/registers and should not be assumed.
 */
typedef struct ShootingTelemetryState {
  uint8_t  _pad_0x0[0x24];
  union {
    uint16_t h;       /* ushort read (lduh) */
    uint8_t  b[2];    /* b[0]=high byte (0x24), b[1]=low byte (0x25) — FR big-endian */
  } f_0x24;           /* +0x24..0x25: char writes (stb) + ushort read (lduh) */
  uint8_t  _pad_0x26[2];
  int      field_0x28;             /* +0x28: int (entry value) */
  uint     field_0x2c;             /* +0x2c: uint (index/limit) */
  uint8_t  _pad_0x30[0x478];
  char     field_0x4a8[8];         /* +0x4a8..0x4af: char buffer */
  uint8_t  field_0x4b0[0x20];      /* +0x4b0..0x4cf: char buffer */
  int      field_0x4d0;            /* +0x4d0: int (config block) */
  uint32_t field_0x4d4;            /* +0x4d4: uint32_t */
  uint16_t field_0x4d8;            /* +0x4d8: uint16_t */
  uint16_t field_0x4da;            /* +0x4da: uint16_t */
  uint8_t  _pad_0x4dc[0x24];
  uint32_t field_0x500;            /* +0x500: zeroed on reset */
  uint32_t field_0x504;            /* +0x504: zeroed on reset */
} ShootingTelemetryState;

_Static_assert(offsetof(ShootingTelemetryState, f_0x24) == 0x24, "ShootingTelemetryState.f_0x24 offset");
_Static_assert(offsetof(ShootingTelemetryState, field_0x28) == 0x28, "ShootingTelemetryState.field_0x28 offset");
_Static_assert(offsetof(ShootingTelemetryState, field_0x2c) == 0x2c, "ShootingTelemetryState.field_0x2c offset");
_Static_assert(offsetof(ShootingTelemetryState, field_0x4a8) == 0x4a8, "ShootingTelemetryState.field_0x4a8 offset");
_Static_assert(offsetof(ShootingTelemetryState, field_0x4b0) == 0x4b0, "ShootingTelemetryState.field_0x4b0 offset");
_Static_assert(offsetof(ShootingTelemetryState, field_0x4d0) == 0x4d0, "ShootingTelemetryState.field_0x4d0 offset");
_Static_assert(offsetof(ShootingTelemetryState, field_0x4d4) == 0x4d4, "ShootingTelemetryState.field_0x4d4 offset");
_Static_assert(offsetof(ShootingTelemetryState, field_0x4d8) == 0x4d8, "ShootingTelemetryState.field_0x4d8 offset");
_Static_assert(offsetof(ShootingTelemetryState, field_0x4da) == 0x4da, "ShootingTelemetryState.field_0x4da offset");
_Static_assert(offsetof(ShootingTelemetryState, field_0x500) == 0x500, "ShootingTelemetryState.field_0x500 offset");
_Static_assert(offsetof(ShootingTelemetryState, field_0x504) == 0x504, "ShootingTelemetryState.field_0x504 offset");

cls_105a6d8c * construct_large_camera_object(cls_105a6d8c *cam_obj);
void delete_object_and_members(uint32_t *param_1,uint param_2);
void test_mode_state_reset(void *param_1);
void bind_struct_fields_to_object(int param_1);
void zero_eight_words_at_offsets(void *param_1);
uint32_t * cls_105d5104_new(uint32_t *param_1);
void cls_105d5104_delete(cls_105d5104 *param_1,uint param_2);
uint32_t update_object_pointer_and_notify(cls_105d5104 *param_1);
uint32_t shooting_telem_vtable_ret1_a(void);
uint32_t shooting_telem_vtable_identity_a(uint32_t param_1);
uint32_t shooting_telem_vtable_ret0_a(void);
uint32_t shooting_telem_vtable_ret1_b(void);
uint find_index_in_byte_table(uint32_t param_1,uint param_2);
uint32_t shooting_telem_vtable_call_helper_ret0_a(void *param_1);
uint32_t dispatch_param_based_on_two_flags(int *param_1);
void call_helper_with_object_and_value(int *param_1);
uint32_t update_entry_and_dispatch(int *param_1,int param_2,uint param_3);
uint32_t extract_and_dispatch_two_byte_pairs(int *param_1,void *param_2);
uint32_t shooting_telem_vtable_call_helper_ret0_b(void *param_1);
uint32_t build_and_send_two_byte_command(void *param_1);
uint32_t shooting_telem_vtable_call_helper_ret0_c(void *param_1);
uint32_t test_mode_config_singleton(void);
uint32_t shooting_telem_vtable_ret1_c(void);
uint32_t shooting_telem_vtable_ret1_d(void);
uint32_t shooting_telem_vtable_identity_b(uint32_t param_1);
void exposure_cfg_loader(int param_1,int *param_2,int param_3);
void copy_settings_to_destination_buffer(uint32_t param_1,int param_2);
void apply_setting_pair_to_target(int param_1,uint8_t param_2,int param_3);
uint8_t read_byte_at_offset_4(int param_1);
void update_setting_pair_from_working_copy(int param_1);
bool call_virtual_slot_two_with_arg_nine(uint32_t param_1,int param_2);
void emit_state_values_to_stream(uint32_t param_1,int param_2,int param_3);
void send_data_blocks_via_channel(uint32_t param_1,int param_2,int param_3,int param_4,void *param_5);

#endif /* K10D_SHOOTING_TELEMETRY_OPS_H */
