/* ---------------------------------------------------------------------------
 * rom_product_info.c — RomProductInfo (ROM header 0x1000006a..0x100000ab: K10D model/DCF prefix getters), 9 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rom_product_info.h"

/* @k10d rom_info_get_model_id @ 0x10459318
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw rom_info_get_model_id(); fidelity via asmdiff.
 * @end */
uint32_t rom_info_get_model_id()
{
  return *(uint16_t *)0x1000006a;
}

/* @k10d rom_info_get_hw_rev_a @ 0x10459322
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw rom_info_get_hw_rev_a(); fidelity via asmdiff.
 * @end */
uint32_t rom_info_get_hw_rev_a()
{
  return *(uint16_t *)0x1000006c;
}

/* @k10d rom_info_get_hw_rev_b @ 0x1045932c
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw rom_info_get_hw_rev_b(); fidelity via asmdiff.
 * @end */
uint32_t rom_info_get_hw_rev_b()
{
  return *(uint16_t *)0x1000006e;
}

/* @k10d rom_info_get_model_name @ 0x10459346
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw rom_info_get_model_name(); fidelity via asmdiff.
 * @end */
uint32_t rom_info_get_model_name()
{
  return 0x1000008a;
}

/* @k10d rom_info_get_device_type @ 0x1045934e
 * unit: 176_key_screen_registry (model-proposed)
 * purpose: recovered leaf called via raw rom_info_get_device_type(); fidelity via asmdiff.
 * @end */
uint32_t rom_info_get_device_type()
{
  return 0x1000008f;
}

/* @k10d rom_info_get_dcf_version @ 0x10459356
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 176_key_screen_registry (address-natural: after rom_info_get_device_type 0x1045934e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t rom_info_get_dcf_version(uint32_t param_x0)

{
  return (*(volatile uint16_t *)0x1000009e);
}

/* @k10d rom_info_get_dcf_dir_suffix @ 0x10459360
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 176_key_screen_registry (address-natural: after rom_info_get_dcf_version 0x10459356)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t rom_info_get_dcf_dir_suffix(uint32_t param_x0)

{
  return 0x100000a0/*ROM*/;
}

/* @k10d rom_info_get_srgb_prefix @ 0x10459368
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 176_key_screen_registry (address-natural: after rom_info_get_dcf_version 0x10459356)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t rom_info_get_srgb_prefix(void)

{
  return 0x100000a6/*ROM*/;
}

/* @k10d rom_info_get_adobergb_prefix @ 0x10459370
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 176_key_screen_registry (address-natural: after rom_info_get_dcf_version 0x10459356)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t rom_info_get_adobergb_prefix(uint32_t param_x0)

{
  return 0x100000ab/*ROM*/;
}
