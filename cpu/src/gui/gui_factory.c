/* ---------------------------------------------------------------------------
 * gui_factory.c — GuiComponentFactory singleton (0x1c bytes, 49 methods)
 *
 * Methods (in ROM address order):
 *   gui_factory_get_instance                 @ 0x10495746
 *   gui_factory_register_info_table          @ 0x1049577e
 *   gui_factory_create_component             @ 0x104957de
 *   gui_factory_build_bitmap_item            @ 0x10495b9c
 *   gui_factory_build_bitmap_leaf            @ 0x10495bb0
 *   gui_factory_build_icon_item              @ 0x10495bc4
 *   gui_factory_build_icon_leaf              @ 0x10495bd8
 *   gui_factory_build_box                    @ 0x10495bec
 *   gui_factory_build_rect                   @ 0x10495c06
 *   gui_factory_build_rounded_rect           @ 0x10495c2e
 *   gui_factory_build_frame_rect             @ 0x10495c5c
 *   gui_factory_build_numeric                @ 0x10495cf2
 *   gui_factory_build_progress_bar           @ 0x10495d1a
 *   gui_factory_build_overlay_leaf           @ 0x10495d48
 *   gui_factory_build_text_left              @ 0x10495d62
 *   gui_factory_build_text_centered          @ 0x10495d8a
 *   gui_factory_build_sprite_leaf            @ 0x10495db2
 *   gui_factory_new_container                @ 0x10495dc6
 *   gui_factory_build_popup                  @ 0x10495df2
 *   gui_factory_new_popup_with_preview       @ 0x10495e7c
 *   gui_factory_new_focus_container          @ 0x10495eda
 *   gui_factory_build_bitmap_focus_container @ 0x10495f06
 *   gui_factory_build_icon_focus_container   @ 0x10495f4e
 *   gui_factory_build_glyph_label            @ 0x10495f96
 *   gui_factory_build_custom_leaf            @ 0x1049600e
 *   gui_factory_new_decorator                @ 0x1049609e
 *   gui_factory_new_spacer                   @ 0x104960ca
 *   gui_factory_wrap_item                    @ 0x104960f6
 *   gui_factory_wrap_leaf                    @ 0x10496128
 *   gui_factory_wrap_numeric                 @ 0x1049615a
 *   gui_factory_wrap_progress_bar            @ 0x1049618c
 *   gui_factory_wrap_rect                    @ 0x104961be
 *   gui_factory_wrap_rounded_rect            @ 0x104961f0
 *   gui_factory_wrap_text                    @ 0x10496222
 *   gui_factory_wrap_overlay_leaf            @ 0x10496254
 *   gui_factory_wrap_box                     @ 0x10496286
 *   gui_factory_wrap_sprite_leaf             @ 0x104962b8
 *   gui_factory_new_bitmap_drawable          @ 0x104962ea
 *   gui_factory_new_icon_drawable            @ 0x1049635c
 *   gui_factory_new_rect_drawable            @ 0x104963cc
 *   gui_factory_new_rounded_rect_drawable    @ 0x1049645a
 *   gui_factory_new_numeric_drawable         @ 0x104964de
 *   gui_factory_new_progress_drawable        @ 0x1049655a
 *   gui_factory_new_box_drawable             @ 0x104965d4
 *   gui_factory_new_overlay_drawable         @ 0x10496644
 *   gui_factory_new_text_left_drawable       @ 0x104966a2
 *   gui_factory_new_text_centered_drawable   @ 0x1049671e
 *   gui_factory_new                          @ 0x1049679a
 *   gui_factory_delete                       @ 0x10496838
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "settings_init_241.h"
#include "settings_handle_mgr.h"
#include "ae_param_mgr.h"
#include "gui_bounds.h"
#include "gui_size.h"
#include "gui_point.h"
#include "gui_slider_bar_widget.h"
#include "gui_text_label_widget.h"
#include "gui_slider_bar.h"
#include "gui_text_label.h"
#include "gui_numeric_label.h"
#include "gui_yuv_bitmap.h"
#include "gui_bevel_rect.h"
#include "gui_rle_icon.h"
#include "gui_filled_rect.h"
#include "gui_drawable.h"
#include "gui_rect_frame.h"
#include "gui_text.h"
#include "gui_focus_container.h"
#include "gui_container.h"
#include "gui_box.h"
#include "gui_rect.h"
#include "gui_decorator.h"
#include "gui_leaf.h"
#include "gui_item.h"
#include "gui_factory.h"
#include "osd_surface_mgr.h"
#include "gui_component.h"
#include "gui_popup.h"
#include "gui_numeric.h"
#include "gui_rounded_rect.h"
#include "gui_glyph_text.h"
#include "console_uart.h"
#include "event_node_ops_b.h"

/* @k10d gui_factory_get_instance @ 0x10495746
 * name: verified (structural evidence: lazy one-time init at 0x80048fb0; returns 0x80048f94)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns the singleton GuiComponentFactory pointer, initializing it once on first call.
 * @end */
GuiComponentFactory *gui_factory_get_instance(void)
{
  /* Lazy one-time init: set flag, allocate 28-byte object, prepend to linked list */
  if (_DAT_80048fb0/*SDRAM*/ == 0) {
    _DAT_80048fb0/*SDRAM*/ = 1;
    gui_factory_new((GuiComponentFactory *)0x80048f94/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x80010508/*SDRAM*/);
  }
  return (GuiComponentFactory *)0x80048f94/*SDRAM*/;
}

/* @k10d gui_factory_register_info_table @ 0x1049577e
 * name: verified (structural evidence: iterates info_tables vector; console_printf on high-16-bit match)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Registers a GuiInformationTable with the factory: checks for duplicate offset (high 16 bits),
 *   then forwards the struct and second field to the linked list.
 * @end */
void gui_factory_register_info_table(GuiComponentFactory *self, uint *table_id, void *arg3, void *arg4)
{
  uint *table_ptr;
  void **iter;
  uint *local_table;

  iter = self->info_tables.begin;
  table_ptr = table_id;
  if (iter != self->info_tables.end) {
    do {
      if ((*(uint *)*iter & 0xffff0000) == (*table_id & 0xffff0000)) {
        console_printf(&DAT_105b50e0/*ROM*/, table_ptr, arg3, arg4);
      }
      iter = iter + 1;
    } while (iter != self->info_tables.end);
  }
  local_table = table_id;
  ptr_vec_push_back(&self->info_tables, &local_table);
}

/* @k10d gui_factory_create_component @ 0x104957de
 * name: verified (structural evidence: large switch on type_id; per-type ctor dispatch; gui_component_set_id)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Selects and invokes a type-specific constructor based on a descriptor field to build a
 *   GUI component. Iterates the info table to find a matching entry, then dispatches to one
 *   of ~24 per-type builders (icon/rect/rounded_rect/frame_rect/bitmap/progress_bar/numeric/
 *   overlay/text_left/text_centered/box/popup/focus_container/glyph_label/container/decorator/
 *   spacer/sprite/custom_leaf).
 * @end */

void * gui_factory_create_component(GuiComponentFactory *self, void *type_tag, void *arg_c, void *arg_d)
{
  uint *entry;
  int off;
  int count;
  uint32_t ctor_ret;
  uint type_id;
  void *tmp_a;
  void *tmp_b;
  void *tmp_c;
  int *obj_fields_plus1;
  int off2;
  int *local_base;
  int sub_ret;
  void *result;
  uint8_t local_buf [8];
  int obj_fields [10];
  uint32_t scratch_buf[2];
  uint32_t pair_buf [2];
  uint32_t pair_lo[2];
  uint32_t copy_dst [5];
  int desc_w2;
  int desc_w1;

  local_base = (int *)local_buf;
  desc_w2 = (int)(uintptr_t)self->info_tables.end;
  obj_fields[0] = desc_w2;
  desc_w1 = (int)(uintptr_t)self->info_tables.begin;
  tmp_c = type_tag;
  tmp_b = arg_c;
  tmp_a = arg_d;
  entry = (uint *)0x0;
  if (desc_w2 != desc_w1) {
    local_base = (int *)local_buf;
    do {
      sub_ret = (int)(uintptr_t)ptr_vec_riter_deref((PtrVecRevIter *)obj_fields);
      entry = *(int **)(uintptr_t)sub_ret;
      if ((*entry & 0xffff0000) == ((uint)type_tag & 0xffff0000)) break;
      tmp_b = (void *)0x0;
      ptr_vec_riter_post_inc((PtrVecRevIter *)scratch_buf, (PtrVecRevIter *)obj_fields);
      desc_w1 = (int)(uintptr_t)self->info_tables.begin;
      entry = (uint *)0x0;
    } while (obj_fields[0] != desc_w1);
  }
  count = 0;
  if (entry == (uint *)0x0) {
    return (void *)0;
  }
  if (*entry != 0) {
    off = 0;
    do {
      if (type_tag == *(void **)((int)entry + off)) break;
      off = off + 0x14;
      count = count + 1;
    } while (*(int *)((int)entry + off) != 0);
  }
  if (entry[count * 5] == 0) {
    console_printf(&DAT_105b511c/*ROM*/,tmp_c,tmp_b,tmp_a);
  }
  obj_fields_plus1 = obj_fields + 1;
  *local_base = 0;
  tmp_c = (void *)0x0;
  tmp_b = (void *)0x0;
  gui_bounds_new_ltrb((GuiBounds *)(void *)obj_fields_plus1, 0, 0, 0, *local_base);
  result = (void *)0;
  off = 0x14;
  do {
    off2 = off + -4;
    *(uint32_t *)((int)obj_fields + off + 0x10) =
         *(uint32_t *)(off2 + (int)(entry + count * 5));
    off = off2;
  } while (off2 != 0);
  switch(obj_fields[6]) {
  case 1:
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    ctor_ret = gui_factory_build_icon_leaf(self,type_id,arg_c,arg_d);
    result = (void *)ctor_ret;
    break;
  case 2:
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    ctor_ret = gui_factory_build_icon_item(self,type_id,arg_c,arg_d);
    result = (void *)ctor_ret;
    break;
  case 3:
    *(ushort *)((int)local_base + 2) = (*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 6) = (*((ushort *)&obj_fields[9] + 1));
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    ctor_ret = gui_factory_build_rect(self,type_id,(uint32_t)arg_c,(uint32_t)arg_d,
                                               (*(ushort *)&obj_fields[9]),(*((ushort *)&obj_fields[9] + 1)));
    result = (void *)ctor_ret;
    break;
  case 4:
    *(ushort *)((int)local_base + 2) = (*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 6) = (*((ushort *)&obj_fields[9] + 1));
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    ctor_ret = gui_factory_build_rounded_rect(self,type_id,(uint32_t)arg_c,(uint32_t)arg_d,(ushort)((*(ushort *)&obj_fields[9])),(ushort)((*((ushort *)&obj_fields[9] + 1))));
    result = (void *)ctor_ret;
    break;
  case 5:
    tmp_c = (void *)(uint)(*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 2) = (*((ushort *)&obj_fields[9] + 1));
    count = gui_factory_build_frame_rect(self,arg_c,arg_d,tmp_c,*(ushort *)((int)local_base + 2));
    result = (void *)count;
    arg_c = arg_d;
    arg_d = tmp_c;
    break;
  case 6:
    ctor_ret = gui_factory_build_bitmap_leaf(self,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    break;
  case 7:
    ctor_ret = gui_factory_build_bitmap_item(self,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    break;
  case 8:
    *(ushort *)((int)local_base + 2) = (*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 6) = (*((ushort *)&obj_fields[9] + 1));
    ctor_ret = gui_factory_build_progress_bar(self,(uint16_t)((*(uint32_t *)&obj_fields[7]) & 0xffff),(uint32_t)arg_c,(uint32_t)arg_d,(ushort)((*(ushort *)&obj_fields[9])),(ushort)((*((ushort *)&obj_fields[9] + 1))));
    result = (void *)ctor_ret;
    break;
  case 9:
    *(uint8_t *)((int)local_base + 3) = 5;
    *(uint8_t *)((int)local_base + 7) = 1;
    ctor_ret = gui_factory_build_numeric(self,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d,(uint8_t)(5),(uint8_t)(1));
    result = (void *)ctor_ret;
    break;
  case 10:
    ctor_ret = gui_factory_build_overlay_leaf(self,(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    arg_c = arg_d;
    arg_d = tmp_b;
    break;
  case 0xb:
    *(short *)((int)local_base + 2) = (short)(intptr_t)arg_d;
    tmp_c = (void *)0x7;
    arg_d = arg_c;
    ctor_ret = gui_factory_build_text_left(self,(*(uint32_t *)&obj_fields[7]),0x7,(uint32_t)(arg_c),*(short *)((int)local_base + 2));
    result = (void *)ctor_ret;
    arg_c = tmp_c;
    break;
  case 0xc:
    *(short *)((int)local_base + 2) = (short)(intptr_t)arg_d;
    tmp_c = (void *)0x7;
    arg_d = arg_c;
    ctor_ret = gui_factory_build_text_centered(self,(*(uint32_t *)&obj_fields[7]),0x7,(uint32_t)(arg_c),*(short *)((int)local_base + 2));
    result = (void *)ctor_ret;
    arg_c = tmp_c;
    break;
  case 0xd:
    ctor_ret = gui_factory_build_box(self,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    break;
  case 0xe:
    tmp_c = (void *)gui_point_new((GuiPoint *)(void *)pair_buf, (uint32_t)(arg_c), (uint32_t)(arg_d));
    gui_bounds_set_origin((GuiBounds *)(void *)obj_fields_plus1, (const GuiPoint *)(const void *)tmp_c);
    gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
    arg_c = (void *)(uint)(*((ushort *)&obj_fields[9] + 1));
    tmp_c = (void *)gui_size_new((GuiSize *)(void *)pair_lo, (uint32_t)((uint)(*(ushort *)&obj_fields[9])), (uint32_t)(arg_c));
    gui_bounds_set_size((GuiBounds *)(void *)obj_fields_plus1, (const GuiSize *)(const void *)tmp_c);
    gui_size_delete((GuiSize *)(void *)pair_lo, 2);
    count = 0x10;
    do {
      off = count + -4;
      *(uint32_t *)((int)copy_dst + count) = *(uint32_t *)((int)obj_fields + count);
      count = off;
    } while (off != 0);
    ctor_ret = gui_factory_build_popup(self,copy_dst + 1);
    gui_bounds_delete((GuiBounds *)(void *)(uintptr_t)(copy_dst + 1), 2);
    result = (void *)ctor_ret;
    arg_d = tmp_b;
    break;
  case 0xf:
    count = gui_factory_build_bitmap_focus_container(self,(int)(*(byte **)&obj_fields[7]),arg_c,arg_d);
    result = (void *)count;
    break;
  case 0x10:
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    count = gui_factory_build_icon_focus_container(self,type_id,arg_c,arg_d);
    result = (void *)count;
    break;
  case 0x11:
    result = (void *)(gui_factory_new_focus_container(self));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x12:
    count = gui_factory_build_glyph_label(self,(*(byte **)&obj_fields[7]),arg_c,arg_d);
    result = (void *)count;
    break;
  case 0x13:
    result = (void *)(gui_factory_new_container(self));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x14:
    result = (void *)(gui_factory_new_decorator(self));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x15:
    result = (void *)(gui_factory_new_spacer(self));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x16:
    ctor_ret = gui_factory_build_sprite_leaf(self,(int)((*(byte **)&obj_fields[7])),(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    break;
  case 0x17:
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    count = gui_factory_build_custom_leaf(self,type_id,arg_c,arg_d);
    result = (void *)count;
    break;
  default:
    arg_c = tmp_c;
    arg_d = tmp_b;
  }
  tmp_c = result;
  if (tmp_c == 0) {
    console_printf(&DAT_105b5158/*ROM*/,result,arg_c,arg_d);
  }
  gui_component_set_id((GuiComponent *)(void *)tmp_c, obj_fields[5]);
  if ((obj_fields[8] == 2) || (obj_fields[6] == 5)) {
    gui_comp_vcall1((GuiComponent *)(void *)tmp_c, 27, *(uint32_t *)(self->osd_ctx + 4));
  }
  else {
    gui_comp_vcall1((GuiComponent *)(void *)tmp_c, 27, *(uint32_t *)(uintptr_t)self->osd_ctx);
  }
  gui_bounds_delete((GuiBounds *)(void *)obj_fields_plus1, 2);
  return tmp_c;
}

/* @k10d gui_factory_build_bitmap_item @ 0x10495b9c
 * name: verified (structural evidence: two-step wrapper: new_bitmap_drawable -> wrap_item)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a bitmap item component: creates the drawable, then wraps it in a GuiItem.
 * @end */
int gui_factory_build_bitmap_item(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_bitmap_drawable(self, r5_in, r6_in, r7_in);
  drawable_ret = gui_factory_wrap_item(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_bitmap_leaf @ 0x10495bb0
 * name: verified (structural evidence: two-step wrapper: new_bitmap_drawable -> wrap_leaf)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a bitmap leaf component: creates the drawable, then wraps it in a GuiLeaf.
 * @end */
int gui_factory_build_bitmap_leaf(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_bitmap_drawable(self, r5_in, r6_in, r7_in);
  drawable_ret = gui_factory_wrap_leaf(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_icon_item @ 0x10495bc4
 * name: verified (structural evidence: two-step wrapper: new_icon_drawable -> wrap_item)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds an icon item component: creates the drawable, then wraps it in a GuiItem.
 * @end */
int gui_factory_build_icon_item(GuiComponentFactory *self, int r5_in, void *arg3, void *arg4)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_icon_drawable(self, r5_in, arg3, arg4);
  drawable_ret = gui_factory_wrap_item(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_icon_leaf @ 0x10495bd8
 * name: verified (structural evidence: two-step wrapper: new_icon_drawable -> wrap_leaf)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds an icon leaf component: creates the drawable, then wraps it in a GuiLeaf.
 * @end */
int gui_factory_build_icon_leaf(GuiComponentFactory *self, int r5_in, void *arg3, void *arg4)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_icon_drawable(self, r5_in, arg3, arg4);
  drawable_ret = gui_factory_wrap_leaf(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_box @ 0x10495bec
 * name: verified (structural evidence: two-step wrapper: new_box_drawable -> wrap_box)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a box component: creates the drawable, then wraps it in a GuiBox.
 * @end */
int gui_factory_build_box(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_box_drawable(self, r5_in, r6_in, r7_in);
  drawable_ret = gui_factory_wrap_box(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_rect @ 0x10495c06
 * name: verified (structural evidence: two-step wrapper: new_rect_drawable -> wrap_rect)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a rect component: creates the drawable, then wraps it in a GuiRect.
 * @end */
int gui_factory_build_rect(GuiComponentFactory *self, uint32_t r5_in, uint32_t r6_in, uint32_t r7_in,
                           ushort width, ushort height)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_rect_drawable(self, r5_in, r6_in, r7_in, width, height);
  drawable_ret = gui_factory_wrap_rect(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_rounded_rect @ 0x10495c2e
 * name: verified (structural evidence: two-step wrapper: new_rounded_rect_drawable -> wrap_rounded_rect)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a rounded rect component: creates the drawable, then wraps it in a GuiRoundedRect.
 * @end */
int gui_factory_build_rounded_rect(GuiComponentFactory *self, uint32_t r5_in, uint32_t r6_in, uint32_t r7_in,
                                   ushort width, ushort height)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_rounded_rect_drawable(self, r5_in, r6_in, r7_in, width, height);
  drawable_ret = gui_factory_wrap_rounded_rect(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_frame_rect @ 0x10495c5c
 * name: verified (structural evidence: heap_alloc(0x10); cls_105d67fc_new; vt[2] with *(short*)(vt+0x10) adj; gui_rect_set_size)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a frame rect component: allocates a 16-byte object, constructs it, and
 *   initializes its drawable (slot 2 with non-standard adj) and size.
 * @end */
int gui_factory_build_frame_rect(GuiComponentFactory *self, void *pos_x, void *pos_y, void *width, ushort height)
{
  short adj_offset;
  cls_105d67fc *frame_obj;
  void *pair_result;
  void *drawable_vtbl;
  /* stock frame offsets 0x18..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_18[2];
    uint32_t auStack_10[2];
  } frame_;

  frame_obj = (cls_105d67fc *)heap_alloc((void *)0x10);
  if (frame_obj != (cls_105d67fc *)0x0) {
    cls_105d67fc_new(frame_obj);
    drawable_vtbl = (void *)(uintptr_t)(((GuiComponent *)(void *)frame_obj)->vtable);
    adj_offset = *(short *)((char *)drawable_vtbl + 0x10);
    pair_result = (void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_18, (uint32_t)(pos_x), (uint32_t)(pos_y));
    {
      vtbl_entry *vt = (vtbl_entry *)drawable_vtbl;
      vt[2].fn((int)frame_obj + (int)adj_offset, pair_result);
    }
    gui_point_delete((GuiPoint *)(void *)frame_.auStack_18, 2);
    pair_result = (void *)gui_size_new((GuiSize *)(void *)frame_.auStack_10, (uint32_t)(width), (uint32_t)((uint)height));
    gui_rect_set_size((GuiRect *)(void *)((frame_obj)), (uint32_t *)(pair_result));
    gui_size_delete((GuiSize *)(void *)frame_.auStack_10, 2);
  }
  return (int)frame_obj;
}

/* @k10d gui_factory_build_numeric @ 0x10495cf2
 * name: verified (structural evidence: two-step wrapper: new_numeric_drawable -> wrap_numeric)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a numeric component: creates the drawable, then wraps it in a GuiNumeric.
 * @end */
int gui_factory_build_numeric(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in,
                              uint8_t min_digits, char max_digits)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_numeric_drawable(self, r5_in, r6_in, r7_in, min_digits, max_digits);
  drawable_ret = gui_factory_wrap_numeric(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_progress_bar @ 0x10495d1a
 * name: verified (structural evidence: two-step wrapper: new_progress_drawable -> wrap_progress_bar)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a progress bar component: creates the drawable, then wraps it in a GuiProgressBar.
 * @end */
int gui_factory_build_progress_bar(GuiComponentFactory *self, uint16_t r5_in, int r6_in, int r7_in,
                                   uint16_t width, uint16_t height)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_progress_drawable(self, r5_in, r6_in, r7_in, width, height);
  drawable_ret = gui_factory_wrap_progress_bar(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_overlay_leaf @ 0x10495d48
 * name: verified (structural evidence: two-step wrapper: new_overlay_drawable -> wrap_overlay_leaf)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds an overlay leaf component: creates the drawable, then wraps it in a GuiOverlayLeaf.
 * @end */
int gui_factory_build_overlay_leaf(GuiComponentFactory *self, uint32_t r5_in, uint32_t r6_in)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_overlay_drawable(self, r5_in, r6_in);
  drawable_ret = gui_factory_wrap_overlay_leaf(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_text_left @ 0x10495d62
 * name: verified (structural evidence: two-step wrapper: new_text_left_drawable -> wrap_text)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a left-aligned text component: creates the drawable, then wraps it in a GuiText.
 * @end */
int gui_factory_build_text_left(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in, ushort style)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_text_left_drawable(self, r5_in, r6_in, r7_in, style);
  drawable_ret = gui_factory_wrap_text(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_text_centered @ 0x10495d8a
 * name: verified (structural evidence: two-step wrapper: new_text_centered_drawable -> wrap_text)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a centered text component: creates the drawable, then wraps it in a GuiText.
 * @end */
int gui_factory_build_text_centered(GuiComponentFactory *self, int r5_in, uint32_t r6_in, uint32_t r7_in, ushort style)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_text_centered_drawable(self, r5_in, r6_in, r7_in, style);
  drawable_ret = gui_factory_wrap_text(self, drawable_ret);
  return drawable_ret;
}

/* @k10d gui_factory_build_sprite_leaf @ 0x10495db2
 * name: verified (structural evidence: two-step wrapper: new_bitmap_drawable -> wrap_sprite_leaf)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a sprite leaf component: creates the drawable, then wraps it in a GuiSpriteLeaf.
 * @end */
/* r5..r7 are the caller's arguments, forwarded to the first helper (qemu FRN_ARITY: arity 4). */
int gui_factory_build_sprite_leaf(GuiComponentFactory *self, int sprite_id, uint32_t arg3, uint32_t arg4)
{
  int drawable_ret;

  drawable_ret = gui_factory_new_bitmap_drawable(self, sprite_id, arg3, arg4);
  return gui_factory_wrap_sprite_leaf(self, drawable_ret);
}

/* @k10d gui_factory_new_container @ 0x10495dc6
 * name: verified (structural evidence: heap_alloc(0x68); gui_container_new)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a GuiContainer (0x68 bytes).
 * @end */
cls_105b44b4 * gui_factory_new_container(GuiComponentFactory *self)
{
  cls_105b44b4 *obj_ptr;

  obj_ptr = (cls_105b44b4 *)heap_alloc((void *)0x68);
  if (obj_ptr == (cls_105b44b4 *)0x0) {
    obj_ptr = (cls_105b44b4 *)0x0;
  }
  else {
    gui_container_new((GuiContainer *)(void *)obj_ptr);
  }
  return obj_ptr;
}

/* @k10d gui_factory_build_popup @ 0x10495df2
 * name: verified (structural evidence: copies 16B rect; gui_factory_new_popup_with_preview)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a popup component: copies the 16-byte bounding rect, then constructs the
 *   popup with preview.
 * @end */
int gui_factory_build_popup(GuiComponentFactory *self, void *rect_src)
{
  int popup_ret;
  int copy_idx;
  uint32_t rect_copy[4];         /* stock SP-0x28: the 16-byte copy of rect_src */
  uint32_t pair_18 [2];            /* stock SP-0x18..SP-0x10: copy of pair_10 */
  uint32_t pair_10 [2];            /* stock SP-0x10..SP-0x8 */

  gui_point_new_default((GuiPoint *)(void *)pair_10);
  gui_point_set((GuiPoint *)(void *)pair_10, 0, 0);
  for (copy_idx = 3; copy_idx >= 0; copy_idx--) {
    rect_copy[copy_idx] = ((uint32_t *)rect_src)[copy_idx];
  }
  pair_18[1] = pair_10[1];
  pair_18[0] = pair_10[0];
  popup_ret = gui_factory_new_popup_with_preview(self, rect_copy, 0, pair_18);
  gui_point_delete((GuiPoint *)(void *)pair_18, 2);
  gui_bounds_delete((GuiBounds *)(void *)rect_copy, 2);
  gui_point_delete((GuiPoint *)(void *)pair_10, 2);
  return popup_ret;
}

/* @k10d gui_factory_new_popup_with_preview @ 0x10495e7c
 * name: verified (structural evidence: copies 16B rect + 8B preview; gui_popup_new)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Constructs a GuiPopupWindow with preview: copies the bounding rect and preview
 *   position, then calls the popup constructor.
 * @end */
int gui_factory_new_popup_with_preview(GuiComponentFactory *self, void *rect_src, uint32_t flags, void *preview_src)
{
  struct {   /* the stock frame: SP-0x24 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[4];
    uint32_t auStack_20[6];
    uint8_t _pad_1c[8];
  } _frm;
  int popup_ret;
  int copy_idx;

  copy_idx = 0x10;
  do {
    int next_idx = copy_idx + -4;
    *(uint32_t *)(((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0x0)) + 0x0) + copy_idx) = *(uint32_t *)(next_idx + (int)rect_src);
    copy_idx = next_idx;
  } while (copy_idx != 0);
  copy_idx = 8;
  do {
    int next_idx = copy_idx + -4;
    *(uint32_t *)((int)_frm.auStack_20 + copy_idx + 0xc) = *(uint32_t *)(next_idx + (int)preview_src);
    copy_idx = next_idx;
  } while (copy_idx != 0);
  popup_ret = (int)(uintptr_t)gui_popup_new((GuiPopupWindow *)0x0, _frm.auStack_20, (uint8_t)flags, _frm.auStack_20 + 4);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(_frm.auStack_20 + 4), 2);
  gui_bounds_delete((GuiBounds *)(void *)_frm.auStack_20, 2);
  return popup_ret;
}

/* @k10d gui_factory_new_focus_container @ 0x10495eda
 * name: verified (structural evidence: heap_alloc(0x68); gui_focus_container_new)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a GuiFocusContainer (0x68 bytes).
 * @end */
cls_105b47b4 * gui_factory_new_focus_container(GuiComponentFactory *self)
{
  cls_105b47b4 *obj_ptr;

  obj_ptr = (cls_105b47b4 *)heap_alloc((void *)0x68);
  if (obj_ptr == (cls_105b47b4 *)0x0) {
    obj_ptr = (cls_105b47b4 *)0x0;
  }
  else {
    gui_focus_container_new((GuiFocusContainer *)(void *)obj_ptr);
  }
  return obj_ptr;
}

/* @k10d gui_factory_build_bitmap_focus_container @ 0x10495f06
 * name: verified (structural evidence: new_bitmap_drawable; heap_alloc(0x68); gui_focus_container_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a bitmap focus container: creates the drawable, allocates and constructs a
 *   GuiFocusContainer, then attaches the drawable via vtable slot 16.
 * @end */
int gui_factory_build_bitmap_focus_container(GuiComponentFactory *self, int r5_in, void *arg3, void *arg4)
{
  int drawable_ret;
  cls_105b47b4 *obj_ptr;

  drawable_ret = gui_factory_new_bitmap_drawable(self, r5_in, (uint32_t)(arg3), (uint32_t)(arg4));
  obj_ptr = (cls_105b47b4 *)heap_alloc((void *)0x68);
  if (obj_ptr != (cls_105b47b4 *)0x0) {
    gui_focus_container_new((GuiFocusContainer *)(void *)obj_ptr);
    gui_comp_vcall2((GuiComponent *)(void *)obj_ptr, 16, drawable_ret, 0);
  }
  return (int)obj_ptr;
}

/* @k10d gui_factory_build_icon_focus_container @ 0x10495f4e
 * name: verified (structural evidence: new_icon_drawable; heap_alloc(0x68); gui_focus_container_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds an icon focus container: creates the drawable, allocates and constructs a
 *   GuiFocusContainer, then attaches the drawable via vtable slot 16.
 * @end */
int gui_factory_build_icon_focus_container(GuiComponentFactory *self, int r5_in, void *arg3, void *arg4)
{
  int drawable_ret;
  cls_105b47b4 *obj_ptr;

  drawable_ret = gui_factory_new_icon_drawable(self, r5_in, arg3, arg4);
  obj_ptr = (cls_105b47b4 *)heap_alloc((void *)0x68);
  if (obj_ptr != (cls_105b47b4 *)0x0) {
    gui_focus_container_new((GuiFocusContainer *)(void *)obj_ptr);
    gui_comp_vcall2((GuiComponent *)(void *)obj_ptr, 16, drawable_ret, 0);
  }
  return (int)obj_ptr;
}

/* @k10d gui_factory_build_glyph_label @ 0x10495f96
 * name: verified (structural evidence: heap_alloc(0x40); gui_glyph_text_new; vt[2] with *(short*)(vt+0x10) adj; gui_glyph_text_draw)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a glyph label component: allocates a 0x40-byte object, constructs it, and
 *   initializes its drawable (slot 2 with non-standard adj) and string content.
 * @end */
int gui_factory_build_glyph_label(GuiComponentFactory *self, byte *glyph_string, void *pos_x, void *pos_y)
{
  short adj_offset;
  cls_105b43cc *label_obj;
  void *pair_result;
  void *drawable_vtbl;
  uint32_t pair_buf[2];

  label_obj = (cls_105b43cc *)heap_alloc((void *)0x40);
  if (label_obj != (cls_105b43cc *)0x0) {
    gui_glyph_text_new((GuiGlyphText *)label_obj);
    drawable_vtbl = (void *)(uintptr_t)(((GuiComponent *)(void *)label_obj)->vtable);
    adj_offset = *(short *)((char*)drawable_vtbl + 0x10);
    pair_result = (void *)gui_point_new((GuiPoint *)(void *)pair_buf, (uint32_t)(pos_x), (uint32_t)(pos_y));
    {
      vtbl_entry *vt = (vtbl_entry *)drawable_vtbl;
      vt[2].fn((int)label_obj + (int)adj_offset, pair_result);
    }
    gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
    gui_glyph_text_draw((GuiGlyphText *)label_obj, glyph_string);
  }
  return (int)label_obj;
}

/* @k10d gui_factory_build_custom_leaf @ 0x1049600e
 * name: verified (structural evidence: heap_alloc(0x48); cls_105c136c_new; vt[2] with *(short*)(vt+0x10) adj)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Builds a custom leaf component: allocates a 0x48-byte object, constructs it, and
 *   initializes its drawable (slot 2 with non-standard adj) and three fields.
 * @end */
int gui_factory_build_custom_leaf(GuiComponentFactory *self, uint32_t field_val, void *pos_x, void *pos_y)
{
  short adj_offset;
  cls_105c136c *leaf_obj;
  void *pair_result;
  void *drawable_vtbl;
  uint32_t pair_buf[2];

  leaf_obj = (cls_105c136c *)heap_alloc((void *)0x48);
  if (leaf_obj != (cls_105c136c *)0x0) {
    cls_105c136c_new(leaf_obj);
    drawable_vtbl = (void *)(uintptr_t)(((GuiComponent *)(void *)leaf_obj)->vtable);
    adj_offset = *(short *)((char*)drawable_vtbl + 0x10);
    pair_result = (void *)gui_point_new((GuiPoint *)(void *)pair_buf, (uint32_t)(pos_x), (uint32_t)(pos_y));
    {
      vtbl_entry *vt = (vtbl_entry *)drawable_vtbl;
      vt[2].fn((int)leaf_obj + (int)adj_offset, pair_result);
    }
    gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
    init_struct_and_set_flag((int)(leaf_obj), (uint16_t)(field_val));
    set_flag_and_call_helper_104e7640((int)(leaf_obj), (uint16_t)(0));
    invoke_virtual_slot_23((int)(leaf_obj), (uint32_t)(8));
  }
  return (int)leaf_obj;
}

/* @k10d gui_factory_new_decorator @ 0x1049609e
 * name: verified (structural evidence: heap_alloc(0x4c); gui_decorator_new)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a GuiDecoratorItem (0x4c bytes).
 * @end */
cls_105b4ad4 * gui_factory_new_decorator(GuiComponentFactory *self)
{
  cls_105b4ad4 *obj_ptr;

  obj_ptr = (cls_105b4ad4 *)heap_alloc((void *)0x4c);
  if (obj_ptr == (cls_105b4ad4 *)0x0) {
    obj_ptr = (cls_105b4ad4 *)0x0;
  }
  else {
    gui_decorator_new((GuiDecoratorItem *)(void *)(obj_ptr));
  }
  return obj_ptr;
}

/* @k10d gui_factory_new_spacer @ 0x104960ca
 * name: verified (structural evidence: heap_alloc(0x14); cls_1061e4c0_new)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a spacer component (0x14 bytes).
 * @end */
GuiSpacerProxy * gui_factory_new_spacer(GuiComponentFactory *self)
{
  GuiSpacerProxy *obj_ptr;

  obj_ptr = (GuiSpacerProxy *)heap_alloc((void *)sizeof(GuiSpacerProxy));
  if (obj_ptr == (GuiSpacerProxy *)0) {
    obj_ptr = (GuiSpacerProxy *)0;
  }
  else {
    gui_spacer_proxy_new(obj_ptr);
  }
  return obj_ptr;
}

/* @k10d gui_factory_wrap_item @ 0x104960f6
 * name: verified (structural evidence: gui_item_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiItem: allocates the item, then attaches the drawable via
 *   vtable slot 16.
 * @end */
int gui_factory_wrap_item(GuiComponentFactory *self, uint32_t drawable_ptr)
{
  int item_obj;

  item_obj = (int)(uintptr_t)gui_item_new((GuiItem *)0);
  gui_comp_vcall2((GuiComponent *)(void *)item_obj, 16, (int)drawable_ptr, 0);
  return item_obj;
}

/* @k10d gui_factory_wrap_leaf @ 0x10496128
 * name: verified (structural evidence: gui_leaf_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiLeaf: allocates the leaf, then attaches the drawable via
 *   vtable slot 16.
 * @end */
int gui_factory_wrap_leaf(GuiComponentFactory *self, uint32_t drawable_ptr)
{
  int leaf_obj;

  leaf_obj = (int)(uintptr_t)gui_leaf_new((GuiLeaf *)0);
  gui_comp_vcall2((GuiComponent *)(void *)leaf_obj, 16, (int)drawable_ptr, 0);
  return leaf_obj;
}

/* @k10d gui_factory_wrap_numeric @ 0x1049615a
 * name: verified (structural evidence: gui_numeric_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiNumeric: allocates the numeric, then attaches the drawable via
 *   vtable slot 16.
 * @end */
int gui_factory_wrap_numeric(GuiComponentFactory *self, uint32_t drawable_ptr)
{
  int numeric_obj;

  numeric_obj = (uintptr_t)(gui_numeric_new((GuiNumeric *)0x0));
  gui_comp_vcall2((GuiComponent *)(void *)numeric_obj, 16, (int)drawable_ptr, 0);
  return numeric_obj;
}

/* @k10d gui_factory_wrap_progress_bar @ 0x1049618c
 * name: verified (structural evidence: cls_105b989c_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiProgressBar: allocates the progress bar, then attaches the
 *   drawable via vtable slot 16.
 * @end */
int gui_factory_wrap_progress_bar(GuiComponentFactory *self, uint32_t drawable_ptr)
{
  int progress_obj;

  progress_obj = cls_105b989c_new((cls_105b989c *)0x0);
  gui_comp_vcall2((GuiComponent *)(void *)progress_obj, 16, (int)drawable_ptr, 0);
  return progress_obj;
}

/* @k10d gui_factory_wrap_rect @ 0x104961be
 * name: verified (structural evidence: gui_rect_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiRect: allocates the rect, then attaches the drawable via
 *   vtable slot 16.
 * @end */
int gui_factory_wrap_rect(GuiComponentFactory *self, uint32_t drawable_ptr)
{
  int rect_obj;

  rect_obj = (int)(uintptr_t)gui_rect_new((GuiRect *)0);
  gui_comp_vcall2((GuiComponent *)(void *)rect_obj, 16, (int)drawable_ptr, 0);
  return rect_obj;
}

/* @k10d gui_factory_wrap_rounded_rect @ 0x104961f0
 * name: verified (structural evidence: gui_rounded_rect_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiRoundedRect: allocates the rounded rect, then attaches the
 *   drawable via vtable slot 16.
 * @end */
int gui_factory_wrap_rounded_rect(GuiComponentFactory *self, uint32_t drawable_ptr)
{
  int rounded_obj;

  rounded_obj = (uintptr_t)(gui_rounded_rect_new((GuiRoundedRect *)0x0));
  gui_comp_vcall2((GuiComponent *)(void *)rounded_obj, 16, (int)drawable_ptr, 0);
  return rounded_obj;
}

/* @k10d gui_factory_wrap_text @ 0x10496222
 * name: verified (structural evidence: gui_text_component_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiTextComponent: allocates the text component, then attaches the
 *   drawable via vtable slot 16.
 * @end */
int gui_factory_wrap_text(GuiComponentFactory *self, uint32_t drawable_ptr)
{
  int text_obj;

  text_obj = (int)(uintptr_t)gui_text_component_new(NULL);
  gui_comp_vcall2((GuiComponent *)(void *)text_obj, 16, (int)drawable_ptr, 0);
  return text_obj;
}

/* @k10d gui_factory_wrap_overlay_leaf @ 0x10496254
 * name: verified (structural evidence: cls_105b8bc4_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiOverlayLeaf: allocates the overlay leaf, then attaches the
 *   drawable via vtable slot 16.
 * @end */
int gui_factory_wrap_overlay_leaf(GuiComponentFactory *self, uint32_t drawable_ptr)
{
  int overlay_obj;

  overlay_obj = (uintptr_t)(gui_slider_bar_widget_new((GuiSliderBarWidget *)(uintptr_t)((cls_105b8bc4 *)0x0)));
  gui_comp_vcall2((GuiComponent *)(void *)overlay_obj, 16, (int)drawable_ptr, 0);
  return overlay_obj;
}

/* @k10d gui_factory_wrap_box @ 0x10496286
 * name: verified (structural evidence: gui_box_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiBox: allocates the box, then attaches the drawable via
 *   vtable slot 16.
 * @end */
int gui_factory_wrap_box(GuiComponentFactory *self, uint32_t drawable_ptr)
{
  int box_obj;

  box_obj = (int)(uintptr_t)gui_box_new((GuiBox *)0);
  gui_comp_vcall2((GuiComponent *)(void *)box_obj, 16, (int)drawable_ptr, 0);
  return box_obj;
}

/* @k10d gui_factory_wrap_sprite_leaf @ 0x104962b8
 * name: verified (structural evidence: cls_105b8a9c_new; vt[16])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Wraps a drawable in a GuiSpriteLeaf: allocates the sprite leaf, then attaches the
 *   drawable via vtable slot 16.
 * @end */
int gui_factory_wrap_sprite_leaf(GuiComponentFactory *self, uint32_t drawable_ptr)
{
  int sprite_obj;

  sprite_obj = (int)gui_text_label_widget_new((GuiTextLabelWidget *)(uintptr_t)((cls_105b8a9c *)0x0));
  gui_comp_vcall2((GuiComponent *)(void *)sprite_obj, 16, (int)drawable_ptr, 0);
  return sprite_obj;
}

/* @k10d gui_factory_new_bitmap_drawable @ 0x104962ea
 * name: verified (structural evidence: heap_alloc(0x34); gui_text_label_new; alloc_two_word_pair; copy_two_shorts; write_two_fields)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a bitmap drawable (0x34 bytes), initializing its dimensions
 *   and optional field.
 * @end */
int gui_factory_new_bitmap_drawable(GuiComponentFactory *self, int field_value, uint32_t pair_arg_lo, uint32_t pair_arg_hi)
{
  cls_105b3ee0 *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105b3ee0 *)heap_alloc((void *)0x34);
  if (obj == (cls_105b3ee0 *)0x0) {
    obj = (cls_105b3ee0 *)0x0;
  }
  else {
    gui_text_label_new((GuiTextLabel *)(uintptr_t)(obj));
  }
  pair_result = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)pair_buf, pair_arg_lo, pair_arg_hi));
  gui_drawable_set_pos((GuiDrawable *)(uintptr_t)((uint16_t *)(obj)), (uint32_t *)(pair_result));
  gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
  if (field_value != 0) {
    gui_text_label_set_text((GuiTextLabel *)(uintptr_t)(obj), field_value, 7);
  }
  return (int)obj;
}

/* @k10d gui_factory_new_icon_drawable @ 0x1049635c
 * name: verified (structural evidence: heap_alloc(0x28); gui_rle_icon_new; alloc_two_word_pair; copy_two_shorts; write_two_bytes)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs an icon drawable (0x28 bytes), initializing its dimensions
 *   and optional field.
 * @end */
int gui_factory_new_icon_drawable(GuiComponentFactory *self, int field_value, void *pos_x, void *pos_y)
{
  cls_105b3ea0 *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105b3ea0 *)heap_alloc((void *)0x28);
  if (obj == (cls_105b3ea0 *)0x0) {
    obj = (cls_105b3ea0 *)0x0;
  }
  else {
    gui_rle_icon_new((GuiRleIcon *)(uintptr_t)(obj));
  }
  pair_result = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)pair_buf, (uint32_t)(pos_x), (uint32_t)(pos_y)));
  gui_drawable_set_pos((GuiDrawable *)(uintptr_t)((uint16_t *)(obj)), (uint32_t *)(pair_result));
  gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
  if (field_value != 0) {
    gui_rle_icon_set_id((GuiRleIcon *)(uintptr_t)((int)obj), (short)field_value);
  }
  return (int)obj;
}

/* @k10d gui_factory_new_rect_drawable @ 0x104963cc
 * name: verified (structural evidence: heap_alloc(0x2c); gui_filled_rect_new; alloc_two_word_pair; copy_two_shorts; drawable vt[4])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a rect drawable (0x2c bytes), clamping dimensions to minimum
 *   2, and initializing its size via the drawable vtable.
 * @end */
int gui_factory_new_rect_drawable(GuiComponentFactory *self, uint32_t color, uint32_t pos_x, uint32_t pos_y,
                                  ushort width, ushort height)
{
  cls_105b3d9c *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  if (width < 2) {
    width = 2;
  }
  if (height < 2) {
    height = 2;
  }
  obj = (cls_105b3d9c *)heap_alloc((void *)0x2c);
  if (obj != (cls_105b3d9c *)0x0) {
    gui_filled_rect_new((GuiFilledRect *)(uintptr_t)(obj));
    pair_result = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)pair_buf, pos_x, pos_y));
    gui_drawable_set_pos((GuiDrawable *)(uintptr_t)((uint16_t *)(obj)), (uint32_t *)(pair_result));
    gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
    {
      vtbl_entry *vt = (vtbl_entry *)(uintptr_t)gui_drawable_vtable((void *)obj);
      vt[4].fn((int)obj + (int)vt[4].adj, width, height, color);
    }
  }
  return (int)obj;
}

/* @k10d gui_factory_new_rounded_rect_drawable @ 0x1049645a
 * name: verified (structural evidence: heap_alloc(0x2c); gui_bevel_rect_new; alloc_two_word_pair; copy_two_shorts; store_three_words)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a rounded rect drawable (0x2c bytes), clamping dimensions to
 *   minimum 8, and initializing its size and corner radius.
 * @end */
int gui_factory_new_rounded_rect_drawable(GuiComponentFactory *self, uint32_t color, uint32_t pos_x, uint32_t pos_y,
                                          ushort width, ushort height)
{
  cls_105b3e68 *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  if (width < 8) {
    width = 8;
  }
  if (height < 8) {
    height = 8;
  }
  obj = (cls_105b3e68 *)heap_alloc((void *)0x2c);
  if (obj == (cls_105b3e68 *)0x0) {
    obj = (cls_105b3e68 *)0x0;
  }
  else {
    gui_bevel_rect_new((GuiBevelRect *)(uintptr_t)(obj));
  }
  pair_result = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)pair_buf, pos_x, pos_y));
  gui_drawable_set_pos((GuiDrawable *)(uintptr_t)((uint16_t *)(obj)), (uint32_t *)(pair_result));
  gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
  gui_bevel_rect_set_rect((GuiBevelRect *)(uintptr_t)((int)(obj)), (uint16_t)(width), (uint16_t)(height), (uint16_t)(color));
  return (int)obj;
}

/* @k10d gui_factory_new_numeric_drawable @ 0x104964de
 * name: verified (structural evidence: heap_alloc(0x30); gui_numeric_label_new; alloc_two_word_pair; copy_two_shorts; gui_numeric_label_set_value)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a numeric drawable (0x30 bytes), initializing its dimensions
 *   and optional format fields.
 * @end */
int gui_factory_new_numeric_drawable(GuiComponentFactory *self, int format_ptr, uint32_t pos_x, uint32_t pos_y,
                                     uint8_t min_digits, char max_digits)
{
  cls_105b3f00 *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105b3f00 *)heap_alloc((void *)0x30);
  if (obj == (cls_105b3f00 *)0x0) {
    obj = (cls_105b3f00 *)0x0;
  }
  else {
    gui_numeric_label_new((GuiNumericLabel *)(uintptr_t)(obj));
  }
  pair_result = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)pair_buf, pos_x, pos_y));
  gui_drawable_set_pos((GuiDrawable *)(uintptr_t)((uint16_t *)(obj)), (uint32_t *)(pair_result));
  gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
  if (format_ptr != 0) {
    gui_numeric_label_set_value((GuiNumericLabel *)(uintptr_t)((int)obj), (uint16_t *)format_ptr, min_digits, max_digits == '\0');
  }
  return (int)obj;
}

/* @k10d gui_factory_new_progress_drawable @ 0x1049655a
 * name: verified (structural evidence: heap_alloc(0x30); gui_rect_frame_new; alloc_two_word_pair; copy_two_shorts; store_four_words)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a progress drawable (0x30 bytes), initializing its dimensions,
 *   fill color, and bar thickness.
 * @end */
int gui_factory_new_progress_drawable(GuiComponentFactory *self, uint16_t fill_color, int pos_x, int pos_y,
                                      uint16_t width, uint16_t height)
{
  cls_105b3cfc *obj;
  uint32_t pair_result;
  uint16_t *fill_ptr;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_28[1];
    uint8_t pad_0_[20];
    uint32_t auStack_10[2];
  } frame_;

  fill_ptr = (uint16_t *)frame_.auStack_28;
  obj = (cls_105b3cfc *)heap_alloc((void *)0x30);
  if (obj == (cls_105b3cfc *)0x0) {
    obj = (cls_105b3cfc *)0x0;
  }
  else {
    gui_rect_frame_new((GuiRectFrame *)(uintptr_t)(obj));
  }
  pair_result = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)frame_.auStack_10, pos_x, pos_y));
  gui_drawable_set_pos((GuiDrawable *)(uintptr_t)((uint16_t *)(obj)), (uint32_t *)(pair_result));
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_10, 2);
  fill_ptr[1] = fill_color;
  gui_rect_frame_set_size_color((GuiRectFrame *)(uintptr_t)((int)obj), width, height, 4, fill_ptr[1]);
  return (int)obj;
}

/* @k10d gui_factory_new_box_drawable @ 0x104965d4
 * name: verified (structural evidence: heap_alloc(0x28); gui_yuv_bitmap_new; alloc_two_word_pair; copy_two_shorts; store_value_at_offset)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a box drawable (0x28 bytes), initializing its dimensions and
 *   optional fill color.
 * @end */
int gui_factory_new_box_drawable(GuiComponentFactory *self, int fill_color, uint32_t pos_x, uint32_t pos_y)
{
  cls_105b3e0c *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105b3e0c *)heap_alloc((void *)0x28);
  if (obj == (cls_105b3e0c *)0x0) {
    obj = (cls_105b3e0c *)0x0;
  }
  else {
    gui_yuv_bitmap_new((GuiYuvBitmap *)(uintptr_t)(obj));
  }
  pair_result = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)pair_buf, pos_x, pos_y));
  gui_drawable_set_pos((GuiDrawable *)(uintptr_t)((uint16_t *)(obj)), (uint32_t *)(pair_result));
  gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
  if (fill_color != 0) {
    gui_yuv_bitmap_set_desc((GuiYuvBitmap *)(uintptr_t)((int)obj), fill_color);
  }
  return (int)obj;
}

/* @k10d gui_factory_new_overlay_drawable @ 0x10496644
 * name: verified (structural evidence: heap_alloc(0x30); gui_slider_bar_new; alloc_two_word_pair; copy_two_shorts)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs an overlay drawable (0x30 bytes), initializing its dimensions.
 * @end */
int gui_factory_new_overlay_drawable(GuiComponentFactory *self, uint32_t pos_x, uint32_t pos_y)
{
  cls_105b3ec0 *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105b3ec0 *)heap_alloc((void *)0x30);
  if (obj == (cls_105b3ec0 *)0x0) {
    obj = (cls_105b3ec0 *)0x0;
  }
  else {
    gui_slider_bar_new((GuiSliderBar *)(uintptr_t)(obj));
  }
  pair_result = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)pair_buf, pos_x, pos_y));
  gui_drawable_set_pos((GuiDrawable *)(uintptr_t)((uint16_t *)(obj)), (uint32_t *)(pair_result));
  gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
  return (int)obj;
}

/* @k10d gui_factory_new_text_left_drawable @ 0x104966a2
 * name: verified (structural evidence: heap_alloc(0x34); cls_105d722c_new; alloc_two_word_pair; copy_two_shorts; drawable vt[4])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a left-aligned text drawable (0x34 bytes), initializing its
 *   dimensions and optional font.
 * @end */
int gui_factory_new_text_left_drawable(GuiComponentFactory *self, int font_ptr, uint32_t font_size, uint32_t pos_x, ushort pos_y)
{
  cls_105d722c *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105d722c *)heap_alloc((void *)0x34);
  if (obj != (cls_105d722c *)0x0) {
    cls_105d722c_new(obj);
    pair_result = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)pair_buf, pos_x, (uint)pos_y));
    gui_drawable_set_pos((GuiDrawable *)(uintptr_t)((uint16_t *)(obj)), (uint32_t *)(pair_result));
    gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
    if (font_ptr != 0) {
      vtbl_entry *vt = (vtbl_entry *)(uintptr_t)gui_drawable_vtable((void *)obj);
      vt[4].fn((int)obj + (int)vt[4].adj, font_ptr, font_size);
    }
  }
  return (int)obj;
}

/* @k10d gui_factory_new_text_centered_drawable @ 0x1049671e
 * name: verified (structural evidence: heap_alloc(0x34); cls_105d71e4_new; alloc_two_word_pair; copy_two_shorts; drawable vt[4])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a centered text drawable (0x34 bytes), initializing its
 *   dimensions and optional font.
 * @end */
int gui_factory_new_text_centered_drawable(GuiComponentFactory *self, int font_ptr, uint32_t font_size, uint32_t pos_x, ushort pos_y)
{
  cls_105d71e4 *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105d71e4 *)heap_alloc((void *)0x34);
  if (obj != (cls_105d71e4 *)0x0) {
    cls_105d71e4_new(obj);
    pair_result = (uintptr_t)((void *)gui_point_new((GuiPoint *)(void *)pair_buf, pos_x, (uint)pos_y));
    gui_drawable_set_pos((GuiDrawable *)(uintptr_t)((uint16_t *)(obj)), (uint32_t *)(pair_result));
    gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
    if (font_ptr != 0) {
      vtbl_entry *vt = (vtbl_entry *)(uintptr_t)gui_drawable_vtable((void *)obj);
      vt[4].fn((int)obj + (int)vt[4].adj, font_ptr, font_size);
    }
  }
  return (int)obj;
}

/* @k10d gui_factory_new @ 0x1049679a
 * name: verified (structural evidence: heap_alloc(0x1c); stores vtable; calls osd_surface_mgr_get_instance)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and initializes a GuiComponentFactory (28 bytes): sets up the OSD context
 *   singleton and registers 46 sprite leaf components in pairs.
 * @end */

GuiComponentFactory *gui_factory_new(GuiComponentFactory *self)
{
  uint32_t helper_ret;
  int loop_count;
  int entry_idx;

  if ((self != (GuiComponentFactory *)0) ||
      (self = (GuiComponentFactory *)heap_alloc((void *)0x1c), self != (GuiComponentFactory *)0)) {
    ptr_vec_new(&self->info_tables, NULL);
    helper_ret = osd_surface_mgr_get_instance();
    self->osd_ctx = helper_ret;
    entry_idx = 0;
    loop_count = 0x2e;
    do {
      helper_ret = gui_factory_build_sprite_leaf(self, entry_idx * _DAT_1056b224 * 4 + -0x7fffb944, 0, 0);
      gui_glyph_text_push_param(helper_ret);
      helper_ret = gui_factory_build_sprite_leaf(self, (entry_idx + 1) * _DAT_1056b224 * 4 + -0x7fffb944, 0, 0);
      gui_glyph_text_push_param(helper_ret);
      loop_count = loop_count + -1;
      entry_idx = entry_idx + 2;
    } while (-1 < loop_count);
  }
  return self;
}

/* @k10d gui_factory_delete @ 0x10496838
 * name: verified (structural evidence: ptr_vec_delete on self->info_tables; heap_free under (flags & 1))
 * unit: 199_settings_menu_manager
 * purpose:
 *   Deletes a GuiComponentFactory: calls the info_tables vector destructor, then frees
 *   the heap block if the flag bit is set.
 * @end */
void gui_factory_delete(GuiComponentFactory *self, uint flags)
{
  if ((self != (GuiComponentFactory *)0) &&
      (ptr_vec_delete(&self->info_tables, 2), (flags & 1) != 0)) {
    heap_free((void *)self);
  }
}
