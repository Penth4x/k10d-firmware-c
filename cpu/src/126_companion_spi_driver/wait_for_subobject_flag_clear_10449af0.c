/* @k10d wait_for_subobject_flag_clear_10449af0 @ 0x10449af0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "sdhc_regs.h"
void wait_for_subobject_flag_clear_10449af0(void *param_1)

{
  bool bVar1;
  
  sdhc_set_reset_all((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),1);
  bVar1 = sdhc_is_reset_all_active((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  if (bVar1) {
    do {
      bVar1 = sdhc_is_reset_all_active((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    } while (bVar1);
  }
  return;
}
