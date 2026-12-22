/* ---------------------------------------------------------------------------
 * gui_drawable.c — GuiDrawable base class (vtable 0x105b3cdc, 12 methods, Unit 187)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_pair_mgr.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "osd_triple_buffer.h"
#include "gui_drawable.h"
#include "runtime_lib_ops.h"

/* @k10d gui_drawable_new @ 0x1048c43a
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105b3cdc; returns param_1)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3cdc (vtable 0x105b3cdc, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105b3cdc; returns param_1
 * @end */
void gui_drawable_new(GuiDrawable *self)
{
  if ((self != (GuiDrawable *)0x0) ||
      (self = (GuiDrawable *)heap_alloc((void *)sizeof(GuiDrawable)),
       self != (GuiDrawable *)0x0)) {
    self->vtable = (uint32_t)(uintptr_t)&DAT_105b3cdc/*ROM*/;
    self->x = 0;
    self->y = 0;
    self->alpha_en = 1;
    self->dirty = 0;
    self->surface = (void *)0x0;
    self->alpha_plane = 0;
    self->u_plane = 0;
    self->v_plane = 0;
    self->y_plane = 0;
    self->surf_w = 0;
    self->surf_h = 0;
  }
}

/* @k10d gui_drawable_new_init @ 0x1048c48e
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105b3cdc; returns param_1)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3cdc (vtable 0x105b3cdc, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105b3cdc; returns param_1
 * @end */
void gui_drawable_new_init(GuiDrawable *self, int geom_src, uint32_t x, uint32_t y,
                           uint8_t visible, uint8_t dirty)
{
  int off;
  int next;

  if ((self != (GuiDrawable *)0x0) ||
      (self = (GuiDrawable *)heap_alloc((void *)sizeof(GuiDrawable)),
       self != (GuiDrawable *)0x0)) {
    self->vtable = (uint32_t)(uintptr_t)&DAT_105b3cdc/*ROM*/;
    self->x = (uint16_t)x;
    self->y = (uint16_t)y;
    off = 0x14;
    do {
      next = off - 4;
      *(uint32_t *)((char *)self + off) = *(uint32_t *)(next + geom_src);
      off = next;
    } while (next != 0);
    self->alpha_en = visible;
    self->dirty = dirty;
    self->surface = (void *)0x0;
  }
}

/* @k10d gui_drawable_delete @ 0x1048c4e4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Nulls the vtable pointer at offset 0x20 and frees the object if the flags argument has
 *   bit 0 set.
 * summary:
 *   This is virtual slot 1 of class cls_105b3cdc. It writes the class vtable address
 *   (0x105b3cdc) into the object's vtable slot at offset 0x20, then calls heap_free on the
 *   object when param_2 & 1 is true. It is invoked by the deleting destructors of several
 *   sibling classes as the final cleanup step.
 * @end */
void gui_drawable_delete(GuiDrawable *self, uint flags)
{
  if ((self != (GuiDrawable *)0x0) &&
      (self->vtable = (uint32_t)(uintptr_t)&DAT_105b3cdc/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
}

/* @k10d gui_drawable_draw_clipped @ 0x1048c506
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Applies a bitwise mask to pixel data in a buffer based on a flag in the object.
 * summary:
 *   The function initializes an object structure and then processes a data buffer (likely a
 *   Bayer image) by applying a bitwise mask. It uses a flag at offset 0x18 to select
 *   between shifting pixels right by 1 (clearing LSB) or masking with
 *   0x44444444/0x11111111. It iterates through rows of the buffer, applying the mask to
 *   each pixel.
 * @end */
/* WARNING: Instruction at (ram,0x1048c606) overlaps instruction at (ram,0x1048c604)
    */

void gui_drawable_draw_clipped(GuiDrawable *self, int clip_rect)

{
  int self_addr = (int)(uintptr_t)self;
  ushort w_val;
  int tmp_2;
  uint32_t tmp_3;
  uint tmp_4;
  void *obj_ptr;
  uint64_t d_tmp;
  int *rect_ptr;
  uint tmp_7;
  int tmp_8;
  int tmp_9;
  int tmp_10;
  uint64_t tmp_11;
  /* stock frame offsets 0x88..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint stk_88;
    uint stk_84;
    uint stk_80;
    uint8_t pad_0_[16];
    int rect_arr[13];
    uint32_t buf_38[2];
    uint32_t buf_30[2];
    uint32_t buf_28[4];
    uint32_t buf_18[2];
    uint32_t buf_10[2];
  } frame_;
  frame_.rect_arr[0] = clip_rect;
  tmp_3 = osd_tb_select_channel((OsdTripleBuffer *)(void *)(*(uint32_t *)(self_addr + 0x1c)));
  *(uint32_t *)(self_addr + 4) = tmp_3;
  *(uint32_t *)(self_addr + 8) = 0;
  *(uint32_t *)(self_addr + 0xc) = 0;
  *(uint32_t *)(self_addr + 0x10) = 0;
  tmp_2 = *(int *)(self_addr + 0x1c);
  tmp_8 = 8;
  do {
    tmp_10 = tmp_8 + -4;
    *(uint32_t *)((int)frame_.rect_arr + tmp_8 + 8) = *(uint32_t *)(tmp_10 + tmp_2 + 0x10);
    tmp_8 = tmp_10;
  } while (tmp_10 != 0);
  tmp_8 = 8;
  do {
    tmp_2 = tmp_8 + -4;
    *(uint32_t *)((int)frame_.rect_arr + tmp_8) = *(uint32_t *)((int)frame_.rect_arr + tmp_8 + 8);
    tmp_8 = tmp_2;
  } while (tmp_2 != 0);
  rect_ptr = frame_.rect_arr + 1;
  tmp_3 = gui_size_get_width((const GuiSize *)(const void *)rect_ptr);
  *(short *)(self_addr + 0x14) = (short)tmp_3;
  gui_size_delete((GuiSize *)(void *)rect_ptr, 2);
  tmp_2 = *(int *)(self_addr + 0x1c);
  tmp_8 = 8;
  do {
    tmp_10 = tmp_8 + -4;
    *(uint32_t *)((int)frame_.rect_arr + tmp_8 + 8) = *(uint32_t *)(tmp_10 + tmp_2 + 0x10);
    tmp_8 = tmp_10;
  } while (tmp_10 != 0);
  tmp_8 = 8;
  do {
    tmp_2 = tmp_8 + -4;
    *(uint32_t *)((int)frame_.rect_arr + tmp_8) = *(uint32_t *)((int)frame_.rect_arr + tmp_8 + 8);
    tmp_8 = tmp_2;
  } while (tmp_2 != 0);
  tmp_3 = gui_size_get_height((const GuiSize *)(const void *)rect_ptr);
  *(short *)(self_addr + 0x16) = (short)tmp_3;
  gui_size_delete((GuiSize *)(void *)rect_ptr, 2);
  tmp_8 = *(int *)(*(int *)(self_addr + 0x1c) + 0x18);
  tmp_3 = (((vtbl_entry*)(tmp_8))[4].fn)(*(int *)(self_addr + 0x1c) + (int)((vtbl_entry*)(tmp_8))[4].adj);
  gui_drawable_set_visible(self,tmp_3);
  (((vtbl_entry*)(*(int *)(self_addr + 0x20)))[2].fn)
            (((vtbl_entry*)(*(int *)(self_addr + 0x20)))[2].adj + self_addr);
  if (frame_.rect_arr[0] == 0) {
    (((vtbl_entry*)(*(int *)(self_addr + 0x20)))[3].fn)
              (frame_.rect_arr + 9,((vtbl_entry*)(*(int *)(self_addr + 0x20)))[3].adj + self_addr);
    tmp_8 = 0x10;
    do {
      tmp_2 = tmp_8 + -4;
      *(uint32_t *)((int)frame_.rect_arr + tmp_8 + 0x10) =
           *(uint32_t *)((int)frame_.rect_arr + tmp_8 + 0x20);
      tmp_8 = tmp_2;
    } while (tmp_2 != 0);
    rect_ptr = frame_.rect_arr + 5;
    if (*(char *)(self_addr + 0x18) == '\0') {
      tmp_8 = call_single_helper_1045c0f2(rect_ptr);
      tmp_10 = *(int *)(self_addr + 4);
      tmp_2 = call_single_helper_with_param_1045c10e((int)rect_ptr);
      tmp_8 = tmp_10 + tmp_8 + tmp_2 * (uint)*(ushort *)(self_addr + 0x14);
      frame_.stk_80 = 0;
      tmp_2 = increment_callee_result_1045c1de(rect_ptr);
      if (tmp_2 != 0) {
        do {
          tmp_2 = increment_callee_result_1045c1c4((int)(frame_.rect_arr + 5));
          tmp_4 = 0;
          if (tmp_2 != 0) {
            do {
              *(char *)(tmp_4 + tmp_8) = (char)((int)(uint)*(byte *)(tmp_4 + tmp_8) >> 1);
              tmp_4 = tmp_4 + 1;
              tmp_7 = increment_callee_result_1045c1c4((int)(frame_.rect_arr + 5));
            } while (tmp_4 < tmp_7);
          }
          tmp_8 = (uint)*(ushort *)(self_addr + 0x14) + tmp_8;
          frame_.stk_80 = frame_.stk_80 + 1;
          tmp_4 = increment_callee_result_1045c1de(frame_.rect_arr + 5);
        } while (frame_.stk_80 < tmp_4);
      }
    }
    else {
      tmp_4 = call_single_helper_1045c0f2(rect_ptr);
      tmp_8 = tmp_4 - (tmp_4 & 0xfffffff8);
      if (tmp_8 != 0) {
        forward_two_args_to_helper_1045c0e4(rect_ptr,tmp_4 - tmp_8);
        tmp_2 = read_field_at_offset_8_1045c1b4((int)rect_ptr);
        tmp_3 = call_helper_with_offset_pointer_1045c1ce((int)rect_ptr);
        obj_ptr = (void *)gui_size_new((GuiSize *)(void *)frame_.buf_38, tmp_2 + tmp_8, tmp_3);
        gui_bounds_set_extent((GuiBounds *)(void *)rect_ptr, (const GuiSize *)(const void *)obj_ptr);
        gui_size_delete((GuiSize *)(void *)frame_.buf_38, 2);
      }
      tmp_4 = read_field_at_offset_8_1045c1b4((int)rect_ptr);
      if (tmp_4 == (tmp_4 & 0xfffffff8)) {
        tmp_8 = read_field_at_offset_8_1045c1b4((int)rect_ptr);
      }
      else {
        tmp_8 = read_field_at_offset_8_1045c1b4((int)rect_ptr);
        tmp_4 = read_field_at_offset_8_1045c1b4((int)rect_ptr);
        tmp_8 = tmp_8 + 8 + ((tmp_4 & 0xfffffff8) - tmp_4);
      }
      tmp_3 = call_helper_with_offset_pointer_1045c1ce((int)rect_ptr);
      obj_ptr = (void *)gui_size_new((GuiSize *)(void *)frame_.buf_30, tmp_8, tmp_3);
      gui_bounds_set_extent((GuiBounds *)(void *)rect_ptr, (const GuiSize *)(const void *)obj_ptr);
      gui_size_delete((GuiSize *)(void *)frame_.buf_30, 2);
      w_val = *(ushort *)(self_addr + 0x14);
      tmp_11 = rt_abs_uint32(*(uint16_t *)(self_addr + 0x16));
      d_tmp = (uint64_t)multiply_two_floats((uint)((ulonglong)tmp_11 >> 0x20),(uint)tmp_11,0x3ff80000,0);
      tmp_8 = normalize_fixed_point_value_105448ac((uint)(d_tmp >> 32),(uint)d_tmp);
      tmp_9 = *(int *)(self_addr + 4);
      tmp_2 = call_single_helper_1045c0f2(rect_ptr);
      tmp_10 = call_single_helper_with_param_1045c10e((int)rect_ptr);
      tmp_2 = (uint)w_val * tmp_8 + tmp_9 + tmp_2 / 2 +
              tmp_10 * ((int)(uint)*(ushort *)(self_addr + 0x14) >> 1);
      frame_.stk_84 = 0;
      tmp_8 = increment_callee_result_1045c1de(rect_ptr);
      if (tmp_8 != 0) {
        do {
          tmp_4 = increment_callee_result_1045c1c4((int)(frame_.rect_arr + 5));
          tmp_7 = 0;
          if (tmp_4 >> 3 != 0) {
            tmp_8 = 0;
            do {
              *(uint *)(tmp_8 + tmp_2) = *(uint *)(tmp_8 + tmp_2) & 0x44444444;
              tmp_7 = tmp_7 + 1;
              tmp_4 = increment_callee_result_1045c1c4((int)(frame_.rect_arr + 5));
              tmp_8 = tmp_8 + 4;
            } while (tmp_7 < tmp_4 >> 3);
          }
          tmp_2 = ((int)(uint)*(ushort *)(self_addr + 0x14) >> 3) * 4 + tmp_2;
          frame_.stk_84 = frame_.stk_84 + 1;
          tmp_4 = increment_callee_result_1045c1de(frame_.rect_arr + 5);
        } while (frame_.stk_84 < tmp_4);
      }
    }
    gui_bounds_delete((GuiBounds *)(void *)(uintptr_t)(frame_.rect_arr + 5), 2);
  }
  if (*(char *)(self_addr + 0x19) != '\0') {
    (((vtbl_entry*)(*(int *)(self_addr + 0x20)))[3].fn)
              (frame_.buf_28,((vtbl_entry*)(*(int *)(self_addr + 0x20)))[3].adj + self_addr);
    tmp_4 = call_single_helper_1045c0f2(frame_.buf_28);
    tmp_8 = tmp_4 - (tmp_4 & 0xfffffff8);
    if (tmp_8 != 0) {
      forward_two_args_to_helper_1045c0e4(frame_.buf_28,tmp_4 - tmp_8);
      tmp_2 = read_field_at_offset_8_1045c1b4((int)frame_.buf_28);
      tmp_3 = call_helper_with_offset_pointer_1045c1ce((int)frame_.buf_28);
      obj_ptr = (void *)gui_size_new((GuiSize *)(void *)frame_.buf_18, tmp_2 + tmp_8, tmp_3);
      gui_bounds_set_extent((GuiBounds *)(void *)frame_.buf_28, (const GuiSize *)(const void *)obj_ptr);
      gui_size_delete((GuiSize *)(void *)frame_.buf_18, 2);
    }
    tmp_4 = read_field_at_offset_8_1045c1b4((int)frame_.buf_28);
    if (tmp_4 == (tmp_4 & 0xfffffff8)) {
      tmp_8 = read_field_at_offset_8_1045c1b4((int)frame_.buf_28);
    }
    else {
      tmp_8 = read_field_at_offset_8_1045c1b4((int)frame_.buf_28);
      tmp_4 = read_field_at_offset_8_1045c1b4((int)frame_.buf_28);
      tmp_8 = tmp_8 + 8 + ((tmp_4 & 0xfffffff8) - tmp_4);
    }
    tmp_3 = call_helper_with_offset_pointer_1045c1ce((int)frame_.buf_28);
    obj_ptr = (void *)gui_size_new((GuiSize *)(void *)frame_.buf_10, tmp_8, tmp_3);
    gui_bounds_set_extent((GuiBounds *)(void *)frame_.buf_28, (const GuiSize *)(const void *)obj_ptr);
    gui_size_delete((GuiSize *)(void *)frame_.buf_10, 2);
    w_val = *(ushort *)(self_addr + 0x14);
    tmp_11 = rt_abs_uint32(*(uint16_t *)(self_addr + 0x16));
    d_tmp = (uint64_t)multiply_two_floats((uint)((ulonglong)tmp_11 >> 0x20),(uint)tmp_11,0x3ff80000,0);
    tmp_8 = normalize_fixed_point_value_105448ac((uint)(d_tmp >> 32),(uint)d_tmp);
    tmp_9 = *(int *)(self_addr + 4);
    tmp_2 = call_single_helper_1045c0f2(frame_.buf_28);
    tmp_10 = call_single_helper_with_param_1045c10e((int)frame_.buf_28);
    tmp_2 = (uint)w_val * tmp_8 + tmp_9 + tmp_2 / 2 +
            tmp_10 * ((int)(uint)*(ushort *)(self_addr + 0x14) >> 1);
    frame_.stk_88 = 0;
    tmp_8 = increment_callee_result_1045c1de(frame_.buf_28);
    if (tmp_8 != 0) {
      do {
        tmp_4 = increment_callee_result_1045c1c4((int)frame_.buf_28);
        tmp_7 = 0;
        if (tmp_4 >> 3 != 0) {
          tmp_8 = 0;
          do {
            *(uint *)(tmp_8 + tmp_2) = *(uint *)(tmp_8 + tmp_2) | 0x11111111;
            tmp_7 = tmp_7 + 1;
            tmp_4 = increment_callee_result_1045c1c4((int)frame_.buf_28);
            tmp_8 = tmp_8 + 4;
          } while (tmp_7 < tmp_4 >> 3);
        }
        tmp_2 = ((int)(uint)*(ushort *)(self_addr + 0x14) >> 3) * 4 + tmp_2;
        frame_.stk_88 = frame_.stk_88 + 1;
        tmp_4 = increment_callee_result_1045c1de(frame_.buf_28);
      } while (frame_.stk_88 < tmp_4);
    }
    gui_bounds_delete((GuiBounds *)(void *)frame_.buf_28, 2);
  }
  return;
}

/* @k10d gui_drawable_stub_noop @ 0x1048cae6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 187_settings_manager (address-natural: after gui_drawable_draw_clipped 0x1048c506)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_drawable_stub_noop(void)
{
}

/* @k10d gui_drawable_bind_surface @ 0x1048caee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
void gui_drawable_bind_surface(GuiDrawable *self)

{
  int self_addr = (int)(uintptr_t)self;
  int surf_addr;
  uint32_t tmp_u32;
  int off;
  int next;
  struct {   /* stock frame layout: SP-0x18 .. SP-0x8 (0x10 bytes) */
    uint32_t sz_hdr;  /* +0x00 */
    uint32_t sz_words[3];  /* +0x04 */
  } _cfg_18;
  
  tmp_u32 = osd_tb_select_buffer((OsdTripleBuffer *)(void *)(*(uint32_t *)(self_addr + 0x1c)));
  *(uint32_t *)(self_addr + 4) = tmp_u32;
  *(uint32_t *)(self_addr + 8) = 0;
  *(uint32_t *)(self_addr + 0xc) = 0;
  *(uint32_t *)(self_addr + 0x10) = 0;
  surf_addr = *(int *)(self_addr + 0x1c);
  off = 8;
  do {
    next = off + -4;
    *(uint32_t *)((int)_cfg_18.sz_words + off) = *(uint32_t *)(next + surf_addr + 0x10);
    off = next;
  } while (next != 0);
  _cfg_18.sz_words[0] = *(uint32_t *)((int)_cfg_18.sz_words + 8);
  _cfg_18.sz_hdr = *(uint32_t *)((int)_cfg_18.sz_words + 4);
  tmp_u32 = gui_size_get_width((const GuiSize *)(const void *)&_cfg_18.sz_hdr);
  *(short *)(self_addr + 0x14) = (short)tmp_u32;
  gui_size_delete((GuiSize *)(void *)&_cfg_18.sz_hdr, 2);
  surf_addr = *(int *)(self_addr + 0x1c);
  off = 8;
  do {
    next = off + -4;
    *(uint32_t *)((int)_cfg_18.sz_words + off) = *(uint32_t *)(next + surf_addr + 0x10);
    off = next;
  } while (next != 0);
  _cfg_18.sz_words[0] = *(uint32_t *)((int)_cfg_18.sz_words + 8);
  _cfg_18.sz_hdr = *(uint32_t *)((int)_cfg_18.sz_words + 4);
  tmp_u32 = gui_size_get_height((const GuiSize *)(const void *)&_cfg_18.sz_hdr);
  *(short *)(self_addr + 0x16) = (short)tmp_u32;
  gui_size_delete((GuiSize *)(void *)&_cfg_18.sz_hdr, 2);
  off = *(int *)(*(int *)(self_addr + 0x1c) + 0x18);
  tmp_u32 = (((vtbl_entry*)(off))[4].fn)(*(int *)(self_addr + 0x1c) + (int)((vtbl_entry*)(off))[4].adj);
  gui_drawable_set_visible(self,tmp_u32);
  (((vtbl_entry*)(*(int *)(self_addr + 0x20)))[2].fn)
            (((vtbl_entry*)(*(int *)(self_addr + 0x20)))[2].adj + self_addr);
  return;
}

/* @k10d gui_drawable_get_pos @ 0x1048cbd4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 187_settings_manager (address-natural: after gui_drawable_bind_surface 0x1048caee)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_drawable_get_pos(int out_pair, GuiDrawable *self)

{
  ushort *pos_words = (ushort *)self;
  /* Cfront struct-return temporary at stock FP-0x20 (Ghidra: stack0xffffffe0); bytes 4..11 are used,
     and stock's overlap with element 0 of the array below is never read: a plain local is equivalent */
  uint32_t ret_tmp_[3];
  uint32_t *pair_ptr;
  int next;
  int off;
  uint32_t pair_buf [3];
  
  pair_ptr = pair_buf + 1;
  gui_point_new_default((GuiPoint *)(void *)pair_ptr);
  gui_point_set_x((GuiPoint *)(void *)pair_ptr, (uint)*pos_words);
  gui_point_set_y((GuiPoint *)(void *)pair_ptr, (uint)pos_words[1]);
  off = 8;
  do {
    next = off + -4;
    *(uint32_t *)((uint8_t *)ret_tmp_ + off) = *(uint32_t *)((int)pair_buf + off);
    off = next;
  } while (next != 0);
  gui_point_delete((GuiPoint *)(void *)pair_ptr, 2);
  off = 8;
  do {
    next = off + -4;
    *(uint32_t *)(next + out_pair) = *(uint32_t *)((uint8_t *)ret_tmp_ + off);
    off = next;
  } while (next != 0);
  return;
}

/* @k10d gui_drawable_set_pos @ 0x1048cc3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
void gui_drawable_set_pos(GuiDrawable *self, uint32_t *pos_pair)
{
  uint32_t pos_x = gui_point_get_x((const GuiPoint *)(const void *)pos_pair);
  uint32_t pos_y;

  self->x = (uint16_t)pos_x;
  pos_y = gui_point_get_y((const GuiPoint *)(const void *)pos_pair);
  self->y = (uint16_t)pos_y;
}

/* @k10d gui_drawable_set_geom @ 0x1048cc66
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 187_settings_manager (address-natural: after gui_drawable_set_pos 0x1048cc3e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void gui_drawable_set_geom(GuiDrawable *self, int geom_src, uint16_t x, uint16_t y,
                           uint8_t visible, uint8_t dirty)
{
  int off;
  int next;

  self->x = x;
  self->y = y;
  off = 0x14;
  do {
    next = off - 4;
    *(uint32_t *)((char *)self + off) = *(uint32_t *)(next + geom_src);
    off = next;
  } while (next != 0);
  self->alpha_en = visible;
  self->dirty = dirty;
}

/* @k10d gui_drawable_set_dirty @ 0x1048cc8c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
void gui_drawable_set_dirty(GuiDrawable *self, uint8_t dirty)
{
  self->dirty = dirty;
}

/* @k10d gui_drawable_set_surface @ 0x1048cc92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
void gui_drawable_set_surface(GuiDrawable *self, uint32_t surface)
{
  self->surface = (void *)(uintptr_t)surface;
}

/* @k10d gui_drawable_set_visible @ 0x1048cc98
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
void gui_drawable_set_visible(GuiDrawable *self, uint8_t visible)
{
  self->alpha_en = visible;
}
