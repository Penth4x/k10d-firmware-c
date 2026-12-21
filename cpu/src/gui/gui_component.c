/* ---------------------------------------------------------------------------
 * gui_component.c — GuiComponent base class (vtable 0x105b45e4, 0x10 bytes, 23 methods)
 *
 * Methods (in ROM address order):
 *   gui_component_set_drawable_flag  @ 0x10493bf8
 *   gui_component_set_pos            @ 0x10493c08
 *   gui_component_get_pos            @ 0x10493c24
 *   gui_component_get_bounds_a       @ 0x10493c50
 *   gui_component_get_bounds_b       @ 0x10493cb0
 *   gui_component_new                @ 0x10493d10
 *   gui_component_delete             @ 0x10493d46
 *   gui_component_noop_slot11        @ 0x10493d8c
 *   gui_component_is_visible         @ 0x10493d8e
 *   gui_component_noop_slot12        @ 0x10493d94
 *   gui_component_noop_slot14        @ 0x10493d96
 *   gui_component_attach_drawable    @ 0x10493d98
 *   gui_component_set_id             @ 0x10493da0
 *   gui_component_get_id             @ 0x10493da6
 *   gui_component_get_drawable       @ 0x10493dac
 *   gui_component_stub_false         @ 0x10493db0
 *   gui_component_set_dirty          @ 0x10493db4
 *   gui_component_is_dirty           @ 0x10493dba
 *   gui_component_noop_slot23        @ 0x10493dc0
 *   gui_component_noop_slot24        @ 0x10493dc2
 *   gui_component_match_id           @ 0x10493dc4
 *   gui_component_set_drawable_style @ 0x10493dd0
 *   gui_component_set_drawable_mask  @ 0x10493de4
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_bounds.h"
#include "gui_drawable.h"
#include "gui_component.h"

/* @k10d gui_component_set_drawable_flag @ 0x10493bf8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Forwards the component's drawable pointer and flag byte to gui_drawable_set_dirty.
 * @end */
void gui_component_set_drawable_flag(GuiComponent *self, uint8_t flag)
{
  gui_drawable_set_dirty((GuiDrawable *)(uintptr_t)((uint32_t)(uintptr_t)self->drawable), flag);
}

/* @k10d gui_component_set_pos @ 0x10493c08
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
void gui_component_set_pos(GuiComponent *self, uint32_t pos_ptr)
{
  gui_drawable_set_pos((GuiDrawable *)(uintptr_t)((uint16_t *)self->drawable), (uint32_t *)(uintptr_t)pos_ptr);
  self->dirty = 1;
}

/* @k10d gui_component_get_pos @ 0x10493c24
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_pos 0x10493c08)
 * purpose:
 *   Copies the component drawable's (x, y) position pair into out_pos.
 * @end */
void gui_component_get_pos(void *out_pos, GuiComponent *self)
{
  uint32_t *out = (uint32_t *)out_pos;
  uint32_t pos_pair[2];

  gui_drawable_get_pos((int)pos_pair,(GuiDrawable *)(uintptr_t)((ushort *)self->drawable));
  out[1] = pos_pair[1];
  out[0] = pos_pair[0];
}

/* @k10d gui_component_get_bounds_a @ 0x10493c50
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_get_pos 0x10493c26)
 * purpose:
 *   Queries drawable vt[3] for its rect, converts via copy_struct_via_stack, and writes out_bounds.
 * @end */
void gui_component_get_bounds_a(void *out_bounds, GuiComponent *self)
{
  uint32_t *out = (uint32_t *)out_bounds;
  const vtbl_entry *vt;
  uint32_t tmp_rect[4];
  uint32_t converted[8];

  vt = gui_drawable_vtable(self->drawable);
  vt[3].fn((uint8_t *)tmp_rect, (int)self->drawable + (int)vt[3].adj);
  gui_bounds_get_size((GuiSize *)(void *)(uintptr_t)((uint8_t *)converted), (const GuiBounds *)(const void *)(uintptr_t)((uint8_t *)tmp_rect));
  gui_bounds_delete((GuiBounds *)(void *)(uintptr_t)((uint8_t *)tmp_rect), 2);
  out[1] = converted[1];
  out[0] = converted[0];
}

/* @k10d gui_component_get_bounds_b @ 0x10493cb0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 96 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_get_bounds_a 0x10493c52)
 * purpose:
 *   Queries drawable vt[3] for its rect, converts via copy_four_words_from_source_1045bfe8, and writes out_bounds.
 * @end */
void gui_component_get_bounds_b(void *out_bounds, GuiComponent *self)
{
  uint32_t *out = (uint32_t *)out_bounds;
  const vtbl_entry *vt;
  uint32_t tmp_rect[4];
  uint32_t converted[8];

  vt = gui_drawable_vtable(self->drawable);
  vt[3].fn((uint8_t *)tmp_rect, (int)self->drawable + (int)vt[3].adj);
  gui_bounds_get_extent((GuiSize *)(void *)converted, (const GuiBounds *)(const void *)tmp_rect);
  gui_bounds_delete((GuiBounds *)(void *)tmp_rect, 2);
  out[1] = converted[1];
  out[0] = converted[0];
}

/* @k10d gui_component_new @ 0x10493d10
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b45e4; returns param_1)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructor of GuiComponent (vtable 0x105b45e4, 0x10 bytes).
 * @end */
GuiComponent *gui_component_new(GuiComponent *self)
{
  if (self != NULL || (self = (GuiComponent *)heap_alloc((void *)0x10), self != NULL)) {
    self->vtable = (const vtbl_entry *)GUI_VTABLE_COMPONENT;
    self->drawable = NULL;
    self->component_id = 0;
    self->visible = 1;
    self->dirty = 0;
  }
  return self;
}

/* @k10d gui_component_delete @ 0x10493d46
 * name: verified (structural evidence: stores vtable 0x105b45e4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of GuiComponent (vtable 0x105b45e4).
 * @end */
void gui_component_delete(GuiComponent *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)GUI_VTABLE_COMPONENT;
    if (self->drawable != NULL) {
      /* Drawable vtable pointer is stored at *(drawable + 0x20), slot 1 deleting dtor */
      const vtbl_entry *vt = gui_drawable_vtable(self->drawable);
      vt[1].fn((int)self->drawable + (int)vt[1].adj, 3);
    }
    if ((flags & 1) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d gui_component_noop_slot11 @ 0x10493d8c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_delete 0x10493d46)
 * @end */
uint32_t gui_component_noop_slot11(uint32_t val)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return val;
}

/* @k10d gui_component_is_visible @ 0x10493d8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
uint8_t gui_component_is_visible(GuiComponent *self)
{
  return self->visible;
}

/* @k10d gui_component_noop_slot12 @ 0x10493d94
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_is_visible 0x10493d8e)
 * @end */
uint32_t gui_component_noop_slot12(uint32_t val)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return val;
}

/* @k10d gui_component_noop_slot14 @ 0x10493d96
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_is_visible 0x10493d8e)
 * @end */
uint32_t gui_component_noop_slot14(uint32_t val)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return val;
}

/* @k10d gui_component_attach_drawable @ 0x10493d98
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
void gui_component_attach_drawable(GuiComponent *self, void *drawable, uint32_t style)
{
  self->drawable = drawable;
  self->component_id = style;
}

/* @k10d gui_component_set_id @ 0x10493da0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
void gui_component_set_id(GuiComponent *self, uint32_t value)
{
  self->component_id = value;
}

/* @k10d gui_component_get_id @ 0x10493da6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_id 0x10493da0)
 * @end */
uint32_t gui_component_get_id(GuiComponent *self)
{
  return self->component_id;
}

/* @k10d gui_component_get_drawable @ 0x10493dac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_id 0x10493da0)
 * @end */
uint32_t gui_component_get_drawable(GuiComponent *self)
{
  return (uint32_t)(uintptr_t)self->drawable;
}

/* @k10d gui_component_stub_false @ 0x10493db0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_id 0x10493da0)
 * @end */
uint32_t gui_component_stub_false(void)
{
  return 0;
}

/* @k10d gui_component_set_dirty @ 0x10493db4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_id 0x10493da0)
 * @end */
void gui_component_set_dirty(GuiComponent *self, uint8_t val)
{
  self->dirty = val;
}

/* @k10d gui_component_is_dirty @ 0x10493dba
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_dirty 0x10493db4)
 * @end */
uint8_t gui_component_is_dirty(GuiComponent *self)
{
  return self->dirty;
}

/* @k10d gui_component_noop_slot23 @ 0x10493dc0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_id 0x10493da0)
 * @end */
uint32_t gui_component_noop_slot23(uint32_t val)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return val;
}

/* @k10d gui_component_noop_slot24 @ 0x10493dc2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_set_id 0x10493da0)
 * @end */
uint32_t gui_component_noop_slot24(uint32_t val)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return val;
}

/* @k10d gui_component_match_id @ 0x10493dc4
 * name: ghidra (decompiled d327 to close a missing-decompile leak)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Returns self if self->component_id equals id, else NULL.
 * @end */
GuiComponent *gui_component_match_id(GuiComponent *self, int id)
{
  if (self->component_id != (uint32_t)id) {
    return NULL;
  }
  return self;
}

/* @k10d gui_component_set_drawable_style @ 0x10493dd0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
void gui_component_set_drawable_style(GuiComponent *self, uint32_t style)
{
  if (self->drawable != NULL) {
    gui_drawable_set_surface((GuiDrawable *)(uintptr_t)(self->drawable), style);
  }
}

/* @k10d gui_component_set_drawable_mask @ 0x10493de4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
void gui_component_set_drawable_mask(GuiComponent *self, uint32_t mask)
{
  if (self->drawable != NULL) {
    gui_drawable_draw_clipped((GuiDrawable *)(uintptr_t)((uint32_t)(uintptr_t)self->drawable), mask);
  }
}
