/* @k10d copy_two_word_blocks_via_helper @ 0x104089fe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 84 bytes)
 * unit: 091_settings_menu_ui (address-natural: after init_event_queue_with_18_slots 0x10408718)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
void copy_two_word_blocks_via_helper(int param_1, uint32_t param_x1)

{
  /* Cfront struct-return temporary at stock FP-0x20 (Ghidra: stack0xffffffe0); bytes 4..11 are used,
     and stock's overlap with element 0 of the array below is never read: a plain local is equivalent */
  uint32_t ret_tmp_[3];
  int iVar1;
  int iVar2;
  uint32_t auStack_18 [3];
  
  gui_size_new((GuiSize *)(void *)(uintptr_t)(auStack_18 + 1), 0x100, 0xc0);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)((uint8_t *)ret_tmp_ + iVar2) = *(uint32_t *)((int)auStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(auStack_18 + 1), 2);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((uint8_t *)ret_tmp_ + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
