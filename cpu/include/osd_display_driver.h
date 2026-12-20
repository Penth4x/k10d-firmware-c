/* ---------------------------------------------------------------------------
 * osd_display_driver.h — OsdDisplayDriver (vtable 0x105b3fbc, 0x38 bytes, 34 methods)
 *
 * Pentax K10D rear LCD / NTSC / PAL display controller & 2D DMA blitter driver
 * (Units 192+193, owned by OsdBlitter). Manages hardware fill/blit DMA jobs
 * (eventflag bits 0x10000/0x20000), layer A/B framebuffers, chroma-key alpha,
 * TV-out cable hot-plug switching, and LCD panel brightness/power.
 * --------------------------------------------------------------------------- */
#ifndef OSD_DISPLAY_DRIVER_H
#define OSD_DISPLAY_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

typedef struct OsdDisplayDriver {
  uint32_t vtable;          /* +0x00: &DAT_105b3fbc (primary vtable) */
  uint32_t iface_vtable;    /* +0x04: &DAT_105b3fec (secondary interface vtable) */
  void    *dev_registry;    /* +0x08: peripheral driver table (104277bc) */
  uint32_t lcd_panel_drv;   /* +0x0c: dev 0xa9 (LCD panel / brightness driver) */
  uint32_t disp_ctrl_drv;   /* +0x10: dev 0xa2 (display controller status 0xc000) */
  uint32_t disp_layer_drv;  /* +0x14: dev 0xa3 (layer A/B framebuffer & alpha regs) */
  uint32_t settings_store;  /* +0x18: SettingsStore pointer (+0x10 of singleton) */
  uint32_t tv_cable_det;    /* +0x1c: dev 0x4c (TV-out cable detect GPIO) */
  void    *backlight_ctl;   /* +0x20: dev 0x30 (LCD backlight / video mute) */
  uint32_t dma_evflag[2];   /* +0x24..+0x2b: cls_105a2af8 (0x10000 fill, 0x20000 blit) */
  int      blitter_mgr;     /* +0x2c: blitter framework singleton (104fb12e) */
  uint32_t dma_queue;       /* +0x30: *(blitter_mgr + 0x18) */
  uint8_t  tv_standard;     /* +0x34: 0=NTSC/LCD (640x480), 1=PAL, 2=1280x760 */
  uint8_t  output_mode;     /* +0x35: 1=TV-out, 2=Rear LCD, 3=Alt LCD */
  uint8_t  lcd_active;      /* +0x36: 1=LCD selected, 0=TV-out selected */
  uint8_t  display_on;      /* +0x37: 1=display enabled, 0=disabled */
} OsdDisplayDriver;

_Static_assert(offsetof(OsdDisplayDriver, vtable)         == 0x00, "OsdDisplayDriver.vtable");
_Static_assert(offsetof(OsdDisplayDriver, iface_vtable)   == 0x04, "OsdDisplayDriver.iface_vtable");
_Static_assert(offsetof(OsdDisplayDriver, dev_registry)   == 0x08, "OsdDisplayDriver.dev_registry");
_Static_assert(offsetof(OsdDisplayDriver, lcd_panel_drv)  == 0x0c, "OsdDisplayDriver.lcd_panel_drv");
_Static_assert(offsetof(OsdDisplayDriver, disp_ctrl_drv)  == 0x10, "OsdDisplayDriver.disp_ctrl_drv");
_Static_assert(offsetof(OsdDisplayDriver, disp_layer_drv) == 0x14, "OsdDisplayDriver.disp_layer_drv");
_Static_assert(offsetof(OsdDisplayDriver, settings_store) == 0x18, "OsdDisplayDriver.settings_store");
_Static_assert(offsetof(OsdDisplayDriver, tv_cable_det)   == 0x1c, "OsdDisplayDriver.tv_cable_det");
_Static_assert(offsetof(OsdDisplayDriver, backlight_ctl)  == 0x20, "OsdDisplayDriver.backlight_ctl");
_Static_assert(offsetof(OsdDisplayDriver, dma_evflag)     == 0x24, "OsdDisplayDriver.dma_evflag");
_Static_assert(offsetof(OsdDisplayDriver, blitter_mgr)    == 0x2c, "OsdDisplayDriver.blitter_mgr");
_Static_assert(offsetof(OsdDisplayDriver, dma_queue)      == 0x30, "OsdDisplayDriver.dma_queue");
_Static_assert(offsetof(OsdDisplayDriver, tv_standard)    == 0x34, "OsdDisplayDriver.tv_standard");
_Static_assert(offsetof(OsdDisplayDriver, output_mode)    == 0x35, "OsdDisplayDriver.output_mode");
_Static_assert(offsetof(OsdDisplayDriver, lcd_active)     == 0x36, "OsdDisplayDriver.lcd_active");
_Static_assert(offsetof(OsdDisplayDriver, display_on)     == 0x37, "OsdDisplayDriver.display_on");
_Static_assert(sizeof(OsdDisplayDriver)                   == 0x38, "OsdDisplayDriver size");

OsdDisplayDriver *osd_display_driver_new(OsdDisplayDriver *self);
void              osd_display_driver_delete(OsdDisplayDriver *self, uint flags);
uint32_t          osd_display_driver_wait_idle(OsdDisplayDriver *self);
uint32_t          osd_display_driver_init(OsdDisplayDriver *self);
uint32_t          osd_display_driver_stub_noop(uint32_t self_raw);
uint32_t          osd_display_driver_on_dma_done(OsdDisplayDriver *self, int event_code);
void              osd_display_driver_fill_rect(OsdDisplayDriver *self, uint32_t dst_addr,
                                               uint16_t fill_val, uint16_t width,
                                               uint16_t height, uint16_t stride);
void              osd_display_driver_blit_plane(OsdDisplayDriver *self, uint32_t src_addr,
                                                uint32_t dst_addr, uint16_t width,
                                                uint16_t height, uint16_t src_stride,
                                                uint16_t dst_stride);
void              osd_display_driver_init_lcd_panel(OsdDisplayDriver *self);
void              osd_display_driver_set_brightness(OsdDisplayDriver *self, uint32_t level);
void              osd_display_driver_clear_fb(OsdDisplayDriver *self, int fb_base, int clear_alpha);
void              osd_display_driver_clear_planes(OsdDisplayDriver *self, int y_base,
                                                  int u_off, int v_off,
                                                  uint32_t alpha_base, char clear_alpha);
void              osd_display_driver_enable(OsdDisplayDriver *self);
void              osd_display_driver_disable(OsdDisplayDriver *self);
uint8_t           osd_display_driver_is_on(OsdDisplayDriver *self);
bool              osd_display_driver_is_lcd_mode(OsdDisplayDriver *self);
void              osd_display_driver_set_layer_a_fb(OsdDisplayDriver *self, uint fb_addr);
void              osd_display_driver_set_layer_b_fb(OsdDisplayDriver *self, int fb_addr);
void              osd_display_driver_set_layer_a_regs(OsdDisplayDriver *self, uint32_t arg1,
                                                      uint32_t arg2, uint32_t arg3);
void              osd_display_driver_set_layer_b_regs(OsdDisplayDriver *self, uint arg1,
                                                      uint32_t arg2, uint32_t arg3, uint32_t arg4);
void              osd_display_driver_enable_layers(OsdDisplayDriver *self, uint32_t mask);
uint              osd_display_driver_get_layer_b_fb(OsdDisplayDriver *self);
uint              osd_display_driver_get_layer_a_fb(OsdDisplayDriver *self);
void              osd_display_driver_get_layer_a_rect(void *out_rect, OsdDisplayDriver *self);
void              osd_display_driver_get_layer_b_rect(void *out_rect, OsdDisplayDriver *self);
void              osd_display_driver_poll_tv_out(OsdDisplayDriver *self);
void              osd_display_driver_configure_output(OsdDisplayDriver *self, uint32_t layer_b_fb, uint32_t layer_a_fb);
void              osd_display_driver_set_mode_lcd_alt(OsdDisplayDriver *self, uint32_t layer_b_fb, uint32_t layer_a_fb);
void              osd_display_driver_set_mode_lcd(OsdDisplayDriver *self, uint32_t layer_b_fb, uint32_t layer_a_fb);
void              osd_display_driver_set_mode_ntsc(OsdDisplayDriver *self, uint32_t layer_b_fb, uint32_t layer_a_fb);
void              osd_display_driver_set_mode_pal(OsdDisplayDriver *self, uint32_t layer_b_fb, uint32_t layer_a_fb);
void              osd_display_driver_draw_text_grid(uint32_t blitter, void *text_ptr,
                                                    short col, short row, uint32_t fb_addr,
                                                    uint16_t fg_color, uint16_t bg_color,
                                                    uint16_t surf_w, uint16_t surf_h,
                                                    uint8_t flags);
void              osd_display_driver_set_layer_a_alpha_key(OsdDisplayDriver *self, uint alpha_val,
                                                           int enable_key, uint color_idx);
void              osd_display_driver_set_layer_b_alpha_key(OsdDisplayDriver *self, ushort alpha_val,
                                                           int enable_key, uint color_idx);

#endif /* OSD_DISPLAY_DRIVER_H */
