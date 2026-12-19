/* ---------------------------------------------------------------------------
 * gui_component.h — GuiComponent base class (vtable 0x105b45e4, 0x10 bytes, 23 methods)
 *
 * Base class for all PENTAX GUI Component Tree elements (Units 198 & 199).
 * Its own primary vtable lives at self->vtable (+0x0c); its underlying
 * drawable subobject at self->drawable (+0x00) has a separate vtable pointer
 * at *(drawable + 0x20).
 * --------------------------------------------------------------------------- */
#ifndef GUI_COMPONENT_H
#define GUI_COMPONENT_H

#include "frv_intrinsics.h"
#include <stddef.h>

/* ---------------------------------------------------------------------------
 * Vtable linker-symbol macros (NEVER raw 0x105b...u literals)
 * --------------------------------------------------------------------------- */

#define GUI_VTABLE_CONTAINER    ((uintptr_t)&DAT_105b44b4)
#define GUI_VTABLE_COMPONENT    ((uintptr_t)&DAT_105b45e4)
#define GUI_VTABLE_TEXT         ((uintptr_t)&DAT_105b46cc)
#define GUI_VTABLE_FOCUS        ((uintptr_t)&DAT_105b47b4)
#define GUI_VTABLE_ITEM         ((uintptr_t)&DAT_105b48dc)
#define GUI_VTABLE_LEAF         ((uintptr_t)&DAT_105b49ec)
#define GUI_VTABLE_DECORATOR    ((uintptr_t)&DAT_105b4ad4)
#define GUI_VTABLE_RECT         ((uintptr_t)&DAT_105b4bbc)
#define GUI_VTABLE_BOX          ((uintptr_t)&DAT_105b4cbc)
#define GUI_VTABLE_POPUP        ((uintptr_t)&DAT_105b4dac)
#define GUI_VTABLE_ROUNDED_RECT ((uintptr_t)&DAT_105b4ef0)
#define GUI_VTABLE_NUMERIC      ((uintptr_t)&DAT_105b4ff0)

/* ---------------------------------------------------------------------------
 * GuiPtrVec — 0x18 bytes, matches cls_105a5c2c
 * --------------------------------------------------------------------------- */

typedef struct GuiPtrVec {
  void    **begin;              /* +0x00: start of pointer array           */
  void    **end;                /* +0x04: end of pointer array             */
  uint8_t   _rest[0x10];        /* +0x08..+0x17: internal bookkeeping      */
} GuiPtrVec;

typedef char _gui_ptrvec_size_check[(sizeof(GuiPtrVec) == 0x18) ? 1 : -1];
typedef char _gui_ptrvec_off_begin_check[(offsetof(GuiPtrVec, begin) == 0x00) ? 1 : -1];
typedef char _gui_ptrvec_off_end_check[(offsetof(GuiPtrVec, end) == 0x04) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * GuiComponent — cls_105b45e4, 0x10 bytes
 * --------------------------------------------------------------------------- */

typedef struct GuiComponent {
  void             *drawable;      /* +0x00: drawable object (vtable at +0x20) */
  uint32_t          component_id;  /* +0x04: unique component identifier       */
  uint8_t           visible;       /* +0x08: nonzero when visible (init 1)     */
  uint8_t           dirty;         /* +0x09: redraw needed (init 0)            */
  uint8_t           _pad_0a[2];    /* +0x0a..+0x0b                             */
  const vtbl_entry *vtable;        /* +0x0c: component vtable                  */
} GuiComponent;

typedef char _gui_comp_size_check[(sizeof(GuiComponent) == 0x10) ? 1 : -1];
typedef char _gui_comp_off_drawable_check[(offsetof(GuiComponent, drawable) == 0x00) ? 1 : -1];
typedef char _gui_comp_off_id_check[(offsetof(GuiComponent, component_id) == 0x04) ? 1 : -1];
typedef char _gui_comp_off_visible_check[(offsetof(GuiComponent, visible) == 0x08) ? 1 : -1];
typedef char _gui_comp_off_dirty_check[(offsetof(GuiComponent, dirty) == 0x09) ? 1 : -1];
typedef char _gui_comp_off_vtable_check[(offsetof(GuiComponent, vtable) == 0x0c) ? 1 : -1];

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

/* Invoke GuiComponent vtable slot N with 0 extra args and return uint32_t. */
static inline uint32_t gui_comp_vcall0_ret(GuiComponent *self, int slot)
{
  const vtbl_entry *vt = self->vtable;
  return (uint32_t)vt[slot].fn((int)self + (int)vt[slot].adj);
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

/* ---------------------------------------------------------------------------
 * GuiComponent methods (23 methods, cpu/src/198_event_dispatch/gui_component.c)
 * --------------------------------------------------------------------------- */

void          gui_component_set_drawable_flag(GuiComponent *self, uint8_t flag);
void          gui_component_set_pos(GuiComponent *self, uint32_t pos_ptr);
void          gui_component_get_pos(void *out_pos, GuiComponent *self);
void          gui_component_get_bounds_a(void *out_bounds, GuiComponent *self);
void          gui_component_get_bounds_b(void *out_bounds, GuiComponent *self);
GuiComponent *gui_component_new(GuiComponent *self);
void          gui_component_delete(GuiComponent *self, uint flags);
uint32_t      gui_component_noop_slot11(uint32_t val);
uint8_t       gui_component_is_visible(GuiComponent *self);
uint32_t      gui_component_noop_slot12(uint32_t val);
uint32_t      gui_component_noop_slot14(uint32_t val);
void          gui_component_attach_drawable(GuiComponent *self, void *drawable, uint32_t style);
void          gui_component_set_id(GuiComponent *self, uint32_t value);
uint32_t      gui_component_get_id(GuiComponent *self);
uint32_t      gui_component_get_drawable(GuiComponent *self);
uint32_t      gui_component_stub_false(void);
void          gui_component_set_dirty(GuiComponent *self, uint8_t val);
uint8_t       gui_component_is_dirty(GuiComponent *self);
uint32_t      gui_component_noop_slot23(uint32_t val);
uint32_t      gui_component_noop_slot24(uint32_t val);
GuiComponent *gui_component_match_id(GuiComponent *self, int id);
void          gui_component_set_drawable_style(GuiComponent *self, uint32_t style);
void          gui_component_set_drawable_mask(GuiComponent *self, uint32_t mask);

#endif /* GUI_COMPONENT_H */
