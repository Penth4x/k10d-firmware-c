/* @k10d toggle_and_wait_for_subsystem @ 0x10449bb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "sdhc_regs.h"
void toggle_and_wait_for_subsystem(void *param_1,int param_2)

{
  bool bVar1;
  
  if (param_2 == 0) {
    sdhc_set_internal_clock_enable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0);
  }
  else {
    sdhc_set_internal_clock_enable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),1);
    bVar1 = sdhc_is_internal_clock_stable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    while (!bVar1) {
      bVar1 = sdhc_is_internal_clock_stable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    }
  }
  return;
}
