/* @k10d FUN_104b5d02 @ 0x104b5d02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 72 bytes)
 * unit: 217_error_display_handler (address-natural: after parse_colon_delimited_fields 0x104b5c58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104b5d02(int param_1)

{
  char cVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = 0;
  uVar2 = 0;
  if (*(int *)(param_1 + 0xc) != 0) {
    do {
      cVar1 = *(char *)(*(int *)(param_1 + 8) + uVar3);
      if ((cVar1 == '/') && (uVar2 < 2)) {
        uVar2 = uVar2 + 1;
      }
      else if (uVar2 < 2) {
        uVar2 = 0;
      }
      else if ((cVar1 == '\n') || (cVar1 == '\r')) {
        uVar2 = 0;
      }
      else {
        *(uint8_t *)(*(int *)(param_1 + 8) + uVar3) = 0x20;
      }
      uVar3 = uVar3 + 1;
    } while (uVar3 < *(uint *)(param_1 + 0xc));
  }
  return;
}
