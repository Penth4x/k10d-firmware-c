/* @k10d exif_image_reader_base_is_ready @ 0x1049a528
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 203_event_dispatcher (address-natural: after exif_image_reader_base_write_chunk 0x1049a4f8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t exif_image_reader_base_is_ready(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    iVar2 = *(int *)(**(int **)(param_1 + 4) + 0x10);
    *(int *)(param_1 + 8) = iVar2;
    uVar1 = 0;
    if (((iVar2 != 0) && (*(int *)(*(int *)(param_1 + 4) + 0xc) != 0)) &&
       (*(int *)(*(int *)(param_1 + 4) + 0x10) != 0)) {
      uVar1 = 1;
    }
  }
  return uVar1;
}
