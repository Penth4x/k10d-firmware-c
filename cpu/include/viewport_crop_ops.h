#ifndef K10D_VIEWPORT_CROP_OPS_H
#define K10D_VIEWPORT_CROP_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * ViewportCropOps (6 viewport/crop/zoom helpers from 233_, VA 0x104c6160..0x104c8616)
 * Consolidated from 233_menu_settings_init (6 functions).
 * VA range: 0x104c6160..0x104c8616.
 */

int configure_viewport_transform_params(int param_1,uint32_t *param_2,int param_3,uint8_t *param_4,int param_5,
                int param_6);
int process_sensor_readout_request_104c6e54(int param_1,uint32_t *param_2,int param_3,int param_4,uint32_t param_5,
                int param_6);
int search_and_apply_zoom_factor(int param_1,uint32_t *param_2,int param_3,int param_4,int param_5,int param_6);
uint32_t process_two_buffer_pairs(int param_1,uint32_t *param_2,void *param_3,int param_4,int param_5,int param_6);
void clamp_crop_to_sensor_bounds(uint32_t param_1,int param_2,uint param_3,uint param_4,ushort *param_5,
                 ushort *param_6,uint *param_7,uint *param_8);
int copy_two_region_blocks(int param_1,int param_2,void *param_3,int param_4);

#endif /* K10D_VIEWPORT_CROP_OPS_H */
