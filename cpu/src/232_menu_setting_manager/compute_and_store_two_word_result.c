/* @k10d compute_and_store_two_word_result @ 0x104c6026
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 314 bytes)
 * unit: 232_menu_setting_manager (address-natural: after test_two_mmio_writes 0x104c5fe6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "runtime_lib_ops.h"
void compute_and_store_two_word_result(int param_1,uint32_t param_2,uint32_t *param_3,uint32_t *param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  int iVar8;
  uint32_t auStack_20 [5];
  
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)param_3);
  uVar1 = uVar1 & 0xffff;
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)param_3);
  uVar3 = rt_negate_signed_integer(uVar1);
  uVar2 = rt_negate_signed_integer(uVar2 & 0xffff);
  auStack_20[0] = compare_version_fields(uVar2,uVar3);
  do {
    do {
      uVar1 = ((int)uVar1 >> 6) << 5;
      uVar2 = rt_negate_signed_integer(uVar1);
      uVar3 = compute_float_division(uVar2,auStack_20[0]);
      uVar3 = count_leading_zeros(uVar3);
      uVar4 = gui_size_get_width((const GuiSize *)(const void *)param_4);
      iVar5 = compute_log2_index(uVar4);
      uVar6 = compare_version_fields(iVar5,uVar2);
      uVar2 = gui_size_get_height((const GuiSize *)(const void *)param_4);
      iVar5 = compute_log2_index(uVar2);
      uVar2 = rt_negate_signed_integer(uVar3 & 0xfffe);
      uVar7 = compare_version_fields(iVar5,uVar2);
      iVar5 = test_two_mmio_writes(param_2,uVar6);
      iVar8 = test_two_mmio_writes(param_2,uVar7);
    } while (iVar5 == 0);
  } while (iVar8 == 0);
  gui_size_new((GuiSize *)(void *)(uintptr_t)(auStack_20 + 3), uVar1, uVar3 & 0xfffe);
  iVar5 = 8;
  do {
    iVar8 = iVar5 + -4;
    *(uint32_t *)((int)auStack_20 + iVar5) = *(uint32_t *)((int)auStack_20 + iVar5 + 8);
    iVar5 = iVar8;
  } while (iVar8 != 0);
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(auStack_20 + 3), 2);
  iVar5 = 8;
  do {
    iVar8 = iVar5 + -4;
    *(uint32_t *)(iVar8 + param_1) = *(uint32_t *)((int)auStack_20 + iVar5);
    iVar5 = iVar8;
  } while (iVar8 != 0);
  return;
}
