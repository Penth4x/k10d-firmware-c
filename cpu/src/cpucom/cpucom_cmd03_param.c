#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_cmd03_param.h"

/* @k10d cpucom_cmd03_param_new @ 0x104bb18e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void cpucom_cmd03_param_new(uint16_t *param_1)

{
  if ((param_1 != (uint16_t *)0x0) ||
     (param_1 = (uint16_t *)heap_alloc((void *)10), param_1 != (uint16_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint8_t *)(param_1 + 2) = 0;
    *(uint8_t *)((int)param_1 + 5) = 0;
    *(uint8_t *)(param_1 + 3) = 0;
    *(uint8_t *)((int)param_1 + 7) = 0;
    *(uint8_t *)(param_1 + 4) = 0;
  }
  return;
}

/* @k10d cpucom_cmd03_param_delete @ 0x104bb1c2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void cpucom_cmd03_param_delete(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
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
void cpucom_cmd03_param_set_val00(uint16_t *param_1,uint16_t param_2)

{
  *param_1 = param_2;
  return;
}

/* @k10d cpucom_cmd03_param_set_bits_0_1 @ 0x104bb1e4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_cmd03_param_set_bits_0_1(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d cpucom_cmd03_param_set_bit_2 @ 0x104bb1ea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_cmd03_param_set_bit_2(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 5) = param_2;
  return;
}

/* @k10d cpucom_cmd03_param_set_bits_3_4 @ 0x104bb1f0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_cmd03_param_set_bits_3_4(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 6) = param_2;
  return;
}

/* @k10d cpucom_cmd03_param_set_bit_5 @ 0x104bb1f6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_cmd03_param_set_bit_5(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 7) = param_2;
  return;
}

/* @k10d cpucom_cmd03_param_set_bits_6_7 @ 0x104bb1fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_cmd03_param_set_bits_6_7(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 8) = param_2;
  return;
}

/* @k10d cpucom_cmd03_param_get_val00 @ 0x104bb202
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t cpucom_cmd03_param_get_val00(uint16_t *param_1)

{
  return *param_1;
}

/* @k10d cpucom_cmd03_param_get_bits_0_1 @ 0x104bb20c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_cmd03_param_get_bits_0_1(int param_1)

{
  return *(uint8_t *)(param_1 + 4);
}

/* @k10d cpucom_cmd03_param_get_bit_2 @ 0x104bb212
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_cmd03_param_get_bit_2(int param_1)

{
  return *(uint8_t *)(param_1 + 5);
}

/* @k10d cpucom_cmd03_param_get_bits_3_4 @ 0x104bb218
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_cmd03_param_get_bits_3_4(int param_1)

{
  return *(uint8_t *)(param_1 + 6);
}

/* @k10d cpucom_cmd03_param_get_bit_5 @ 0x104bb21e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_cmd03_param_get_bit_5(int param_1)

{
  return *(uint8_t *)(param_1 + 7);
}

/* @k10d cpucom_cmd03_param_get_bits_6_7 @ 0x104bb224
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 224_ae_settings_manager (address-natural: after cpucom_cmd03_param_delete 0x104bb1c2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_cmd03_param_get_bits_6_7(int param_1)

{
  return *(uint8_t *)(param_1 + 8);
}
