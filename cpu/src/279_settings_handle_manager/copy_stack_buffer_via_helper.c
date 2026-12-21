/* @k10d copy_stack_buffer_via_helper @ 0x10520fdc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 279_settings_handle_manager (address-natural: after fill_and_configure_object_regions 0x10520dea)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
void copy_stack_buffer_via_helper(int param_1)

{
  int iVar1;
  int iVar2;
  /* stock frame offsets 0x1c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_1c;
    uint32_t auStack_18[3];
    uint8_t tail_[4];
  } frame_;
  /* stk_frame (stack0xffffffe0, entry SP - 0x20) is a position in the same stock frame as frame_ (entry SP - 0x1c), not a separate buffer */
  uint8_t *const stk_frame = (uint8_t *)&frame_ - 0x4;
  gui_size_new((GuiSize *)(void *)&frame_.uStack_1c, 0x1c8, 0x9c);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)((int)frame_.auStack_18 + iVar2) = *(uint32_t *)(((uint8_t *)stk_frame + 0x0) + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  gui_size_delete((GuiSize *)(void *)&frame_.uStack_1c, 2);
  iVar2 = 8;
  do {
    iVar1 = iVar2 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)((int)frame_.auStack_18 + iVar2);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return;
}
