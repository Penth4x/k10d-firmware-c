/* @k10d FUN_10529e56 @ 0x10529e56
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 285_event_queue_manager (address-natural: after initialize_object_buffer_pointers 0x10529d58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10529e56(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  *(uint32_t *)(param_1 + 8) = param_3;
  *(uint32_t *)(param_1 + 0xc) = param_4;
  return;
}
