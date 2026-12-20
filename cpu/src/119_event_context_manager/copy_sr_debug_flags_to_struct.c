/* @k10d copy_sr_debug_flags_to_struct @ 0x10433c78
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 119_event_context_manager (unit names are model-proposed)
 * purpose:
 *   Reads five boolean flags from an object and stores them into consecutive bytes of the
 *   caller's structure.
 * summary:
 *   The function retrieves a pointer via return_sram_address_10435ae4 and calls five
 *   accessor functions (debug_flag_reader_0x08, debug_flag_reader_0x0c,
 *   check_magic_at_offset_0xc, check_magic_at_offset_0x10, debug_flag_writer_0x18) to get
 *   boolean values. It writes these values to offsets 0x14 through 0x18 of the structure
 *   pointed to by param_1. It also calls nv_settings_subsystem_get_instance and nv_settings_mgr_get_module with a
 *   constant argument of 3, likely for logging or state management, but the specific
 *   subsystem (e.g., AE, AF) is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"

void copy_sr_debug_flags_to_struct(void *dest_struct)

{
  uint32_t sr_driver;
  void *sram_obj;
  bool flag_val;
  uint8_t *dest;

  sr_driver = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(NvSettingsMgr **)(sr_driver + 4), 3);
  sram_obj = (void *)return_sram_address_10435ae4();
  dest = (uint8_t *)dest_struct;
  flag_val = debug_flag_reader_0x08(sram_obj);
  dest[0x14] = flag_val;
  flag_val = debug_flag_reader_0x0c(sram_obj);
  dest[0x15] = flag_val;
  flag_val = check_magic_at_offset_0xc(sram_obj);
  dest[0x16] = flag_val;
  flag_val = check_magic_at_offset_0x10(sram_obj);
  dest[0x17] = flag_val;
  flag_val = debug_flag_writer_0x18(sram_obj);
  dest[0x18] = flag_val;
  return;
}
