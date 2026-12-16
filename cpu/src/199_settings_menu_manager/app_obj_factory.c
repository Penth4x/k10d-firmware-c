/* @k10d app_obj_factory @ 0x104957de
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_object_constructor)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Selects and invokes a type-specific constructor based on a descriptor field to build an
 *   object.
 * summary:
 *   The function iterates through a list to find a matching entry, then uses a large switch
 *   statement on a type identifier (aiStack_60[6]) to call one of many per-type
 *   initialization routines (chain_two_helper_calls_10495b9c through
 *   alloc_and_init_0x14_object). It initializes a local object structure, calls a virtual
 *   method on the resulting object, and returns the pointer to the newly constructed
 *   instance.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x1049588a) overlaps instruction at (ram,0x10495888)
    */
/* WARNING: Type propagation algorithm not settling */

void * app_obj_factory(int *desc,void *type_tag,void *arg_c,void *arg_d)

{
  uint *entry;
  int off;
  int count;
  uint32_t ctor_ret;
  uint type_id;
  uint32_t free_flag;
  void *tmp_a;
  void *tmp_b;
  void *tmp_c;
  int *obj_fields_plus1;
  int off2;
  uintptr_t sp_unused;
  int *local_base;
  int sub_ret;                     /* stock returns a plain int (r4); the
                                     64-bit type was a decompiler artifact */
  void *result;
  uint8_t local_buf [8];
  int obj_fields [10];             /* stock frame Stack_60..Stack_3a: the descriptor copy loop fills all of it;
                                     [7] = field_44, [8] = field_40, [9] = field_3c:field_3a (big-endian halves) */
  uint8_t scratch_buf [8];
  uint32_t pair_buf [2];
  uint32_t pair_lo[2];             /* alloc_two_word_pair_1045c3dc writes TWO words here */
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
      /* stock disasm 0x1049582e-0x10495836: the helper's int result (r4 =
         *obj_fields - 4) is used DIRECTLY as a pointer (ld @r4,r1; ld @r1,r12)
         — there is no 64-bit return and no >>0x20. The old form
         `entry = *(int *)((ulonglong)sub_ret >> 0x20)` read a phantom high
         half: gcc correctly zero-extends (hi=0) -> entry=*(int*)0; fcc's
         codegen left r5 stale, which masked it (coincidental register
         crossover). */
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
  type_id = 0;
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
    ctor_ret = chain_two_helper_calls_10495bd8(desc,type_id,arg_c,arg_d);
    result = (void *)ctor_ret;
    break;
  case 2:
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    ctor_ret = chain_two_helper_calls_10495bc4(desc,type_id,arg_c,arg_d);
    result = (void *)ctor_ret;
    break;
  case 3:
    *(ushort *)((int)local_base + 2) = (*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 6) = (*((ushort *)&obj_fields[9] + 1));
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    ctor_ret = chain_two_helper_calls_10495c06(desc,type_id,(uint32_t)arg_c,(uint32_t)arg_d,
                                               (*(ushort *)&obj_fields[9]),(*((ushort *)&obj_fields[9] + 1)));
    result = (void *)ctor_ret;
    break;
  case 4:
    *(ushort *)((int)local_base + 2) = (*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 6) = (*((ushort *)&obj_fields[9] + 1));
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    ctor_ret = chain_two_helper_calls_10495c2e(desc,type_id,(uint32_t)arg_c,(uint32_t)arg_d,(ushort)((*(ushort *)&obj_fields[9])),(ushort)((*((ushort *)&obj_fields[9] + 1))));
    result = (void *)ctor_ret;
    break;
  case 5:
    tmp_c = (void *)(uint)(*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 2) = (*((ushort *)&obj_fields[9] + 1));
    count = allocate_and_initialize_object(desc,arg_c,arg_d,tmp_c,*(ushort *)((int)local_base + 2));
    result = (void *)count;
    arg_c = arg_d;
    arg_d = tmp_c;
    break;
  case 6:
    ctor_ret = chain_two_helper_calls_10495bb0(desc,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    break;
  case 7:
    ctor_ret = chain_two_helper_calls_10495b9c(desc,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    break;
  case 8:
    *(ushort *)((int)local_base + 2) = (*(ushort *)&obj_fields[9]);
    *(ushort *)((int)local_base + 6) = (*((ushort *)&obj_fields[9] + 1));
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    ctor_ret = chain_two_helper_calls_10495d1a(desc,(uint16_t)((*(uint32_t *)&obj_fields[7]) & 0xffff),(uint32_t)arg_c,(uint32_t)arg_d,(ushort)((*(ushort *)&obj_fields[9])),(ushort)((*((ushort *)&obj_fields[9] + 1))));
    result = (void *)ctor_ret;
    break;
  case 9:
    *(uint8_t *)((int)local_base + 3) = 5;
    *(uint8_t *)((int)local_base + 7) = 1;
    ctor_ret = chain_two_helper_calls_10495cf2(desc,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d,(uint8_t)(5),(uint8_t)(1));
    result = (void *)ctor_ret;
    break;
  case 10:
    ctor_ret = chain_two_helper_calls_10495d48(desc,(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    arg_c = arg_d;
    arg_d = tmp_b;
    break;
  case 0xb:
    *(short *)((int)local_base + 2) = (short)(intptr_t)arg_d;
    tmp_c = (void *)0x7;
    arg_d = arg_c;
    ctor_ret = chain_two_helper_calls_10495d62(desc,(*(uint32_t *)&obj_fields[7]),0x7,(uint32_t)(arg_c),(short)((short)(intptr_t)arg_d));
    result = (void *)ctor_ret;
    arg_c = tmp_c;
    break;
  case 0xc:
    *(short *)((int)local_base + 2) = (short)(intptr_t)arg_d;
    tmp_c = (void *)0x7;
    arg_d = arg_c;
    ctor_ret = chain_two_helper_calls_10495d8a(desc,(*(uint32_t *)&obj_fields[7]),0x7,(uint32_t)(arg_c),(short)((short)(intptr_t)arg_d));
    result = (void *)ctor_ret;
    arg_c = tmp_c;
    break;
  case 0xd:
    ctor_ret = chain_two_helper_calls_10495bec(desc,(*(uint32_t *)&obj_fields[7]),(uint32_t)arg_c,(uint32_t)arg_d);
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
    ctor_ret = copy_and_dispatch_buffer(desc,copy_dst + 1);
    free_flag = 2;
    destroy_text_widget(copy_dst + 1,2);
    result = (void *)ctor_ret;
    arg_d = tmp_b;
    break;
  case 0xf:
    count = create_object_with_init_call_10495f06(desc,(int)(*(byte **)&obj_fields[7]),arg_c,arg_d);
    result = (void *)count;
    break;
  case 0x10:
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    count = create_object_with_heap_alloc(desc,type_id,arg_c,arg_d);
    result = (void *)count;
    break;
  case 0x11:
    result = (void *)(alloc_and_construct_object((uint32_t)(desc)));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x12:
    count = draw_string_at(desc,(*(byte **)&obj_fields[7]),arg_c,arg_d);
    result = (void *)count;
    break;
  case 0x13:
    result = (void *)(allocate_and_construct_object((uint32_t)(desc)));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x14:
    result = (void *)(alloc_and_init_object_1049609e((uint32_t)(desc)));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x15:
    result = (void *)(alloc_and_init_0x14_object((uint32_t)(desc)));
    arg_c = tmp_c;
    arg_d = tmp_b;
    break;
  case 0x16:
    ctor_ret = chain_two_helper_calls_10495db2(desc,(int)((*(byte **)&obj_fields[7])),(uint32_t)arg_c,(uint32_t)arg_d);
    result = (void *)ctor_ret;
    break;
  case 0x17:
    type_id = (uint)(*(byte **)&obj_fields[7]) & 0xffff;
    count = allocate_and_init_object_1049600e(desc,type_id,arg_c,arg_d);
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
  write_field_at_offset_four_10493da0(tmp_c,obj_fields[5]);
  if ((obj_fields[8] == 2) || (obj_fields[6] == 5)) {
    (((vtbl_entry*)(*(int *)((int)tmp_c + 0xc)))[27].fn)
              ((int)((vtbl_entry*)(*(int *)((int)tmp_c + 0xc)))[27].adj + (int)tmp_c,
               *(uint32_t *)(*desc + 4));
  }
  else {
    (((vtbl_entry*)(*(int *)((int)tmp_c + 0xc)))[27].fn)
              ((int)((vtbl_entry*)(*(int *)((int)tmp_c + 0xc)))[27].adj + (int)tmp_c,
               *(uint32_t *)*desc);
  }
  destroy_text_widget(obj_fields_plus1,2);
  return tmp_c;
}
