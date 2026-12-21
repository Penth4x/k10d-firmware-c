#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_cmd03_param.h"

/* @k10d cpucom_cmd03_param_new @ 0x104bb18e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void cpucom_cmd03_param_new(CpucomCmd03Param *self)
{
  if ((self != (CpucomCmd03Param *)0x0) ||
     (self = (CpucomCmd03Param *)heap_alloc((void *)sizeof(CpucomCmd03Param)), self != (CpucomCmd03Param *)0x0)) {
    self->val_00 = 0;
    self->val_02 = 0;
    self->bits_0_1 = 0;
    self->bit_2 = 0;
    self->bits_3_4 = 0;
    self->bit_5 = 0;
    self->bits_6_7 = 0;
  }
  return;
}

/* @k10d cpucom_cmd03_param_delete @ 0x104bb1c2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void cpucom_cmd03_param_delete(CpucomCmd03Param *self, uint flags)
{
  if ((self != (CpucomCmd03Param *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d cpucom_cmd03_param_set_val00 @ 0x104bb1da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void cpucom_cmd03_param_set_val00(CpucomCmd03Param *self, uint16_t val)
{
  self->val_00 = val;
  return;
}

/* @k10d cpucom_cmd03_param_set_bits_0_1 @ 0x104bb1e4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void cpucom_cmd03_param_set_bits_0_1(CpucomCmd03Param *self, uint8_t val)
{
  self->bits_0_1 = val;
  return;
}

/* @k10d cpucom_cmd03_param_set_bit_2 @ 0x104bb1ea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void cpucom_cmd03_param_set_bit_2(CpucomCmd03Param *self, uint8_t val)
{
  self->bit_2 = val;
  return;
}

/* @k10d cpucom_cmd03_param_set_bits_3_4 @ 0x104bb1f0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void cpucom_cmd03_param_set_bits_3_4(CpucomCmd03Param *self, uint8_t val)
{
  self->bits_3_4 = val;
  return;
}

/* @k10d cpucom_cmd03_param_set_bit_5 @ 0x104bb1f6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void cpucom_cmd03_param_set_bit_5(CpucomCmd03Param *self, uint8_t val)
{
  self->bit_5 = val;
  return;
}

/* @k10d cpucom_cmd03_param_set_bits_6_7 @ 0x104bb1fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void cpucom_cmd03_param_set_bits_6_7(CpucomCmd03Param *self, uint8_t val)
{
  self->bits_6_7 = val;
  return;
}

/* @k10d cpucom_cmd03_param_get_val00 @ 0x104bb202
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint16_t cpucom_cmd03_param_get_val00(CpucomCmd03Param *self)
{
  return self->val_00;
}

/* @k10d cpucom_cmd03_param_get_bits_0_1 @ 0x104bb20c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint8_t cpucom_cmd03_param_get_bits_0_1(CpucomCmd03Param *self)
{
  return self->bits_0_1;
}

/* @k10d cpucom_cmd03_param_get_bit_2 @ 0x104bb212
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint8_t cpucom_cmd03_param_get_bit_2(CpucomCmd03Param *self)
{
  return self->bit_2;
}

/* @k10d cpucom_cmd03_param_get_bits_3_4 @ 0x104bb218
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint8_t cpucom_cmd03_param_get_bits_3_4(CpucomCmd03Param *self)
{
  return self->bits_3_4;
}

/* @k10d cpucom_cmd03_param_get_bit_5 @ 0x104bb21e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint8_t cpucom_cmd03_param_get_bit_5(CpucomCmd03Param *self)
{
  return self->bit_5;
}

/* @k10d cpucom_cmd03_param_get_bits_6_7 @ 0x104bb224
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint8_t cpucom_cmd03_param_get_bits_6_7(CpucomCmd03Param *self)
{
  return self->bits_6_7;
}
