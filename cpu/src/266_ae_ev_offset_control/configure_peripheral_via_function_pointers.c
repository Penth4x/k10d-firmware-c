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

void configure_peripheral_via_function_pointers(int param_1)

{
  FUN_1045403a((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  FUN_10453fee((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  FUN_10453fa2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  FUN_1045411e((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  FUN_104540d2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  FUN_10454086((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0));
  if (*(char *)(param_1 + 0xc) != '\0') {
    FUN_104540d2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
    FUN_10454086((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
    FUN_10454246((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(0x8001131c/*SDRAM*/));
    FUN_10453fee((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
    FUN_10453fa2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (int)(1));
  }
  FUN_1045416a((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  FUN_10454192((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  FUN_104541ba((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  FUN_104541e2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(1));
  FUN_10453f6e((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (ushort)(1));
  FUN_10453efc((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(1));
  FUN_10453f36((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(2));
  FUN_10453ec2((uint32_t)(*(uint32_t *)(param_1 + 0x14)), (short)(2));
  return;
}
