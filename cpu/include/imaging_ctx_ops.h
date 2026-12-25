#ifndef K10D_IMAGING_CTX_OPS_H
#define K10D_IMAGING_CTX_OPS_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "gui_size.h"

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

/* Forward declarations — full definitions in camera_settings_store.h / cpucom_*.h */
struct CameraSettingsStore;
typedef struct CameraSettingsStore CameraSettingsStore;
struct CpucomStatusChannel;
typedef struct CpucomStatusChannel CpucomStatusChannel;
struct CpucomCamCtrl;
typedef struct CpucomCamCtrl CpucomCamCtrl;

/*
 * #219 ImagingCtxOps (47 imaging/EXIF/settings context helpers from 237_/240_/244_): clean Phase-A consolidation
 * Consolidated from 237_menu_settings_manager, 240_menu_event_system, 244_menu_context_builder (47 functions).
 * VA range: 0x104ccbe0..0x104d3c50.
 */

/*
 * ImagingCtxConfigSubObj — the config sub-object at ctx->field_0x1e4.
 * Offsets verified against raw cast-soup expressions in imaging_ctx_ops.c.
 * NOTE: field_0x1e4 is typed as 'void*' in ImagingCtx (byte arithmetic).
 * When retyped to this struct, ALL 'ctx->field_0x1e4 + 0xNN' must become
 * 'ctx->field_0x1e4->field_0xNN' in the SAME commit (pointer scaling trap).
 */
typedef struct ImagingCtxConfigSubObj {
  uint8_t  _pad_0x0[0x10];
  int      field_0x10;             /* +0x10: mode (checked == 2) */
  uint8_t  _pad_0x14[4];
  uint32_t field_0x18;             /* +0x18: set to 3 */
  uint32_t field_0x1c;             /* +0x1c: config value */
  uint32_t field_0x20;             /* +0x20: config value */
  uint32_t field_0x24;             /* +0x24: config value */
  uint32_t field_0x28;             /* +0x28: config value */
  GuiSize field_0x2c;              /* +0x2c..+0x33: embedded GuiSize (width u32 @0, height u32 @4) */
  uint32_t field_0x34[0x77];       /* +0x34..+0x20f: embedded data array (decays to uint32_t*) */
  uint8_t  field_0x210;            /* +0x210: flag byte (set to 1) */
} ImagingCtxConfigSubObj;

_Static_assert(offsetof(ImagingCtxConfigSubObj, field_0x10) == 0x10, "ImagingCtxConfigSubObj.field_0x10 offset");
_Static_assert(offsetof(ImagingCtxConfigSubObj, field_0x18) == 0x18, "ImagingCtxConfigSubObj.field_0x18 offset");
_Static_assert(offsetof(ImagingCtxConfigSubObj, field_0x1c) == 0x1c, "ImagingCtxConfigSubObj.field_0x1c offset");
_Static_assert(offsetof(ImagingCtxConfigSubObj, field_0x20) == 0x20, "ImagingCtxConfigSubObj.field_0x20 offset");
_Static_assert(offsetof(ImagingCtxConfigSubObj, field_0x24) == 0x24, "ImagingCtxConfigSubObj.field_0x24 offset");
_Static_assert(offsetof(ImagingCtxConfigSubObj, field_0x28) == 0x28, "ImagingCtxConfigSubObj.field_0x28 offset");
_Static_assert(offsetof(ImagingCtxConfigSubObj, field_0x2c) == 0x2c, "ImagingCtxConfigSubObj.field_0x2c offset");
_Static_assert(sizeof(GuiSize) == 8, "GuiSize must be 8 bytes (width u32 + height u32)");
_Static_assert(offsetof(ImagingCtxConfigSubObj, field_0x34) == 0x34, "ImagingCtxConfigSubObj.field_0x34 offset");
_Static_assert(offsetof(ImagingCtxConfigSubObj, field_0x210) == 0x210, "ImagingCtxConfigSubObj.field_0x210 offset");

/*
 * ImagingCtx — the imaging context object (param_1 in most functions).
 * Offsets verified against raw cast-soup expressions in imaging_ctx_ops.c.
 * NOTE: param_1 is typed as 'int' (not a pointer) in most function signatures,
 * so '(int)param_1 + N' always means byte offset N (integer arithmetic).
 * Field names are neutral (field_0xNNN) — domain meanings not proven by callers/registers.
 */
typedef struct ImagingCtx {
  uint8_t  _pad_0x0[0x08];
  CpucomStatusChannel *field_0x08;  /* +0x08: CpucomStatusChannel pointer */
  CpucomCamCtrl *field_0x0c;        /* +0x0c: CpucomCamCtrl pointer */
  uint8_t  _pad_0x10[4];
  CameraSettingsStore *field_0x14;  /* +0x14: CameraSettingsStore pointer (value, not address) */
  uint8_t  _pad_0x18[4];
  int      *field_0x1c;             /* +0x1c: vtable pointer (int**) */
  uint8_t  _pad_0x20[0x28];
  int      field_0x48;              /* +0x48: PlaybackImageCatalog pointer */
  uint32_t field_0x4c;              /* +0x4c: handle/ID */
  uint8_t  _pad_0x50[0x30];
  int      field_0x80;              /* +0x80: mode (checked == 1 or 2) */
  uint8_t  _pad_0x84[8];
  uint32_t field_0x8c;              /* +0x8c: handle/ID */
  uint8_t  _pad_0x90[4];
  uint32_t field_0x94;              /* +0x94: handle/ID */
  uint8_t  _pad_0x98[0x148];
  uint32_t field_0x1e0;             /* +0x1e0: source object pointer */
  ImagingCtxConfigSubObj *field_0x1e4; /* +0x1e4: config sub-object */
  uint32_t field_0x1e8[2];          /* +0x1e8..+0x1ef: embedded buffer info passed by address */
  int      field_0x1f0;             /* +0x1f0: count */
  char     field_0x1f4;             /* +0x1f4: flag byte (decimal 500) */
  uint8_t  _pad_0x1f5[3];
  int      field_0x1f8;             /* +0x1f8: pointer */
  uint     field_0x1fc;             /* +0x1fc: flag bits (bits 0-3) */
  int      field_0x200;             /* +0x200: value */
  int      field_0x204;             /* +0x204: value */
  int      field_0x208;             /* +0x208: value */
  int      field_0x20c;             /* +0x20c: value */
  uint32_t field_0x210;             /* +0x210: status code */
  uint32_t field_0x214;             /* +0x214: state flag */
  char     field_0x218;             /* +0x218: flag byte */
  char     field_0x219;             /* +0x219: flag byte */
} ImagingCtx;

_Static_assert(offsetof(ImagingCtx, field_0x08) == 0x08, "ImagingCtx.field_0x08 offset");
_Static_assert(offsetof(ImagingCtx, field_0x0c) == 0x0c, "ImagingCtx.field_0x0c offset");
_Static_assert(offsetof(ImagingCtx, field_0x14) == 0x14, "ImagingCtx.field_0x14 offset");
_Static_assert(offsetof(ImagingCtx, field_0x1c) == 0x1c, "ImagingCtx.field_0x1c offset");
_Static_assert(offsetof(ImagingCtx, field_0x48) == 0x48, "ImagingCtx.field_0x48 offset");
_Static_assert(offsetof(ImagingCtx, field_0x4c) == 0x4c, "ImagingCtx.field_0x4c offset");
_Static_assert(offsetof(ImagingCtx, field_0x80) == 0x80, "ImagingCtx.field_0x80 offset");
_Static_assert(offsetof(ImagingCtx, field_0x8c) == 0x8c, "ImagingCtx.field_0x8c offset");
_Static_assert(offsetof(ImagingCtx, field_0x94) == 0x94, "ImagingCtx.field_0x94 offset");
_Static_assert(offsetof(ImagingCtx, field_0x1e0) == 0x1e0, "ImagingCtx.field_0x1e0 offset");
_Static_assert(offsetof(ImagingCtx, field_0x1e4) == 0x1e4, "ImagingCtx.field_0x1e4 offset");
_Static_assert(offsetof(ImagingCtx, field_0x1e8) == 0x1e8, "ImagingCtx.field_0x1e8 offset");
_Static_assert(offsetof(ImagingCtx, field_0x1f0) == 0x1f0, "ImagingCtx.field_0x1f0 offset");
_Static_assert(offsetof(ImagingCtx, field_0x1f4) == 0x1f4, "ImagingCtx.field_0x1f4 offset");
_Static_assert(offsetof(ImagingCtx, field_0x1f8) == 0x1f8, "ImagingCtx.field_0x1f8 offset");
_Static_assert(offsetof(ImagingCtx, field_0x1fc) == 0x1fc, "ImagingCtx.field_0x1fc offset");
_Static_assert(offsetof(ImagingCtx, field_0x200) == 0x200, "ImagingCtx.field_0x200 offset");
_Static_assert(offsetof(ImagingCtx, field_0x204) == 0x204, "ImagingCtx.field_0x204 offset");
_Static_assert(offsetof(ImagingCtx, field_0x208) == 0x208, "ImagingCtx.field_0x208 offset");
_Static_assert(offsetof(ImagingCtx, field_0x20c) == 0x20c, "ImagingCtx.field_0x20c offset");
_Static_assert(offsetof(ImagingCtx, field_0x210) == 0x210, "ImagingCtx.field_0x210 offset");
_Static_assert(offsetof(ImagingCtx, field_0x214) == 0x214, "ImagingCtx.field_0x214 offset");
_Static_assert(offsetof(ImagingCtx, field_0x218) == 0x218, "ImagingCtx.field_0x218 offset");
_Static_assert(offsetof(ImagingCtx, field_0x219) == 0x219, "ImagingCtx.field_0x219 offset");

void imaging_ctx_process_sensor_readout_event_a(int param_1);
void imaging_ctx_process_sensor_readout_event_b(int param_1);
void process_sensor_readout_buffers(int param_1);
uint32_t imaging_ctx_configure_sensor_readout_params(int param_1);
void write_params_and_table_to_device(int param_1);
uint32_t imaging_ctx_get_or_create_singleton(void);
void imaging_ctx_allocate_and_init_subobject(cls_105b9634 *param_1);
uint32_t imaging_ctx_invoke_vtable_slot2_with_zero(cls_105b9634 *param_1);
void imaging_ctx_release_child_object_slot4(cls_105b9634 *param_1);
void imaging_ctx_call_helper_with_offset_arg(cls_105b9634 *param_1);
cls_1059e380 * cls_105b9634_new(cls_105b9634 *param_1);
void cls_105b9634_delete(cls_105b9634 *param_1,uint param_2);
uint imaging_ctx_return_min_of_two(uint param_1,uint param_2);
int alloc_and_init_small_object(void *param_1);
void destroy_and_maybe_free_object(void *param_1,uint param_2);
uint32_t combine_two_helper_results(void *param_1,int r5_in,uint32_t r6_in);
uint imaging_ctx_call_helper_with_three_args(int r4_in,int r5_in,uint32_t r6_in);
uint32_t get_field_if_flag_set(int param_1);
uint compute_division_ratio(int param_1,int param_2,int param_3);
uint ceil_divide_by_field_size(int param_1,int param_2);
void imaging_ctx_alloc_zeroed_struct(uint32_t *param_1);
void imaging_ctx_free_if_flag_set(void *param_1,uint param_2);
void cls_105b9664_delete(int param_1,uint param_2);
uint8_t imaging_ctx_extract_low_byte(int param_1);
void cls_105b9734_new(cls_105b9734 *param_1);
void imaging_ctx_reset_vtable_and_free_if_flagged(void *param_1,uint param_2);
uint traverse_tree_with_virtual_handlers(int param_1,int param_2,int param_3,uint32_t param_4);
uint32_t * cls_105b979c_new(uint32_t *param_1);
void cls_105b979c_delete(cls_105b979c *param_1,uint param_2);
uint32_t imaging_ctx_init_object_fields_with_helpers(cls_105b979c *param_1);
uint32_t initialize_subsystem_with_four_channels(cls_105b979c *param_1,uint32_t param_2,void *param_3,void *param_4);
void imaging_ctx_invoke_vtable_on_nested_object(cls_105b979c *param_1);
bool imaging_ctx_store_value_and_set_flag(int param_1,void *param_2,int param_3);
void poll_display_state_and_dispatch(cls_105b979c *param_1);
void register_menu_item_with_status_104cf4e6(int param_1,int param_2);
void build_and_send_two_param_message(int param_1,int param_2);
void imaging_ctx_call_helper_and_set_flag(int *param_1,uint16_t param_2);
uint32_t dispatch_command_by_type_byte(cls_105b9e6c *param_1,uint32_t param_2,int param_3);
uint32_t imaging_ctx_build_mode_settings_snapshot(int param_1,int *param_2);
uint32_t build_settings_output_array(int param_1,int *param_2);
uint32_t apply_three_setting_groups(int param_1,uint param_2,uint param_3,uint param_4);
uint32_t imaging_ctx_compute_and_store_setting_a(int param_1,short param_2,int param_3);
uint32_t imaging_ctx_compute_and_store_setting_b(int param_1,uint param_2);
uint32_t imaging_ctx_compute_and_store_setting_c(int param_1,uint param_2);
uint32_t return_constant_0x81(uint32_t param_x0, uint32_t param_x1);
uint32_t write_setting_entry_with_index(int param_1,uint param_2,uint32_t param_3,uint32_t param_4,uint param_5);
uint32_t write_setting_by_index_and_value(int param_1,uint param_2);

#endif /* K10D_IMAGING_CTX_OPS_H */
