/* @k10d FUN_103fe792 @ 0x103fe792
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 089_settings_menu_ui (address-natural: after parse_escaped_string_width 0x103fe66c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103fe792(void)

{
  int r1_in;
  int r2_in;
  int iVar1;
  void *caller_r8;
  int r13_in;
  int iVar2;
  int caller_r14;
  char in_ZF;
  
  while (in_ZF == '\0') {
    r13_in = r13_in + -4;
    *(uint32_t *)(r13_in + r1_in) = *(uint32_t *)(r13_in + r2_in);
    in_ZF = r13_in == 0;
  }
  free_heap_if_flagged_1045c402(caller_r8,2);
  iVar1 = *(int *)(caller_r14 + 8);
  iVar2 = 8;
  do {
    iVar2 = iVar2 + -4;
    *(uint32_t *)(iVar2 + iVar1) = *(uint32_t *)(iVar2 + caller_r14 + -8);
  } while (iVar2 != 0);
  return;
}
