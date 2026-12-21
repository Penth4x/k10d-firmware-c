#ifndef __K10D_PLAYBACK_VIEWPORT_H__
#define __K10D_PLAYBACK_VIEWPORT_H__

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

uint32_t * playback_viewport_new(uint32_t *param_1);
void playback_viewport_delete(void *param_1,uint param_2);
void playback_viewport_init(void *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint16_t param_5,uint16_t param_6);
void playback_viewport_set_zoom_pct(int param_1,uint16_t param_2);
void playback_viewport_set_rotation(void *param_1,uint32_t param_2);
void playback_viewport_set_exif_orientation(void *param_1,uint32_t param_2);
uint32_t playback_viewport_exif_orient_to_rot(int param_1);
void playback_viewport_get_crop_dim(void *param_1,void *param_2);
void playback_viewport_get_disp_dim(int param_1,int param_2);
void playback_viewport_pan_up(void *param_1);
void playback_viewport_pan_down(void *param_1);
void playback_viewport_pan_left(void *param_1);
void playback_viewport_pan_right(void *param_1);
uint playback_viewport_get_pan_step(int param_1);
uint playback_viewport_can_pan_up(void *param_1);
uint playback_viewport_can_pan_down(void *param_1);
uint playback_viewport_can_pan_left(void *param_1);
uint playback_viewport_can_pan_right(void *param_1);
void playback_viewport_get_view_dim(void *param_1,void *param_2);
void playback_viewport_get_src_dim(int param_1,int param_2);
void playback_viewport_get_origin(void *param_1,void *param_2);
void playback_viewport_get_crop_origin(int param_1,uint32_t *param_2);
void playback_viewport_get_pan_offset(void *param_1,int param_2);
void playback_viewport_get_view_offset(void *param_1,uint32_t *param_2);
void playback_viewport_set_center_from_pt(int param_1,uint32_t *param_2);
void playback_viewport_set_center_rotated(uint32_t *param_1,uint32_t *param_2);
void playback_viewport_get_scaled_dim(void *param_1,int param_2);
void playback_viewport_update_overlay_rect(int param_1,void *param_2,uint32_t param_3,uint16_t param_4,uint16_t param_5,uint32_t param_6,uint32_t param_7,uint32_t param_8,uint32_t param_9,int param_10,int param_11);
void playback_viewport_reset_pan(int param_1);
void playback_viewport_set_src_dim(uint32_t *param_1,uint32_t param_2,uint32_t param_3);
void playback_viewport_set_lcd_dim(int param_1,uint16_t param_2,uint16_t param_3);
void playback_viewport_fit_to_lcd(uint32_t *param_1);
void playback_viewport_calc_fit_dim(uint32_t *param_1,uint param_2,uint param_3,uint32_t *param_4);
void playback_viewport_recalc(int param_1);
uint32_t playback_viewport_step_y_neg(uint32_t *param_1);
uint32_t playback_viewport_step_y_pos(uint32_t *param_1);
uint32_t playback_viewport_step_x_neg(void *param_1);
uint32_t playback_viewport_step_x_pos(uint32_t *param_1);
bool playback_viewport_can_step_y_neg(void *param_1);
bool playback_viewport_can_step_y_pos(void *param_1);
bool playback_viewport_can_step_x_neg(int param_1);
bool playback_viewport_can_step_x_pos(uint32_t *param_1);

#endif /* __K10D_PLAYBACK_VIEWPORT_H__ */
