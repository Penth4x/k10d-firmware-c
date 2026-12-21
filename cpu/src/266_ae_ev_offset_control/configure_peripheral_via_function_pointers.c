/* @k10d configure_peripheral_via_function_pointers @ 0x10501e12
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Invokes a sequence of functions stored in a structure to reset and enable a peripheral.
 * summary:
 *   The function extracts a pointer from offset 0x14 of the input structure and uses it to
 *   call a series of functions located at 0x10453xxx-0x10454xxx. It first calls six
 *   functions with a parameter of 0, then conditionally calls four functions with a
 *   parameter of 1 and one with 0x8001131c if a flag at offset 0xc is non-zero. Finally, it
 *   calls seven more functions with parameters 1 or 2. The specific peripheral or subsystem
 *   is not identifiable from the provided code or callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"

void configure_peripheral_via_function_pointers(int param_1)

{
  prime_ccd_dma_reg_c014_403a((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  prime_ccd_dma_reg_c014_3fee((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  prime_ccd_dma_reg_c014((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  prime_ccd_dma_reg_c014_411e((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  prime_ccd_dma_reg_c014_40d2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  prime_ccd_dma_reg_c014_4086((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  if (*(char *)(param_1 + 0xc) != '\0') {
    prime_ccd_dma_reg_c014_40d2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
    prime_ccd_dma_reg_c014_4086((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
    prime_ccd_dma_reg_e000((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0x8001131c/*SDRAM*/));
    prime_ccd_dma_reg_c014_3fee((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
    prime_ccd_dma_reg_c014((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
  }
  prime_ccd_dma_reg_c014_416a((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  prime_ccd_dma_reg_c014_4192((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  prime_ccd_dma_reg_c014_41ba((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  prime_ccd_dma_reg_c014_41e2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(1));
  prime_ccd_dma_reg_c012_3f6e((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(1));
  prime_ccd_dma_reg_c012_3efc((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  prime_ccd_dma_reg_c012_3f36((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(2));
  prime_ccd_dma_reg_c012((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(2));
  return;
}
