/* @k10d get_byte_from_struct_field @ 0x1043405c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 120_sr_menu_driver (unit names are model-proposed)
 * purpose:
 *   Retrieves a byte value from the second field of a structure returned by an unknown
 *   helper.
 * summary:
 *   Calls factory_test_host_mgr_get_instance to obtain a pointer to a structure. It then
 *   accesses the second field of that structure (offset +4) and passes it to
 *   factory_test_host_check_pin, which returns a byte value. This byte is returned as the
 *   function's result. The specific subsystem or data type is not identifiable from the
 *   provided pseudocode and unknown callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host_mgr.h"
#include "factory_test_host.h"

uint get_byte_from_struct_field(void)

{
  int iVar1;
  byte bVar2;
  
  iVar1 = (uint32_t)(uintptr_t)factory_test_host_mgr_get_instance();
  bVar2 = factory_test_host_check_pin((FactoryTestHost *)(uintptr_t)(*(void **)(iVar1 + 4)));
  return (uint)bVar2;
}
