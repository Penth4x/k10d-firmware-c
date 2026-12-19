/* @k10d exif_file_task_set_codec @ 0x1049a9ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 204_settings_manager (address-natural: after exif_file_task_on_progress_event 0x1049a9d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t exif_file_task_set_codec(int param_1,int param_2,uint32_t param_3)

{
  *(uint32_t *)(param_1 + 0x24 + param_2 * 4) = param_3;
  return 1;
}
