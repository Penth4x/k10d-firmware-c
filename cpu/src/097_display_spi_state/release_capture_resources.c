/* @k10d release_capture_resources @ 0x104208e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_pipeline_clients.h"
#include "prime_ccd_dma_driver.h"

void release_capture_resources(void *param_1)

{
  release_three_resource_groups(*(uint32_t *)((int)param_1 + 0x28));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xd4)), (int)(0));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xd8)), (int)(0));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xdc)), (int)(0));
  prime_ccd_ch_reg_40_695c((int *)(*(uint32_t *)((int)param_1 + 0xe0)), (int)(0));
  return;
}
