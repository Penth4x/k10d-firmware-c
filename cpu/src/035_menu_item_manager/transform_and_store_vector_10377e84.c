/* @k10d transform_and_store_vector_10377e84 @ 0x10377e84
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 035_menu_item_manager (address-natural: after register_menu_items_in_batches_10377ae6 0x10377ae6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
void transform_and_store_vector_10377e84(int param_1,int param_2)

{
  uint32_t stk_frame[8];   /* frame slots Ghidra left untyped (stack0xffffffe0..) */
  int iVar1;
  int iVar2;
  /* auStack_18 (entry SP - 0x18) lies inside stk_frame (entry SP - 0x20) in the stock frame: one region */
  uint32_t *const auStack_18 = &stk_frame[2];
  
  gui_size_new((GuiSize *)(void *)(uintptr_t)(auStack_18 + 1), *(int *)(param_2 + 0x44) - *(int *)(param_2 + 0x4c), *(int *)(param_2 + 0x48) - *(int *)(param_2 + 0x50));
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(((uint8_t *)stk_frame + 0x0) + iVar2) = *(uint32_t *)((int)auStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(auStack_18 + 1), 2);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)(((uint8_t *)stk_frame + 0x0) + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
