/* ──────────────────────────────────────────────────────────────────────
 * gui_glyph_text.c — GuiGlyphText (cls_105b43cc, 0x40 bytes)
 * Units 196+197: 10 functions consolidated from individual .c files.
 * Sorted by @k10d VA. Verbatim headers preserved.
 * ────────────────────────────────────────────────────────────────────── */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "gui_text_label_widget.h"
#include "ptr_vec.h"
#include "gui_leaf.h"
#include "gui_glyph_text.h"

/* @k10d gui_glyph_text_draw @ 0x10492fde
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed render_char_sequence)
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * purpose:
 *   Iterates a null-terminated byte sequence, maps each byte to a table entry, and passes
 *   it to a per-item draw routine.
 * summary:
 *   Calls ptr_vec_clear on param_1+0x18 to prepare the context. For each non-
 *   zero byte in param_2, it computes a pointer into the table at DAT_80048f7c (base +
 *   4*(byte-0x20)) and passes it to ptr_vec_push_back. Finally, it sets the
 *   byte at param_1+9 to 1. The specific nature of the table entries and the draw routine
 *   is not determinable from the provided callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void gui_glyph_text_draw(GuiGlyphText *self, const char *glyph_str)
{
  byte cur_glyph;
  uint glyph_code;
  int offset_steps;
  void *table_entry;

  ptr_vec_clear(&self->glyph_vec);
  if (glyph_str != (const char *)0x0) {
    cur_glyph = *glyph_str;
    while (glyph_code = (uint)cur_glyph, glyph_code != 0) {
      offset_steps = 0;
      table_entry = (void *)((uintptr_t)(_DAT_80048f7c/*SDRAM*/));
      if (0x20 < glyph_code) {
        do {
          offset_steps = offset_steps + 1;
          table_entry = (void *)((int)table_entry + 4);
        } while (offset_steps < (int)(glyph_code - 0x20));
      }
      ptr_vec_push_back(&self->glyph_vec, table_entry);
      glyph_str = glyph_str + 1;
      if (glyph_str == NULL) break;
      cur_glyph = *glyph_str;
    }
  }
  self->base.dirty = 1;
  return;
}

/* @k10d gui_glyph_text_copy_and_set_dirty @ 0x10493040
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 196_settings_event_handler (unit names are model-proposed)
 * @end */

void gui_glyph_text_copy_and_set_dirty(GuiGlyphText *self, void *src)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)((char *)self->origin + iVar1) = *(uint32_t *)((char *)src + iVar1);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  self->base.dirty = 1;
  return;
}

/* @k10d gui_glyph_text_copy_bitmap_row @ 0x10493056
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 196_settings_event_handler (address-natural: after gui_glyph_text_copy_and_set_dirty 0x10493040)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_glyph_text_copy_bitmap_row(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 8;
  do {
    iVar1 = iVar1 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)(iVar1 + param_2 + 0x10);
  } while (iVar1 != 0);
  return;
}

/* @k10d gui_glyph_text_set_mode_and_flag @ 0x1049306e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 197_settings_registry (unit names are model-proposed)
 * @end */

void gui_glyph_text_set_mode_and_flag(GuiGlyphText *self, uint16_t mode, uint32_t field_0x38)

{
  self->mode_word = mode;
  self->field_0x38 = field_0x38;
  self->base.dirty = 1;
  return;
}

/* @k10d gui_glyph_text_new @ 0x1049308a
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x105b43cc; returns param_1)
 * unit: 197_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b43cc (vtable 0x105b43cc, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x105b43cc; returns param_1
 * @end */

GuiGlyphText *gui_glyph_text_new(GuiGlyphText *obj)

{
  if ((obj != (GuiGlyphText *)0x0) ||
     (obj = (GuiGlyphText *)heap_alloc((void *)0x40), obj != (GuiGlyphText *)0x0)) {
    
    gui_leaf_new(&obj->base);
    obj->base.vtable = (const vtbl_entry *)&DAT_105b43cc/*ROM*/;
    gui_point_new_default((GuiPoint *)(void *)(uintptr_t)(&obj->origin[0]));
    ptr_vec_new(&obj->glyph_vec, NULL);
    obj->scroll_offset = 0;
    obj->mode_word = 0;
    obj->field_0x38 = 0;
    obj->field_0x3c = 7;
  }
  return obj;
}

/* @k10d gui_glyph_text_delete @ 0x104930ee
 * name: verified (structural evidence: stores vtable 0x105b43cc to *this; heap_free(this) under (param_2 & 1))
 * unit: 197_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b43cc (vtable 0x105b43cc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b43cc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void gui_glyph_text_delete(GuiGlyphText *self, uint flags)

{
  if (self != (GuiGlyphText *)0x0) {
    self->base.vtable = (const vtbl_entry *)&DAT_105b43cc/*ROM*/;
    ptr_vec_delete(&self->glyph_vec,2);
    gui_point_delete((GuiPoint *)(void *)(uintptr_t)(&self->origin[0]), 2);
    gui_leaf_delete(&self->base,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d gui_glyph_text_push_param @ 0x10493142
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 197_settings_registry (unit names are model-proposed)
 * @end */

uint32_t gui_glyph_text_push_param(uint32_t value)

{
  uint32_t stored_value;

  stored_value = value;
  ptr_vec_push_back((PtrVec *)&DAT_80048f7c/*SDRAM*/, &stored_value);
  return 1;
}

/* @k10d gui_glyph_text_render_pass @ 0x10493164
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 197_settings_registry (unit names are model-proposed)
 * purpose:
 *   Iterates over an array of object pointers, invoking virtual methods and accumulating a
 *   computed sum.
 * summary:
 *   The function iterates through a range of pointers defined by fields at offsets 0x18 and
 *   0x1c of param_1. In the first pass, it calls a virtual method (slot at offset 0x2c) on
 *   each object's sub-object, copies the result, and accumulates a value returned by
 *   return_first_word_1045c514. It then calculates a derived value (uStack_50) based on a
 *   mode field at offset 0x38. In the second pass, it performs similar virtual calls,
 *   including methods at offsets 0x14, 0xdc, and 0xe4, while managing local stack
 *   structures and calling alloc_two_word_pair_1045bc2e and
 *   free_heap_block_if_flagged_1045bc54.
 * @end */

void gui_glyph_text_render_pass(void *self, void *param_2, void *param_3, void *param_4)
{
  GuiGlyphText *gt = (GuiGlyphText *)self;
  short sVar1;
  void *uVar2;
  uint32_t **ppuVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int *piStack_6c;
  int iStack_64;
  uint uStack_50;
  uint32_t *apuStack_44 [3];
  uint32_t pair_38[2];             /* vtbl slot 5 returns TWO words here (stock Stack_38..Stack_34) */
  uint8_t auStack_30 [8];
  uint8_t auStack_28 [8];
  uint32_t auStack_20[2];
  uint32_t pair_18[2];             /* 0x1045bc90 writes TWO words here */
  uint32_t auStack_14 [3];
  
  apuStack_44[0] = (uint32_t *)&gt->glyph_vec;
  piStack_6c = (int *)*apuStack_44[0];
  iVar5 = 0;
  if ((uint32_t)(piStack_6c) != (uint32_t)gt->glyph_vec.end) {
    ppuVar3 = apuStack_44 + 1;
    do {
      iVar4 = *piStack_6c;
      (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].fn)
                (pair_38,((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].adj + iVar4);
      iVar6 = 8;
      do {
        iVar6 = iVar6 + -4;
        *(uint32_t *)(iVar6 + (int)ppuVar3) = *(uint32_t *)((uint8_t *)pair_38 + iVar6);
      } while (iVar6 != 0);
      iVar6 = gui_size_get_width((const GuiSize *)(const void *)ppuVar3);
      iVar5 = iVar6 + iVar5;
      gui_size_delete((GuiSize *)(void *)ppuVar3, 2);
      gui_text_label_widget_set_color((GuiTextLabelWidget *)(uintptr_t)((int *)(iVar4)),(void *)(gt->field_0x3c & 0xffff),(void *)(uint32_t)param_3,(void *)(uint32_t)param_4);
      piStack_6c = piStack_6c + 1;
    } while ((uint32_t)(piStack_6c) != (uint32_t)gt->glyph_vec.end);
  }
  uStack_50 = 0;
  if (gt->field_0x38 == 1) {
    uStack_50 = (uint)(ushort)gt->mode_word - iVar5 >> 1;
  }
  else if (gt->field_0x38 == 2) {
    uStack_50 = (uint)(ushort)gt->mode_word - iVar5;
  }
  if (uStack_50 != (uStack_50 & 0xfffffffe)) {
    uStack_50 = uStack_50 - 1;
  }
  iStack_64 = 0;
  piStack_6c = (int *)*apuStack_44[0];
  if (piStack_6c != (int *)apuStack_44[0][1]) {
    do {
      iVar6 = *piStack_6c;
      iVar4 = *(int *)(iVar6 + 0xc);
      sVar1 = *(short *)(iVar4 + 0x10);
      uVar2 = (void *)gui_point_new((GuiPoint *)(void *)(uintptr_t)(&auStack_20[0]), uStack_50 + iStack_64, 0);
      gui_point_add((GuiPoint *)(void *)pair_18, (const GuiPoint *)(const void *)gt->origin, (const GuiPoint *)(const void *)uVar2);
      *(uint32_t *)auStack_28 = pair_18[0];
      *(uint32_t *)((uint8_t *)auStack_28 + 4) = pair_18[1];
      *(uint32_t *)auStack_30 = *(uint32_t *)auStack_28;
      *(uint32_t *)((uint8_t *)auStack_30 + 4) = *(uint32_t *)((uint8_t *)auStack_28 + 4);
      (((vtbl_entry*)(iVar4))[2].fn)(sVar1 + iVar6,auStack_30,uVar2);
      gui_point_delete((GuiPoint *)(void *)auStack_30, 2);
      gui_point_delete((GuiPoint *)(void *)auStack_28, 2);
      gui_point_delete((GuiPoint *)(void *)(uintptr_t)(&auStack_20[0]), 2);
      (((vtbl_entry*)(iVar4))[27].fn)
                (((vtbl_entry*)(iVar4))[27].adj + iVar6,gt->scroll_offset);
      (((vtbl_entry*)(iVar4))[28].fn)
                (((vtbl_entry*)(iVar4))[28].adj + iVar6,param_2);
      (((vtbl_entry*)(iVar4))[5].fn)
                (pair_38,((vtbl_entry*)(iVar4))[5].adj + iVar6);
      iVar5 = 8;
      do {
        iVar4 = iVar5 + -4;
        /* stock reads Stack_44+0x0c/+0x10, i.e. the pair just returned at Stack_38/Stack_34 */
        *(uint32_t *)((int)auStack_14 + iVar5) = *(uint32_t *)((uint8_t *)pair_38 + iVar5 - 4);
        iVar5 = iVar4;
      } while (iVar4 != 0);
      iVar5 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(auStack_14 + 1));
      iStack_64 = iVar5 + iStack_64;
      gui_size_delete((GuiSize *)(void *)(uintptr_t)(auStack_14 + 1), 2);
      piStack_6c = piStack_6c + 1;
    } while ((uint32_t)(piStack_6c) != (uint32_t)gt->glyph_vec.end);
  }
  return;
}

/* @k10d gui_glyph_text_set_scroll @ 0x104933ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 197_settings_registry (unit names are model-proposed)
 * @end */

void gui_glyph_text_set_scroll(GuiGlyphText *self, uint32_t offset)

{
  self->scroll_offset = offset;
  return;
}

/* @k10d gui_glyph_text_init_table @ 0x104933c0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 197_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructs an object at a fixed SDRAM address and then calls an unnamed helper with a
 *   fixed SDRAM pointer.
 * summary:
 *   The function calls ptr_vec_new to initialize an object at DAT_80048f7c with
 *   argument 0. It then calls prepend_to_singly_linked_list with the constant address
 *   0x800104f0. No camera-specific behavior is evident from the pseudocode or the single
 *   unnamed callee.
 * @end */

void gui_glyph_text_init_table(void)

{
  ptr_vec_new((PtrVec *)&DAT_80048f7c/*SDRAM*/,NULL);
  prepend_to_singly_linked_list((void *)0x800104f0/*SDRAM*/);
  return;
}

