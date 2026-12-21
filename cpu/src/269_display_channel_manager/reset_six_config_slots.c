/* @k10d reset_six_config_slots @ 0x1050a88a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Invokes six distinct subroutines with a derived pointer and specific constant
 *   arguments.
 * summary:
 *   The function extracts a pointer from offset 8 of the input parameter and adds 0x13 to
 *   it. It then calls six different functions at fixed addresses (0x10450cfe through
 *   0x10450e88), passing the derived pointer and various constants (0, 1, 0x80) as
 *   arguments. No other side effects or memory writes are visible in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_b2y_lut_driver.h"

void reset_six_config_slots(cls_105d5428 *param_1)

{
  prime_b2y_lut_set_reg_0c00_2((uint32_t)(param_1->field_0x8 + 0x13), (int)(0));
  prime_b2y_lut_set_reg_0c00_3((uint32_t)(param_1->field_0x8 + 0x13), (int)(0));
  prime_b2y_lut_set_reg_0c00_4((uint32_t)(param_1->field_0x8 + 0x13), (int)(0));
  prime_b2y_lut_set_reg_0c00_5((uint32_t)(param_1->field_0x8 + 0x13), (int)(1));
  prime_b2y_lut_set_reg_0c00_6((uint32_t)(param_1->field_0x8 + 0x13), (ushort)(0), (ushort)(0));
  prime_b2y_lut_set_reg_0c02((uint32_t)(param_1->field_0x8 + 0x13), (short)(0x80), (ushort)(0x80));
  return;
}
