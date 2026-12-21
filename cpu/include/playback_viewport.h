#ifndef __K10D_PLAYBACK_VIEWPORT_H__
#define __K10D_PLAYBACK_VIEWPORT_H__

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

typedef struct PlaybackViewport {
    uint32_t src_dim[2];    /* +0x00: source image (w, h) */
    uint32_t disp_dim[2];   /* +0x08: landscape fit display (w, h) */
    uint32_t crop_dim[2];   /* +0x10: portrait fit display (w, h) */
    uint32_t view_dim[2];   /* +0x18: active scaled viewport (w, h) */
    uint32_t origin[2];     /* +0x20: active viewport origin (x, y) */
    uint16_t lcd_w;         /* +0x28: target LCD width */
    uint16_t lcd_h;         /* +0x2a: target LCD height */
    int32_t  rotation;      /* +0x2c: 0=0deg, 1=270deg, 2=180deg, 3=90deg */
    uint8_t  flag_30;       /* +0x30 */
    uint8_t  pad_31;        /* +0x31 */
    uint16_t zoom_pct;      /* +0x32: zoom percentage (default 100) */
    uint8_t  flag_34;       /* +0x34 */
    uint8_t  flag_35;       /* +0x35 */
    uint8_t  flag_36;       /* +0x36 */
    uint8_t  flag_37;       /* +0x37 */
    int32_t  center_x;      /* +0x38: pan center X */
    int32_t  center_y;      /* +0x3c: pan center Y */
    int32_t  crop_x0;       /* +0x40: crop left X */
    int32_t  crop_y0;       /* +0x44: crop top Y */
    int32_t  crop_x1;       /* +0x48: crop right X */
    int32_t  crop_y1;       /* +0x4c: crop bottom Y */
    int16_t  field_50;      /* +0x50 */
    int16_t  field_52;      /* +0x52 */
    int32_t  pan_step;      /* +0x54: half-width/height pan margin */
    uint16_t field_58;      /* +0x58 */
    uint16_t field_5a;      /* +0x5a */
} PlaybackViewport;

_Static_assert(sizeof(PlaybackViewport) == 0x5c, "PlaybackViewport size");
_Static_assert(offsetof(PlaybackViewport, src_dim) == 0x00, "src_dim");
_Static_assert(offsetof(PlaybackViewport, disp_dim) == 0x08, "disp_dim");
_Static_assert(offsetof(PlaybackViewport, crop_dim) == 0x10, "crop_dim");
_Static_assert(offsetof(PlaybackViewport, view_dim) == 0x18, "view_dim");
_Static_assert(offsetof(PlaybackViewport, origin) == 0x20, "origin");
_Static_assert(offsetof(PlaybackViewport, lcd_w) == 0x28, "lcd_w");
_Static_assert(offsetof(PlaybackViewport, lcd_h) == 0x2a, "lcd_h");
_Static_assert(offsetof(PlaybackViewport, rotation) == 0x2c, "rotation");
_Static_assert(offsetof(PlaybackViewport, flag_30) == 0x30, "flag_30");
_Static_assert(offsetof(PlaybackViewport, zoom_pct) == 0x32, "zoom_pct");
_Static_assert(offsetof(PlaybackViewport, flag_34) == 0x34, "flag_34");
_Static_assert(offsetof(PlaybackViewport, center_x) == 0x38, "center_x");
_Static_assert(offsetof(PlaybackViewport, center_y) == 0x3c, "center_y");
_Static_assert(offsetof(PlaybackViewport, crop_x0) == 0x40, "crop_x0");
_Static_assert(offsetof(PlaybackViewport, crop_y0) == 0x44, "crop_y0");
_Static_assert(offsetof(PlaybackViewport, crop_x1) == 0x48, "crop_x1");
_Static_assert(offsetof(PlaybackViewport, crop_y1) == 0x4c, "crop_y1");
_Static_assert(offsetof(PlaybackViewport, field_50) == 0x50, "field_50");
_Static_assert(offsetof(PlaybackViewport, field_52) == 0x52, "field_52");
_Static_assert(offsetof(PlaybackViewport, pan_step) == 0x54, "pan_step");
_Static_assert(offsetof(PlaybackViewport, field_58) == 0x58, "field_58");
_Static_assert(offsetof(PlaybackViewport, field_5a) == 0x5a, "field_5a");

PlaybackViewport *playback_viewport_new(PlaybackViewport *self);
void     playback_viewport_delete(PlaybackViewport *self, uint flags);
void     playback_viewport_init(PlaybackViewport *self, uint32_t lcd_w, uint32_t lcd_h, uint32_t src_w, uint16_t src_h, uint16_t zoom_pct);
void     playback_viewport_set_zoom_pct(PlaybackViewport *self, uint16_t zoom_pct);
void     playback_viewport_set_rotation(PlaybackViewport *self, uint32_t rotation);
void     playback_viewport_set_exif_orientation(PlaybackViewport *self, uint32_t exif_orient);
uint32_t playback_viewport_exif_orient_to_rot(int exif_orient);
void     playback_viewport_get_crop_dim(void *out, PlaybackViewport *self);
void     playback_viewport_get_disp_dim(void *out, PlaybackViewport *self);
void     playback_viewport_pan_up(PlaybackViewport *self);
void     playback_viewport_pan_down(PlaybackViewport *self);
void     playback_viewport_pan_left(PlaybackViewport *self);
void     playback_viewport_pan_right(PlaybackViewport *self);
uint     playback_viewport_get_pan_step(PlaybackViewport *self);
uint     playback_viewport_can_pan_up(PlaybackViewport *self);
uint     playback_viewport_can_pan_down(PlaybackViewport *self);
uint     playback_viewport_can_pan_left(PlaybackViewport *self);
uint     playback_viewport_can_pan_right(PlaybackViewport *self);
void     playback_viewport_get_view_dim(void *out, PlaybackViewport *self);
void     playback_viewport_get_src_dim(void *out, PlaybackViewport *self);
void     playback_viewport_get_origin(void *out, PlaybackViewport *self);
void     playback_viewport_get_crop_origin(void *out, PlaybackViewport *self);
void     playback_viewport_get_pan_offset(void *out, PlaybackViewport *self);
void     playback_viewport_get_view_offset(void *out, PlaybackViewport *self);
void     playback_viewport_set_center_from_pt(void *out, PlaybackViewport *self);
void     playback_viewport_set_center_rotated(PlaybackViewport *self, uint32_t *pt);
void     playback_viewport_get_scaled_dim(void *out, PlaybackViewport *self);
void     playback_viewport_update_overlay_rect(PlaybackViewport *self, void *param_2, uint32_t param_3, uint16_t param_4, uint16_t param_5, uint32_t param_6, uint32_t param_7, uint32_t param_8, uint32_t param_9, int param_10, int param_11);
void     playback_viewport_reset_pan(PlaybackViewport *self);
void     playback_viewport_set_src_dim(PlaybackViewport *self, uint32_t w, uint32_t h);
void     playback_viewport_set_lcd_dim(PlaybackViewport *self, uint16_t w, uint16_t h);
void     playback_viewport_fit_to_lcd(PlaybackViewport *self);
void     playback_viewport_calc_fit_dim(PlaybackViewport *self, uint param_2, uint param_3, uint32_t *out_dim);
void     playback_viewport_recalc(PlaybackViewport *self);
uint32_t playback_viewport_step_y_neg(PlaybackViewport *self);
uint32_t playback_viewport_step_y_pos(PlaybackViewport *self);
uint32_t playback_viewport_step_x_neg(PlaybackViewport *self);
uint32_t playback_viewport_step_x_pos(PlaybackViewport *self);
bool     playback_viewport_can_step_y_neg(PlaybackViewport *self);
bool     playback_viewport_can_step_y_pos(PlaybackViewport *self);
bool     playback_viewport_can_step_x_neg(PlaybackViewport *self);
bool     playback_viewport_can_step_x_pos(PlaybackViewport *self);

#endif /* __K10D_PLAYBACK_VIEWPORT_H__ */
