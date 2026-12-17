/* @k10d text_widget_layout @ 0x1048edd6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 224 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after call_helper_if_flag_set_1048edc6 0x1048edc6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void text_widget_layout(int param_1,ushort *param_2)

{
  ushort uVar1;
  int iVar2;
  uint32_t uVar3;
  uint uVar4;
  void *pvVar5;
  uint32_t uVar6;
  uint32_t *puVar7;
  int iVar8;
  uintptr_t sp;
  /* stock frame offsets 0x4c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_4c;
    uint32_t uStack_48;
    uint32_t uStack_44;
    uint32_t auStack_40[5];
    uint32_t uStack_2c;
    uint32_t auStack_28[7];
    uint8_t tail_[4];
  } frame_;
  iVar2 = get_or_create_singleton_object_10485138();
  iVar2 = setting_get(*(int *)(iVar2 + 0x10),0xa9);
  uVar6 = *(uint32_t *)(*(int *)(param_2 + 0x18) + iVar2 * 4);
  uVar3 = get_or_init_static_buffer_103fe528();
  parse_escaped_string_width((int)(&frame_.uStack_4c), (void *)(uVar3), (byte *)(uVar6));
  frame_.uStack_2c = frame_.uStack_4c;
  frame_.auStack_28[0] = frame_.uStack_48;
  free_heap_if_flagged_1045c402(&frame_.uStack_4c,2);
  uVar1 = param_2[0x13];
  uVar4 = return_first_word_1045c514(&frame_.uStack_2c);
  if (uVar4 <= uVar1) {
    store_value_to_pointer_1045c510(&frame_.uStack_2c,(uint)param_2[0x13]);
  }
  uVar1 = param_2[0x15];
  uVar4 = read_struct_field_at_offset_4(&frame_.uStack_2c);
  if (uVar4 <= uVar1) {
    write_field_at_offset_four_1045c518(&frame_.uStack_2c,(uint)param_2[0x15]);
  }
  puVar7 = frame_.auStack_28 + 1;
  allocate_and_init_widget(puVar7);
  copy_four_words(puVar7,&frame_.uStack_2c);
  pvVar5 = (void *)alloc_two_word_pair_1045bc2e(&frame_.uStack_44,(uint)*param_2,(uint)param_2[1]);
  copy_eight_bytes_1045bf68(puVar7,pvVar5);
  free_heap_block_if_flagged_1045bc54(&frame_.uStack_44,2);
  iVar2 = 0x10;
  do {
    iVar8 = iVar2 + -4;
    *(uint32_t *)((int)frame_.auStack_40 + iVar2) = *(uint32_t *)((int)frame_.auStack_28 + iVar2);
    iVar2 = iVar8;
  } while (iVar8 != 0);
  destroy_text_widget(puVar7,2);
  free_heap_if_flagged_1045c402(&frame_.uStack_2c,2);
  iVar2 = 0x10;
  do {
    iVar8 = iVar2 + -4;
    *(uint32_t *)(iVar8 + param_1) = *(uint32_t *)((int)frame_.auStack_40 + iVar2);
    iVar2 = iVar8;
  } while (iVar8 != 0);
  return;
}
