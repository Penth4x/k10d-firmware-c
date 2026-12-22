/* @k10d reset_and_query_state @ 0x104f35a6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Resets a state object via a helper call and returns a status value from a query
 *   function.
 * summary:
 *   Calls nv_settings_subsystem_get_instance to obtain a pointer, then calls nv_settings_mgr_get_module with the
 *   second field of that structure and zero. Subsequently calls
 *   return_sram_address_0x8001e720 and returns the result of read_offset_0x14. The specific
 *   subsystem is not identifiable from the provided pseudocode and unknown callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_blocks_b.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"

uint32_t reset_and_query_state(void)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(void **)(iVar1 + 4),0);
  uVar2 = read_offset_0x14(return_sram_address_0x8001e720());
  return uVar2;
}
