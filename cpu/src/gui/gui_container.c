/* ---------------------------------------------------------------------------
 * gui_container.c — GuiContainer widget class (vtable 0x105b44b4, 0x68 bytes, 20 methods)
 *
 * Methods (in ROM address order):
 *   gui_container_new                  @ 0x104934d4
 *   gui_container_delete               @ 0x10493524
 *   gui_container_on_enter             @ 0x1049358e
 *   gui_container_draw_children        @ 0x104935cc
 *   gui_container_is_any_dirty         @ 0x10493622
 *   gui_container_on_exit              @ 0x10493672
 *   gui_container_reset_children       @ 0x1049373e
 *   gui_container_handle_input         @ 0x1049377c
 *   gui_container_broadcast_slot19     @ 0x1049380e
 *   gui_container_set_children_dirty   @ 0x10493858
 *   gui_container_update_children      @ 0x104938a2
 *   gui_container_check_children_dirty @ 0x104938e0
 *   gui_container_find_by_id           @ 0x1049392e
 *   gui_container_broadcast_slot1      @ 0x10493990
 *   gui_container_get_drawable         @ 0x104939d8
 *   gui_container_find_default_focus   @ 0x10493a14
 *   gui_container_blur_focused         @ 0x10493ad4
 *   gui_container_focus_selected       @ 0x10493af4
 *   gui_container_contains_child       @ 0x10493b14
 *   gui_container_set_focus            @ 0x10493b44
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"
#include "gui_container.h"
#include "console_uart.h"

/* @k10d gui_container_add_child @ 0x104933e4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 197_settings_registry (unit names are model-proposed)
 * purpose:
 *   Iterates a linked list at param_1+0x48, calls a handler for the entry matching param_2,
 *   then removes that entry.
 * summary:
 *   The function walks a singly-linked list whose head is at param_1+0x48 and end marker at
 *   param_1+0x4c. For each node, if the node's first field equals param_2, it calls
 *   console_printf with a global constant, param_2, param_3, and param_4. After the loop,
 *   it calls ptr_vec_push_back with the list head and a pointer to param_2,
 *   which likely performs the removal or update. The specific camera subsystem is not
 *   identifiable from the pseudocode alone.
 * @end */

void gui_container_add_child(void *self, void *child, void *param_3, void *param_4)

{
  GuiContainer *gc = (GuiContainer *)self;
  void *pvVar1;
  uint32_t *puVar2;
  void *pvStack_c;
  
  puVar2 = (uint32_t *)gc->children.begin;
  pvVar1 = child;
  if (puVar2 != (uint32_t *)gc->children.end) {
    do {
      if ((void *)*puVar2 == child) {
        console_printf(&DAT_105b45b4/*ROM*/,pvVar1,param_3,param_4);
      }
      puVar2 = puVar2 + 1;
    } while (puVar2 != (uint32_t *)gc->children.end);
  }
  pvStack_c = child;
  ptr_vec_push_back(&gc->children,&pvStack_c);
  return;
}
/* @k10d gui_container_set_children_active @ 0x1049343a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 197_settings_registry (unit names are model-proposed)
 * @end */

void gui_container_set_children_active(GuiContainer *self, uint32_t active)

{
  int *piVar1;
  int iVar2;
  
  gui_item_set_active((GuiItem *)self, (uint8_t)active);
  piVar1 = (int *)self->children.begin;
  if ((uint32_t)(piVar1) != (uint32_t)self->children.end) {
    do {
      iVar2 = *(int *)(*piVar1 + 0xc);
      (((vtbl_entry*)(iVar2))[12].fn)(*piVar1 + (int)((vtbl_entry*)(iVar2))[12].adj,active);
      piVar1 = piVar1 + 1;
    } while ((uint32_t)(piVar1) != (uint32_t)self->children.end);
  }
  return;
}
/* @k10d gui_container_set_children_focusable @ 0x10493484
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 197_settings_registry (unit names are model-proposed)
 * purpose:
 *   Iterates a linked list of objects and invokes a virtual method on each with a single
 *   parameter.
 * summary:
 *   The function first calls an external routine at 0x1049417c. It then accesses a range of
 *   pointers stored at offsets 0x48 and 0x4c in the object pointed to by param_1. For each
 *   pointer in this range, it reads a vtable pointer from offset 0xc of the object,
 *   retrieves a function pointer from offset 0x74 of the vtable, and calls it with a this-
 *   adjusted pointer and param_2. This is a standard Cfront virtual dispatch loop over a
 *   collection of objects.
 * @end */

void gui_container_set_children_focusable(GuiContainer *self, uint32_t focusable)

{
  int *piVar1;
  int iVar2;
  
  gui_item_set_focusable((GuiItem *)self, (uint8_t)focusable);
  piVar1 = (int *)self->children.begin;
  if ((uint32_t)(piVar1) != (uint32_t)self->children.end) {
    do {
      iVar2 = *(int *)(*piVar1 + 0xc);
      (((vtbl_entry*)(iVar2))[14].fn)(*piVar1 + (int)((vtbl_entry*)(iVar2))[14].adj,focusable);
      piVar1 = piVar1 + 1;
    } while ((uint32_t)(piVar1) != (uint32_t)self->children.end);
  }
  return;
}
/* @k10d gui_container_set_nav_enabled @ 0x104934ce
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 197_settings_registry (address-natural: after gui_container_set_children_focusable 0x10493484)
 * purpose:
 *   Reached from the candidate only through 3 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_container_set_nav_enabled(GuiContainer *self, uint8_t enabled)

{
  self->nav_enabled = enabled;
  return;
}

/* @k10d gui_container_new @ 0x104934d4
 * name: verified (structural evidence: heap_alloc(0x68) when NULL; stores vtable 0x105b44b4; returns param_1)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructor of GuiContainer (vtable 0x105b44b4, 0x68 bytes).
 * @end */
GuiContainer *gui_container_new(GuiContainer *self)
{
  if (self != NULL || (self = (GuiContainer *)heap_alloc((void *)0x68), self != NULL)) {
    gui_item_new(&self->base);
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_CONTAINER;
    ptr_vec_new(&self->children, NULL);
    self->focused_item = NULL;
    self->nav_enabled = 1;
  }
  return self;
}

/* @k10d gui_container_delete @ 0x10493524
 * name: verified (structural evidence: stores vtable 0x105b44b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of GuiContainer (vtable 0x105b44b4).
 * @end */
void gui_container_delete(GuiContainer *self, uint flags)
{
  void **child_ptr;

  if (self != NULL) {
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_CONTAINER;

    child_ptr = self->children.begin;
    while (child_ptr != self->children.end) {
      heap_free(*child_ptr);
      child_ptr++;
    }

    ptr_vec_delete(&self->children, 2);
    gui_item_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d gui_container_on_enter @ 0x1049358e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Draws children, triggers item focus gain, selects default focus, and focuses it (vt[7]).
 * @end */
void gui_container_on_enter(GuiContainer *self)
{
  GuiComponent **focused;

  gui_container_draw_children(self);
  gui_item_on_focus_gain(&self->base);
  focused = gui_container_find_default_focus(self);
  self->focused_item = focused;
  if (focused != NULL && *focused != NULL) {
    gui_comp_vcall0(*focused, 7);
  }
}

/* @k10d gui_container_draw_children @ 0x104935cc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls vt[8] on every visible child component, then blurs item focus.
 * @end */
void gui_container_draw_children(GuiContainer *self)
{
  GuiComponent **child_ptr;

  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != (GuiComponent **)self->children.end) {
    if (gui_component_is_visible(*child_ptr) != 0) {
      gui_comp_vcall0(*child_ptr, 8);
    }
    child_ptr++;
  }
  gui_item_on_focus_blur(&self->base);
}

/* @k10d gui_container_is_any_dirty @ 0x10493622
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Returns non-zero if self or any child reports dirty via vt[9].
 * @end */
uint gui_container_is_any_dirty(GuiContainer *self)
{
  uint result;
  GuiComponent **child_ptr;
  int call_result;

  result = (uint)(unsigned char)gui_item_is_any_dirty(&self->base);
  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != (GuiComponent **)self->children.end) {
    call_result = (int)gui_comp_vcall0_ret(*child_ptr, 9);
    result = (uint)(call_result != 0 || result != 0);
    child_ptr++;
  }
  return result;
}

/* @k10d gui_container_on_exit @ 0x10493672
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Renders self and broadcasts vt[10], vt[24], and vt[23] across all child components.
 * @end */
void gui_container_on_exit(GuiContainer *self)
{
  uint32_t sram_block;
  GuiComponent **child_ptr;

  sram_block = get_or_init_sram_block_10409fec();
  empty_stub_1040a01e(sram_block, self->base.base.component_id);
  gui_item_render(&self->base);

  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != (GuiComponent **)self->children.end) {
    gui_comp_vcall0(*child_ptr, 10);
    child_ptr++;
  }

  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != (GuiComponent **)self->children.end) {
    gui_comp_vcall0(*child_ptr, 24);
    child_ptr++;
  }

  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != (GuiComponent **)self->children.end) {
    gui_comp_vcall0(*child_ptr, 23);
    child_ptr++;
  }

  sram_block = get_or_init_sram_block_10409fec();
  empty_stub_1040a020(sram_block, self->base.base.component_id);
}

/* @k10d gui_container_reset_children @ 0x1049373e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Broadcasts vt[23] to every child component.
 * @end */
void gui_container_reset_children(GuiContainer *self)
{
  GuiComponent **child_ptr;

  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != (GuiComponent **)self->children.end) {
    gui_comp_vcall0(*child_ptr, 23);
    child_ptr++;
  }
}

/* @k10d gui_container_handle_input @ 0x1049377c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Forwards input to focused child vt[20]; if unhandled and nav_enabled, follows vt[26]
 *   directional links until a focusable child (vt[15]) is found and moves focus to it.
 * @end */
int gui_container_handle_input(GuiContainer *self, uint32_t input)
{
  int result = 0;
  GuiComponent *focused_obj;

  uRam80010500 = input;

  if (self->focused_item != NULL && (focused_obj = *self->focused_item, focused_obj != NULL)) {
    result = (int)gui_comp_vcall1(focused_obj, 20, input);
    if (result == 0 && self->nav_enabled != 0) {
      GuiComponent *candidate = *self->focused_item;
      int call_result;
      do {
        candidate = (GuiComponent *)(uintptr_t)gui_comp_vcall1(candidate, 26, uRam80010500);
        call_result = (int)gui_container_contains_child(self, (int)(uintptr_t)candidate);
        if (call_result == 0) {
          return 0;
        }
        call_result = (int)gui_comp_vcall0_ret(candidate, 15);
      } while (call_result == 0);

      gui_container_set_focus(self, (int)(uintptr_t)candidate);
      result = 1;
    }
  }
  return result;
}

/* @k10d gui_container_broadcast_slot19 @ 0x1049380e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Sets listener on self and broadcasts vt[19] (set_listener) to all children.
 * @end */
void gui_container_broadcast_slot19(GuiContainer *self, uint32_t arg)
{
  GuiComponent **child_ptr;

  gui_item_set_listener(&self->base, arg);
  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != (GuiComponent **)self->children.end) {
    gui_comp_vcall1(*child_ptr, 19, arg);
    child_ptr++;
  }
}

/* @k10d gui_container_set_children_dirty @ 0x10493858
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
void gui_container_set_children_dirty(GuiContainer *self, uint32_t val)
{
  GuiComponent **child_ptr;

  gui_item_set_sub_items_dirty(&self->base, val);
  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != (GuiComponent **)self->children.end) {
    gui_comp_vcall1(*child_ptr, 21, val);
    child_ptr++;
  }
}

/* @k10d gui_container_update_children @ 0x104938a2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Broadcasts vt[11] to every child component.
 * @end */
void gui_container_update_children(GuiContainer *self)
{
  GuiComponent **child_ptr;

  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != (GuiComponent **)self->children.end) {
    gui_comp_vcall0(*child_ptr, 11);
    child_ptr++;
  }
}

/* @k10d gui_container_check_children_dirty @ 0x104938e0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Returns non-zero if self or any child component is dirty (vt[22]).
 * @end */
uint32_t gui_container_check_children_dirty(GuiContainer *self)
{
  uint32_t result;
  GuiComponent **child_ptr;

  result = (uint32_t)gui_component_is_dirty(&self->base.base);
  if (result == 0) {
    child_ptr = (GuiComponent **)self->children.begin;
    while (child_ptr != (GuiComponent **)self->children.end) {
      result = gui_comp_vcall0_ret(*child_ptr, 22);
      if (result != 0) {
        return result;
      }
      child_ptr++;
    }
  }
  return result;
}

/* @k10d gui_container_find_by_id @ 0x1049392e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Searches self, sub-items, and child components (via vt[25]) for a matching component_id.
 * @end */
GuiComponent *gui_container_find_by_id(GuiContainer *self, int id)
{
  GuiComponent *result;
  GuiComponent **child_ptr;

  result = gui_component_match_id(&self->base.base, id);
  if (result == NULL) {
    result = (GuiComponent *)gui_item_find_by_id(&self->base, id);
    if (result == NULL) {
      child_ptr = (GuiComponent **)self->children.begin;
      while (child_ptr != (GuiComponent **)self->children.end) {
        result = (GuiComponent *)(uintptr_t)gui_comp_vcall1(*child_ptr, 25, (uint32_t)id);
        if (result != NULL) {
          return result;
        }
        child_ptr++;
      }
    }
  }
  return result;
}

/* @k10d gui_container_broadcast_slot1 @ 0x10493990
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Sets visibility on self and broadcasts vt[1] to all child components.
 * @end */
void gui_container_broadcast_slot1(GuiContainer *self, uint32_t arg)
{
  GuiComponent **child_ptr;

  gui_item_set_visible(&self->base, (uint8_t)arg);
  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != (GuiComponent **)self->children.end) {
    gui_comp_vcall1(*child_ptr, 1, arg);
    child_ptr++;
  }
}

/* @k10d gui_container_get_drawable @ 0x104939d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Returns self's drawable, falling back to the default-focused child's vt[18].
 * @end */
int gui_container_get_drawable(GuiContainer *self)
{
  int result;
  GuiComponent **focused_ptr;

  result = (int)gui_component_get_drawable(&self->base.base);
  if (result == 0) {
    focused_ptr = gui_container_find_default_focus(self);
    if (focused_ptr != NULL && *focused_ptr != NULL) {
      result = (int)gui_comp_vcall0_ret(*focused_ptr, 18);
    }
  }
  return result;
}

/* @k10d gui_container_find_default_focus @ 0x10493a14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Queries the listener for the default focus ID and returns the matching active child
 *   slot pointer, or falls back to the first active child slot pointer (NULL if none).
 * @end */
GuiComponent **gui_container_find_default_focus(GuiContainer *self)
{
  uint32_t slot17_result;
  int expected;
  GuiComponent **child_ptr;
  GuiComponent **end_ptr;

  slot17_result = gui_comp_vcall0_ret(&self->base.base, 17);
  expected = (int)gui_item_listener_get_default_focus(&self->base, slot17_result);

  end_ptr = (GuiComponent **)self->children.end;
  child_ptr = (GuiComponent **)self->children.begin;
  while (child_ptr != end_ptr) {
    if ((int)gui_comp_vcall0_ret(*child_ptr, 17) == expected &&
        gui_comp_vcall0_ret(*child_ptr, 13) != 0) {
      break;
    }
    child_ptr++;
  }

  if (child_ptr == end_ptr) {
    child_ptr = (GuiComponent **)self->children.begin;
    while (child_ptr != end_ptr) {
      if (gui_comp_vcall0_ret(*child_ptr, 13) != 0) {
        break;
      }
      child_ptr++;
    }
  }

  if (child_ptr == end_ptr) {
    return NULL;
  }
  return child_ptr;
}

/* @k10d gui_container_blur_focused @ 0x10493ad4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
void gui_container_blur_focused(GuiContainer *self)
{
  if (self->focused_item != NULL) {
    gui_comp_vcall0(*self->focused_item, 8);
  }
}

/* @k10d gui_container_focus_selected @ 0x10493af4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
void gui_container_focus_selected(GuiContainer *self)
{
  if (self->focused_item != NULL) {
    gui_comp_vcall0(*self->focused_item, 7);
  }
}

/* @k10d gui_container_contains_child @ 0x10493b14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
uint32_t gui_container_contains_child(GuiContainer *self, int child_id)
{
  GuiComponent *target = (GuiComponent *)(uintptr_t)child_id;
  GuiComponent **child_ptr;

  if (target != NULL) {
    child_ptr = (GuiComponent **)self->children.begin;
    while (child_ptr != (GuiComponent **)self->children.end) {
      if (target == *child_ptr) {
        return 1;
      }
      child_ptr++;
    }
  }
  return 0;
}

/* @k10d gui_container_set_focus @ 0x10493b44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
uint32_t gui_container_set_focus(GuiContainer *self, int child_id)
{
  GuiComponent *target = (GuiComponent *)(uintptr_t)child_id;
  GuiComponent **old_focused;
  GuiComponent **child_ptr;
  GuiComponent **match_ptr;

  if (target != NULL) {
    match_ptr = (GuiComponent **)self->children.begin;
    while (match_ptr != (GuiComponent **)self->children.end) {
      if (target == *match_ptr) {
        old_focused = self->focused_item;
        gui_comp_vcall1(&self->base.base, 30, (uint32_t)child_id);

        child_ptr = (GuiComponent **)self->children.begin;
        while (child_ptr != (GuiComponent **)self->children.end) {
          if (child_ptr != old_focused && child_ptr != match_ptr &&
              gui_component_is_visible(*child_ptr) != 0) {
            gui_comp_vcall0(*child_ptr, 8);
          }
          child_ptr++;
        }

        self->focused_item = match_ptr;
        gui_comp_vcall0(&self->base.base, 31);
        return 1;
      }
      match_ptr++;
    }
  }
  return 0;
}
