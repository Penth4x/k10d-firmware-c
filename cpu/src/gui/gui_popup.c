/* ---------------------------------------------------------------------------
 * gui_popup.c — GuiPopupWindow widget class (vtable 0x105b4dac, 0xb4 bytes)
 *
 * Methods (in ROM address order):
 *   gui_popup_set_preview_pos         @ 0x10494c12
 *   gui_popup_new                     @ 0x10494c28
 *   gui_popup_delete                  @ 0x10494cd2
 *   gui_popup_open                    @ 0x10494d34
 *   gui_popup_close                   @ 0x10494d62
 *   gui_popup_is_any_dirty            @ 0x10494db4
 *   gui_popup_render_preview          @ 0x10494e24
 *   gui_popup_update_and_close        @ 0x10494e84
 *   gui_popup_render_overlay          @ 0x10494eaa
 *   gui_popup_handle_nav_key          @ 0x10494f0a
 *   gui_popup_set_rect                @ 0x10494f30
 *   gui_popup_get_origin              @ 0x10494fee
 *   gui_popup_notify_listener         @ 0x1049501e
 *   gui_popup_move_focus_to_preview   @ 0x10495072
 *   gui_popup_restore_focus_rect      @ 0x10495120
 *   gui_popup_clear_osd_region        @ 0x10495188
 *   gui_popup_fill_plane_rect         @ 0x104952ec
 *   gui_popup_get_osd_fb_base         @ 0x1049536a
 *   gui_popup_calc_cb_plane_offset    @ 0x10495384
 *   gui_popup_calc_cr_plane_offset    @ 0x10495454
 *   gui_popup_calc_alpha_plane_offset @ 0x1049552c
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_pair_mgr.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "gui_drawable.h"
#include "gui_container.h"
#include "gui_component.h"
#include "gui_item.h"
#include "gui_popup.h"
#include "osd_surface_mgr.h"
#include "console_uart.h"

/* @k10d gui_popup_set_preview_pos @ 0x10494c12
 * name: verified (enables preview and copies 8-byte preview position point)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Activates preview display on the popup and copies the 8-byte preview
 *   position point (x, y).
 * @end */
void gui_popup_set_preview_pos(GuiPopupWindow *self, void *pos_src)
{
  const uint32_t *src = (const uint32_t *)pos_src;

  self->has_preview = 1;
  self->preview_pos[1] = src[1];
  self->preview_pos[0] = src[0];
}

/* @k10d gui_popup_new @ 0x10494c28
 * name: verified (structural evidence: heap_alloc(0xb4) when NULL; stores vtable 0x105b4dac)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Constructor of GuiPopupWindow (0xb4 bytes): constructs GuiContainer base,
 *   copies popup rect and preview position, and caches the OSD singleton.
 * @end */
GuiPopupWindow *gui_popup_new(GuiPopupWindow *self, void *rect_src,
                              uint8_t preview_flag, uint32_t *pos_pair)
{
  const uint32_t *src_words = (const uint32_t *)rect_src;
  uint32_t singleton;

  if ((self != (GuiPopupWindow *)0) ||
      (self = (GuiPopupWindow *)heap_alloc((void *)0xb4), self != (GuiPopupWindow *)0)) {
    gui_container_new(&self->base);
    self->base.base.base.vtable = (const vtbl_entry *)GUI_VTABLE_POPUP;
    self->pending_key = 0;

    self->popup_rect[1] = src_words[1];
    self->popup_rect[0] = src_words[0];
    self->popup_rect[3] = src_words[3];
    self->popup_rect[2] = src_words[2];

    gui_bounds_new_default((GuiBounds *)(void *)(uintptr_t)(&self->saved_rect[0]));
    self->has_preview = preview_flag;
    self->preview_pos[0] = pos_pair[0];
    self->preview_pos[1] = pos_pair[1];
    self->popup_open = 0;
    self->saved_state[0] = 0;
    self->saved_state[1] = 0;
    self->saved_state[2] = 0;
    self->saved_state[3] = 0;
    self->saved_state[4] = 0;
    singleton = osd_surface_mgr_get_instance();
    self->osd_ctx = singleton;
  }
  return self;
}

/* @k10d gui_popup_delete @ 0x10494cd2
 * name: verified (structural evidence: restores vtable 0x105b4dac; destroys members & base)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Deleting destructor of GuiPopupWindow: destroys preview_pos, saved_rect,
 *   popup_rect, and GuiContainer base; frees storage when (flags & 1) is set.
 * @end */
void gui_popup_delete(GuiPopupWindow *self, uint flags)
{
  if (self != (GuiPopupWindow *)0) {
    self->base.base.base.vtable = (const vtbl_entry *)GUI_VTABLE_POPUP;
    gui_point_delete((GuiPoint *)(void *)(uintptr_t)(&self->preview_pos[0]), 2);
    gui_bounds_delete((GuiBounds *)(void *)(uintptr_t)(&self->saved_rect[0]), 2);
    gui_bounds_delete((GuiBounds *)(void *)(uintptr_t)(&self->popup_rect[0]), 2);
    gui_container_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d gui_popup_open @ 0x10494d34
 * name: verified (opens popup once: focus gain + container enter + popup_open = 1)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Opens the popup window if not already open, propagating focus gain and
 *   container enter.
 * @end */
void gui_popup_open(GuiPopupWindow *self)
{
  if (self->popup_open == '\0') {
    gui_item_on_focus_gain(&self->base.base);
    gui_container_on_enter(&self->base);
    self->popup_open = 1;
  }
}

/* @k10d gui_popup_close @ 0x10494d62
 * name: verified (closes open popup, blurs item, restores default focused child)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Closes the popup if open, blurs focus, resets focused_item to the default
 *   focusable child, and invokes its vtable slot 8.
 * @end */
void gui_popup_close(GuiPopupWindow *self)
{
  GuiComponent **focused_ptr;
  GuiComponent *focused;
  const vtbl_entry *vt;

  if (self->popup_open != '\0') {
    gui_container_draw_children(&self->base);
    self->popup_open = 0;
  }
  gui_item_on_focus_blur(&self->base.base);
  focused_ptr = gui_container_find_default_focus(&self->base);
  self->base.focused_item = focused_ptr;
  focused = *focused_ptr;
  vt = focused->vtable;
  vt[8].fn((int)(uintptr_t)focused + (int)vt[8].adj);
}

/* @k10d gui_popup_is_any_dirty @ 0x10494db4
 * name: verified (checks item dirty + either open container or visible preview child)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns true if the popup item itself or its active preview/open children
 *   need repainting.
 * @end */
bool gui_popup_is_any_dirty(GuiPopupWindow *self)
{
  bool self_dirty;
  bool result;
  int focused_obj;
  const vtbl_entry *vt;
  int dirty_check;

  self_dirty = (gui_item_is_any_dirty(&self->base.base) != 0);
  if (self->popup_open == '\0') {
    result = self_dirty;
    if ((gui_component_is_visible(&self->base.base.base) != 0) && (self->has_preview != '\0')) {
      focused_obj = (int)(uintptr_t)(*self->base.focused_item);
      vt = (*self->base.focused_item)->vtable;
      dirty_check = (int)vt[9].fn(focused_obj + (int)vt[9].adj);
      result = (dirty_check != 0) || self_dirty;
    }
  } else {
    dirty_check = gui_container_is_any_dirty(&self->base);
    result = (dirty_check != 0) || self_dirty;
  }
  return result;
}

/* @k10d gui_popup_render_preview @ 0x10494e24
 * name: verified (renders item and, when closed with preview active, draws focused child at preview pos)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Renders the popup item; when closed and visible with preview active, moves
 *   the focused child to preview_pos, renders it (vt[10]), and restores its rect.
 * @end */
void gui_popup_render_preview(GuiPopupWindow *self)
{
  gui_item_render(&self->base.base);
  if (((self->popup_open == '\0') &&
       (gui_component_is_visible(&self->base.base.base) != 0)) &&
      (self->has_preview != '\0')) {
    GuiComponent *focused;
    const vtbl_entry *vt;
    gui_popup_move_focus_to_preview(self);
    focused = *self->base.focused_item;
    vt = focused->vtable;
    vt[10].fn((int)(uintptr_t)focused + (int)vt[10].adj);
    gui_popup_restore_focus_rect(self);
  }
  gui_container_set_children_dirty(&self->base, 0);
}

/* @k10d gui_popup_update_and_close @ 0x10494e84
 * name: verified (updates container children and notifies listener before closing popup)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Updates container children; if the popup is open, notifies the listener
 *   and clears popup_open.
 * @end */
void gui_popup_update_and_close(GuiPopupWindow *self)
{
  gui_container_update_children(&self->base);
  if (self->popup_open != '\0') {
    gui_popup_notify_listener(self);
    self->popup_open = 0;
  }
}

/* @k10d gui_popup_render_overlay @ 0x10494eaa
 * name: verified (renders open popup overlay and clears its OSD plane region)
 * unit: 199_settings_menu_manager
 * purpose:
 *   When popup_open is set, renders the popup item, clears the popup OSD
 *   region, runs container exit, and clears children dirty flags.
 * @end */
void gui_popup_render_overlay(GuiPopupWindow *self, uint32_t arg2,
                              uint32_t arg3, uint32_t arg4)
{
  uint32_t sram_block;

  if (self->popup_open != '\0') {
    sram_block = get_or_init_sram_block_10409fec();
    empty_stub_1040a01e(sram_block, self->base.base.base.component_id);
    gui_item_render(&self->base.base);
    gui_popup_clear_osd_region(self, (void *)arg2, (void *)arg3, (void *)arg4);
    gui_container_on_exit(&self->base);
    sram_block = get_or_init_sram_block_10409fec();
    empty_stub_1040a020(sram_block, self->base.base.base.component_id);
  }
  gui_container_set_children_dirty(&self->base, 0);
}

/* @k10d gui_popup_handle_nav_key @ 0x10494f0a
 * name: verified (looks up nav link, records pending_key, notifies listener)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Handles a navigation key: if gui_item_find_next_link matches, stores
 *   pending_key and notifies the listener.
 * @end */
int gui_popup_handle_nav_key(GuiPopupWindow *self, uint32_t key_code)
{
  int result;

  result = gui_item_find_next_link(&self->base.base, (int)key_code);
  if (result != 0) {
    self->pending_key = key_code;
    gui_popup_notify_listener(self);
  }
  return result;
}

/* @k10d gui_popup_set_rect @ 0x10494f30
 * name: verified (updates popup_rect, shifts preview_pos by origin delta, marks dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Updates popup_rect to rect_src, shifts preview_pos by the origin delta,
 *   and marks the popup dirty.
 * @end */
void gui_popup_set_rect(GuiPopupWindow *self, void *rect_src)
{
  int prev_off;
  int copy_off;
  int *rect_ptr;
  uint32_t auStack_30[2];   /* a two-word pair: stock's next slot is its second word */
  struct {   /* stock frame layout: SP-0x2c .. SP-0x8 (0x24 bytes, merged) */
    uint32_t uStack_2c;  /* +0x00 */
    uint8_t auStack_28[4];  /* +0x04 */
    uint32_t uStack_24;  /* +0x08 */
    uint8_t auStack_20[24];  /* +0x0c */
  } _cfg_2c;

  rect_ptr = (int *)self->popup_rect;
  FUN_1045c290((int)(_cfg_2c.auStack_28), (int)rect_ptr);
  gui_point_sub((GuiPoint *)(void *)auStack_30, (const GuiPoint *)(const void *)rect_src, (const GuiPoint *)(const void *)_cfg_2c.auStack_28);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)&_cfg_2c.uStack_24 + copy_off) = *(uint32_t *)((uint8_t *)auStack_30 + copy_off - 4);
    copy_off = prev_off;
  } while (prev_off != 0);
  gui_point_delete((GuiPoint *)(void *)auStack_30, 2);
  gui_point_delete((GuiPoint *)(void *)_cfg_2c.auStack_28, 2);
  gui_bounds_set_origin((GuiBounds *)(void *)rect_ptr, (const GuiPoint *)(const void *)rect_src);
  gui_point_add((GuiPoint *)(void *)_cfg_2c.auStack_28, (const GuiPoint *)(const void *)self->preview_pos, (const GuiPoint *)(const void *)_cfg_2c.auStack_20);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)(prev_off + (int)self->preview_pos) = *(uint32_t *)((int)&_cfg_2c.uStack_2c + copy_off);
    copy_off = prev_off;
  } while (prev_off != 0);
  gui_point_delete((GuiPoint *)(void *)_cfg_2c.auStack_28, 2);
  self->base.base.base.dirty = 1;
  gui_point_delete((GuiPoint *)(void *)_cfg_2c.auStack_20, 2);
}

/* @k10d gui_popup_get_origin @ 0x10494fee
 * name: verified (sret-convention origin getter from self->popup_rect)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns the popup_rect origin point into caller-provided sret buffer out_pair.
 * @end */
void gui_popup_get_origin(int out_pair, GuiPopupWindow *self)
{
  int prev_off;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_18;
    uint8_t auStack_14[8];
    uint8_t tail_[4];
  } frame_;
  int copy_off;

  FUN_1045c290((int)(frame_.auStack_14), (int)self->popup_rect);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)(prev_off + out_pair) = *(uint32_t *)((int)&frame_.uStack_18 + copy_off);
    copy_off = prev_off;
  } while (prev_off != 0);
}

/* @k10d gui_popup_notify_listener @ 0x1049501e
 * name: verified (invokes listener vt[5] with item_id and pending_key, then clears pending_key)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Notifies self->base.base.listener (vtable slot 5) with the popup's ID
 *   (vt[17]) and pending_key (or global fallback), then clears pending_key.
 * @end */
void gui_popup_notify_listener(GuiPopupWindow *self)
{
  int *listener = (int *)self->base.base.listener;

  if (listener != (int *)0x0) {
    int listener_vt = *listener;
    short slot5_adj = *(short *)(listener_vt + 0x28);
    const vtbl_entry *self_vt = self->base.base.base.vtable;
    uint32_t item_id = self_vt[17].fn((int)self_vt[17].adj + (int)(uintptr_t)self);
    int key_val = (int)self->pending_key;
    if (key_val == 0) {
      key_val = iRam80010500;
    }
    (((vtbl_entry *)(uintptr_t)listener_vt)[5].fn)((int)slot5_adj + (int)listener, item_id, key_val);
    self->pending_key = 0;
  }
}

/* @k10d gui_popup_move_focus_to_preview @ 0x10495072
 * name: verified (saves focused child's drawable bounds to saved_rect, moves it to preview_pos)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Saves the focused child drawable's current bounds into self->saved_rect and
 *   repositions the drawable to self->preview_pos.
 * @end */
void gui_popup_move_focus_to_preview(GuiPopupWindow *self)
{
  GuiComponent *focused = *self->base.focused_item;
  const vtbl_entry *vt = focused->vtable;
  const vtbl_entry *draw_vt;
  int drawable;
  uint pos_x;
  uint pos_y;
  int copy_off;
  int prev_off;
  /* stock frame offsets 0x44..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_44[8];
    uint8_t pad_0_[16];
    int aiStack_2c[9];
  } frame_;

  drawable = (int)vt[18].fn((int)(uintptr_t)focused + (int)vt[18].adj);
  frame_.aiStack_2c[0] = drawable + 4;
  draw_vt = gui_drawable_vtable((void *)(uintptr_t)drawable);
  draw_vt[3].fn(frame_.aiStack_2c + 1, (int)draw_vt[3].adj + drawable);
  copy_off = 0x10;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)(prev_off + (int)self->saved_rect) = *(uint32_t *)((int)frame_.aiStack_2c + copy_off);
    copy_off = prev_off;
  } while (prev_off != 0);
  gui_bounds_delete((GuiBounds *)(void *)(uintptr_t)(frame_.aiStack_2c + 1), 2);
  pos_x = gui_point_get_x((const GuiPoint *)(const void *)self->preview_pos);
  pos_y = gui_point_get_y((const GuiPoint *)(const void *)self->preview_pos);
  gui_drawable_set_geom((GuiDrawable *)(uintptr_t)((uint16_t *)(drawable)), (int)(frame_.aiStack_2c[0]), (uint16_t)(pos_x & 0xffff), (uint16_t)(pos_y & 0xffff), (uint8_t)(1), (uint8_t)(0));   /* stack args: stock stores them at @(r15+3/+7) */
}

/* @k10d gui_popup_restore_focus_rect @ 0x10495120
 * name: verified (restores focused child drawable position from self->saved_rect)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Restores the focused child drawable's position from self->saved_rect after
 *   preview rendering.
 * @end */
void gui_popup_restore_focus_rect(GuiPopupWindow *self)
{
  uint saved_x;
  uint saved_y;
  GuiComponent *focused = *self->base.focused_item;
  const vtbl_entry *vt = focused->vtable;
  int drawable;

  drawable = (int)vt[18].fn((int)(uintptr_t)focused + (int)vt[18].adj);
  saved_x = call_single_helper_1045c0f2((uint32_t *)self->saved_rect);
  saved_y = call_single_helper_with_param_1045c10e((int)self->saved_rect);
  gui_drawable_set_geom((GuiDrawable *)(uintptr_t)((uint16_t *)(drawable)), (int)(drawable + 4), (uint16_t)(saved_x & 0xffff), (uint16_t)(saved_y & 0xffff), (uint8_t)(1), (uint8_t)(0));   /* stack args: stock stores them at @(r15+3/+7) */
}

/* @k10d gui_popup_clear_osd_region @ 0x10495188
 * name: verified (fills Cb=0x80, Cr=0x80, Alpha=0x00 across popup_rect on OSD framebuffer)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Clears the popup's bounding region across the Cb, Cr (neutral 0x80), and
 *   Alpha (transparent 0x00) planes of the active OSD framebuffer.
 * @end */
void gui_popup_clear_osd_region(GuiPopupWindow *self, void *arg2,
                                void *arg3, void *arg4)
{
  uint16_t half_stride;
  uint32_t *dims_pair;
  int osd_info;
  int copy_off;
  int prev_off;
  int rect_w;
  uint rect_h;
  int plane_off;
  uint half_w;
  uint32_t *rect_ptr;
  uint half_h;
  int fb_base;
  int fb_width;
  uint8_t *arg_bytes;
  uint16_t *arg_halves;
  /* stock frame offsets 0x4c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_4c[2];
    uint8_t pad_0_[32];
    uint32_t uStack_24;
    uint8_t auStack_20[4];
    uint32_t auStack_1c[5];
  } frame_;
  arg_bytes = (uint8_t *)frame_.auStack_4c;
  arg_halves = (uint16_t *)frame_.auStack_4c;
  rect_ptr = (uint32_t *)self->popup_rect;
  if ((call_helper_with_offset_pointer_1045c1ce((int)rect_ptr) == 0) ||
      (read_field_at_offset_8_1045c1b4((int)rect_ptr) == 0)) {
    console_printf((void *)0x105b4eac/*ROM*/, arg2, arg3, arg4);
  }
  dims_pair = frame_.auStack_1c + 1;
  gui_size_new_default((GuiSize *)(void *)dims_pair);
  osd_info = *(int *)((uintptr_t)self->osd_ctx + 4);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)frame_.auStack_1c + copy_off + 8) = *(uint32_t *)(prev_off + osd_info + 0x10);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)(frame_.auStack_20 + copy_off - 4) = *(uint32_t *)((int)frame_.auStack_1c + copy_off + 8);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)frame_.auStack_1c + copy_off) = *(uint32_t *)(frame_.auStack_20 + copy_off - 4);
    copy_off = prev_off;
  } while (prev_off != 0);
  gui_size_delete((GuiSize *)(void *)frame_.auStack_20, 2);
  rect_w = increment_callee_result_1045c1c4((uint)rect_ptr);
  rect_h = increment_callee_result_1045c1de(rect_ptr);
  call_single_helper_1045c0f2(rect_ptr);
  fb_width = gui_size_get_width((const GuiSize *)(const void *)dims_pair);
  fb_base = gui_popup_get_osd_fb_base();
  plane_off = gui_popup_calc_cb_plane_offset(self);
  half_stride = (uint16_t)(fb_width / 2);
  arg_halves[1] = half_stride;
  frame_.uStack_24 = 0x80;
  half_w = (uint)(rect_w / 2) & 0xffff;
  half_h = (uint)((int)rect_h / 2) & 0xffff;
  arg_bytes[7] = 0x80;
  gui_popup_fill_plane_rect(self, fb_base + plane_off, half_w, half_h, arg_halves[1], arg_bytes[7]);
  fb_base = gui_popup_get_osd_fb_base();
  plane_off = gui_popup_calc_cr_plane_offset(self);
  arg_halves[1] = half_stride;
  arg_bytes[7] = (char)frame_.uStack_24;
  gui_popup_fill_plane_rect(self, fb_base + plane_off, half_w, half_h, arg_halves[1], arg_bytes[7]);
  fb_base = gui_popup_get_osd_fb_base();
  plane_off = gui_popup_calc_alpha_plane_offset(self);
  arg_halves[1] = half_stride;
  arg_bytes[7] = 0;
  gui_popup_fill_plane_rect(self, fb_base + plane_off, half_w, rect_h & 0xffff, arg_halves[1], arg_bytes[7]);
  gui_size_delete((GuiSize *)(void *)dims_pair, 2);
}

/* @k10d gui_popup_fill_plane_rect @ 0x104952ec
 * name: verified (32-bit word-aligned rectangular byte fill on an OSD plane)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Fills a width x height byte rectangle starting at fb_offset with fill_byte
 *   replicated across 32-bit words, advancing by stride bytes per row.
 * @end */
void gui_popup_fill_plane_rect(GuiPopupWindow *self, int fb_offset, int width,
                               int height, ushort stride, byte fill_byte)
{
  int words_per_row;
  uint fill_u32;
  int col_byte;
  int row_off;
  int row_count;
  int dst_base;

  (void)self;
  if (width == 0) {
    console_printf((void *)0x105b4ed8/*ROM*/, (void *)fb_offset, (void *)0x0, (void *)height);
  }
  fill_u32 = (uint)fill_byte;
  if (0 < height) {
    words_per_row = (int)(((uint)(width >> 1) >> 0x1e) + width) >> 2;
    row_count = 0;
    row_off = 0;
    do {
      if (0 < words_per_row) {
        col_byte = 0;
        do {
          dst_base = fb_offset + col_byte;
          col_byte = col_byte + 4;
          *(uint *)(dst_base + row_off) = fill_u32 | fill_u32 << 8 | fill_u32 << 0x10 | fill_u32 << 0x18;
        } while (col_byte < words_per_row * 4);
      }
      row_count = row_count + 4;
      row_off = row_off + (stride & 0xfffffffc);
    } while (row_count < height * 4);
  }
}

/* @k10d gui_popup_get_osd_fb_base @ 0x1049536a
 * name: verified (queries active OSD framebuffer base address via OsdSurfaceMgr singleton)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns the active OSD framebuffer base address from the OSD surface manager.
 * @end */
uint32_t gui_popup_get_osd_fb_base(void)
{
  int osd_singleton;
  uint32_t fb_base;

  osd_singleton = osd_surface_mgr_get_instance();
  fb_base = osd_tb_select_channel((OsdTripleBuffer *)(void *)(*(uint32_t *)((uintptr_t)osd_singleton + 4)));
  return fb_base;
}

/* @k10d gui_popup_calc_cb_plane_offset @ 0x10495384
 * name: verified (computes byte offset of popup_rect top-left inside YUV420 Cb plane)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Computes the byte offset of self->popup_rect inside the OSD Cb chroma plane.
 * @end */
int gui_popup_calc_cb_plane_offset(GuiPopupWindow *self)
{
  struct {   /* the stock frame: SP-0x24 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[4];
    uint8_t auStack_20[4];
    uint32_t auStack_1c[5];
    uint8_t _pad_1c[8];
  } _frm;
  int osd_info;
  int copy_off;
  int prev_off;
  int fb_width;
  int fb_height;
  int rect_x;
  int rect_y;
  uint stride_w;
  uint32_t *dims_pair;

  dims_pair = _frm.auStack_1c + 1;
  gui_size_new_default((GuiSize *)(void *)dims_pair);
  osd_info = *(int *)((uintptr_t)self->osd_ctx + 4);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)_frm.auStack_1c + copy_off + 8) = *(uint32_t *)(prev_off + osd_info + 0x10);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((uint8_t *)&_frm + copy_off) = *(uint32_t *)((int)_frm.auStack_1c + copy_off + 8);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)_frm.auStack_1c + copy_off) = *(uint32_t *)((uint8_t *)&_frm + copy_off);
    copy_off = prev_off;
  } while (prev_off != 0);
  gui_size_delete((GuiSize *)(void *)_frm.auStack_20, 2);
  fb_width = gui_size_get_width((const GuiSize *)(const void *)dims_pair);
  fb_height = gui_size_get_height((const GuiSize *)(const void *)dims_pair);
  rect_x = call_single_helper_1045c0f2((uint32_t *)self->popup_rect);
  rect_y = call_single_helper_with_param_1045c10e((int)self->popup_rect);
  stride_w = gui_size_get_width((const GuiSize *)(const void *)dims_pair);
  gui_size_delete((GuiSize *)(void *)dims_pair, 2);
  return fb_width * fb_height + rect_x / 2 + (rect_y / 2) * (stride_w >> 1);
}

/* @k10d gui_popup_calc_cr_plane_offset @ 0x10495454
 * name: verified (computes byte offset of popup_rect top-left inside YUV420 Cr plane)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Computes the byte offset of self->popup_rect inside the OSD Cr chroma plane.
 * @end */
int gui_popup_calc_cr_plane_offset(GuiPopupWindow *self)
{
  struct {   /* the stock frame: SP-0x24 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[4];
    uint8_t auStack_20[4];
    uint32_t auStack_1c[5];
    uint8_t _pad_1c[8];
  } _frm;
  int osd_info;
  int copy_off;
  int prev_off;
  int fb_width;
  int fb_height;
  int rect_x;
  int rect_y;
  uint stride_w;
  uint32_t *dims_pair;

  dims_pair = _frm.auStack_1c + 1;
  gui_size_new_default((GuiSize *)(void *)dims_pair);
  osd_info = *(int *)((uintptr_t)self->osd_ctx + 4);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)_frm.auStack_1c + copy_off + 8) = *(uint32_t *)(prev_off + osd_info + 0x10);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((uint8_t *)&_frm + copy_off) = *(uint32_t *)((int)_frm.auStack_1c + copy_off + 8);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)_frm.auStack_1c + copy_off) = *(uint32_t *)((uint8_t *)&_frm + copy_off);
    copy_off = prev_off;
  } while (prev_off != 0);
  gui_size_delete((GuiSize *)(void *)_frm.auStack_20, 2);
  fb_width = gui_size_get_width((const GuiSize *)(const void *)dims_pair);
  fb_height = gui_size_get_height((const GuiSize *)(const void *)dims_pair);
  rect_x = call_single_helper_1045c0f2((uint32_t *)self->popup_rect);
  rect_y = call_single_helper_with_param_1045c10e((int)self->popup_rect);
  stride_w = gui_size_get_width((const GuiSize *)(const void *)dims_pair);
  gui_size_delete((GuiSize *)(void *)dims_pair, 2);
  return ((uint)(fb_width * fb_height * 5) >> 2) + rect_x / 2 + (rect_y / 2) * (stride_w >> 1);
}

/* @k10d gui_popup_calc_alpha_plane_offset @ 0x1049552c
 * name: verified (computes byte offset of popup_rect top-left inside OSD Alpha plane)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Computes the byte offset of self->popup_rect inside the OSD Alpha plane.
 * @end */
int gui_popup_calc_alpha_plane_offset(GuiPopupWindow *self)
{
  struct {   /* the stock frame: SP-0x24 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[4];
    uint8_t auStack_20[4];
    uint32_t auStack_1c[5];
    uint8_t _pad_1c[8];
  } _frm;
  int osd_info;
  int copy_off;
  int prev_off;
  int fb_width;
  int fb_height;
  int rect_x;
  int rect_y;
  uint stride_w;
  uint32_t *dims_pair;

  dims_pair = _frm.auStack_1c + 1;
  gui_size_new_default((GuiSize *)(void *)dims_pair);
  osd_info = *(int *)((uintptr_t)self->osd_ctx + 4);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)_frm.auStack_1c + copy_off + 8) = *(uint32_t *)(prev_off + osd_info + 0x10);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((uint8_t *)&_frm + copy_off) = *(uint32_t *)((int)_frm.auStack_1c + copy_off + 8);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)_frm.auStack_1c + copy_off) = *(uint32_t *)((uint8_t *)&_frm + copy_off);
    copy_off = prev_off;
  } while (prev_off != 0);
  gui_size_delete((GuiSize *)(void *)_frm.auStack_20, 2);
  fb_width = gui_size_get_width((const GuiSize *)(const void *)dims_pair);
  fb_height = gui_size_get_height((const GuiSize *)(const void *)dims_pair);
  rect_x = call_single_helper_1045c0f2((uint32_t *)self->popup_rect);
  rect_y = call_single_helper_with_param_1045c10e((int)self->popup_rect);
  stride_w = gui_size_get_width((const GuiSize *)(const void *)dims_pair);
  gui_size_delete((GuiSize *)(void *)dims_pair, 2);
  return ((uint)(fb_width * fb_height * 3) >> 1) + rect_x / 2 + rect_y * (stride_w >> 1);
}
