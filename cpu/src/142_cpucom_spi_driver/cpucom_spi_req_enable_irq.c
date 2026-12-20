/* @k10d cpucom_spi_req_enable_irq @ 0x1046618c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_spi_req_enable_irq(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*(int *)(param_1 + 0x14) + 4);
  (((vtbl_entry*)(iVar1))[13].fn)(*(int *)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar1))[13].adj,1);
  return;
}
