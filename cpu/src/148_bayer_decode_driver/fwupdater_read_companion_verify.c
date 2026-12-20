/* @k10d fwupdater_read_companion_verify @ 0x10468aba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool fwupdater_read_companion_verify(void *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_spi_req_is_low((CpucomSpiDriver *)(uintptr_t)(*(int *)((int)param_1 + 0x240)));
  while (iVar1 != 0) {
    iVar1 = cpucom_spi_req_is_low((CpucomSpiDriver *)(uintptr_t)(*(int *)((int)param_1 + 0x240)));
  }
  iVar1 = cpucom_spi_read_block((CpucomSpiDriver *)(uintptr_t)(*(int *)((int)param_1 + 0x240)), 0xf0, (uint8_t *)(uintptr_t)(_DAT_800042c0/*SDRAM*/ + 0x840000), 0x40000);
  return iVar1 == (int)_DAT_105a7ce8/*ROM*/;
}
