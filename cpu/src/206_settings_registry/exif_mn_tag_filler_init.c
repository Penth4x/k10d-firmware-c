/* @k10d initialize_object_state_104a387c @ 0x104a387c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Initializes object fields by calling setup routines and storing results from two getter
 *   functions.
 * summary:
 *   The function calls nv_settings_subsystem_get_instance and passes a pointer offset by 4 to
 *   nv_settings_mgr_get_module with argument 9. It then stores the return values of
 *   return_sram_address_104357ec and get_or_init_sram_buffer_1052c5b8 into offsets 0x5c and
 *   0x64 of the object. Finally, it calls initialize_two_entry_table and
 *   initialize_parameter_table on the object and returns 1. The specific roles of the
 *   callees are unknown, preventing a more specific camera-subsystem name.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"

uint32_t exif_mn_tag_filler_init(cls_105b6554 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = nv_settings_subsystem_get_instance();
  nv_settings_mgr_get_module(*(void **)(iVar1 + 4),9);
  uVar2 = return_sram_address_104357ec();
  param_1->field_0x5c = uVar2;
  uVar2 = get_or_init_sram_buffer_1052c5b8();
  param_1->field_0x64 = uVar2;
  exif_mn_tag_filler_init_raw_dev_table((int)(param_1));
  exif_mn_tag_filler_init_custom_table((int)(param_1));
  return 1;
}
