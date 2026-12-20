/* @k10d clear_field_at_offset_0x240 @ 0x104688a2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 147_sram_integrity_check (unit names are model-proposed)
 * purpose:
 *   Passes the pointer at offset 0x240 of param_1 to cpucom_spi_driver_configure_hw with a
 *   zero argument.
 * summary:
 *   The function dereferences param_1 at offset 0x240 and calls cpucom_spi_driver_configure_hw
 *   with that value and 0. It acts as a thin wrapper around cpucom_spi_driver_configure_hw for
 *   a specific object field. No other side effects are visible in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_spi_driver.h"

void clear_field_at_offset_0x240(void *param_1)

{
  cpucom_spi_driver_configure_hw((CpucomSpiDriver *)(uintptr_t)(*(void **)((int)param_1 + 0x240)), 0);
  return;
}
