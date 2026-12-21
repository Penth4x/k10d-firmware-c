/* ---------------------------------------------------------------------------
 * gui_decorator.c — GuiDecoratorItem class (vtable 0x105b4ad4, 0x4c bytes, 11 methods)
 *
 * Methods (in ROM address order):
 *   gui_decorator_set_wrapped        @ 0x104947cc
 *   gui_decorator_new                @ 0x104947d2
 *   gui_decorator_delete             @ 0x1049480e
 *   gui_decorator_on_focus_blur      @ 0x10494864
 *   gui_decorator_is_any_dirty       @ 0x10494892
 *   gui_decorator_render             @ 0x104948ca
 *   gui_decorator_set_children_dirty @ 0x104948f8
 *   gui_decorator_find_by_id         @ 0x1049492e
 *   gui_decorator_get_drawable       @ 0x10494962
 *   gui_decorator_set_visible        @ 0x10494996
 *   gui_decorator_check_dirty        @ 0x104949c6
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"
#include "gui_item.h"
#include "gui_decorator.h"

/* @k10d gui_decorator_set_wrapped @ 0x104947cc
 * name: verified (assigns self->wrapped child pointer)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Attaches the wrapped child component to this decorator item.
 * @end */
void gui_decorator_set_wrapped(GuiDecoratorItem *self, uint32_t wrapped)
{
  self->wrapped = (GuiComponent *)(uintptr_t)wrapped;
}

/* @k10d gui_decorator_new @ 0x104947d2
 * name: verified (structural evidence: heap_alloc(0x4c) when NULL; stores vtable 0x105b4ad4)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Constructor of GuiDecoratorItem (0x4c bytes): heap-allocates when self is
 *   NULL, constructs GuiItem base, installs GUI_VTABLE_DECORATOR, clears wrapped.
 * @end */
GuiDecoratorItem *gui_decorator_new(GuiDecoratorItem *self)
{
  if ((self != (GuiDecoratorItem *)0) ||
      (self = (GuiDecoratorItem *)heap_alloc((void *)0x4c), self != (GuiDecoratorItem *)0)) {
    gui_item_new(&self->base);
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_DECORATOR;
    self->wrapped = (GuiComponent *)0;
  }
  return self;
}

/* @k10d gui_decorator_delete @ 0x1049480e
 * name: verified (structural evidence: deletes wrapped child via vt[6](3), destroys GuiItem base)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Deleting destructor of GuiDecoratorItem: deletes wrapped child if non-null,
 *   destroys GuiItem base, and frees storage when (flags & 1) is set.
 * @end */
void gui_decorator_delete(GuiDecoratorItem *self, uint flags)
{
  if (self != (GuiDecoratorItem *)0) {
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_DECORATOR;
    if (self->wrapped != (GuiComponent *)0) {
      gui_comp_vcall1(self->wrapped, 6, 3);
    }
    gui_item_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d gui_decorator_on_focus_blur @ 0x10494864
 * name: verified (forwards vt[8] blur to wrapped child then calls gui_item_on_focus_blur)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Blurs the wrapped component (vt[8]) if present, then runs GuiItem blur.
 * @end */
void gui_decorator_on_focus_blur(GuiDecoratorItem *self)
{
  if (self->wrapped != (GuiComponent *)0) {
    gui_comp_vcall0(self->wrapped, 8);
  }
  gui_item_on_focus_blur(&self->base);
}

/* @k10d gui_decorator_is_any_dirty @ 0x10494892
 * name: verified (returns true if wrapped child vt[9] or GuiItem base is dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Checks whether either the wrapped child (vt[9]) or this item needs repainting.
 * @end */
bool gui_decorator_is_any_dirty(GuiDecoratorItem *self)
{
  int wrapped_result = 0;
  int item_result;

  if (self->wrapped != (GuiComponent *)0) {
    wrapped_result = (int)gui_comp_vcall0_ret(self->wrapped, 9);
  }
  item_result = gui_item_is_any_dirty(&self->base);
  return (wrapped_result != 0) || (item_result != 0);
}

/* @k10d gui_decorator_render @ 0x104948ca
 * name: verified (renders wrapped child via vt[10] then calls gui_item_render)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Renders the wrapped child (vt[10]) if present, then renders the item base.
 * @end */
void gui_decorator_render(GuiDecoratorItem *self)
{
  if (self->wrapped != (GuiComponent *)0) {
    gui_comp_vcall0(self->wrapped, 10);
  }
  gui_item_render(&self->base);
}

/* @k10d gui_decorator_set_children_dirty @ 0x104948f8
 * name: verified (propagates dirty flag to sub-items and wrapped child vt[21])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Marks sub-items dirty, then forwards dirty flag to wrapped child (vt[21]).
 * @end */
void gui_decorator_set_children_dirty(GuiDecoratorItem *self, uint32_t flags)
{
  gui_item_set_sub_items_dirty(&self->base, flags);
  if (self->wrapped != (GuiComponent *)0) {
    gui_comp_vcall1(self->wrapped, 21, flags);
  }
}

/* @k10d gui_decorator_find_by_id @ 0x1049492e
 * name: verified (searches GuiItem base, falling back to wrapped child vt[25])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Searches self and sub-items by ID, delegating to wrapped child (vt[25]) on miss.
 * @end */
void gui_decorator_find_by_id(GuiDecoratorItem *self, int id)
{
  GuiItem *found = gui_item_find_by_id(&self->base, id);
  if ((found == (GuiItem *)0) && (self->wrapped != (GuiComponent *)0)) {
    const vtbl_entry *vt = self->wrapped->vtable;
    vt[25].fn((int)(uintptr_t)self->wrapped + (int)*(const short *)((const char *)vt + 200), id);
  }
}

/* @k10d gui_decorator_get_drawable @ 0x10494962
 * name: verified (checks own drawable, falling back to wrapped child vt[18])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Delegates drawable lookup to wrapped child (vt[18]) when own drawable is NULL.
 * @end */
void gui_decorator_get_drawable(GuiDecoratorItem *self)
{
  int result = (int)gui_component_get_drawable(&self->base.base);
  if ((result == 0) && (self->wrapped != (GuiComponent *)0)) {
    gui_comp_vcall0(self->wrapped, 18);
  }
}

/* @k10d gui_decorator_set_visible @ 0x10494996
 * name: verified (forwards visibility to wrapped child vt[1] then calls gui_item_set_visible)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Updates visibility on the wrapped child (vt[1]), then on the GuiItem base.
 * @end */
void gui_decorator_set_visible(GuiDecoratorItem *self, uint32_t visible)
{
  if (self->wrapped != (GuiComponent *)0) {
    const vtbl_entry *vt = self->wrapped->vtable;
    vt[1].fn((int)(uintptr_t)self->wrapped + (int)*(const short *)((const char *)vt + 8), visible);
  }
  gui_item_set_visible(&self->base, (uint8_t)visible);
}

/* @k10d gui_decorator_check_dirty @ 0x104949c6
 * name: verified (checks own dirty flag, falling back to wrapped child vt[22])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Delegates dirty check to wrapped child (vt[22]) when own dirty flag is clear.
 * @end */
void gui_decorator_check_dirty(GuiDecoratorItem *self)
{
  if (gui_component_is_dirty(&self->base.base) == 0) {
    if (self->wrapped != (GuiComponent *)0) {
      gui_comp_vcall0(self->wrapped, 22);
    }
  }
}
