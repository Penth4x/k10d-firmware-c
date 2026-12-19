/* gui_component.h — PENTAX GUI Component Tree Framework (Unit 198)
 *
 * GuiComponent is the base class for all GUI elements. Its own primary vtable
 * lives at self->vtable (+0x0c); its underlying drawable subobject at
 * self->drawable (+0x00) has its own separate vtable pointer at drawable+0x20.
 *
 * GuiItem extends GuiComponent with state, focus, and sub-item tracking.
 * GuiContainer extends GuiItem with children management and focus navigation.
 * GuiTextComponent extends GuiComponent with a text buffer.
 */

#ifndef GUI_COMPONENT_H
#define GUI_COMPONENT_H

#include "frv_intrinsics.h"
#include <stddef.h>

/* ---------------------------------------------------------------------------
 * Vtable linker-symbol macros (NEVER raw 0x105b...u literals)
 * --------------------------------------------------------------------------- */

#define GUI_VTABLE_CONTAINER   ((uintptr_t)&DAT_105b44b4)
#define GUI_VTABLE_COMPONENT   ((uintptr_t)&DAT_105b45e4)
#define GUI_VTABLE_TEXT        ((uintptr_t)&DAT_105b46cc)
#define GUI_VTABLE_FOCUS       ((uintptr_t)&DAT_105b47b4)
#define GUI_VTABLE_ITEM        ((uintptr_t)&DAT_105b48dc)
#define GUI_VTABLE_LEAF        ((uintptr_t)&DAT_105b49ec)
#define GUI_VTABLE_DECORATOR   ((uintptr_t)&DAT_105b4ad4)
#define GUI_VTABLE_RECT        ((uintptr_t)&DAT_105b4bbc)
#define GUI_VTABLE_BOX         ((uintptr_t)&DAT_105b4cbc)
#define GUI_VTABLE_POPUP       ((uintptr_t)&DAT_105b4dac)
#define GUI_VTABLE_ROUNDED_RECT ((uintptr_t)&DAT_105b4ef0)
#define GUI_VTABLE_NUMERIC     ((uintptr_t)&DAT_105b4ff0)

/* ---------------------------------------------------------------------------
 * GuiPtrVec — 0x18 bytes, matches cls_105a5c2c
 * --------------------------------------------------------------------------- */

typedef struct GuiPtrVec {
  void    **begin;              /* +0x00: start of pointer array           */
  void    **end;                /* +0x04: end of pointer array             */
  uint8_t  _rest[0x10];        /* +0x08..+0x17: internal bookkeeping      */
} GuiPtrVec;

typedef char _gui_ptrvec_size_check[(sizeof(GuiPtrVec) == 0x18) ? 1 : -1];
typedef char _gui_ptrvec_off_begin_check[(offsetof(GuiPtrVec, begin) == 0x00) ? 1 : -1];
typedef char _gui_ptrvec_off_end_check[(offsetof(GuiPtrVec, end) == 0x04) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * GuiComponent — cls_105b45e4, 0x10 bytes
 * --------------------------------------------------------------------------- */

typedef struct GuiComponent {
  void     *drawable;           /* +0x00: drawable object (vtable at +0x20) */
  uint32_t  component_id;       /* +0x04: unique component identifier       */
  uint8_t   visible;            /* +0x08: nonzero when visible (init 1)     */
  uint8_t   dirty;              /* +0x09: redraw needed (init 0)            */
  uint8_t   _pad_0a[2];        /* +0x0a..+0x0b                             */
  const vtbl_entry *vtable;     /* +0x0c: component vtable                  */
} GuiComponent;

typedef char _gui_comp_size_check[(sizeof(GuiComponent) == 0x10) ? 1 : -1];
typedef char _gui_comp_off_drawable_check[(offsetof(GuiComponent, drawable) == 0x00) ? 1 : -1];
typedef char _gui_comp_off_id_check[(offsetof(GuiComponent, component_id) == 0x04) ? 1 : -1];
typedef char _gui_comp_off_visible_check[(offsetof(GuiComponent, visible) == 0x08) ? 1 : -1];
typedef char _gui_comp_off_dirty_check[(offsetof(GuiComponent, dirty) == 0x09) ? 1 : -1];
typedef char _gui_comp_off_vtable_check[(offsetof(GuiComponent, vtable) == 0x0c) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * GuiItem — cls_105b48dc, 0x48 bytes
 * --------------------------------------------------------------------------- */

typedef struct GuiItem {
  GuiComponent base;            /* +0x00..+0x0f                             */
  void        *listener;        /* +0x10: listener object (vt[2]=get_default_focus_id,
                                   vt[3]=on_focus_gain, vt[4]=on_focus_blur)     */
  uint8_t      focusable;       /* +0x14: can receive focus (init 1)        */
  uint8_t      active_state;    /* +0x15: currently active (init 1)         */
  uint8_t      _pad_16[2];     /* +0x16..+0x17                             */
  GuiPtrVec    sub_items;       /* +0x18..+0x2f: sub-item pointer vector    */
  GuiPtrVec    next_links;      /* +0x30..+0x47: next/prev link vector      */
} GuiItem;

typedef char _gui_item_size_check[(sizeof(GuiItem) == 0x48) ? 1 : -1];
typedef char _gui_item_off_listener_check[(offsetof(GuiItem, listener) == 0x10) ? 1 : -1];
typedef char _gui_item_off_focusable_check[(offsetof(GuiItem, focusable) == 0x14) ? 1 : -1];
typedef char _gui_item_off_active_check[(offsetof(GuiItem, active_state) == 0x15) ? 1 : -1];
typedef char _gui_item_off_subitems_check[(offsetof(GuiItem, sub_items) == 0x18) ? 1 : -1];
typedef char _gui_item_off_nextlinks_check[(offsetof(GuiItem, next_links) == 0x30) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * GuiNextLink — 0x08 bytes (element of GuiItem.next_links array)
 * --------------------------------------------------------------------------- */

typedef struct GuiNextLink {
  void    *target;              /* +0x00: target component                  */
  int      key_dir;             /* +0x04: key direction for navigation      */
} GuiNextLink;

typedef char _gui_nextlink_size_check[(sizeof(GuiNextLink) == 0x08) ? 1 : -1];
typedef char _gui_nextlink_off_target_check[(offsetof(GuiNextLink, target) == 0x00) ? 1 : -1];
typedef char _gui_nextlink_off_keydir_check[(offsetof(GuiNextLink, key_dir) == 0x04) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * GuiDecoratorItem — cls_105b4ad4, 0x4c bytes
 * --------------------------------------------------------------------------- */

typedef struct GuiDecoratorItem {
  GuiItem        base;          /* +0x00..+0x47                             */
  GuiComponent *wrapped;        /* +0x48: wrapped component                 */
} GuiDecoratorItem;

typedef char _gui_decorator_size_check[(sizeof(GuiDecoratorItem) == 0x4c) ? 1 : -1];
typedef char _gui_decorator_off_wrapped_check[(offsetof(GuiDecoratorItem, wrapped) == 0x48) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * GuiContainer — cls_105b44b4 & cls_105b47b4, 0x68 bytes
 * --------------------------------------------------------------------------- */

typedef struct GuiContainer {
  GuiItem      base;            /* +0x00..+0x47                             */
  GuiPtrVec    children;        /* +0x48..+0x5f: child component vector     */
  GuiComponent **focused_item;  /* +0x60: pointer into children array       */
  uint8_t      nav_enabled;     /* +0x64: navigation enabled (init 1)       */
  uint8_t      _pad_65[3];     /* +0x65..+0x67                             */
} GuiContainer;

typedef char _gui_cont_size_check[(sizeof(GuiContainer) == 0x68) ? 1 : -1];
typedef char _gui_cont_off_children_check[(offsetof(GuiContainer, children) == 0x48) ? 1 : -1];
typedef char _gui_cont_off_focused_check[(offsetof(GuiContainer, focused_item) == 0x60) ? 1 : -1];
typedef char _gui_cont_off_nav_check[(offsetof(GuiContainer, nav_enabled) == 0x64) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * GuiPopupWindow — cls_105b4dac, 0xb4 bytes
 * YUV420+Alpha OSD plane clear (Cb/Cr/Alpha/U/V/A planes)
 * --------------------------------------------------------------------------- */

typedef struct GuiPopupWindow {
  GuiContainer base;            /* +0x00..+0x67                             */
  uint32_t     saved_state[5];  /* +0x68..+0x7b: saved state words          */
  uint32_t     pending_key;     /* +0x7c: pending key code                  */
  uint32_t     popup_rect[4];   /* +0x80..+0x8f: 16B popup bounding rect    */
  uint32_t     saved_rect[4];   /* +0x90..+0x9f: 16B saved preview rect     */
  uint8_t      has_preview;     /* +0xa0: preview active flag               */
  uint8_t      _pad_a1[3];     /* +0xa1..+0xa3                             */
  uint32_t     preview_pos[2];  /* +0xa4..+0xab: 8B preview position pair   */
  uint8_t      popup_open;      /* +0xac: popup currently open              */
  uint8_t      _pad_ad[3];     /* +0xad..+0xaf                             */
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

/* ---------------------------------------------------------------------------
 * GuiTextBuffer — 0x08 bytes
 * --------------------------------------------------------------------------- */

typedef struct GuiTextBuffer {
  uint8_t   *data;              /* +0x00: heap_alloc_2(0x280) text storage  */
  uint16_t   format_flags;      /* +0x04: text formatting flags (init 0)    */
  uint16_t   byte_len;          /* +0x06: current text length in bytes      */
} GuiTextBuffer;

typedef char _gui_textbuf_size_check[(sizeof(GuiTextBuffer) == 0x08) ? 1 : -1];
typedef char _gui_textbuf_off_data_check[(offsetof(GuiTextBuffer, data) == 0x00) ? 1 : -1];
typedef char _gui_textbuf_off_flags_check[(offsetof(GuiTextBuffer, format_flags) == 0x04) ? 1 : -1];
typedef char _gui_textbuf_off_len_check[(offsetof(GuiTextBuffer, byte_len) == 0x06) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * GuiTextComponent — cls_105b46cc, 0x18 bytes
 * --------------------------------------------------------------------------- */

typedef struct GuiTextComponent {
  GuiComponent base;            /* +0x00..+0x0f                             */
  GuiTextBuffer text_buf;       /* +0x10..+0x17: text buffer                */
} GuiTextComponent;

typedef char _gui_textcomp_size_check[(sizeof(GuiTextComponent) == 0x18) ? 1 : -1];
typedef char _gui_textcomp_off_textbuf_check[(offsetof(GuiTextComponent, text_buf) == 0x10) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * GuiComponentFactory — 0x1c bytes (28 bytes)
 * Backed by Shift-JIS ROM strings:
 *   0x105b50e0: GuiInformationTable duplicate offset
 *   0x105b511c: unregistered component ID
 *   0x105b5158: unrecognized component type
 * --------------------------------------------------------------------------- */

typedef struct GuiComponentFactory {
  uint32_t     osd_ctx;      /* +0x00: OSD singleton (from get_or_init_singleton_10491684) */
  GuiPtrVec    info_tables;  /* +0x04..+0x1b: vector of GuiInformationTable* pointers      */
} GuiComponentFactory;

typedef char _gui_factory_size_check[(sizeof(GuiComponentFactory) == 0x1c) ? 1 : -1];
typedef char _gui_factory_off_info_tables_check[(offsetof(GuiComponentFactory, info_tables) == 0x04) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * Genuine virtual-call inline helpers
 *
 * GuiComponent's own vtable pointer is at self->vtable (+0x0c).
 * Drawable's vtable pointer is stored at *(const vtbl_entry *const *)((char *)drawable + 0x20).
 * --------------------------------------------------------------------------- */

/* Invoke GuiComponent vtable slot N with 0 extra args: vt[N](this + adj). */
static inline void gui_comp_vcall0(GuiComponent *self, int slot)
{
  const vtbl_entry *vt = self->vtable;
  vt[slot].fn((int)self + (int)vt[slot].adj);
}

/* Invoke GuiComponent vtable slot N with 1 extra arg: vt[N](this + adj, arg). */
static inline uint32_t gui_comp_vcall1(GuiComponent *self, int slot, uint32_t arg)
{
  const vtbl_entry *vt = self->vtable;
  return (uint32_t)vt[slot].fn((int)self + (int)vt[slot].adj, arg);
}

/* Invoke GuiComponent vtable slot N with 2 extra args: vt[N](this + adj, arg1, arg2). */
static inline uint32_t gui_comp_vcall2(GuiComponent *self, int slot, uint32_t arg1, uint32_t arg2)
{
  const vtbl_entry *vt = self->vtable;
  return (uint32_t)vt[slot].fn((int)self + (int)vt[slot].adj, arg1, arg2);
}

/* Read drawable's vtable pointer from *(drawable + 0x20). */
static inline const vtbl_entry *gui_drawable_vtable(void *drawable)
{
  return *(const vtbl_entry *const *)((const char *)drawable + 0x20);
}

#endif /* GUI_COMPONENT_H */
