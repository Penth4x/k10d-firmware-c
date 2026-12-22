/* @k10d compute_shifted_bitfield @ 0x104c929c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 234_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Extracts a 10-bit field from a helper result and left-shifts it by 5.
 * summary:
 *   The function calls two accessors on param_2 and passes their results to
 *   compute_lens_fw_crc32. It then performs a series of calls to functions in the
 *   0x10544xxx range, passing constants like 0x3fa00000 and 0x3fe00000. Finally, it calls
 *   normalize_fixed_point_value_105448ac, masks the result with 0x7ff (10 bits), and
 *   returns the value shifted left by 5. The specific subsystem is not identifiable from
 *   the available callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "runtime_lib_ops.h"

int compute_shifted_bitfield(uint32_t param_1,uint32_t *param_2,uint32_t param_3)

{
  uint uVar1;
  uint64_t d1, d2, d3, d4, d5;
  uint64_t uVar2;
  
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)param_2);
  d1 = compute_lens_fw_crc32(uVar1);
  uVar1 = gui_size_get_height((const GuiSize *)(const void *)param_2);
  d2 = compute_lens_fw_crc32(uVar1);
  uVar2 = rt_abs_uint32(param_3);
  d3 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar2 >> 0x20),(uint)uVar2,0x3fa00000,0);
  uVar2 = multiply_fixed_point_values_105445a2((uint)(d2 >> 32),(uint)d2,(uint)(d1 >> 32),(uint)d1);
  d4 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar2 >> 0x20),(uint)uVar2,(uint)(d3 >> 32),(uint)d3);
  d5 = add_two_64_bit_integers((uint)(d4 >> 32),(uint)d4,0x3fe00000,0);
  uVar1 = normalize_fixed_point_value_105448ac((uint)(d5 >> 32),(uint)d5);
  return (uVar1 & 0x7ff) << 5;
}
