/* ---------------------------------------------------------------------------
 * gui_popup.h — GuiPopupWindow widget class (0xb4 bytes, vtable 0x105b4dac)
 *
 * Popup menu container inheriting GuiContainer (0x68 bytes), adding popup
 * bounding rect, preview positioning, saved focus-item rect, and direct
 * YUV420 + Alpha OSD plane clearing.
 * --------------------------------------------------------------------------- */
#ifndef GUI_POPUP_H
#define GUI_POPUP_H

#include "gui_container.h"

typedef struct GuiPopupWindow {
  GuiContainer base;            /* +0x00..+0x67: GuiContainer base          */
  uint32_t     saved_state[5];  /* +0x68..+0x7b: saved state words          */
  uint32_t     pending_key;     /* +0x7c: pending key code                  */
  uint32_t     popup_rect[4];   /* +0x80..+0x8f: 16B popup bounding rect    */
  uint32_t     saved_rect[4];   /* +0x90..+0x9f: 16B saved preview rect     */
  uint8_t      has_preview;     /* +0xa0: preview active flag               */
  uint8_t      _pad_a1[3];      /* +0xa1..+0xa3                             */
  uint32_t     preview_pos[2];  /* +0xa4..+0xab: 8B preview position pair   */
  uint8_t      popup_open;      /* +0xac: popup currently open              */
  uint8_t      _pad_ad[3];      /* +0xad..+0xaf                             */
  uint32_t     osd_ctx;         /* +0xb0: OSD context (singleton)           */
} GuiPopupWindow;

typedef char _gui_popup_size_check[(sizeof(GuiPopupWindow) == 0xb4) ? 1 : -1];
typedef char _gui_popup_off_pending_key_check[(offsetof(GuiPopupWindow, pending_key) == 0x7c) ? 1 : -1];
typedef char _gui_popup_off_popup_rect_check[(offsetof(GuiPopupWindow, popup_rect) == 0x80) ? 1 : -1];
typedef char _gui_popup_off_saved_rect_check[(offsetof(GuiPopupWindow, saved_rect) == 0x90) ? 1 : -1];
typedef char _gui_popup_off_has_preview_check[(offsetof(GuiPopupWindow, has_preview) == 0xa0) ? 1 : -1];
typedef char _gui_popup_off_preview_pos_check[(offsetof(GuiPopupWindow, preview_pos) == 0xa4) ? 1 : -1];
typedef char _gui_popup_off_popup_open_check[(offsetof(GuiPopupWindow, popup_open) == 0xac) ? 1 : -1];
typedef char _gui_popup_off_osd_ctx_check[(offsetof(GuiPopupWindow, osd_ctx) == 0xb0) ? 1 : -1];

void            gui_popup_set_preview_pos(GuiPopupWindow *self, void *pos_src);
GuiPopupWindow *gui_popup_new(GuiPopupWindow *self, void *rect_src,
                              uint8_t preview_flag, uint32_t *pos_pair);
void            gui_popup_delete(GuiPopupWindow *self, uint flags);
void            gui_popup_open(GuiPopupWindow *self);
void            gui_popup_close(GuiPopupWindow *self);
bool            gui_popup_is_any_dirty(GuiPopupWindow *self);
void            gui_popup_render_preview(GuiPopupWindow *self);
void            gui_popup_update_and_close(GuiPopupWindow *self);
void            gui_popup_render_overlay(GuiPopupWindow *self, uint32_t arg2,
                                         uint32_t arg3, uint32_t arg4);
int             gui_popup_handle_nav_key(GuiPopupWindow *self, uint32_t key_code);
void            gui_popup_set_rect(GuiPopupWindow *self, void *rect_src);
void            gui_popup_get_origin(int out_pair, GuiPopupWindow *self);
void            gui_popup_notify_listener(GuiPopupWindow *self);
void            gui_popup_move_focus_to_preview(GuiPopupWindow *self);
void            gui_popup_restore_focus_rect(GuiPopupWindow *self);
void            gui_popup_clear_osd_region(GuiPopupWindow *self, void *arg2,
                                           void *arg3, void *arg4);
void            gui_popup_fill_plane_rect(GuiPopupWindow *self, int fb_offset,
                                          int width, int height,
                                          ushort stride, byte fill_byte);
uint32_t        gui_popup_get_osd_fb_base(void);
int             gui_popup_calc_cb_plane_offset(GuiPopupWindow *self);
int             gui_popup_calc_cr_plane_offset(GuiPopupWindow *self);
int             gui_popup_calc_alpha_plane_offset(GuiPopupWindow *self);

#endif /* GUI_POPUP_H */
