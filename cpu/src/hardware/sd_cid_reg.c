/* SdCidReg (16-byte SD Card Identification Register value class, 12 methods) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sd_cid_reg.h"

/* @k10d zero_initialize_16_bytes_1044b964 @ 0x1044b964
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void sd_cid_new(void *param_1)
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

/* @k10d free_heap_if_flagged_1044b9bc @ 0x1044b9bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void sd_cid_delete(void *param_1,uint param_2)
{
  if ((param_1 != (void *)0x0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d clear_sixteen_bytes @ 0x1044b9d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void sd_cid_clear(void *param_1)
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

/* @k10d return_r4_passthrough_1044ba22 @ 0x1044ba22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t sd_cid_raw_ptr(uint32_t r4_in)
{
  return r4_in;
}

/* @k10d read_first_byte_1044ba24 @ 0x1044ba24
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint8_t sd_cid_get_mid(const void *param_1)
{
  return *(const uint8_t *)param_1;
}

/* @k10d FUN_1044ba28 @ 0x1044ba28
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after read_first_byte_1044ba24 0x1044ba24)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int sd_cid_get_oid_ptr(int param_1)
{
  return param_1 + 1;
}

/* @k10d FUN_1044ba2c @ 0x1044ba2c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after read_first_byte_1044ba24 0x1044ba24)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int sd_cid_get_pnm_ptr(int param_1)
{
  return param_1 + 3;
}

/* @k10d FUN_1044ba30 @ 0x1044ba30
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after read_first_byte_1044ba24 0x1044ba24)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t sd_cid_get_prv(int param_1)
{
  return *(uint8_t *)(param_1 + 8);
}

/* @k10d FUN_1044ba36 @ 0x1044ba36
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after read_first_byte_1044ba24 0x1044ba24)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int sd_cid_get_psn_ptr(int param_1)
{
  return param_1 + 9;
}

/* @k10d read_two_byte_value_1044ba3a @ 0x1044ba3a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads two consecutive bytes from a memory location and combines them into a single byte
 *   value.
 * summary:
 *   The function takes a pointer, reads the byte at offset 0xd, shifts it left by 4 bits,
 *   and ORs it with the byte at offset 0xe. It returns the resulting 8-bit value. No
 *   callees are involved.
 * @end */
byte sd_cid_get_mdt_raw(void *param_1)
{
  return *(char *)((int)param_1 + 0xd) << 4 | *(byte *)((int)param_1 + 0xe);
}

/* @k10d compute_value_from_high_nibble @ 0x1044ba50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
int sd_cid_get_mfg_year(int param_1)
{
  byte bVar1;

  bVar1 = sd_cid_get_mdt_raw((void *)param_1);
  return ((int)(uint)bVar1 >> 4) + 2000;
}

/* @k10d get_low_three_bits @ 0x1044ba62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
byte sd_cid_get_mfg_month(int param_1)
{
  byte bVar1;

  bVar1 = sd_cid_get_mdt_raw((void *)param_1);
  return bVar1 & 7;
}
