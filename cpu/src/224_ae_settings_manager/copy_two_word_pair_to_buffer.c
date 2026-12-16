/* @k10d copy_two_word_pair_to_buffer @ 0x104bbbc2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 188 bytes)
 * unit: 224_ae_settings_manager (address-natural: after copy_structured_record_104bbb28 0x104bbb28)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void copy_two_word_pair_to_buffer(int param_1,uint32_t *param_2)

{
  /* Cfront struct-return temporary at stock FP-0x20 (Ghidra: stack0xffffffe0); bytes 4..11 are used,
     and stock's overlap with element 0 of the array below is never read: a plain local is equivalent */
  uint32_t ret_tmp_[3];
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  int iVar4;
  uintptr_t sp;
  uint32_t auStack_18 [3];
  
  puVar3 = auStack_18 + 1;
  alloc_two_word_pair_1045c3dc(puVar3,0,0);
  iVar1 = param_2[0xb];
  if ((iVar1 == 0) || (iVar1 == 2)) {
    uVar2 = return_first_word_1045c514(param_2);
    store_value_to_pointer_1045c510(puVar3,uVar2);
    uVar2 = read_struct_field_at_offset_4(param_2);
  }
  else {
    if ((iVar1 != 1) && (iVar1 != 3)) goto LAB_104bbc48;
    uVar2 = read_struct_field_at_offset_4(param_2);
    store_value_to_pointer_1045c510(puVar3,uVar2);
    uVar2 = return_first_word_1045c514(param_2);
  }
  write_field_at_offset_four_1045c518(puVar3,uVar2);
LAB_104bbc48:
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)((uint8_t *)ret_tmp_ + iVar1) = *(uint32_t *)((int)auStack_18 + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  free_heap_if_flagged_1045c402(puVar3,2);
  iVar1 = 8;
  do {
    iVar4 = iVar1 + -4;
    *(uint32_t *)(iVar4 + param_1) = *(uint32_t *)((uint8_t *)ret_tmp_ + iVar1);
    iVar1 = iVar4;
  } while (iVar4 != 0);
  return;
}
