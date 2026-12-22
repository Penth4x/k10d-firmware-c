/* @k10d build_exposure_menu_items @ 0x103ad658
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 048_menu_item_builder (unit names are model-proposed)
 * purpose:
 *   Renders the integer and fractional digits of an exposure value by calling a display
 *   widget for each non-zero digit.
 * summary:
 *   The function retrieves two numeric values from param_1+0x28 via
 *   lookup_shutter_speed_value and check_buffer_size_by_type. It iterates through digit
 *   positions, extracting individual digits using modulo 10 and calling
 *   map_mode_index_to_resource_id_103ad9ee to prepare them. For each digit, it obtains a
 *   display object via menu_item_register, allocates a buffer with
 *   alloc_two_word_pair_1045bc2e, and invokes a virtual method to draw the digit, followed
 *   by a second virtual call likely to update the display state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"
#include "ui_screen_base.h"
#include "shooting_ctrl_ops_a.h"

/* WARNING: Instruction at (ram,0x103ad936) overlaps instruction at (ram,0x103ad934)
    */

void build_exposure_menu_items(int param_1,uint32_t param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  void *uVar5;
  int iVar6;
  int iVar7;
  int iStack_44;
  int iStack_3c;
  uint uStack_38;
  int iStack_14;
  uint32_t auStack_10 [2];
  
  iVar2 = lookup_shutter_speed_value(*(uint32_t *)(param_1 + 0x28),param_2);
  iVar3 = check_buffer_size_by_type(*(uint32_t *)(param_1 + 0x28),param_2);
  iStack_44 = 0;
  iStack_14 = 1;
  iStack_3c = 0;
  uStack_38 = 0x248;
  do {
    iVar7 = iVar2 / *(int *)(iStack_3c + 0x10565760/*ROM*/);
    if (iVar7 != 0) {
      if (iVar3 == 0) {
        uVar4 = map_mode_index_to_table_offset(param_1,iVar7 % 10,iStack_44);
      }
      else {
        uVar4 = map_mode_index_to_resource_id_103ad9ee(param_1,iVar7 % 10,iStack_44);
      }
      iVar7 = menu_item_register(param_1 + 8,uVar4);
      iVar6 = *(int *)(iVar7 + 0xc);
      sVar1 = *(short *)(iVar6 + 0x10);
      uVar5 = (void *)gui_point_new((GuiPoint *)(void *)auStack_10, uStack_38 & 0xffff, 0x18);
      (((vtbl_entry*)(iVar6))[2].fn)(iVar7 + sVar1,uVar5);
      gui_point_delete((GuiPoint *)(void *)auStack_10, 2);
      iVar7 = menu_item_register(param_1 + 8,uVar4);
      (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
    }
    iVar7 = iVar2 / *(int *)(iStack_3c + 0x10565764/*ROM*/);
    if (iVar7 != 0) {
      if (iVar3 == 0) {
        uVar4 = map_mode_index_to_table_offset(param_1,iVar7 % 10,iStack_44 + 1);
      }
      else {
        uVar4 = map_mode_index_to_resource_id_103ad9ee(param_1,iVar7 % 10,iStack_44 + 1);
      }
      iVar7 = menu_item_register(param_1 + 8,uVar4);
      iVar6 = *(int *)(iVar7 + 0xc);
      sVar1 = *(short *)(iVar6 + 0x10);
      uVar5 = (void *)gui_point_new((GuiPoint *)(void *)auStack_10, uStack_38 - 0x18 & 0xffff, 0x18);
      (((vtbl_entry*)(iVar6))[2].fn)(iVar7 + sVar1,uVar5);
      gui_point_delete((GuiPoint *)(void *)auStack_10, 2);
      iVar7 = menu_item_register(param_1 + 8,uVar4);
      (((vtbl_entry*)(*(int *)(iVar7 + 0xc)))[1].fn)(iVar7 + *(short *)(*(int *)(iVar7 + 0xc) + 8),1);
    }
    iStack_44 = iStack_44 + 2;
    uStack_38 = uStack_38 - 0x30;
    iStack_3c = iStack_3c + 8;
    iStack_14 = iStack_14 + -1;
  } while (-1 < iStack_14);
  return;
}
