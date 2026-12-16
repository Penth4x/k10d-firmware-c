/* @k10d copy_two_words_to_buffer @ 0x1048cbd4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 187_settings_manager (address-natural: after init_object_with_two_ids_1048caee 0x1048caee)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void copy_two_words_to_buffer(int param_1,ushort *param_2)

{
  /* Cfront struct-return temporary at stock FP-0x20 (Ghidra: stack0xffffffe0); bytes 4..11 are used,
     and stock's overlap with element 0 of the array below is never read: a plain local is equivalent */
  uint32_t ret_tmp_[3];
  uint32_t *puVar1;
  int iVar2;
  int iVar3;
  uintptr_t sp;
  uint32_t auStack_18 [3];
  
  puVar1 = auStack_18 + 1;
  alloc_and_zero_two_words_1045bc0e(puVar1);
  store_word_to_pointer_1045bd48(puVar1,(uint)*param_2);
  write_field_at_offset_four_1045bd50(puVar1,(uint)param_2[1]);
  iVar3 = 8;
  do {
    iVar2 = iVar3 + -4;
    *(uint32_t *)((uint8_t *)ret_tmp_ + iVar3) = *(uint32_t *)((int)auStack_18 + iVar3);
    iVar3 = iVar2;
  } while (iVar2 != 0);
  free_heap_block_if_flagged_1045bc54(puVar1,2);
  iVar3 = 8;
  do {
    iVar2 = iVar3 + -4;
    *(uint32_t *)(iVar2 + param_1) = *(uint32_t *)((uint8_t *)ret_tmp_ + iVar3);
    iVar3 = iVar2;
  } while (iVar2 != 0);
  return;
}
