/* @k10d update_object_field_with_guard @ 0x10449b30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "sdhc_regs.h"
void update_object_field_with_guard(void *param_1,uint param_2)

{
  uint uVar1;
  bool bVar2;
  
  uVar1 = compute_bit_mask_from_threshold(param_1,param_2);
  bVar2 = sdhc_is_sd_clock_enabled((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  if (bVar2) {
    sdhc_set_sd_clock_enable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0);
  }
  sdhc_set_clock_divider((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),(short)uVar1);
  if (bVar2) {
    sdhc_set_sd_clock_enable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),1);
  }
  return;
}
