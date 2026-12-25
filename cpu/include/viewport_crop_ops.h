#ifndef K10D_VIEWPORT_CROP_OPS_H
#define K10D_VIEWPORT_CROP_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

/*
 * ViewportCropOps (6 viewport/crop/zoom helpers from 233_, VA 0x104c6160..0x104c8616)
 * Consolidated from 233_menu_settings_init (6 functions).
 * VA range: 0x104c6160..0x104c8616.
 */

/*
 * Context struct for viewport/crop/zoom operations.
 * param_1 in the 5 pointer-using functions points to this struct.
 * Offsets verified against cast-soup expressions in viewport_crop_ops.c:
 *   - 0x4c: uint32_t (pointer/word, read by register_two_pointers_with_flags)
 *   - 0x6c: char (checked for '\0' before processing)
 *   - 0x219: uint8_t (status flag, set to 0 on entry / 1 on success)
 */
typedef struct viewport_crop_ctx {
  uint8_t _pad_0x0[0x4c];
  uint32_t field_0x4c;          /* pointer/word for register_two_pointers_with_flags */
  uint8_t _pad_0x50[0x1c];
  char field_0x6c;              /* checked for '\0' before processing */
  uint8_t _pad_0x6d[0x1ac];
  uint8_t status_flag_0x219;    /* 0=entry, 1=success */
} viewport_crop_ctx;

_Static_assert(offsetof(viewport_crop_ctx, field_0x4c) == 0x4c, "viewport_crop_ctx.field_0x4c offset");
_Static_assert(offsetof(viewport_crop_ctx, field_0x6c) == 0x6c, "viewport_crop_ctx.field_0x6c offset");
_Static_assert(offsetof(viewport_crop_ctx, status_flag_0x219) == 0x219, "viewport_crop_ctx.status_flag_0x219 offset");

int configure_viewport_transform_params(int param_1,uint32_t *param_2,int param_3,uint8_t *param_4,int param_5,
                int param_6);
int process_sensor_readout_request(int param_1,uint32_t *param_2,int param_3,int param_4,uint32_t param_5,
                int param_6);
int search_and_apply_zoom_factor(int param_1,uint32_t *param_2,int param_3,int param_4,int param_5,int param_6);
uint32_t process_two_buffer_pairs(int param_1,uint32_t *param_2,void *param_3,int param_4,int param_5,int param_6);
void clamp_crop_to_sensor_bounds(uint32_t param_1,int param_2,uint param_3,uint param_4,ushort *param_5,
                 ushort *param_6,uint *param_7,uint *param_8);
int copy_two_region_blocks(int param_1,int param_2,void *param_3,int param_4);

#endif /* K10D_VIEWPORT_CROP_OPS_H */
