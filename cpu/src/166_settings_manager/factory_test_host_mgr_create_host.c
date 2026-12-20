/* @k10d factory_test_host_mgr_create_host @ 0x1047319e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 166_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "factory_test_host.h"

void factory_test_host_mgr_create_host(void *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)heap_alloc((void *)100);
  *(int **)((int)param_1 + 4) = piVar1;
  if (piVar1 != (int *)0x0) {
    factory_test_host_new((FactoryTestHost *)(uintptr_t)(piVar1));
    (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0);
  }
  return;
}
