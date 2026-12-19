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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

/* WARNING: Instruction at (ram,0x1049588a) overlaps instruction at (ram,0x10495888)
    */
/* WARNING: Type propagation algorithm not settling */

void * gui_factory_create_component(int *desc, void *type_tag, void *arg_c, void *arg_d)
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
  desc_w2 = desc[2];
  obj_fields[0] = desc_w2;
  desc_w1 = desc[1];
  tmp_c = type_tag;
  tmp_b = arg_c;
  tmp_a = arg_d;
  entry = (uint *)0x0;
  if (desc_w2 != desc_w1) {
    local_base = (int *)local_buf;
    do {
      sub_ret = subtract_four_from_pointer(obj_fields);
      entry = *(int **)(uintptr_t)sub_ret;
      if ((*entry & 0xffff0000) == ((uint)type_tag & 0xffff0000)) break;
      tmp_b = (void *)0x0;
      swap_first_word_and_call(scratch_buf,obj_fields);
      desc_w1 = desc[1];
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
  allocate_and_init_object_1045bd94(obj_fields_plus1,0,0,0,*local_base);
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
    ctor_ret = gui_factory_build_icon_leaf(desc,type_id,arg_c,arg_d);
    result = (void *)ctor_ret;
    break;
  case 2:
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    ctor_ret = gui_factory_build_icon_item(desc,type_id,arg_c,arg_d);
    result = (void *)ctor_ret;
    break;
  case 3:
    *(ushort *)((int)local_base + 2) = (*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 6) = (*((ushort *)&obj_fields[9] + 1));
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    ctor_ret = gui_factory_build_rect(desc,type_id,(uint32_t)arg_c,(uint32_t)arg_d,
                                               (*(ushort *)&obj_fields[9]),(*((ushort *)&obj_fields[9] + 1)));
    result = (void *)ctor_ret;
    break;
  case 4:
    *(ushort *)((int)local_base + 2) = (*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 6) = (*((ushort *)&obj_fields[9] + 1));
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    ctor_ret = gui_factory_build_rounded_rect(desc,type_id,(uint32_t)arg_c,(uint32_t)arg_d,(ushort)((*(ushort *)&obj_fields[9])),(ushort)((*((ushort *)&obj_fields[9] + 1))));
    result = (void *)ctor_ret;
    break;
  case 5:
    tmp_c = (void *)(uint)(*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 2) = (*((ushort *)&obj_fields[9] + 1));
    count = gui_factory_build_frame_rect(desc,arg_c,arg_d,tmp_c,*(ushort *)((int)local_base + 2));
    result = (void *)count;
    arg_c = arg_d;
    arg_d = tmp_c;
    break;
  case 6:
    ctor_ret = gui_factory_build_bitmap_leaf(desc,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    break;
  case 7:
    ctor_ret = gui_factory_build_bitmap_item(desc,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    break;
  case 8:
    *(ushort *)((int)local_base + 2) = (*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 6) = (*((ushort *)&obj_fields[9] + 1));
    ctor_ret = gui_factory_build_progress_bar(desc,(uint16_t)((*(uint32_t *)&obj_fields[7]) & 0xffff),(uint32_t)arg_c,(uint32_t)arg_d,(ushort)((*(ushort *)&obj_fields[9])),(ushort)((*((ushort *)&obj_fields[9] + 1))));
    result = (void *)ctor_ret;
    break;
  case 9:
    *(uint8_t *)((int)local_base + 3) = 5;
    *(uint8_t *)((int)local_base + 7) = 1;
    ctor_ret = gui_factory_build_numeric(desc,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d,(uint8_t)(5),(uint8_t)(1));
    result = (void *)ctor_ret;
    break;
  case 10:
    ctor_ret = gui_factory_build_overlay_leaf(desc,(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    arg_c = arg_d;
    arg_d = tmp_b;
    break;
  case 0xb:
    *(short *)((int)local_base + 2) = (short)(intptr_t)arg_d;
    tmp_c = (void *)0x7;
    arg_d = arg_c;
    ctor_ret = gui_factory_build_text_left(desc,(*(uint32_t *)&obj_fields[7]),0x7,(uint32_t)(arg_c),*(short *)((int)local_base + 2));
    result = (void *)ctor_ret;
    arg_c = tmp_c;
    break;
  case 0xc:
    *(short *)((int)local_base + 2) = (short)(intptr_t)arg_d;
    tmp_c = (void *)0x7;
    arg_d = arg_c;
    ctor_ret = gui_factory_build_text_centered(desc,(*(uint32_t *)&obj_fields[7]),0x7,(uint32_t)(arg_c),*(short *)((int)local_base + 2));
    result = (void *)ctor_ret;
    arg_c = tmp_c;
    break;
  case 0xd:
    ctor_ret = gui_factory_build_box(desc,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    break;
  case 0xe:
    tmp_c = (void *)alloc_two_word_pair_1045bc2e((uint32_t *)(pair_buf),(uint32_t)(arg_c),(uint32_t)(arg_d));
    copy_eight_bytes_1045bf68(obj_fields_plus1,tmp_c);
    free_heap_block_if_flagged_1045bc54(pair_buf,2);
    arg_c = (void *)(uint)(*((ushort *)&obj_fields[9] + 1));
    tmp_c = (void *)alloc_two_word_pair_1045c3dc((uint32_t *)(pair_lo),(uint32_t)((uint)(*(ushort *)&obj_fields[9])),(uint32_t)(arg_c));
    copy_and_dispatch_two_params(obj_fields_plus1,tmp_c);
    free_heap_if_flagged_1045c402(pair_lo,2);
    count = 0x10;
    do {
      off = count + -4;
      *(uint32_t *)((int)copy_dst + count) = *(uint32_t *)((int)obj_fields + count);
      count = off;
    } while (off != 0);
    ctor_ret = gui_factory_build_popup(desc,copy_dst + 1);
    destroy_text_widget(copy_dst + 1,2);
    result = (void *)ctor_ret;
    arg_d = tmp_b;
    break;
  case 0xf:
    count = gui_factory_build_bitmap_focus_container(desc,(int)(*(byte **)&obj_fields[7]),arg_c,arg_d);
    result = (void *)count;
    break;
  case 0x10:
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    count = gui_factory_build_icon_focus_container(desc,type_id,arg_c,arg_d);
    result = (void *)count;
    break;
  case 0x11:
    result = (void *)(gui_factory_new_focus_container((uint32_t)(desc)));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x12:
    count = gui_factory_build_glyph_label(desc,(*(byte **)&obj_fields[7]),arg_c,arg_d);
    result = (void *)count;
    break;
  case 0x13:
    result = (void *)(gui_factory_new_container((uint32_t)(desc)));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x14:
    result = (void *)(gui_factory_new_decorator((uint32_t)(desc)));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x15:
    result = (void *)(gui_factory_new_spacer((uint32_t)(desc)));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x16:
    ctor_ret = gui_factory_build_sprite_leaf(desc,(int)((*(byte **)&obj_fields[7])),(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    break;
  case 0x17:
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    count = gui_factory_build_custom_leaf(desc,type_id,arg_c,arg_d);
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
  gui_component_set_id(tmp_c,obj_fields[5]);
  if ((obj_fields[8] == 2) || (obj_fields[6] == 5)) {
    gui_comp_vcall1((GuiComponent *)(void *)tmp_c, 27, *(uint32_t *)(*desc + 4));
  }
  else {
    gui_comp_vcall1((GuiComponent *)(void *)tmp_c, 27, *(uint32_t *)*desc);
  }
  destroy_text_widget(obj_fields_plus1,2);
  return tmp_c;
}
