/* SdStatusReg (65-byte ACMD13 SD Status register value class, 7 methods) */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sd_status_reg.h"

/* @k10d alloc_and_init_65_byte_buffer @ 0x1044b6d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1044b6ee) overlaps instruction at (ram,0x1044b6ec)
    */

int sd_status_new(void *param_1)
{
  if ((param_1 != 0) || (param_1 = (void *)heap_alloc((void *)0x41), param_1 != 0)) {
    initialize_lens_update_object(param_1,0x40);
    *(uint8_t *)((int)param_1 + 0x40) = 0;
    fill_byte_array(param_1,0,0x40);
  }
  return (int)param_1;
}

/* @k10d free_if_flag_set_1044b716 @ 0x1044b716
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void sd_status_delete(void *param_1,uint param_2)
{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d call_helper_with_zero_and_64 @ 0x1044b72e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the input pointer, 0, and 0x40.
 * summary:
 *   The function forwards its first argument to fill_byte_array along with the constants 0
 *   and 0x40 (64). No other operations, side effects, or globals are touched. The role of
 *   fill_byte_array is unknown, so the camera subsystem cannot be determined.
 * @end */
void sd_status_reset(void *param_1)
{
  fill_byte_array(param_1,0,0x40);
  return;
}

/* @k10d return_r4_passthrough_1044b752 @ 0x1044b752
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t sd_status_raw_data(uint32_t r4_in)
{

  return r4_in;
}

/* @k10d get_value_if_flag_set_1044b784 @ 0x1044b784
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint16_t sd_status_get_card_type(void *param_1)
{
  uint16_t uVar1;

  if (*(char *)((int)param_1 + 0x40) == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint16_t *)((int)param_1 + 2);
  }
  return uVar1;
}

/* @k10d get_high_nibble_if_valid @ 0x1044b7f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
int sd_status_get_au_size_code(int param_1)
{
  int iVar1;

  if (*(byte *)(param_1 + 0x40) < 2) {
    iVar1 = 0;
  }
  else {
    iVar1 = (int)(uint)*(byte *)(param_1 + 10) >> 4;
  }
  return iVar1;
}

/* @k10d convert_index_to_bitmask @ 0x1044b85a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Converts a 4-bit index from a callee into a single-bit mask or zero.
 * summary:
 *   Calls get_high_nibble_if_valid to obtain an integer value. If the value is zero,
 *   returns zero. Otherwise, masks the lower 4 bits of the value and left-shifts 8 by that
 *   amount to produce a single-bit bitmask. The function acts as a simple index-to-bitmask
 *   converter.
 * @end */
int sd_status_get_au_size_kb(uint32_t param_x0)
{
  int iVar1;

  iVar1 = sd_status_get_au_size_code((uint32_t)param_x0);
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = 8 << ((byte)iVar1 & 0x1f);
  }
  return iVar1;
}
