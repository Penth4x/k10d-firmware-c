/* @k10d FUN_1048eeb6 @ 0x1048eeb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 191_sr_calibration_setup (address-natural: after text_widget_layout 0x1048edd8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1048eeb6(void)

{
  void *caller_r9;
  void *caller_r10;
  void *caller_r11;
  code *r12_in;
  int iVar1;
  int iVar2;
  int caller_r14;
  
  (*r12_in)();
  free_heap_block_if_flagged_1045bc54(caller_r9,2);
  iVar1 = *(int *)(caller_r14 + -0x44) + caller_r14;
  *(int *)(caller_r14 + -0x44) = iVar1;
  iVar2 = 0x10;
  do {
    iVar2 = iVar2 + -4;
    *(uint32_t *)(iVar2 + caller_r14 + -0x30) = *(uint32_t *)(iVar2 + iVar1);
  } while (iVar2 != 0);
  destroy_text_widget(caller_r11,2);
  free_heap_if_flagged_1045c402(caller_r10,2);
  iVar1 = *(int *)(caller_r14 + 8);
  iVar2 = 0x10;
  do {
    iVar2 = iVar2 + -4;
    *(uint32_t *)(iVar2 + iVar1) = *(uint32_t *)(iVar2 + caller_r14 + -0x30);
  } while (iVar2 != 0);
  return;
}
