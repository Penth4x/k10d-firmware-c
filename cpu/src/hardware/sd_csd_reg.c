/* SdCsdReg (16-byte SD Card-Specific Data Register value class, 16 methods) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sd_csd_reg.h"

/* @k10d zero_initialize_16_bytes_1044ba70 @ 0x1044ba70
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void sd_csd_new(void *param_1)
{
  if ((param_1 != (void *)0x0) ||
     (param_1 = (void *)heap_alloc((void *)0x10), param_1 != (void *)0x0)) {
    *(uint8_t *)param_1 = 0;
    ((uint8_t *)param_1)[1] = 0;
    ((uint8_t *)param_1)[2] = 0;
    ((uint8_t *)param_1)[3] = 0;
    ((uint8_t *)param_1)[4] = 0;
    ((uint8_t *)param_1)[5] = 0;
    ((uint8_t *)param_1)[6] = 0;
    ((uint8_t *)param_1)[7] = 0;
    ((uint8_t *)param_1)[8] = 0;
    ((uint8_t *)param_1)[9] = 0;
    ((uint8_t *)param_1)[10] = 0;
    ((uint8_t *)param_1)[0xb] = 0;
    ((uint8_t *)param_1)[0xc] = 0;
    ((uint8_t *)param_1)[0xd] = 0;
    ((uint8_t *)param_1)[0xe] = 0;
    ((uint8_t *)param_1)[0xf] = 0;
  }
  return;
}

/* @k10d free_heap_if_flagged_1044bac8 @ 0x1044bac8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void sd_csd_delete(void *param_1,uint param_2)
{
  if ((param_1 != (void *)0x0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d zero_sixteen_bytes @ 0x1044bae0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void sd_csd_clear(void *param_1)
{
  *(uint8_t *)param_1 = 0;
  ((uint8_t *)param_1)[1] = 0;
  ((uint8_t *)param_1)[2] = 0;
  ((uint8_t *)param_1)[3] = 0;
  ((uint8_t *)param_1)[4] = 0;
  ((uint8_t *)param_1)[5] = 0;
  ((uint8_t *)param_1)[6] = 0;
  ((uint8_t *)param_1)[7] = 0;
  ((uint8_t *)param_1)[8] = 0;
  ((uint8_t *)param_1)[9] = 0;
  ((uint8_t *)param_1)[10] = 0;
  ((uint8_t *)param_1)[0xb] = 0;
  ((uint8_t *)param_1)[0xc] = 0;
  ((uint8_t *)param_1)[0xd] = 0;
  ((uint8_t *)param_1)[0xe] = 0;
  ((uint8_t *)param_1)[0xf] = 0;
  return;
}

/* @k10d return_r4_passthrough_1044bb2e @ 0x1044bb2e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t sd_csd_raw_ptr(uint32_t r4_in)
{
  return r4_in;
}

/* @k10d extract_high_two_bits @ 0x1044bb30
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the top two bits (bits 7 and 6) of the first byte of the input pointer.
 * summary:
 *   The function takes a byte pointer, reads the first byte, and right-shifts it by 6
 *   positions to isolate the most significant two bits. It returns this 2-bit value as an
 *   integer. No other operations or memory accesses are performed.
 * @end */
int sd_csd_get_structure(byte *param_1)
{
  return (int)(uint)*param_1 >> 6;
}

/* @k10d read_byte_at_offset_3_1044bb46 @ 0x1044bb46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint8_t sd_csd_get_tran_speed(void *param_1)
{
  return *(uint8_t *)((int)param_1 + 3);
}

/* @k10d read_low_nibble_at_offset_5 @ 0x1044bb68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
byte sd_csd_get_read_bl_len(void *param_1)
{
  return *(byte *)((int)param_1 + 5) & 0xf;
}

/* @k10d extract_16bit_value_from_packet @ 0x1044bba2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Extracts a 16-bit value from a byte buffer based on a type code returned by a helper
 *   function.
 * summary:
 *   Calls extract_high_two_bits to determine the data format (0 or 1). If 0, it constructs
 *   a 16-bit value from bits in bytes 6-8. If 1, it constructs a 16-bit value from bytes
 *   7-9. Returns 0 for other cases. The specific camera subsystem is not identifiable from
 *   the pseudocode alone.
 * @end */
uint sd_csd_get_c_size(byte *param_1)
{
  int iVar1;
  uint uVar2;

  iVar1 = sd_csd_get_structure(param_1);
  if (iVar1 == 0) {
    uVar2 = (param_1[6] & 3) << 10 | (uint)param_1[7] << 2 | (int)(uint)param_1[8] >> 6;
  }
  else if (iVar1 == 1) {
    uVar2 = (param_1[7] & 0x3f) << 0x10 | (uint)param_1[8] << 8 | (uint)param_1[9];
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d extract_three_bit_field_1044bbf8 @ 0x1044bbf8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns a 3-bit value from byte offset 8 of the input buffer if a validity check
 *   passes.
 * summary:
 *   Calls extract_high_two_bits with the input pointer to perform a check. If the check
 *   returns 0, it extracts bits 3-5 from the byte at offset 8 of the buffer. If the check
 *   fails (non-zero), it returns 0. The specific meaning of the 3-bit field is unknown
 *   without further context.
 * @end */
uint sd_csd_get_vdd_r_curr_min(byte *param_1)
{
  int iVar1;
  uint uVar2;

  iVar1 = sd_csd_get_structure(param_1);
  if (iVar1 == 0) {
    uVar2 = (int)(uint)param_1[8] >> 3 & 7;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d get_low_three_bits_if_valid @ 0x1044bc1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
byte sd_csd_get_vdd_r_curr_max(byte *param_1)
{
  int iVar1;
  byte bVar2;

  iVar1 = sd_csd_get_structure(param_1);
  if (iVar1 == 0) {
    bVar2 = param_1[8] & 7;
  }
  else {
    bVar2 = 0;
  }
  return bVar2;
}

/* @k10d extract_bits_5_to_7_from_byte @ 0x1044bc3a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
int sd_csd_get_vdd_w_curr_min(byte *param_1)
{
  int iVar1;

  iVar1 = sd_csd_get_structure(param_1);
  if (iVar1 == 0) {
    iVar1 = (int)(uint)param_1[9] >> 5;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d extract_three_bit_field_1044bc5c @ 0x1044bc5c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns a 3-bit value from byte 9 of the input if a validity check passes, else 0.
 * summary:
 *   Calls extract_high_two_bits with the input pointer as a validity or status check. If
 *   the callee returns 0, it extracts bits 2-4 (value 0-7) from the 10th byte of the input
 *   structure. If the check fails, it returns 0. The specific meaning of the 3-bit field is
 *   unknown without more context.
 * @end */
uint sd_csd_get_vdd_w_curr_max(byte *param_1)
{
  int iVar1;
  uint uVar2;

  iVar1 = sd_csd_get_structure(param_1);
  if (iVar1 == 0) {
    uVar2 = (int)(uint)param_1[9] >> 2 & 7;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d extract_two_bit_field @ 0x1044bc7e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Extracts a 2-bit value from bytes 9 and 10 of a structure if a validity check passes.
 * summary:
 *   Calls extract_high_two_bits to validate the input pointer. If valid, it constructs a
 *   2-bit integer by taking the lower 2 bits of byte 9 and the highest bit of byte 10.
 *   Returns 0 if the validation fails or the field is zero.
 * @end */
uint sd_csd_get_c_size_mult(byte *param_1)
{
  int iVar1;
  uint uVar2;

  iVar1 = sd_csd_get_structure(param_1);
  if (iVar1 == 0) {
    uVar2 = (param_1[9] & 3) << 1 | (int)(uint)param_1[10] >> 7;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d FUN_1044bd30 @ 0x1044bd30
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 126_companion_spi_driver (address-natural: after extract_two_bit_field 0x1044bc7e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint sd_csd_is_write_protected(int param_1)
{
  return (int)(uint)*(byte *)(param_1 + 0xe) >> 5 & 1;
}

/* @k10d compute_sensor_pixel_count @ 0x1044bd60
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calculates the total number of pixels in a sensor region based on its type and
 *   dimensions.
 * summary:
 *   The function first calls extract_high_two_bits to determine a type or mode. If the
 *   result is 0, it retrieves parameters via read_low_nibble_at_offset_5 and
 *   extract_two_bit_field, and a base value via extract_16bit_value_from_packet, then
 *   computes a product involving shifts and multiplications. If the result is 1, it
 *   multiplies the value from extract_16bit_value_from_packet by 0x400. Otherwise, it
 *   returns 0. The arithmetic suggests calculating a size or count, likely related to
 *   sensor readout or buffer dimensions.
 * @end */
int sd_csd_get_sector_count(byte *param_1)
{
  int iVar1;
  byte bVar2;
  char cVar3;

  iVar1 = sd_csd_get_structure(param_1);
  if (iVar1 == 0) {
    bVar2 = sd_csd_get_read_bl_len(param_1);
    cVar3 = sd_csd_get_c_size_mult(param_1);
    iVar1 = sd_csd_get_c_size(param_1);
    iVar1 = (iVar1 + 1) * (2 << (cVar3 + 1U & 0x1f)) * ((uint)(2 << (bVar2 - 1 & 0x1f)) >> 9);
  }
  else if (iVar1 == 1) {
    iVar1 = sd_csd_get_c_size(param_1);
    iVar1 = (iVar1 + 1) * 0x400;
  }
  else {
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d compute_scaled_lookup_value @ 0x1044bdb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
int sd_csd_get_max_clock_khz(void *param_1)
{
  byte bVar1;
  byte bVar2;

  bVar1 = sd_csd_get_tran_speed(param_1);
  bVar2 = sd_csd_get_tran_speed(param_1);
  return *(int *)(((int)(uint)bVar2 >> 3 & 0xfU) * 4 + 0x105a1b88/*ROM*/) *
         (*(uint *)((bVar1 & 7) * 4 + 0x105a1b78/*ROM*/) / 10);
}
