#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_filler_base.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "exif_image_slot_table.h"
#include "exif_tag_entry.h"
#include "cpucom_pkt_n.h"
#include "cpucom_release_count.h"
#include "exif_mn_tag_filler.h"

/* @k10d cls_105b6554_new @ 0x104a3798
 * name: verified (structural evidence: heap_alloc(0x70) when NULL; stores vtable 0x105b6554; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6554 (vtable 0x105b6554, 0x70 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x70) when NULL; stores vtable 0x105b6554; returns param_1
 * @end */
int exif_mn_tag_filler_new(cls_105b6554 *param_1)

{
  uint32_t uVar1;
  
  if ((param_1 != (cls_105b6554 *)0x0) ||
     (param_1 = (cls_105b6554 *)heap_alloc((void *)0x70), param_1 != (cls_105b6554 *)0x0)) {
    exif_tag_filler_base_new((ExifTagFillerBase *)(uintptr_t)((cls_105b6320 *)param_1));
    param_1->field_0x4 = 0x105b6554/*ROM*/;
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
    param_1->field_0x24 = 0;
    param_1->field_0x28 = 0;
    param_1->field_0x2c = 0;
    param_1->field_0x30 = 0;
    param_1->field_0x34 = 0;
    param_1->field_0x38 = 0;
    param_1->field_0x3c = 0;
    param_1->field_0x40 = 0;
    param_1->field_0x44 = 0;
    param_1->field_0x48 = 0;
    param_1->field_0x4c = 0;
    param_1->field_0x50 = 0;
    param_1->field_0x54 = 0;
    param_1->field_0x58 = 0;
    param_1->field_0x5c = 0;
    param_1->field_0x60 = 0;
    param_1->field_0x64 = 0;
    param_1->field_0x68 = 0;
    param_1->field_0x6c = 0;
    uVar1 = get_or_init_heap_block();
    param_1->field_0x50 = uVar1;
  }
  return (int)param_1;
}

/* @k10d cls_105b6554_delete @ 0x104a3844
 * name: verified (structural evidence: stores vtable 0x105b6554 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6554 (vtable 0x105b6554): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6554 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_mn_tag_filler_delete(cls_105b6554 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6554 *)0x0) {
    param_1->field_0x4 = 0x105b6554/*ROM*/;
    exif_tag_filler_base_delete((ExifTagFillerBase *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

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

/* @k10d release_two_handles @ 0x104a38cc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a single helper twice on two consecutive pointer fields of a struct.
 * summary:
 *   Reads the 32-bit values at offsets 0x68 and 0x6c of the object pointed to by param_1
 *   and passes each to heap_free_2. The helper's role is unknown, so the operation is
 *   described mechanically as two sequential calls on adjacent fields. No other side
 *   effects are visible.
 * @end */
void exif_mn_tag_filler_release_tables(cls_105b6554 *param_1)

{
  heap_free_2((void *)(uintptr_t)(param_1->field_0x68));
  heap_free_2((void *)(uintptr_t)(param_1->field_0x6c));
  return;
}

/* @k10d dispatch_event_by_code_104a38f0 @ 0x104a38f0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Dispatches to a specific handler function based on the value of the first ushort in
 *   param_2.
 * summary:
 *   Reads the first 16-bit value from param_2 and uses a large binary search tree to select
 *   one of many handler functions. Returns 1 if a handler is found and called, or 0 if the
 *   code is unrecognized. Some codes map to a shared handler
 *   (write_four_bytes_to_mmio_block_104a5c9c or compute_four_channel_weights) with an
 *   additional integer parameter derived from the code.
 * @end */
/* WARNING: Instruction at (ram,0x104a3904) overlaps instruction at (ram,0x104a3902)
    */

uint32_t exif_mn_tag_filler_fill_tag(cls_105b6554 *param_1,ushort *param_2)

{
  ushort uVar1;
  uint32_t uVar2;
  
  uVar1 = *param_2;
  if (uVar1 == 0x49) {
    exif_mn_tag_filler_fill_noise_reduction((uint32_t)param_1, (uint32_t)param_2);
    return 1;
  }
  if (uVar1 < 0x4a) {
    if (uVar1 == 0x20) {
      exif_mn_tag_filler_fill_contrast((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 < 0x21) {
      if (uVar1 == 0xd) {
        exif_mn_tag_filler_fill_focus_mode((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (0xd < uVar1) {
        if (uVar1 == 0x17) {
          exif_mn_tag_filler_fill_metering_mode((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (0x17 < uVar1) {
          if (uVar1 == 0x1a) {
            exif_mn_tag_filler_fill_wb_mode((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (0x1a < uVar1) {
            if (uVar1 == 0x1d) {
              exif_mn_tag_filler_fill_focal_length((uint32_t)param_1, (uint32_t)param_2);
              return 1;
            }
            if (uVar1 != 0x1f) {
              return 0;
            }
            exif_mn_tag_filler_fill_saturation((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 == 0x18) {
            exif_mn_tag_filler_fill_auto_bracketing((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 != 0x19) {
            return 0;
          }
          exif_mn_tag_filler_fill_white_balance((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x13) {
          exif_mn_tag_filler_fill_fnumber((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (0x13 < uVar1) {
          if (uVar1 == 0x14) {
            exif_mn_tag_filler_fill_iso((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 != 0x16) {
            return 0;
          }
          exif_mn_tag_filler_fill_exposure_comp((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xe) {
          exif_mn_tag_filler_fill_af_point((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 != 0x12) {
          return 0;
        }
        exif_mn_tag_filler_fill_exposure_time((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 == 4) {
        exif_mn_tag_filler_fill_preview_start((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (4 < uVar1) {
        if (uVar1 == 7) {
          exif_mn_tag_filler_fill_time((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (7 < uVar1) {
          if (uVar1 == 8) {
            exif_mn_tag_filler_fill_quality((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 != 0xc) {
            return 0;
          }
          exif_mn_tag_filler_fill_flash_mode((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 5) {
          exif_mn_tag_filler_fill_model_id((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 != 6) {
          return 0;
        }
        exif_mn_tag_filler_fill_date((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 == 0) {
        exif_mn_tag_filler_fill_version((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 == 1) {
        exif_mn_tag_filler_fill_mode((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 == 2) {
        exif_mn_tag_filler_fill_preview_size((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 != 3) {
        return 0;
      }
      exif_mn_tag_filler_fill_preview_len((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 == 0x34) {
      exif_mn_tag_filler_fill_drive_mode((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (0x34 < uVar1) {
      if (uVar1 == 0x3e) {
        exif_mn_tag_filler_fill_preview_borders((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (0x3e < uVar1) {
        if (uVar1 == 0x41) {
          exif_mn_tag_filler_fill_img_proc_count((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (0x41 < uVar1) {
          if (uVar1 == 0x47) {
            exif_mn_tag_filler_fill_camera_temp((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 != 0x48) {
            return 0;
          }
          exif_mn_tag_filler_fill_ae_lock((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x3f) {
          exif_mn_tag_filler_fill_lens_type((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 != 0x40) {
          return 0;
        }
        exif_mn_tag_filler_fill_sensitivity_adj((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 == 0x38) {
        exif_mn_tag_filler_fill_image_area_offset((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (0x38 < uVar1) {
        if (uVar1 == 0x39) {
          exif_mn_tag_filler_fill_raw_image_size((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 != 0x3d) {
          return 0;
        }
        exif_mn_tag_filler_fill_data_scaling((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 == 0x35) {
        exif_mn_tag_filler_fill_sensor_size((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 != 0x37) {
        return 0;
      }
      exif_mn_tag_filler_fill_color_space((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 == 0x26) {
      exif_mn_tag_filler_fill_dest_dst((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (0x26 < uVar1) {
      if (uVar1 == 0x2d) {
        exif_mn_tag_filler_fill_effective_lv((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (0x2d < uVar1) {
        if (uVar1 == 0x32) {
          exif_mn_tag_filler_fill_image_processing((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 != 0x33) {
          return 0;
        }
        exif_mn_tag_filler_fill_picture_mode((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 == 0x27) {
        exif_mn_tag_filler_fill_dsp_fw_ver((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 != 0x28) {
        return 0;
      }
      exif_mn_tag_filler_fill_cpu_fw_ver((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 == 0x23) {
      exif_mn_tag_filler_fill_hometown_city((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (0x23 < uVar1) {
      if (uVar1 == 0x24) {
        exif_mn_tag_filler_fill_dest_city((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 != 0x25) {
        return 0;
      }
      exif_mn_tag_filler_fill_hometown_dst((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 == 0x21) {
      exif_mn_tag_filler_fill_sharpness((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 != 0x22) {
      return 0;
    }
    exif_mn_tag_filler_fill_world_time_loc((uint32_t)param_1, (uint32_t)param_2);
    return 1;
  }
  if (uVar1 != 0x20d) {
    if (uVar1 < 0x20e) {
      if (uVar1 == 0x5c) {
        exif_mn_tag_filler_fill_sr_info((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0x5d) {
        if (uVar1 == 0x55) {
          uVar2 = 2;
        }
        else if (uVar1 < 0x56) {
          if (uVar1 == 0x50) {
            exif_mn_tag_filler_fill_color_temp((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 < 0x51) {
            if (uVar1 == 0x4d) {
              exif_mn_tag_filler_fill_flash_exp_comp((uint32_t)param_1, (uint32_t)param_2);
              return 1;
            }
            if (uVar1 != 0x4f) {
              return 0;
            }
            exif_mn_tag_filler_fill_image_tone((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 == 0x53) {
            uVar2 = 0;
          }
          else {
            if (uVar1 != 0x54) {
              return 0;
            }
            uVar2 = 1;
          }
        }
        else if (uVar1 == 0x58) {
          uVar2 = 4;
        }
        else if (uVar1 < 0x59) {
          if (uVar1 == 0x56) {
            uVar2 = 6;
          }
          else {
            if (uVar1 != 0x57) {
              return 0;
            }
            uVar2 = 3;
          }
        }
        else if (uVar1 == 0x59) {
          uVar2 = 5;
        }
        else {
          if (uVar1 != 0x5a) {
            return 0;
          }
          uVar2 = 7;
        }
        exif_mn_tag_filler_fill_color_temp_preset((uint32_t)(param_1),(void *)(param_2),(uint32_t)(uVar2));
        return 1;
      }
      if (uVar1 == 0x206) {
        exif_mn_tag_filler_fill_ae_info((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0x207) {
        if (uVar1 == 0x200) {
          exif_mn_tag_filler_fill_black_point((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 < 0x201) {
          if (uVar1 == 0x5d) {
            exif_mn_tag_filler_fill_shutter_count((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 == 0x62) {
            exif_mn_tag_filler_fill_raw_dev_proc((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
        }
        else {
          if (uVar1 == 0x201) {
            exif_mn_tag_filler_fill_white_point((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 == 0x205) {
            exif_mn_tag_filler_fill_shot_info((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
        }
      }
      else {
        if (uVar1 == 0x209) {
          exif_mn_tag_filler_fill_ae_metering_segs((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 < 0x20a) {
          if (uVar1 == 0x207) {
            exif_mn_tag_filler_fill_lens_info((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 == 0x208) {
            exif_mn_tag_filler_fill_flash_info((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
        }
        else {
          if (uVar1 == 0x20a) {
            exif_mn_tag_filler_fill_flash_metering_segs((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 == 0x20b) {
            exif_mn_tag_filler_fill_slave_flash_segs((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
        }
      }
    }
    else {
      if (uVar1 == 0x21c) {
        exif_mn_tag_filler_fill_saturation_info((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0x21d) {
        if (uVar1 == 0x213) {
          uVar2 = 5;
        }
        else if (uVar1 < 0x214) {
          if (uVar1 == 0x210) {
            uVar2 = 6;
          }
          else if (uVar1 < 0x211) {
            if (uVar1 == 0x20e) {
              uVar2 = 1;
            }
            else {
              if (uVar1 != 0x20f) {
                return 0;
              }
              uVar2 = 2;
            }
          }
          else if (uVar1 == 0x211) {
            uVar2 = 3;
          }
          else {
            if (uVar1 != 0x212) {
              return 0;
            }
            uVar2 = 4;
          }
        }
        else {
          if (uVar1 == 0x216) {
            exif_mn_tag_filler_fill_filter_info((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (0x216 < uVar1) {
            if (uVar1 == 0x21a) {
              exif_mn_tag_filler_fill_custom_levels((uint32_t)param_1, (uint32_t)param_2);
              return 1;
            }
            if (uVar1 != 0x21b) {
              return 0;
            }
            exif_mn_tag_filler_fill_color_info((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 != 0x214) {
            if (uVar1 != 0x215) {
              return 0;
            }
            exif_mn_tag_filler_fill_camera_batt_info((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          uVar2 = 7;
        }
        goto code_r0x104a4486;
      }
      if (uVar1 == 0x222) {
        exif_mn_tag_filler_fill_color_matrix((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0x223) {
        if (uVar1 == 0x21f) {
          exif_mn_tag_filler_fill_lens_corr((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 < 0x220) {
          if (uVar1 == 0x21d) {
            exif_mn_tag_filler_fill_contrast_info((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 == 0x21e) {
            exif_mn_tag_filler_fill_sharpness_info((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
        }
        else {
          if (uVar1 == 0x220) {
            exif_mn_tag_filler_fill_camera_settings((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 == 0x221) {
            exif_mn_tag_filler_fill_ae_info2((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
        }
      }
      else {
        if (uVar1 == 0x3ff) {
          exif_mn_tag_filler_fill_unknown_3ff((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 < 0x400) {
          if (uVar1 == 0x223) {
            exif_mn_tag_filler_fill_raw_dev_info((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 == 0x224) {
            exif_mn_tag_filler_fill_tone_curves((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
        }
        else {
          if (uVar1 == 0x404) {
            exif_mn_tag_filler_fill_sensor_info((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
          if (uVar1 == 0x405) {
            exif_mn_tag_filler_fill_debug_info((uint32_t)param_1, (uint32_t)param_2);
            return 1;
          }
        }
      }
    }
    return 0;
  }
  uVar2 = 0;
code_r0x104a4486:
  exif_mn_tag_filler_fill_wb_rggb_levels((int)param_1,param_2,uVar2);
  return 1;
}

/* @k10d dispatch_virtual_slot_with_guard @ 0x104a455c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object, then conditionally calls another virtual method
 *   based on a helper's return value.
 * summary:
 *   The function first invokes virtual slot 7 (offset 0x3c) on the object pointed to by
 *   param_1+4. It then calls an unknown function at 0x104a29d0 with param_1 as an argument.
 *   If that function returns non-zero, it invokes virtual slot 8 (offset 0x44) on the same
 *   object and returns its result; otherwise, it returns 0. No camera-specific subsystems
 *   are identifiable from the available information.
 * @end */
uint32_t exif_mn_tag_filler_bind_source(cls_105b6554 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  (((vtbl_entry*)(param_1->field_0x4))[7].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[7].adj);
  iVar1 = exif_tag_filler_base_has_source((ExifTagFillerBase *)(uintptr_t)((int *)(param_1)));
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(param_1->field_0x4))[8].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[8].adj);
  }
  return uVar2;
}

/* @k10d FUN_104a45a0 @ 0x104a45a0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 206_settings_registry (address-natural: after dispatch_virtual_slot_with_guard 0x104a455c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void exif_mn_tag_filler_clear_ptrs(int param_1)

{
  *(uint32_t *)(param_1 + 8) = 0;
  *(uint32_t *)(param_1 + 0xc) = 0;
  *(uint32_t *)(param_1 + 0x10) = 0;
  *(uint32_t *)(param_1 + 0x14) = 0;
  *(uint32_t *)(param_1 + 0x18) = 0;
  *(uint32_t *)(param_1 + 0x1c) = 0;
  *(uint32_t *)(param_1 + 0x20) = 0;
  *(uint32_t *)(param_1 + 0x24) = 0;
  *(uint32_t *)(param_1 + 0x28) = 0;
  *(uint32_t *)(param_1 + 0x2c) = 0;
  *(uint32_t *)(param_1 + 0x30) = 0;
  *(uint32_t *)(param_1 + 0x34) = 0;
  *(uint32_t *)(param_1 + 0x38) = 0;
  *(uint32_t *)(param_1 + 0x3c) = 0;
  *(uint32_t *)(param_1 + 0x40) = 0;
  *(uint32_t *)(param_1 + 0x44) = 0;
  *(uint32_t *)(param_1 + 0x48) = 0;
  *(uint32_t *)(param_1 + 0x4c) = 0;
  *(uint32_t *)(param_1 + 0x60) = 0;
  *(uint32_t *)(param_1 + 0x58) = 0;
  *(uint32_t *)(param_1 + 0x54) = 0;
  return;
}

/* @k10d init_struct_with_offset_table @ 0x104a45f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_mn_tag_filler_bind_metadata(cls_105b6554 *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  param_1->field_0x58 = *(uint32_t *)((int)param_1->field_0x0 + 4);
  uVar2 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)((char*)(param_1) ->field_0x0),1);
  param_1->field_0x8 = uVar2;
  iVar1 = *(int *)(*(int *)param_1->field_0x0 + 4);
  if ((iVar1 == 2) || (iVar1 == 3)) {
    uVar2 = exif_image_slot_table_get_slot((ExifImageSlotTable *)(uintptr_t)((int *)param_1->field_0x0),3);
    param_1->field_0xc = uVar2;
  }
  param_1->field_0x10 = param_1->field_0x58;
  param_1->field_0x14 = param_1->field_0x58 + 0x1c;
  param_1->field_0x18 = param_1->field_0x58 + 0x30;
  param_1->field_0x1c = param_1->field_0x58 + 0x7c;
  param_1->field_0x20 = param_1->field_0x58 + 0x9c;
  param_1->field_0x24 = param_1->field_0x58 + 0xa4;
  param_1->field_0x28 = param_1->field_0x58 + 0xb0;
  param_1->field_0x2c = param_1->field_0x58 + 0xc4;
  param_1->field_0x30 = param_1->field_0x58 + 0xd8;
  param_1->field_0x34 = param_1->field_0x58 + 0xec;
  param_1->field_0x38 = param_1->field_0x58 + 0xfc;
  param_1->field_0x3c = param_1->field_0x58 + 0x10c;
  param_1->field_0x40 = param_1->field_0x58 + 0x4bc;
  param_1->field_0x44 = param_1->field_0x58 + 0x164;
  param_1->field_0x48 = param_1->field_0x58 + 0x4a8;
  param_1->field_0x4c = param_1->field_0x58 + 0x4b0;
  param_1->field_0x60 = *(uint32_t *)(param_1->field_0x58 + 0x4c4);
  param_1->field_0x54 = *(uint32_t *)(param_1->field_0x58 + 0x4d0);
  return 1;
}

/* @k10d read_four_status_bytes @ 0x104a471e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_encode_date(int param_1,uint8_t *param_2)

{
  uint8_t uVar1;

  /* the year's high byte: stock asr #8 of the 16-bit year */
  *param_2 = (uint8_t)((int)read_first_word_1045c66c((uint16_t *)(*(uint32_t *)(param_1 + 0x48))) >> 8);
  uVar1 = read_first_word_1045c66c((uint16_t *)(*(uint32_t *)(param_1 + 0x48)));
  param_2[1] = uVar1;
  uVar1 = read_byte_at_offset_two(*(void **)(param_1 + 0x48));
  param_2[2] = uVar1;
  uVar1 = read_byte_at_offset_three(*(void **)(param_1 + 0x48));
  param_2[3] = uVar1;
  return;
}

/* @k10d read_three_byte_status @ 0x104a476c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads three consecutive bytes from an object at offset 0x48 and writes them into a
 *   4-byte output buffer.
 * summary:
 *   The function calls three adjacent helper functions (read_byte_at_offset_5,
 *   read_byte_at_offset_six, read_byte_at_offset_seven), passing the pointer stored at
 *   param_1 + 0x48 to each. It stores the returned bytes into param_2[0], param_2[1], and
 *   param_2[2], respectively, and sets param_2[3] to 0. The specific role of the data at
 *   offset 0x48 is not determinable from the provided pseudocode and unnamed callees.
 * @end */
void exif_mn_tag_filler_encode_time(int param_1,uint8_t *param_2)

{
  uint8_t uVar1;
  
  uVar1 = read_byte_at_offset_5(*(void **)(param_1 + 0x48));
  *param_2 = uVar1;
  uVar1 = read_byte_at_offset_six(*(void **)(param_1 + 0x48));
  param_2[1] = uVar1;
  uVar1 = read_byte_at_offset_seven(*(void **)(param_1 + 0x48));
  param_2[2] = uVar1;
  param_2[3] = 0;
  return;
}

/* @k10d call_helper_with_fixed_args_104a47ae @ 0x104a47ae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with param_2, a fixed data pointer, and a constant length of 4.
 * summary:
 *   The function passes its second argument and the address of DAT_105b5ac8 to
 *   copy_bytes_to_struct_field, along with the integer 4. It contains no other logic or
 *   side effects. The role of the callee and the data pointer is unknown.
 * @end */
void exif_mn_tag_filler_fill_version(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),&DAT_105b5ac8/*ROM*/,4);
  return;
}

/* @k10d call_helper_with_param_and_zeros_104a47c8 @ 0x104a47c8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Forwards param_2 to write_word_to_dynamic_array with two zero arguments.
 * summary:
 *   The function takes two parameters and immediately calls write_word_to_dynamic_array,
 *   passing param_2 as the first argument and 0 for the second and third arguments. It then
 *   returns without any additional processing. The specific role of
 *   write_word_to_dynamic_array is unknown, so the camera subsystem context cannot be
 *   determined.
 * @end */
void exif_mn_tag_filler_fill_mode(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,0);
  return;
}

/* @k10d send_two_short_values_104a47dc @ 0x104a47dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Extracts two 16-bit values from a pointer field in param_1 and passes them to a helper
 *   with indices 0 and 1.
 * summary:
 *   The function reads a pointer from offset 8 of the param_1 structure. It dereferences
 *   this pointer to get the first 16-bit value and reads the second 16-bit value from
 *   offset 4 of the same pointed-to structure. Both values are passed to
 *   write_word_to_dynamic_array along with param_2 and indices 0 and 1 respectively. The
 *   specific role of write_word_to_dynamic_array is unknown, so the mechanical behavior is
 *   described as sending or passing two short values.
 * @end */
void exif_mn_tag_filler_fill_preview_size(int param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)**(uint32_t **)(param_1 + 8));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,(short)*(uint32_t *)(*(int *)(param_1 + 8) + 4));
  return;
}

/* @k10d forward_param_to_helper_104a4814 @ 0x104a4814
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Passes param_2 and a value from param_1's structure to write_to_dynamic_array.
 * summary:
 *   The function extracts a 32-bit value from the object pointed to by param_1 (at offset
 *   0x18 of the pointer stored at offset 8) and passes it along with param_2 to
 *   write_to_dynamic_array. It acts as a thin wrapper or adapter for the callee. No other
 *   operations or side effects are visible in the pseudocode.
 * @end */
void exif_mn_tag_filler_fill_preview_len(int param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint32_t *)(*(int *)(param_1 + 8) + 0x18));
  return;
}

/* @k10d forward_param_to_helper_104a482e @ 0x104a482e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Passes param_2 and a value loaded from an object field to a helper function.
 * summary:
 *   The function loads a 32-bit value from the memory address at offset 0x30 of the object
 *   pointed to by *(param_1 + 8). It then calls write_to_dynamic_array with param_2, 0, and
 *   the loaded value. No other operations or side effects are visible.
 * @end */
void exif_mn_tag_filler_fill_preview_start(int param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint32_t *)(*(int *)(param_1 + 8) + 0x30));
  return;
}

/* @k10d forward_param_to_helper_104a4848 @ 0x104a4848
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Passes param_2 and a value loaded from an object field to write_to_dynamic_array.
 * summary:
 *   The function dereferences param_1 + 0x58, then adds 0x4d4 to that pointer to read a
 *   32-bit value. It calls write_to_dynamic_array with param_2, 0, and the loaded value as
 *   arguments. No other operations or side effects are visible.
 * @end */
void exif_mn_tag_filler_fill_model_id(int param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint32_t *)(*(int *)(param_1 + 0x58) + 0x4d4));
  return;
}

/* @k10d call_two_helpers_with_stack_buffer @ 0x104a4864
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, passing a 4-byte stack buffer as the second argument to
 *   both.
 * summary:
 *   The function allocates a 4-byte local buffer on the stack. It first calls
 *   read_four_status_bytes with param_1 and the buffer, then calls
 *   copy_bytes_to_struct_field with param_2, the buffer, and the constant 4. The buffer
 *   likely serves as an intermediate data exchange between the two callees.
 * @end */
void exif_mn_tag_filler_fill_date(uint32_t param_1,int param_2)

{
  uint8_t auStack_c [4];
  
  exif_mn_tag_filler_encode_date(param_1,auStack_c);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),auStack_c,4);
  return;
}

/* @k10d write_two_byte_value_104a488a @ 0x104a488a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Formats a 16-bit value into a 4-byte buffer and writes it to a destination.
 * summary:
 *   The function calls read_three_byte_status to populate a local 4-byte stack buffer
 *   (auStack_c) using param_1. It then calls copy_bytes_to_struct_field, passing param_2,
 *   the buffer, and the length 4, likely to transmit or store the data. The specific roles
 *   of the callees are unknown, but the pattern suggests a data preparation and output
 *   operation.
 * @end */
void exif_mn_tag_filler_fill_time(uint32_t param_1,int param_2)

{
  uint8_t auStack_c [4];
  
  exif_mn_tag_filler_encode_time(param_1,auStack_c);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),auStack_c,4);
  return;
}

/* @k10d query_and_report_state @ 0x104a48b0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Queries a status value from an object and reports a derived state code to a handler.
 * summary:
 *   The function checks if the field at offset 0xc of the first argument is zero. If so, it
 *   calls settings_getter with the value at offset 0x44 and the constant 0x53, mapping the
 *   result (0, 1, or 2) to state codes 2, 1, or 0 respectively. If the field at 0xc is non-
 *   zero, it sets the state code to 4. Finally, it calls write_word_to_dynamic_array with
 *   the second argument, 0, and the determined state code.
 * @end */
void exif_mn_tag_filler_fill_quality(int param_1,int param_2)

{
  char cVar1;
  uint16_t uVar2;
  
  uVar2 = 0;
  if (*(int *)(param_1 + 0xc) == 0) {
    cVar1 = settings_getter(*(int *)(param_1 + 0x44),0x53);
    if (cVar1 == '\0') {
      uVar2 = 2;
    }
    else if (cVar1 == '\x01') {
      uVar2 = 1;
    }
    else if (cVar1 == '\x02') {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 4;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  return;
}

/* @k10d query_exposure_mode_state_104a4900 @ 0x104a4900
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads exposure mode and related camera state via virtual calls and writes a status word
 *   to a destination buffer.
 * summary:
 *   The function retrieves an object pointer from param_1+0x1c and invokes virtual slot 2
 *   (offset 0x14) with various integer arguments (4, 10, 6, 7, 9) to query camera state. It
 *   maps the result of the query with argument 6 into a specific status code (uVar3) using
 *   a switch statement, and checks a virtual call with argument 3 to set bit 8 (0x100).
 *   Finally, it calls write_word_to_dynamic_array to write the status code to param_2, and
 *   if a specific condition is met, writes a combined value from queries 10 and 9.
 * @end */
void exif_mn_tag_filler_fill_flash_mode(int param_1,int param_2)

{
  uint32_t uVar1;
  short sVar2;
  ushort uVar3;
  int iVar4;
  
  uVar3 = 0;
  iVar4 = **(int **)(param_1 + 0x1c);
  iVar4 = (((vtbl_entry*)(iVar4))[2].fn)
                    ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar4))[2].adj,4);
  if ((iVar4 == 0) &&
     (iVar4 = **(int **)(param_1 + 0x1c),
     iVar4 = (((vtbl_entry*)(iVar4))[2].fn)
                       ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar4))[2].adj,10),
     iVar4 == 0)) {
    uVar3 = 1;
  }
  else {
    iVar4 = **(int **)(param_1 + 0x1c);
    uVar1 = (((vtbl_entry*)(iVar4))[2].fn)
                      ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar4))[2].adj,6);
    switch(uVar1) {
    case 0:
      uVar3 = 2;
      break;
    case 1:
      uVar3 = 4;
      break;
    case 2:
      uVar3 = 0;
      break;
    case 3:
      uVar3 = 3;
      break;
    case 4:
      uVar3 = 1;
      break;
    case 5:
      uVar3 = 5;
      break;
    case 6:
      uVar3 = 6;
      break;
    case 7:
      iVar4 = **(int **)(param_1 + 0x1c);
      iVar4 = (((vtbl_entry*)(iVar4))[2].fn)
                        ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar4))[2].adj,7);
      if (iVar4 == 8) {
        uVar3 = 6;
      }
      else {
        uVar3 = 7;
      }
      break;
    case 8:
      uVar3 = 9;
      break;
    case 9:
      uVar3 = 10;
      break;
    case 10:
      uVar3 = 0xb;
    default:
      break;
    }
    iVar4 = **(int **)(param_1 + 0x1c);
    iVar4 = (((vtbl_entry*)(iVar4))[3].fn)
                      ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar4))[3].adj,3);
    if (iVar4 != 0) {
      uVar3 = uVar3 | 0x100;
    }
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar3);
  if (*(int *)(param_2 + 4) == 2) {
    iVar4 = **(int **)(param_1 + 0x1c);
    sVar2 = (((vtbl_entry*)(iVar4))[2].fn)
                      ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar4))[2].adj,10);
    iVar4 = **(int **)(param_1 + 0x1c);
    uVar3 = (((vtbl_entry*)(iVar4))[2].fn)
                      ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar4))[2].adj,9);
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,sVar2 << 8 | uVar3);
  }
  return;
}

/* @k10d query_object_state_and_report_104a4a3a @ 0x104a4a3a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object to get a state code and forwards it to a
 *   reporting function.
 * summary:
 *   The function retrieves a pointer from param_1 at offset 0x10 and performs a virtual
 *   call (slot 2) with argument 8. The return value is mapped to a specific code (3, 0x10,
 *   or 0x11) and passed to write_word_to_dynamic_array along with param_2 and 0. The
 *   specific meaning of the state codes and the reporting function is unknown.
 * @end */
void exif_mn_tag_filler_fill_focus_mode(int param_1,int param_2)

{
  uint16_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  iVar2 = **(int **)(param_1 + 0x10);
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar2))[2].adj,8);
  if (iVar2 == 0) {
    uVar1 = 3;
  }
  else if (iVar2 == 1) {
    uVar1 = 0x10;
  }
  else if (iVar2 == 2) {
    uVar1 = 0x11;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  return;
}

/* @k10d map_virtual_call_result_to_code @ 0x104a4a88
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_af_point(int param_1,int param_2)

{
  uint16_t uVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x10);
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar2))[2].adj,9);
  if (iVar2 == 1) {
    iVar2 = **(int **)(param_1 + 0x10);
    iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                      ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar2))[2].adj,10);
    if (iVar2 == 0x20) {
      uVar1 = 6;
    }
    else {
      if (iVar2 < 0x21) {
        if (iVar2 == 4) {
          uVar1 = 3;
          goto LAB_104a4b58;
        }
        if (iVar2 < 5) {
          if (iVar2 == 1) {
            uVar1 = 1;
            goto LAB_104a4b58;
          }
          if (iVar2 == 2) {
            uVar1 = 2;
            goto LAB_104a4b58;
          }
        }
        else {
          if (iVar2 == 8) {
            uVar1 = 4;
            goto LAB_104a4b58;
          }
          if (iVar2 == 0x10) {
            uVar1 = 5;
            goto LAB_104a4b58;
          }
        }
      }
      else {
        if (iVar2 == 0x100) {
          uVar1 = 9;
          goto LAB_104a4b58;
        }
        if (iVar2 < 0x101) {
          if (iVar2 == 0x40) {
            uVar1 = 7;
            goto LAB_104a4b58;
          }
          if (iVar2 == 0x80) {
            uVar1 = 8;
            goto LAB_104a4b58;
          }
        }
        else {
          if (iVar2 == 0x200) {
            uVar1 = 10;
            goto LAB_104a4b58;
          }
          if (iVar2 == 0x400) {
            uVar1 = 0xb;
            goto LAB_104a4b58;
          }
        }
      }
      uVar1 = 0;
    }
  }
  else if (iVar2 == 2) {
    uVar1 = 0xfffe;
  }
  else {
    uVar1 = 0xffff;
  }
LAB_104a4b58:
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  return;
}

/* @k10d compute_exposure_time_value @ 0x104a4b68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_exposure_time(int param_1,int param_2)

{
  uint32_t uVar1;
  char cVar5;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar6;
  int iVar7;
  int *piVar8;
  /* stock frame offsets 0x34..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_34[3];
    uint8_t pad_0_[28];
    ushort auStack_c[2];
  } frame_;
  piVar8 = (int *)frame_.auStack_34;
  uVar6 = 0;
  iVar7 = **(int **)(param_1 + 0x10);
  cVar5 = (((vtbl_entry*)(iVar7))[2].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar7))[2].adj,0);
  if ((cVar5 == '\t') || (cVar5 == '\f')) {
    uVar6 = *(int *)(*(int *)(param_1 + 0x58) + 0x508) * 100;
    if (0xa7c4 < uVar6) {
      uVar6 = 0xffffffff;
    }
  }
  else if ((cVar5 == '\x10') || (cVar5 == '\x11')) {
    uVar6 = 0x22b;
  }
  else {
    frame_.auStack_c[0] = 0;
    frame_.auStack_c[1] = 0;
    uVar1 = *(uint32_t *)(param_1 + 0x50);
    iVar7 = **(int **)(param_1 + 0x14);
    uVar2 = (((vtbl_entry*)(iVar7))[2].fn)
                      ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar7))[2].adj,0);
    uVar3 = exif_mn_tag_filler_is_manual_mode(param_1);
    iVar7 = **(int **)(param_1 + 0x14);
    uVar4 = (((vtbl_entry*)(iVar7))[2].fn)
                      ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar7))[2].adj,5);
    iVar7 = *(int *)(param_1 + 0x1c);
    *piVar8 = (int)&frame_.auStack_c[0];
    piVar8[1] = (int)&frame_.auStack_c[1];
    piVar8[2] = iVar7;
    validate_and_lookup_pair(uVar1,uVar2 & 0xff,uVar3,uVar4 & 0xff,(uint16_t *)*piVar8,(uint16_t *)piVar8[1]
                 ,(int *)piVar8[2]);
    if (frame_.auStack_c[1] != 0) {
      uVar6 = (int)((uint)frame_.auStack_c[0] * 100000) / (int)(uint)frame_.auStack_c[1];
    }
  }
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,uVar6);
  return;
}

/* @k10d collect_and_send_object_properties @ 0x104a4cac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Gathers several properties from two objects via virtual calls and passes them to a
 *   helper function.
 * summary:
 *   The function reads a pointer from param_1+0x14 and param_1+0x18, treating them as
 *   objects with virtual method tables. It invokes virtual slot 2 (offset 0x14) on both
 *   objects with various integer arguments (1, 0x12, 0x29, 8, 0x13) and slot 3 (offset
 *   0x1c) on the first object with argument 0x10. It also calls
 *   query_object_slot_three_104a6a48(param_1). The results are packed into a local buffer
 *   and passed, along with a value from param_1+0x50, to
 *   dispatch_rtos_call_with_conditional_args. The return value of
 *   dispatch_rtos_call_with_conditional_args is then passed to
 *   write_word_to_dynamic_array(param_2, 0, result).
 * @end */
void exif_mn_tag_filler_fill_fnumber(int param_1,int param_2)

{
  uint32_t uVar1;
  uint uVar2;
  uint32_t uVar3;
  uint8_t uVar5;
  uint8_t uVar6;
  uint8_t uVar7;
  uint16_t uVar4;
  uint8_t uVar8;
  int iVar9;
  int iVar10;
  uint8_t *puVar11;
  uint16_t *puVar11_h;
  uint32_t auStack_48[5];
  
  puVar11 = (uint8_t *)auStack_48;
  
  puVar11_h = (uint16_t *)auStack_48;
  uVar1 = *(uint32_t *)(param_1 + 0x50);
  iVar9 = **(int **)(param_1 + 0x14);
  uVar2 = (((vtbl_entry*)(iVar9))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar9))[2].adj,1);
  uVar3 = exif_mn_tag_filler_is_manual_mode(param_1);
  iVar9 = **(int **)(param_1 + 0x14);
  iVar9 = (((vtbl_entry*)(iVar9))[3].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar9))[3].adj,0x10);
  iVar10 = **(int **)(param_1 + 0x14);
  uVar5 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar10))[2].adj,0x12);
  iVar10 = **(int **)(param_1 + 0x18);
  uVar6 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar10))[2].adj,0x29);
  iVar10 = **(int **)(param_1 + 0x18);
  uVar7 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar10))[2].adj,1);
  iVar10 = **(int **)(param_1 + 0x18);
  uVar4 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar10))[2].adj,8);
  iVar10 = **(int **)(param_1 + 0x14);
  uVar8 = (((vtbl_entry*)(iVar10))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar10))[2].adj,0x13);
  puVar11[3] = uVar5;
  puVar11[7] = uVar6;
  puVar11[0xb] = uVar7;
  puVar11_h[7] = uVar4;
  puVar11[0x13] = uVar8;
  uVar1 = dispatch_rtos_call_with_conditional_args(uVar1,uVar2 & 0xff,uVar3,iVar9,puVar11[3],puVar11[7],puVar11[0xb],
                       puVar11_h[7],puVar11[0x13]);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)uVar1);
  return;
}

/* @k10d select_and_send_value @ 0x104a4db8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Selects a 16-bit value based on a status check and passes it to a send function.
 * summary:
 *   Calls check_mode_status_flags to get a status. If the status is zero, it retrieves a
 *   value from map_iso_code_to_index using param_1; otherwise, it retrieves a value from
 *   map_status_code_to_enum. Finally, it calls write_word_to_dynamic_array with param_2, 0,
 *   and the selected value. The specific subsystem is not identifiable from the provided
 *   information.
 * @end */
void exif_mn_tag_filler_fill_iso(uint32_t param_1,int param_2)

{
  int iVar1;
  uint16_t uVar2;
  
  iVar1 = exif_mn_tag_filler_get_drive_mode_flags((uint32_t)param_1);
  if (iVar1 == 0) {
    uVar2 = exif_mn_tag_filler_map_iso_to_index(param_1);
  }
  else {
    uVar2 = exif_mn_tag_filler_map_iso_to_tag((uint32_t)param_1);
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  return;
}

/* @k10d compute_and_write_offset_value @ 0x104a4df6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Computes a value from object state and virtual calls, then writes it to a target
 *   location.
 * summary:
 *   Reads a pointer from param_1+0x50 and calls query_object_slot_three_104a6a48. Invokes
 *   virtual slots 2 on an object pointed to by param_1+0x14 with arguments 3 and 4. Passes
 *   the results to lookup_two_byte_table_entry_1045a89c, adds 0x32, and passes the final
 *   value to write_word_to_dynamic_array with param_2 and 0.
 * @end */
void exif_mn_tag_filler_fill_exposure_comp(int param_1,int param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  char cVar4;
  char cVar5;
  short sVar3;
  int iVar6;
  
  uVar1 = *(uint32_t *)(param_1 + 0x50);
  uVar2 = exif_mn_tag_filler_is_manual_mode(param_1);
  iVar6 = **(int **)(param_1 + 0x14);
  cVar4 = (((vtbl_entry*)(iVar6))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar6))[2].adj,3);
  iVar6 = **(int **)(param_1 + 0x14);
  cVar5 = (((vtbl_entry*)(iVar6))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar6))[2].adj,4);
  sVar3 = lookup_two_byte_table_entry_1045a89c(uVar1,uVar2,cVar4 + cVar5);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,sVar3 + 0x32);
  return;
}

/* @k10d query_and_forward_state @ 0x104a4e72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_metering_mode(int param_1,int param_2)

{
  uint32_t uVar1;
  uint16_t uVar2;
  int iVar3;
  
  uVar2 = 0;
  iVar3 = **(int **)(param_1 + 0x14);
  uVar1 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar3))[2].adj,0x15);
  switch(uVar1) {
  case 0:
    uVar2 = 0;
    break;
  case 1:
    uVar2 = 1;
    break;
  case 2:
    uVar2 = 2;
    break;
  case 3:
    uVar2 = 3;
    break;
  case 4:
    uVar2 = 4;
    break;
  case 5:
    uVar2 = 5;
  default:
    break;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  return;
}

/* @k10d query_and_report_object_state_104a4ecc @ 0x104a4ecc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Queries an object's state via virtual calls and reports the result to a handler.
 * summary:
 *   The function retrieves a sub-object from param_1 at offset 0x10 and invokes virtual
 *   slot 3 (offset 0x1c) with argument 0xf. If the result is non-zero, it invokes virtual
 *   slot 2 (offset 0x14) with argument 0x11 and maps the return value to a small integer
 *   code via a switch statement. It then calls write_word_to_dynamic_array with param_2, 0,
 *   and the mapped code. If a field at param_2+4 equals 2, it calls
 *   query_two_byte_status_flags and passes the result to write_word_to_dynamic_array with
 *   index 1.
 * @end */
void exif_mn_tag_filler_fill_auto_bracketing(int param_1,int param_2)

{
  uint32_t uVar1;
  uint16_t uVar2;
  int iVar3;
  
  uVar2 = 0;
  iVar3 = **(int **)(param_1 + 0x10);
  iVar3 = (((vtbl_entry*)(iVar3))[3].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar3))[3].adj,0xf);
  if (iVar3 != 0) {
    iVar3 = **(int **)(param_1 + 0x10);
    uVar1 = (((vtbl_entry*)(iVar3))[2].fn)
                      ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar3))[2].adj,0x11);
    switch(uVar1) {
    case 0:
      uVar2 = 0;
      break;
    case 3:
      uVar2 = 1;
      break;
    case 4:
      uVar2 = 10;
      break;
    case 5:
      uVar2 = 2;
      break;
    case 8:
      uVar2 = 3;
      break;
    case 0xb:
      uVar2 = 4;
      break;
    case 0xc:
      uVar2 = 0xb;
      break;
    case 0xd:
      uVar2 = 5;
      break;
    case 0x10:
      uVar2 = 6;
    default:
      break;
    }
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  if (*(int *)(param_2 + 4) == 2) {
    uVar2 = exif_mn_tag_filler_get_picture_mode_code(param_1);
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,uVar2);
  }
  return;
}

/* @k10d map_state_to_code_and_write @ 0x104a4f72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_white_balance(int param_1,int param_2)

{
  char cVar1;
  uint8_t uVar2;
  uint16_t uVar3;
  int iVar4;
  
  uVar3 = 0;
  if (((*(char *)(*(int *)(param_1 + 0x58) + 0x50c) == '\0') &&
      (cVar1 = settings_getter(*(int *)(param_1 + 0x44),0xba), cVar1 == '\x01')) &&
     (iVar4 = **(int **)(param_1 + 0x1c),
     iVar4 = (((vtbl_entry*)(iVar4))[3].fn)
                       ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar4))[3].adj,3),
     iVar4 != 0)) {
    uVar3 = 9;
  }
  else {
    uVar2 = settings_getter(*(int *)(param_1 + 0x44),0xd);
    switch(uVar2) {
    case 0:
      uVar3 = 0;
      break;
    case 1:
      uVar3 = 1;
      break;
    case 2:
      uVar3 = 2;
      break;
    case 3:
      uVar3 = 10;
      break;
    case 4:
      uVar3 = 6;
      break;
    case 5:
      uVar3 = 7;
      break;
    case 6:
      uVar3 = 8;
      break;
    case 7:
      uVar3 = 4;
      break;
    case 8:
      uVar3 = 9;
      break;
    case 9:
    case 10:
    case 0xb:
      uVar3 = 5;
      break;
    case 0xc:
    case 0xd:
    case 0xe:
      uVar3 = 0x11;
    default:
      break;
    }
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar3);
  return;
}

/* @k10d map_mode_value_to_code @ 0x104a5018
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_wb_mode(int param_1,int param_2)

{
  ushort uVar1;
  char cVar2;
  uint16_t uVar3;
  
  cVar2 = settings_getter(*(int *)(param_1 + 0x44),0xd);
  uVar3 = 0;
  if (cVar2 == '\0') {
    uVar1 = *(ushort *)(*(int *)(param_1 + 0x60) + 0x10);
    if (uVar1 == 4) {
      uVar3 = 7;
    }
    else if (uVar1 < 5) {
      if (uVar1 == 0) {
        uVar3 = 1;
      }
      else if (uVar1 == 1) {
        uVar3 = 2;
      }
      else if (uVar1 == 2) {
        uVar3 = 10;
      }
      else if (uVar1 == 3) {
        uVar3 = 6;
      }
    }
    else if (uVar1 == 5) {
      uVar3 = 8;
    }
    else if (uVar1 == 6) {
      uVar3 = 4;
    }
    else if (uVar1 == 0xfffe) {
      uVar3 = 0xfffe;
    }
    else if (uVar1 == 0xffff) {
      uVar3 = 0xffff;
    }
  }
  else {
    uVar3 = 0xffff;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar3);
  return;
}

/* @k10d read_four_virtual_values_and_pack @ 0x104a50b8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads four values from a virtual object via slot 2, packs them into a short, and passes
 *   the result to two helpers.
 * summary:
 *   The function dereferences a pointer at param_1+0x18 to get an object, then calls
 *   virtual slot 2 (offset 0x14) four times with arguments 0x14, 0x36, 1, and 8. It masks
 *   the first three results to bytes and the fourth to a short, storing the short on the
 *   stack. It then calls compute_exposure_value_from_table with a value from param_1+0x50
 *   and the four extracted values, and finally calls write_to_dynamic_array with param_2,
 *   0, and the return value of the first helper. The specific camera subsystem is not
 *   identifiable from the pseudocode or callee names.
 * @end */
void exif_mn_tag_filler_fill_focal_length(int param_1,int param_2)

{
  uint32_t uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint16_t uVar5;
  int iVar6;
  uint16_t *puVar7_h;
  uint32_t auStack_28[1];
  
  
  puVar7_h = (uint16_t *)auStack_28;
  uVar1 = *(uint32_t *)(param_1 + 0x50);
  iVar6 = **(int **)(param_1 + 0x18);
  uVar2 = (((vtbl_entry*)(iVar6))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar6))[2].adj,0x14);
  iVar6 = **(int **)(param_1 + 0x18);
  uVar3 = (((vtbl_entry*)(iVar6))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar6))[2].adj,0x36);
  iVar6 = **(int **)(param_1 + 0x18);
  uVar4 = (((vtbl_entry*)(iVar6))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar6))[2].adj,1);
  iVar6 = **(int **)(param_1 + 0x18);
  uVar5 = (((vtbl_entry*)(iVar6))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar6))[2].adj,8);
  puVar7_h[1] = uVar5;
  iVar6 = compute_exposure_value_from_table(uVar1,uVar2 & 0xff,uVar3 & 0xff,uVar4 & 0xff,((int16_t *)puVar7_h)[1]);
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,iVar6);
  return;
}

/* @k10d remap_mode_index_and_dispatch @ 0x104a515e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads two fields from an object, remaps a 0-6 index to a different order, and passes
 *   the result to a dispatch function.
 * summary:
 *   The function calls settings_getter twice on a pointer at param_1+0x44 with arguments
 *   0x50 and either 0x58 or 0x55. The result of the second call is used in a switch
 *   statement to remap values 0-6 to a different order (0->5, 1->0, 2->3, 3->1, 4->4, 5->2,
 *   6->6). The mapped value is then passed to write_word_to_dynamic_array along with
 *   param_2 and 0. The specific camera subsystem is not identifiable from the provided
 *   callees.
 * @end */
void exif_mn_tag_filler_fill_saturation(int param_1,int param_2)

{
  char cVar1;
  uint8_t uVar2;
  int iVar3;
  uint16_t uVar4;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x44),0x50);
  uVar4 = 1;
  if (cVar1 == '\0') {
    iVar3 = 0x58;
  }
  else {
    iVar3 = 0x55;
  }
  uVar2 = settings_getter(*(int *)(param_1 + 0x44),iVar3);
  switch(uVar2) {
  case 0:
    uVar4 = 5;
    break;
  case 1:
    uVar4 = 0;
    break;
  case 2:
    uVar4 = 3;
    break;
  case 3:
    uVar4 = 1;
    break;
  case 4:
    uVar4 = 4;
    break;
  case 5:
    uVar4 = 2;
    break;
  case 6:
    uVar4 = 6;
  default:
    break;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar4);
  return;
}

/* @k10d map_status_to_index_and_write @ 0x104a51ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_contrast(int param_1,int param_2)

{
  char cVar1;
  uint8_t uVar2;
  int iVar3;
  uint16_t uVar4;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x44),0x50);
  uVar4 = 1;
  if (cVar1 == '\0') {
    iVar3 = 0x5a;
  }
  else {
    iVar3 = 0x57;
  }
  uVar2 = settings_getter(*(int *)(param_1 + 0x44),iVar3);
  switch(uVar2) {
  case 0:
    uVar4 = 5;
    break;
  case 1:
    uVar4 = 0;
    break;
  case 2:
    uVar4 = 3;
    break;
  case 3:
    uVar4 = 1;
    break;
  case 4:
    uVar4 = 4;
    break;
  case 5:
    uVar4 = 2;
    break;
  case 6:
    uVar4 = 6;
  default:
    break;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar4);
  return;
}

/* @k10d map_mode_index_to_state @ 0x104a5236
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_sharpness(int param_1,int param_2)

{
  char cVar1;
  uint8_t uVar2;
  int iVar3;
  uint16_t uVar4;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x44),0x50);
  uVar4 = 1;
  if (cVar1 == '\0') {
    iVar3 = 0x59;
  }
  else {
    iVar3 = 0x56;
  }
  uVar2 = settings_getter(*(int *)(param_1 + 0x44),iVar3);
  switch(uVar2) {
  case 0:
    uVar4 = 5;
    break;
  case 1:
    uVar4 = 0;
    break;
  case 2:
    uVar4 = 3;
    break;
  case 3:
    uVar4 = 1;
    break;
  case 4:
    uVar4 = 4;
    break;
  case 5:
    uVar4 = 2;
    break;
  case 6:
    uVar4 = 6;
  default:
    break;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar4);
  return;
}

/* @k10d query_and_set_flag_104a52a2 @ 0x104a52a2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Queries a value from an object field and sets a boolean flag in a second object based
 *   on the result.
 * summary:
 *   The function reads an integer from offset 0x44 of the object pointed to by param_1 and
 *   passes it to settings_getter with a constant argument of 0x96. The return value of this
 *   call is compared to 1. The result of this comparison (converted to a ushort 0 or 1) is
 *   passed as the third argument to write_word_to_dynamic_array, along with param_2 and 0.
 *   The specific roles of the objects and the callees are not determinable from the
 *   provided information.
 * @end */
void exif_mn_tag_filler_fill_world_time_loc(int param_1,int param_2)

{
  char cVar1;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x44),0x96);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(ushort)(cVar1 == '\x01'));
  return;
}

/* @k10d read_byte_from_buffer_and_write_104a52d2 @ 0x104a52d2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads a byte from a buffer at a computed offset and writes it to a destination.
 * summary:
 *   The function calls settings_getter with a value from param_1+0x44 and constant 0xa5 to
 *   obtain a pointer. It then reads a byte from that pointer at offset 0x105b6458 and
 *   passes it to write_word_to_dynamic_array along with param_2 and 0. The specific roles
 *   of the callees and the data are unknown.
 * @end */
void exif_mn_tag_filler_fill_hometown_city(int param_1,int param_2)

{
  byte bVar1;
  
  bVar1 = settings_getter(*(int *)(param_1 + 0x44),0xa5);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(ushort)*(byte *)(bVar1 + 0x105b6458/*ROM*/));
  return;
}

/* @k10d read_byte_from_buffer_and_write_104a5300 @ 0x104a5300
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads a byte from a buffer at a computed offset and writes it to a destination.
 * summary:
 *   The function calls settings_getter with a value from param_1+0x44 and a constant 0xa6,
 *   likely to get a buffer pointer. It then reads a byte from that buffer at offset
 *   0x105b6458 and passes it to write_word_to_dynamic_array along with param_2 and 0. The
 *   specific roles of the callees are unknown, so the operation is described mechanically
 *   as a read-and-write sequence.
 * @end */
void exif_mn_tag_filler_fill_dest_city(int param_1,int param_2)

{
  byte bVar1;
  
  bVar1 = settings_getter(*(int *)(param_1 + 0x44),0xa6);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(ushort)*(byte *)(bVar1 + 0x105b6458/*ROM*/));
  return;
}

/* @k10d check_flag_and_set_bit @ 0x104a532e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Checks a flag at offset 0x44 in a struct and sets a boolean value in a target.
 * summary:
 *   The function calls settings_getter with a pointer from param_1+0x44 and the constant
 *   0xa7. It then calls write_word_to_dynamic_array with param_2, 0, and a boolean result
 *   indicating if the first call returned 1. The specific roles of the callees and the data
 *   structures are unknown.
 * @end */
void exif_mn_tag_filler_fill_hometown_dst(int param_1,int param_2)

{
  char cVar1;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x44),0xa7);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(ushort)(cVar1 == '\x01'));
  return;
}

/* @k10d query_and_set_flag_104a535e @ 0x104a535e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Queries a value from an object field and sets a boolean flag in a second object based
 *   on the result.
 * summary:
 *   The function reads an integer from offset 0x44 of the object pointed to by param_1 and
 *   passes it to settings_getter with a constant argument of 0xa8. It then calls
 *   write_word_to_dynamic_array with param_2, 0, and a boolean value indicating whether the
 *   result of the first call was equal to 1. The specific roles of the objects and the
 *   callees are not determinable from the provided information.
 * @end */
void exif_mn_tag_filler_fill_dest_dst(int param_1,int param_2)

{
  char cVar1;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x44),0xa8);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(ushort)(cVar1 == '\x01'));
  return;
}

/* @k10d write_four_inverted_bytes @ 0x104a538e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_dsp_fw_ver(int param_1,int param_2)

{
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,
               (byte)((ushort)*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4d8) >> 8) ^ 0xff);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),1,(byte)*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4d8) ^ 0xff);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),2,
               (byte)((ushort)*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4da) >> 8) ^ 0xff);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),3,(byte)*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4da) ^ 0xff);
  return;
}

/* @k10d write_four_inverted_status_bytes @ 0x104a5414
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_cpu_fw_ver(int param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = cpucom_pkt_n_get_byte0((CpucomPktN *)(uintptr_t)(*(int **)(param_1 + 0x24)));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,(byte)uVar1 ^ 0xff);
  uVar1 = cpucom_pkt_n_get_byte1((CpucomPktN *)(uintptr_t)(*(int **)(param_1 + 0x24)));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),1,(byte)uVar1 ^ 0xff);
  uVar1 = cpucom_pkt_n_get_byte2((CpucomPktN *)(uintptr_t)(*(int **)(param_1 + 0x24)));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),2,(byte)uVar1 ^ 0xff);
  uVar1 = cpucom_pkt_n_get_byte3((CpucomPktN *)(uintptr_t)(*(int **)(param_1 + 0x24)));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),3,(byte)uVar1 ^ 0xff);
  return;
}

/* @k10d compute_and_write_checksum @ 0x104a549e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_effective_lv(int param_1,int param_2)

{
  signed char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  
  iVar2 = **(int **)(param_1 + 0x14);
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar2))[2].adj,0);
  iVar3 = **(int **)(param_1 + 0x14);
  iVar3 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar3))[2].adj,1);
  iVar4 = **(int **)(param_1 + 0x14);
  iVar4 = (((vtbl_entry*)(iVar4))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar4))[2].adj,2);
  iVar5 = **(int **)(param_1 + 0x14);
  iVar5 = (((vtbl_entry*)(iVar5))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar5))[2].adj,3);
  iVar6 = **(int **)(param_1 + 0x14);
  cVar1 = (((vtbl_entry*)(iVar6))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar6))[2].adj,4);
  iVar2 = (((((iVar2 + iVar3) - iVar4) - iVar5) - (int)cVar1 & 0xffU) - 0x28) * 0x400;
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)((int)(((uint)(iVar2 >> 2) >> 0x1d) + iVar2) >> 3));
  return;
}

/* @k10d call_single_param_helper @ 0x104a5548
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Forwards param_2 to write_to_dynamic_array with two zero arguments and ignores param_1.
 * summary:
 *   The function takes two parameters but only uses param_2, passing it as the first
 *   argument to write_to_dynamic_array along with two zero values. It does not use param_1
 *   at all. The role of write_to_dynamic_array is unknown, so the specific subsystem cannot
 *   be determined.
 * @end */
void exif_mn_tag_filler_fill_image_processing(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,0);
  return;
}

/* @k10d report_two_virtual_states @ 0x104a555c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Queries two virtual objects for their current state and forwards the results to a
 *   reporting function.
 * summary:
 *   The function retrieves a virtual object from param_1+0x10 and calls its virtual slot 2
 *   (offset 0x14) to get a state value. It normalizes this value (with a special check for
 *   state 2 via slot 3) and passes it to write_byte_to_struct_offset_104a8be2 with index 0.
 *   It repeats this process for the object at param_1+0x14, passing the result with index
 *   1. Finally, it calls query_object_slot_three_104a6a48 to get a third value (clamped to
 *   0 or 1) and passes it with index 2, and passes 0 with index 3.
 * @end */
void exif_mn_tag_filler_fill_picture_mode(int param_1,int param_2)

{
  uint32_t uVar1;
  uint8_t uVar2;
  int iVar3;
  
  uVar2 = 0;
  iVar3 = **(int **)(param_1 + 0x10);
  uVar1 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar3))[2].adj,0);
  switch(uVar1) {
  case 0:
    uVar2 = 0;
    break;
  case 1:
    uVar2 = 1;
    break;
  case 2:
    iVar3 = **(int **)(param_1 + 0x10);
    iVar3 = (((vtbl_entry*)(iVar3))[3].fn)
                      ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar3))[3].adj,4);
    uVar2 = 0;
    if (iVar3 == 0) {
      uVar2 = 2;
    }
    break;
  case 3:
    uVar2 = 3;
    break;
  case 4:
    uVar2 = 4;
    break;
  case 5:
    uVar2 = 5;
    break;
  case 6:
    uVar2 = 6;
    break;
  case 7:
    uVar2 = 7;
    break;
  case 8:
    uVar2 = 8;
    break;
  case 9:
    uVar2 = 9;
    break;
  case 10:
    uVar2 = 10;
    break;
  case 0xb:
    uVar2 = 0xb;
    break;
  case 0xc:
    uVar2 = 0xc;
    break;
  case 0xd:
    uVar2 = 0xd;
    break;
  case 0xe:
    uVar2 = 0xe;
    break;
  case 0xf:
    uVar2 = 0xf;
    break;
  case 0x10:
    uVar2 = 0x10;
    break;
  case 0x11:
    uVar2 = 0x11;
  default:
    break;
  }
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  uVar2 = 0;
  iVar3 = **(int **)(param_1 + 0x14);
  uVar1 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar3))[2].adj,8);
  switch(uVar1) {
  case 0:
    uVar2 = 0;
    break;
  case 1:
    uVar2 = 1;
    break;
  case 2:
    uVar2 = 2;
    break;
  case 3:
    uVar2 = 3;
    break;
  case 4:
    uVar2 = 4;
    break;
  case 5:
    uVar2 = 5;
    break;
  case 6:
    uVar2 = 6;
    break;
  case 7:
    uVar2 = 7;
    break;
  case 8:
    uVar2 = 8;
    break;
  case 9:
    uVar2 = 9;
    break;
  case 10:
    uVar2 = 10;
    break;
  case 0xb:
    uVar2 = 0xb;
    break;
  case 0xc:
    uVar2 = 0xc;
    break;
  case 0xd:
    uVar2 = 0xd;
    break;
  case 0xe:
    uVar2 = 0xe;
    break;
  case 0xf:
    uVar2 = 0xf;
    break;
  case 0x10:
    uVar2 = 0x10;
    break;
  case 0x11:
    uVar2 = 0x11;
    break;
  case 0x12:
    uVar2 = 0x12;
  default:
    break;
  }
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),1,uVar2);
  iVar3 = exif_mn_tag_filler_is_manual_mode(param_1);
  uVar2 = 0;
  if (iVar3 == 0) {
    uVar2 = 0;
  }
  else if (iVar3 == 1) {
    uVar2 = 1;
  }
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),2,uVar2);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),3,0);
  return;
}

/* @k10d query_and_report_four_states @ 0x104a56c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_drive_mode(int param_1,int param_2)

{
  uint8_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  iVar2 = **(int **)(param_1 + 0x10);
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar2))[2].adj,0xc);
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else if (iVar2 == 1) {
    uVar1 = 1;
  }
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  uVar1 = 0;
  iVar2 = **(int **)(param_1 + 0x10);
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar2))[2].adj,0xd);
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else if (iVar2 == 1) {
    uVar1 = 1;
  }
  else if (iVar2 == 2) {
    uVar1 = 2;
  }
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),1,uVar1);
  uVar1 = 0;
  iVar2 = **(int **)(param_1 + 0x10);
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar2))[2].adj,0xe);
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else if (iVar2 == 1) {
    uVar1 = 1;
  }
  else if (iVar2 == 2) {
    uVar1 = 2;
  }
  else if (iVar2 == 3) {
    uVar1 = 3;
  }
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),2,uVar1);
  uVar1 = 0;
  iVar2 = **(int **)(param_1 + 0x10);
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar2))[2].adj,0x10);
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else if (iVar2 == 1) {
    uVar1 = 1;
  }
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),3,uVar1);
  return;
}

/* @k10d write_two_scaled_shorts @ 0x104a57ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_sensor_size(int param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,
               (short)((*(int *)(*(int *)(param_1 + 0xc) + 0x10) *
                       (uint)*(ushort *)(*(int *)(param_1 + 0x58) + 0x4e4)) / 2000));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,
               (short)((*(int *)(*(int *)(param_1 + 0xc) + 0x14) *
                       (uint)*(ushort *)(*(int *)(param_1 + 0x58) + 0x4e4)) / 2000));
  return;
}

/* @k10d check_and_set_flag_104a58b4 @ 0x104a58b4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Checks a condition via a helper and sets a boolean flag in a target structure.
 * summary:
 *   The function calls settings_getter with a value from offset 0x44 of param_1 and the
 *   constant 0xc2. It then calls write_word_to_dynamic_array with param_2, 0, and a boolean
 *   result indicating whether the first call returned non-zero. The specific roles of the
 *   helpers and the data structures are unknown.
 * @end */
void exif_mn_tag_filler_fill_color_space(int param_1,int param_2)

{
  char cVar1;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x44),0xc2);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(ushort)(cVar1 != '\0'));
  return;
}

/* @k10d send_two_short_values_104a58e4 @ 0x104a58e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Extracts two 16-bit values from a structure and passes them to a helper with indices 0
 *   and 1.
 * summary:
 *   The function reads a pointer from offset 0xc of the object in param_1. It then
 *   dereferences that pointer to get a base address, reads a 16-bit value at offset 8, and
 *   passes it to write_word_to_dynamic_array with index 0. It repeats this process for the
 *   16-bit value at offset 0xc, passing it to write_word_to_dynamic_array with index 1. The
 *   specific role of write_word_to_dynamic_array is unknown, but the pattern suggests
 *   transmitting or setting two consecutive fields.
 * @end */
void exif_mn_tag_filler_fill_image_area_offset(int param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)*(uint32_t *)(*(int *)(param_1 + 0xc) + 8));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,(short)*(uint32_t *)(*(int *)(param_1 + 0xc) + 0xc));
  return;
}

/* @k10d write_two_shorts_from_struct @ 0x104a591c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads two consecutive 16-bit values from a struct and passes them to a helper with
 *   indices 0 and 1.
 * summary:
 *   The function dereferences a pointer at offset 0xc of param_1 to get a base address,
 *   then reads two 16-bit values at offsets 0x10 and 0x14 from that base. It calls
 *   write_word_to_dynamic_array twice, passing param_2, the index (0 or 1), and the
 *   respective 16-bit value. The specific role of the data or the helper is not
 *   determinable from the provided context.
 * @end */
void exif_mn_tag_filler_fill_raw_image_size(int param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)*(uint32_t *)(*(int *)(param_1 + 0xc) + 0x10));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,(short)*(uint32_t *)(*(int *)(param_1 + 0xc) + 0x14));
  return;
}

/* @k10d forward_param2_and_struct_field @ 0x104a5956
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Passes param_2 and a 16-bit field from a struct pointed to by param_1+0x60 to a helper.
 * summary:
 *   The function dereferences the pointer at offset 0x60 of the object in param_1, then
 *   reads the 16-bit value at offset 0x22 of that sub-object. It calls
 *   write_word_to_dynamic_array with param_2, 0, and this 16-bit value. No other operations
 *   are performed.
 * @end */
void exif_mn_tag_filler_fill_data_scaling(int param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint16_t *)(*(int *)(param_1 + 0x60) + 0x22));
  return;
}

/* @k10d extract_and_send_four_bytes @ 0x104a5970
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Extracts four bytes from a structure pointed to by param_1 and passes them to a callee.
 * summary:
 *   The function reads four specific byte offsets from a memory block located at *(param_1
 *   + 8). It performs some arithmetic on these bytes (subtraction) before storing them in a
 *   local stack buffer. Finally, it calls copy_bytes_to_struct_field with param_2 and the
 *   address of this 4-byte buffer. The role of copy_bytes_to_struct_field is unknown, so
 *   the specific subsystem (e.g., lens comm, sensor) cannot be determined.
 * @end */
void exif_mn_tag_filler_fill_preview_borders(int param_1,int param_2)

{
  struct {
    char cStack_c;
    char cStack_b;
    char cStack_a;
    char cStack_9;
  } _cfg_c;
  _cfg_c.cStack_c = (char)*(uint32_t *)(*(int *)(param_1 + 8) + 0xc);
  _cfg_c.cStack_b = (char)*(uint32_t *)(*(int *)(param_1 + 8) + 4) -
             (_cfg_c.cStack_c + (char)*(uint32_t *)(*(int *)(param_1 + 8) + 0x14));
  _cfg_c.cStack_a = (char)*(uint32_t *)(*(int *)(param_1 + 8) + 8);
  _cfg_c.cStack_9 = (char)**(uint32_t **)(param_1 + 8) -
             (_cfg_c.cStack_a + (char)(*(uint32_t **)(param_1 + 8))[4]);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),&_cfg_c.cStack_c,4);
  return;
}

/* @k10d query_and_report_object_state_104a59c2 @ 0x104a59c2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object to retrieve state values and passes them to a
 *   reporting function.
 * summary:
 *   The function retrieves a pointer from param_1+0x18 and calls virtual slot 2 (offset
 *   0x14) with arguments 1 and 8. It clamps the first result to 0-8 and passes it to
 *   write_byte_to_struct_offset_104a8be2 with index 0. It then calls the same virtual
 *   method with argument 8, passing the result to write_byte_to_struct_offset_104a8be2 with
 *   index 1, and finally passes the return value of a third call (or extraout_var) with
 *   index 2 and a constant 0 with index 3. The specific camera subsystem is not
 *   identifiable from the pseudocode alone.
 * @end */
void exif_mn_tag_filler_fill_lens_type(int param_1,int param_2)

{
  uint32_t uVar1;
  uint8_t uVar2;
  int iVar3;
  
  uVar2 = 0;
  iVar3 = **(int **)(param_1 + 0x18);
  uVar1 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar3))[2].adj,1);
  switch(uVar1) {
  case 0:
    uVar2 = 0;
    break;
  case 1:
    uVar2 = 1;
    break;
  case 2:
    uVar2 = 2;
    break;
  case 3:
    uVar2 = 3;
    break;
  case 4:
    uVar2 = 4;
    break;
  case 5:
    uVar2 = 5;
    break;
  case 6:
    uVar2 = 6;
    break;
  case 7:
    uVar2 = 7;
    break;
  case 8:
    uVar2 = 8;
  default:
    break;
  }
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  iVar3 = **(int **)(param_1 + 0x18);
  uVar2 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar3))[2].adj,8);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),1,uVar2);
  iVar3 = **(int **)(param_1 + 0x18);
  uVar1 = (((vtbl_entry*)(iVar3))[2].fn)((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar3))[2].adj,8);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),2,(uint8_t)((int)uVar1 >> 8));   /* stock asr #8 */
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),3,0);
  return;
}

/* @k10d call_helper_with_offset_value_104a5a86 @ 0x104a5a86
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads a value from a nested pointer structure and passes it to a helper function.
 * summary:
 *   The function dereferences a pointer at offset 0x60 of param_1, then reads a 4-byte
 *   value at offset 0x2048 from that location. It adds 0x32 to this value and casts it to a
 *   short. This result is passed as the third argument to write_word_to_dynamic_array,
 *   along with param_2 and 0. The specific role of the data or the helper function is not
 *   determinable from the provided context.
 * @end */
void exif_mn_tag_filler_fill_sensitivity_adj(int param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(short)*(uint32_t *)(*(int *)(param_1 + 0x60) + 0x2048) + 0x32);
  return;
}

/* @k10d call_helper_with_param_and_zeros_104a5aa8 @ 0x104a5aa8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Forwards param_2 to write_to_dynamic_array with two zero arguments.
 * summary:
 *   The function takes two parameters and immediately calls write_to_dynamic_array, passing
 *   param_2 as the first argument and 0 as the second and third arguments. It returns void.
 *   The specific role of write_to_dynamic_array is unknown, so the camera subsystem cannot
 *   be determined.
 * @end */
void exif_mn_tag_filler_fill_img_proc_count(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,0);
  return;
}

/* @k10d invoke_virtual_and_clear_slots @ 0x104a5abc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_camera_temp(int param_1,int param_2)

{
  uint8_t uVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x20);
  uVar1 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)(param_1 + 0x20) + (int)((vtbl_entry*)(iVar2))[2].adj,0);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),1,0);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),2,0);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),3,0);
  return;
}

/* @k10d invoke_virtual_slot_and_set_flag_104a5b1a @ 0x104a5b1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_ae_lock(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x14);
  iVar1 = (((vtbl_entry*)(iVar1))[3].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar1))[3].adj,0xc);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(ushort)(iVar1 != 0));
  return;
}

/* @k10d forward_flag_from_object_field @ 0x104a5b54
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_noise_reduction(int param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,(ushort)(*(char *)(*(int *)(param_1 + 0x58) + 0x4e6) != '\0'));
  return;
}

/* @k10d dispatch_virtual_call_and_store_result @ 0x104a5b7a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object, conditionally calls helpers, and stores the
 *   result via another function.
 * summary:
 *   The function performs a virtual call on the object at param_1+0x10 (slot 2). If the
 *   return value is not 3, it calls query_object_slot_three_104a6a48, performs another
 *   virtual call on the object at param_1+0x14 (slot 2) with argument 0x17, and passes the
 *   results to lookup_exposure_compensation_table. Finally, it calls write_to_dynamic_array
 *   with param_2, 0, and the computed result. The specific camera subsystem is not
 *   identifiable from the provided pseudocode and unknown callees.
 * @end */
void exif_mn_tag_filler_fill_flash_exp_comp(int param_1,int param_2)

{
  uint8_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  int iVar4;
  
  uVar2 = 0;
  iVar4 = **(int **)(param_1 + 0x10);
  iVar4 = (((vtbl_entry*)(iVar4))[2].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar4))[2].adj,0);
  if (iVar4 != 3) {
    uVar3 = *(uint32_t *)(param_1 + 0x50);
    uVar2 = exif_mn_tag_filler_is_manual_mode(param_1);
    iVar4 = **(int **)(param_1 + 0x14);
    uVar1 = (((vtbl_entry*)(iVar4))[2].fn)
                      ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar4))[2].adj,0x17);
    uVar2 = lookup_exposure_compensation_table(uVar3,uVar2,uVar1);
  }
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  return;
}

/* @k10d map_flag_to_two_state @ 0x104a5bf0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads a byte from an object, maps it to 0 or 1, and passes the result to a setter.
 * summary:
 *   The function calls settings_getter with a field at offset 0x44 of the object in param_1
 *   and the constant 0x50. It normalizes the returned character to 0 if it is not 1, then
 *   calls write_word_to_dynamic_array with param_2, 0, and the normalized value. The
 *   specific subsystem is not identifiable from the available information.
 * @end */
void exif_mn_tag_filler_fill_image_tone(int param_1,int param_2)

{
  char cVar1;
  uint16_t uVar2;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x44),0x50);
  uVar2 = 0;
  if (cVar1 == '\0') {
    uVar2 = 0;
  }
  else if (cVar1 == '\x01') {
    uVar2 = 1;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar2);
  return;
}

/* @k10d dispatch_mode_specific_handler_104a5c2c @ 0x104a5c2c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Selects and executes a handler based on a mode value retrieved from an object field.
 * summary:
 *   Reads a mode identifier from offset 0x44 of the object in param_1 via settings_getter.
 *   Maps specific mode values (0x0c, 0x0d, 0x0e) to indices (0x2b, 0x2e, 0x31) to look up a
 *   function pointer from a table at 0x105b64a0. Calls the resolved handler with the object
 *   and passes the result to write_word_to_dynamic_array.
 * @end */
void exif_mn_tag_filler_fill_color_temp(int param_1,int param_2)

{
  char cVar2;
  uint16_t uVar1;
  int iVar3;
  byte bVar4;
  
  cVar2 = settings_getter(*(int *)(param_1 + 0x44),0xd);
  iVar3 = -1;
  if (cVar2 == '\f') {
    iVar3 = 0x2b;
  }
  else if (cVar2 == '\r') {
    iVar3 = 0x2e;
  }
  else {
    if (cVar2 != '\x0e') {
      bVar4 = 1;
      goto LAB_104a5c62;
    }
    iVar3 = 0x31;
  }
  bVar4 = 0;
LAB_104a5c62:
  uVar1 = 0;
  if (!(bool)(bVar4 | iVar3 == 0)) {
    bVar4 = settings_getter(*(int *)(param_1 + 0x44),iVar3);
    uVar1 = exif_mn_tag_filler_encode_obfuscated_u16((uint32_t)(param_1), (short)(*(uint16_t *)((uint)bVar4 * 2 + 0x105b64a0/*ROM*/)));
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  return;
}

/* @k10d write_four_bytes_to_mmio_block_104a5c9c @ 0x104a5c9c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_color_temp_preset(uint32_t param_1,void *param_2,uint32_t param_3)

{
  uint32_t uVar1;
  uint16_t uVar2;
  uint16_t uVar3;
  
  uVar1 = exif_mn_tag_filler_get_cal_table_a((int)(param_1), (int)(param_3));
  uVar2 = exif_mn_tag_filler_encode_obfuscated_u16((uint32_t)(param_1), (short)(uVar1));
  uVar3 = exif_mn_tag_filler_get_cal_table_b((int)(param_1), (int)(param_3));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),0,(char)((ushort)uVar2 >> 8));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),1,(char)uVar2);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),2,(char)((ushort)uVar3 >> 8));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)((int)param_2),3,(char)uVar3);
  return;
}

/* @k10d call_virtual_slot_and_forward_104a5d16 @ 0x104a5d16
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 4 of an object referenced by param_1 and forwards the result to a
 *   helper.
 * summary:
 *   Reads a vtable pointer from offset 0x40 of param_1, then performs a Cfront-style
 *   virtual call to slot 4 (offset 0x2c) using the this-adjustment at 0x28. The returned
 *   pointer is passed, along with param_2 and the constant 4, to
 *   copy_bytes_to_struct_field. No camera-specific behavior is evident from the pseudocode
 *   or the single unnamed callee.
 * @end */
void exif_mn_tag_filler_fill_sr_info(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x40);
  pvVar1 = (void *)(((vtbl_entry*)(iVar2))[5].fn)
                             ((int)*(int **)(param_1 + 0x40) + (int)((vtbl_entry*)(iVar2))[5].adj,param_2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,4);
  return;
}

/* @k10d compute_and_store_checksum @ 0x104a5d46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_shutter_count(int param_1,int param_2)

{
  struct {
    byte bStack_10;
    byte bStack_f;
    byte bStack_e;
    byte bStack_d;
    byte bStack_c;
    byte bStack_b;
    byte bStack_a;
    byte bStack_9;
  } _cfg_10;
  uint uVar1;
  uVar1 = cpucom_release_count_get_value((CpucomReleaseCount *)(uintptr_t)(*(int **)(param_1 + 0x3c)));
  exif_mn_tag_filler_encode_date(param_1,&_cfg_10.bStack_10);
  exif_mn_tag_filler_encode_time(param_1,&_cfg_10.bStack_c);
  uVar1 = uVar1 ^ ((uint)_cfg_10.bStack_10 << 0x18 | (uint)_cfg_10.bStack_f << 0x10 | (uint)_cfg_10.bStack_e << 8 |
                  (uint)_cfg_10.bStack_d) ^ 0xffffffff ^
          ((uint)_cfg_10.bStack_c << 0x18 | (uint)_cfg_10.bStack_b << 0x10 | (uint)_cfg_10.bStack_a << 8 | (uint)_cfg_10.bStack_9);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,(char)(uVar1 >> 0x18));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),1,(char)(uVar1 >> 0x10));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),2,(char)(uVar1 >> 8));
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),3,(char)uVar1);
  return;
}

/* @k10d call_helper_with_zero_and_one @ 0x104a5dfa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the second argument, zero, and one.
 * summary:
 *   This function is a thin wrapper that forwards its second parameter to
 *   write_word_to_dynamic_array along with the constants 0 and 1. It performs no other
 *   operations and returns immediately. The specific role of the callee is unknown, so the
 *   wrapper's behavior is described mechanically.
 * @end */
void exif_mn_tag_filler_fill_raw_dev_proc(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,1);
  return;
}

/* @k10d write_four_values_to_target @ 0x104a5e0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_black_point(int param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4dc));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4de));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),2,*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4e0));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),3,*(uint16_t *)(*(int *)(param_1 + 0x58) + 0x4e2));
  return;
}

/* @k10d write_four_shifted_values @ 0x104a5e74
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_white_point(int param_1,int param_2)

{
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,*(short *)(*(int *)(param_1 + 0x60) + 8) << 5);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),1,*(short *)(*(int *)(param_1 + 0x60) + 10) << 5);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),2,*(short *)(*(int *)(param_1 + 0x60) + 0xc) << 5);
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),3,*(short *)(*(int *)(param_1 + 0x60) + 0xe) << 5);
  return;
}

/* @k10d call_virtual_slot_and_forward_104a5ee2 @ 0x104a5ee2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object referenced by param_1 and forwards the result to
 *   a helper.
 * summary:
 *   The function dereferences a pointer at offset 0x10 of param_1 to get an object pointer.
 *   It then performs a virtual call to slot 5 (offset 0x2c) of that object, passing a this-
 *   adjusted pointer. The return value of this virtual call is passed as the second
 *   argument to copy_bytes_to_struct_field, along with param_2 and the constant 0x17.
 * @end */
void exif_mn_tag_filler_fill_shot_info(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x10);
  pvVar1 = (void *)(((vtbl_entry*)(iVar2))[5].fn)
                             ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar2))[5].adj,param_2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,0x17);
  return;
}

/* @k10d call_virtual_slot_and_forward_result_104a5f12 @ 0x104a5f12
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object referenced by param_1 and passes the result to a
 *   helper.
 * summary:
 *   The function dereferences a pointer at offset 0x14 of param_1 to get an object, then
 *   performs a virtual call to slot 5 (offset 0x2c) using the this-adjustment at 0x28. The
 *   return value of this virtual call is passed as the second argument to
 *   copy_bytes_to_struct_field along with param_2 and a constant 0x10. The role of the
 *   virtual method and the helper function is not determinable from the provided context.
 * @end */
void exif_mn_tag_filler_fill_ae_info(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x14);
  pvVar1 = (void *)(((vtbl_entry*)(iVar2))[5].fn)
                             ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar2))[5].adj,param_2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,0x10);
  return;
}

/* @k10d call_virtual_slot_and_forward_104a5f42 @ 0x104a5f42
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object and forwards the result to a helper.
 * summary:
 *   Reads a pointer from param_1+0x18, then performs a Cfront-style virtual call using the
 *   vtable at offset 0x2c and this-adjustment at 0x28. The returned pointer is passed as
 *   the second argument to copy_bytes_to_struct_field along with param_2 and the constant
 *   0x45. The function acts as a thin wrapper that bridges an object method call to a
 *   downstream handler.
 * @end */
void exif_mn_tag_filler_fill_lens_info(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x18);
  pvVar1 = (void *)(((vtbl_entry*)(iVar2))[5].fn)
                             ((int)*(int **)(param_1 + 0x18) + (int)((vtbl_entry*)(iVar2))[5].adj,param_2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,0x45);
  return;
}

/* @k10d call_virtual_slot_and_forward_104a5f72 @ 0x104a5f72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object referenced by param_1 and forwards the result to
 *   copy_bytes_to_struct_field.
 * summary:
 *   The function dereferences a pointer at offset 0x1c of param_1 to get an object pointer.
 *   It then performs a virtual call to slot 5 (offset 0x2c) of that object, passing a this-
 *   adjusted pointer. The return value of this virtual call is passed as the second
 *   argument to copy_bytes_to_struct_field, along with param_2 and the constant 0x1b. The
 *   role of the specific subsystem is not determinable from the provided pseudocode and
 *   unknown callees.
 * @end */
void exif_mn_tag_filler_fill_flash_info(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x1c);
  pvVar1 = (void *)(((vtbl_entry*)(iVar2))[5].fn)
                             ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar2))[5].adj,param_2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,0x1b);
  return;
}

/* @k10d call_virtual_method_and_forward_result_104a5fa2 @ 0x104a5fa2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object referenced by param_1 and passes the result to a
 *   helper.
 * summary:
 *   The function dereferences a pointer at offset 0x28 of param_1 to get an object pointer.
 *   It then performs a virtual call on that object using the vtable entry at offset 0x2c,
 *   with a this-adjustment from offset 0x28. The result of this virtual call is passed as
 *   the second argument to copy_bytes_to_struct_field, along with param_1 and a constant
 *   0x10.
 * @end */
void exif_mn_tag_filler_fill_ae_metering_segs(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x28);
  pvVar1 = (void *)(((vtbl_entry*)(iVar2))[5].fn)
                             ((int)*(int **)(param_1 + 0x28) + (int)((vtbl_entry*)(iVar2))[5].adj,param_2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,0x10);
  return;
}

/* @k10d call_virtual_method_and_pass_result @ 0x104a5fd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_flash_metering_segs(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x2c);
  pvVar1 = (void *)(((vtbl_entry*)(iVar2))[5].fn)
                             ((int)*(int **)(param_1 + 0x2c) + (int)((vtbl_entry*)(iVar2))[5].adj,param_2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,0x10);
  return;
}

/* @k10d call_virtual_method_and_forward_result_104a6002 @ 0x104a6002
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object referenced by param_1 and passes the result to a
 *   helper.
 * summary:
 *   The function dereferences a pointer at offset 0x30 of param_1 to get an object pointer.
 *   It then performs a virtual call using the vtable at offset 0x2c of that object,
 *   applying a this-adjustment from offset 0x28. The return value of this virtual call is
 *   passed as the second argument to copy_bytes_to_struct_field, along with param_1 and a
 *   constant 0x10.
 * @end */
void exif_mn_tag_filler_fill_slave_flash_segs(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x30);
  pvVar1 = (void *)(((vtbl_entry*)(iVar2))[5].fn)
                             ((int)*(int **)(param_1 + 0x30) + (int)((vtbl_entry*)(iVar2))[5].adj,param_2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,0x10);
  return;
}

/* @k10d compute_four_channel_weights @ 0x104a6032
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Selects a 4-element ushort table by index and writes four scaled values to a
 *   destination via a helper.
 * summary:
 *   The function uses param_3 (0-7) to select an offset (0x40-0x5c) into a table pointer
 *   stored at param_1+100, loading a pointer to four ushort values. It then calls
 *   write_word_to_dynamic_array four times with indices 0-3, passing values computed by
 *   multiplying each table element by a corresponding ushort from a block at param_1+0x60
 *   (offsets 0x1a-0x20) and dividing by a corresponding ushort from a block at
 *   *(param_1+100)+0x38. The exact photographic role (e.g., metering weights, WB gains) is
 *   not determinable without knowing the contents of these tables or the purpose of
 *   write_word_to_dynamic_array.
 * @end */
void exif_mn_tag_filler_fill_wb_rggb_levels(int param_1,void *param_2,uint32_t param_3)

{
  int iVar1;
  ushort *puVar2;
  int iVar3;
  
  puVar2 = (ushort *)0x0;
  switch(param_3) {
  case 0:
    iVar1 = *(int *)(param_1 + 100);
    iVar3 = 0x40;
    break;
  case 1:
    iVar1 = *(int *)(param_1 + 100);
    iVar3 = 0x44;
    break;
  case 2:
    iVar1 = *(int *)(param_1 + 100);
    iVar3 = 0x48;
    break;
  case 3:
    iVar1 = *(int *)(param_1 + 100);
    iVar3 = 0x4c;
    break;
  case 4:
    iVar1 = *(int *)(param_1 + 100);
    iVar3 = 0x50;
    break;
  case 5:
    iVar1 = *(int *)(param_1 + 100);
    iVar3 = 0x54;
    break;
  case 6:
    iVar1 = *(int *)(param_1 + 100);
    iVar3 = 0x58;
    break;
  case 7:
    iVar1 = *(int *)(param_1 + 100);
    iVar3 = 0x5c;
    break;
  default:
    goto LAB_104a608c;
  }
  puVar2 = *(ushort **)(iVar3 + iVar1);
LAB_104a608c:
  if (puVar2 == (ushort *)0x0) {
    return;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),0,
               (short)((int)((uint)*puVar2 * (uint)*(ushort *)(*(int *)(param_1 + 0x60) + 0x1a)) /
                      (int)(uint)**(ushort **)(*(int *)(param_1 + 100) + 0x38)));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),1,
               (short)((int)((uint)puVar2[1] * (uint)*(ushort *)(*(int *)(param_1 + 0x60) + 0x1c)) /
                      (int)(uint)*(ushort *)(*(int *)(*(int *)(param_1 + 100) + 0x38) + 2)));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),2,
               (short)((int)((uint)puVar2[2] * (uint)*(ushort *)(*(int *)(param_1 + 0x60) + 0x1e)) /
                      (int)(uint)*(ushort *)(*(int *)(*(int *)(param_1 + 100) + 0x38) + 4)));
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)((int)param_2),3,
               (short)((int)((uint)puVar2[3] * (uint)*(ushort *)(*(int *)(param_1 + 0x60) + 0x20)) /
                      (int)(uint)*(ushort *)(*(int *)(*(int *)(param_1 + 100) + 0x38) + 6)));
  return;
}

/* @k10d write_five_values_to_param2 @ 0x104a6266
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads five consecutive values from a struct at offset 0x54 and writes them to param_2
 *   via a helper.
 * summary:
 *   The function extracts five 32-bit values from the memory block pointed to by param_1 +
 *   0x54 using five distinct getter functions (read_field_at_offset_four_10436d7e through
 *   write_five_values_to_param2's callees). It then passes each value to
 *   write_to_dynamic_array along with param_2 and an index (0-4). The specific meaning of
 *   the data and the target of write_to_dynamic_array are unknown as the callees are not
 *   named.
 * @end */
void exif_mn_tag_filler_fill_camera_batt_info(int param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = read_field_at_offset_four_10436d7e(*(uint32_t *)(param_1 + 0x54));
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  uVar1 = read_field_at_offset_8_10436d84(*(uint32_t *)(param_1 + 0x54));
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),1,uVar1);
  uVar1 = get_offset_c_from_struct(*(uint32_t *)(param_1 + 0x54));
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),2,uVar1);
  uVar1 = get_field_at_offset_0x10_10436d90(*(uint32_t *)(param_1 + 0x54));
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),3,uVar1);
  uVar1 = read_offset_0x14(*(uint32_t *)(param_1 + 0x54));
  exif_tag_entry_set_u32((ExifTagEntry *)(uintptr_t)(param_2),4,uVar1);
  return;
}

/* @k10d call_virtual_slot_and_forward_104a62f6 @ 0x104a62f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object referenced by param_1 and forwards the result to
 *   copy_bytes_to_struct_field.
 * summary:
 *   The function reads a pointer from offset 0x4c of param_1, then performs a Cfront-style
 *   virtual call using the vtable at offset 0x2c of that object, applying the this-
 *   adjustment from offset 0x28. The return value of the virtual call is passed as the
 *   second argument to copy_bytes_to_struct_field along with param_2 and the constant 6.
 *   The specific subsystem or camera role is not determinable from the provided pseudocode
 *   and unknown callee.
 * @end */
void exif_mn_tag_filler_fill_filter_info(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x4c);
  pvVar1 = (void *)(((vtbl_entry*)(iVar2))[5].fn)
                             ((int)*(int **)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar2))[5].adj,param_2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,6);
  return;
}

/* @k10d call_helper_with_offset_0x6c @ 0x104a6326
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls copy_bytes_to_struct_field with param_2, the value at param_1+0x6c, and constant
 *   0x26.
 * summary:
 *   The function reads a pointer-sized value from offset 0x6c of the structure pointed to
 *   by param_1 and passes it, along with param_2 and the constant 0x26, to
 *   copy_bytes_to_struct_field. It performs no other operations. The role of
 *   copy_bytes_to_struct_field is unknown, so the specific subsystem cannot be determined.
 * @end */
void exif_mn_tag_filler_fill_custom_levels(int param_1,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),*(void **)(param_1 + 0x6c),0x26);
  return;
}

/* @k10d process_two_sample_blocks @ 0x104a633e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads two sample blocks from a source, transforms 16-bit values, and writes them to a
 *   destination buffer.
 * summary:
 *   The function iterates over two indices (0 and 1), calling an unknown getter
 *   (0x104a71fe) to obtain a pointer to a 12-bit sample block. For each valid block, it
 *   processes three 16-bit words, masking them to 12 bits and left-shifting by 5 (scaling
 *   to 16-bit range), writing the results via write_two_byte_value_104a7246 into a local
 *   buffer. Finally, it calls copy_bytes_to_struct_field to transfer the processed buffer
 *   to the destination specified by param_2. The specific camera subsystem (e.g., sensor
 *   readout, metering) is not identifiable from the provided callees.
 * @end */
void exif_mn_tag_filler_fill_color_info(uint32_t param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iStack_40;
  int iStack_3c;
  uint8_t auStack_30 [40];
  
  exif_mn_tag_filler_pack_u32((uint32_t)(param_1), (uint8_t *)(auStack_30), (uint)(2), (int)(1));
  iVar2 = 4;
  iStack_3c = 0;
  do {
    iVar1 = exif_mn_tag_filler_get_sensor_dim((int)(param_1), (int)(iStack_3c));
    if (iVar1 != 0) {
      iStack_40 = 2;
      iVar3 = 0;
      do {
        exif_mn_tag_filler_pack_u16(param_1,auStack_30 + iVar2,(*(ushort *)(iVar1 + iVar3) & 0x7ff) << 5,1);
        exif_mn_tag_filler_pack_u16(param_1,auStack_30 + iVar2 + 2,(*(ushort *)(iVar1 + iVar3 + 2) & 0x7ff) << 5,1)
        ;
        exif_mn_tag_filler_pack_u16(param_1,auStack_30 + iVar2 + 4,(*(ushort *)(iVar1 + iVar3 + 4) & 0x7ff) << 5,1)
        ;
        iVar3 = iVar3 + 6;
        iVar2 = iVar2 + 6;
        iStack_40 = iStack_40 + -1;
      } while (-1 < iStack_40);
    }
    iStack_3c = iStack_3c + 1;
  } while (iStack_3c < 2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),auStack_30,*(uint32_t *)(param_2 + 4));
  return;
}

/* @k10d write_three_words_to_buffer_104a6402 @ 0x104a6402
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Copies three 16-bit words from a source buffer into a destination buffer via a byte-
 *   wise setter.
 * summary:
 *   Reads a pointer from offset 100 of param_1 and iterates three times, extracting two
 *   16-bit words per iteration. For each word, it calls
 *   write_byte_to_struct_offset_104a8be2 twice to write the high and low bytes to
 *   consecutive indices in param_2. The function performs a total of 12 byte writes to
 *   param_2, effectively copying 6 bytes of data from the source buffer pointed to by the
 *   dereferenced pointer.
 * @end */
void exif_mn_tag_filler_fill_saturation_info(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int uStack_c;
  
  iVar4 = **(int **)(param_1 + 100);
  iVar3 = 0;
  uStack_c = 2;
  iVar1 = 0;
  do {
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar3 * 2,(char)((ushort)*(uint16_t *)(iVar4 + iVar1) >> 8));
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar3 * 2 + 1,(char)*(uint16_t *)(iVar4 + iVar1));
    iVar2 = (iVar3 + 1) * 2;
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar2,(char)((ushort)*(uint16_t *)(iVar4 + iVar1 + 2) >> 8));
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar2 + 1,(char)*(uint16_t *)(iVar4 + iVar1 + 2));
    iVar2 = (iVar3 + 2) * 2;
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar2,(char)((ushort)*(uint16_t *)(iVar4 + iVar1 + 4) >> 8));
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar2 + 1,(char)*(uint16_t *)(iVar4 + iVar1 + 4));
    iVar3 = iVar3 + 3;
    uStack_c = uStack_c + -1;
    iVar1 = iVar1 + 6;
  } while (-1 < uStack_c);
  return;
}

/* @k10d write_three_words_to_buffer_104a64bc @ 0x104a64bc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Copies three 16-bit words from a source buffer into a destination buffer via a byte-
 *   wise helper.
 * summary:
 *   The function reads a pointer from param_1+100, then iterates three times to extract
 *   16-bit values. It calls write_byte_to_struct_offset_104a8be2 six times per iteration to
 *   write the high and low bytes of each word to consecutive indices in param_2. The callee
 *   write_byte_to_struct_offset_104a8be2 is not named, but the pattern suggests a byte-wise
 *   write or set operation.
 * @end */
void exif_mn_tag_filler_fill_contrast_info(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int uStack_c;
  
  iVar4 = *(int *)(*(int *)(param_1 + 100) + 4);
  iVar3 = 0;
  uStack_c = 2;
  iVar1 = 0;
  do {
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar3 * 2,(char)((ushort)*(uint16_t *)(iVar4 + iVar1) >> 8));
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar3 * 2 + 1,(char)*(uint16_t *)(iVar4 + iVar1));
    iVar2 = (iVar3 + 1) * 2;
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar2,(char)((ushort)*(uint16_t *)(iVar4 + iVar1 + 2) >> 8));
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar2 + 1,(char)*(uint16_t *)(iVar4 + iVar1 + 2));
    iVar2 = (iVar3 + 2) * 2;
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar2,(char)((ushort)*(uint16_t *)(iVar4 + iVar1 + 4) >> 8));
    exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),iVar2 + 1,(char)*(uint16_t *)(iVar4 + iVar1 + 4));
    iVar3 = iVar3 + 3;
    uStack_c = uStack_c + -1;
    iVar1 = iVar1 + 6;
  } while (-1 < uStack_c);
  return;
}

/* @k10d copy_four_words_from_struct @ 0x104a6578
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads four 16-bit values from a struct at offsets 0x12-0x18 and passes them to a
 *   helper.
 * summary:
 *   The function dereferences a pointer stored at param_1+0x60 to get a base address. It
 *   then reads four consecutive 16-bit values from offsets 0x12, 0x14, 0x16, and 0x18 of
 *   that struct. Each value is passed to write_two_byte_value_104a7246 along with param_1
 *   and a flag of 1. Finally, it calls copy_bytes_to_struct_field with param_2, the first
 *   local buffer, and a size of 8. The specific camera subsystem is not identifiable from
 *   the pseudocode alone.
 * @end */
void exif_mn_tag_filler_fill_sharpness_info(int param_1,int param_2)

{
  /* stock frame offsets 0x10..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_10[2];
    uint8_t auStack_e[2];
    uint8_t auStack_c[2];
    uint8_t auStack_a[2];
  } frame_;
  exif_mn_tag_filler_pack_u16(param_1,frame_.auStack_10,*(uint16_t *)(*(int *)(param_1 + 0x60) + 0x12),1);
  exif_mn_tag_filler_pack_u16(param_1,frame_.auStack_e,*(uint16_t *)(*(int *)(param_1 + 0x60) + 0x14),1);
  exif_mn_tag_filler_pack_u16(param_1,frame_.auStack_c,*(uint16_t *)(*(int *)(param_1 + 0x60) + 0x16),1);
  exif_mn_tag_filler_pack_u16(param_1,frame_.auStack_a,*(uint16_t *)(*(int *)(param_1 + 0x60) + 0x18),1);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),frame_.auStack_10,8);
  return;
}

/* @k10d call_virtual_slot_and_forward_result_104a65f8 @ 0x104a65f8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object referenced by param_1 and forwards the result to
 *   a helper.
 * summary:
 *   Reads a pointer from offset 0x34 of param_1, then performs a Cfront-style virtual call
 *   using the vtable at offset 0x2c of that object (slot 4, with this-adjustment from
 *   offset 0x28). The return value of that virtual call is passed as the second argument to
 *   copy_bytes_to_struct_field along with param_2 and the constant 0xc. The function itself
 *   returns void.
 * @end */
void exif_mn_tag_filler_fill_lens_corr(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x34);
  pvVar1 = (void *)(((vtbl_entry*)(iVar2))[5].fn)
                             ((int)*(int **)(param_1 + 0x34) + (int)((vtbl_entry*)(iVar2))[5].adj,param_2);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,0xc);
  return;
}

/* @k10d copy_buffer_to_new_heap_block @ 0x104a6628
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a new heap buffer, copies a source buffer into it, and passes the copy to a
 *   downstream handler.
 * summary:
 *   Checks a length field at offset 0x4e8 in a sub-object of param_1. If non-zero,
 *   allocates a new buffer of that length plus 2 bytes via heap_alloc_2. Calls
 *   write_two_byte_value_104a7246 to initialize the buffer, then performs a backward byte-
 *   wise copy of the source data into the new buffer. Finally, calls
 *   copy_bytes_to_struct_field with param_2 and the new buffer, and frees the buffer via
 *   heap_free_2.
 * @end */
void exif_mn_tag_filler_fill_camera_settings(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  
  if (*(int *)(*(int *)(param_1 + 0x58) + 0x4e8) != 0) {
    pvVar3 = (void *)heap_alloc_2(*(int *)(*(int *)(param_1 + 0x58) + 0x4ec) + 2);
    exif_mn_tag_filler_pack_u16(param_1,pvVar3,1,1);
    iVar2 = *(int *)(*(int *)(param_1 + 0x58) + 0x4e8);
    iVar1 = *(int *)(*(int *)(param_1 + 0x58) + 0x4ec);
    while (iVar1 != 0) {
      *(uint8_t *)((int)pvVar3 + iVar1 + 1) = *(uint8_t *)(iVar1 + -1 + iVar2);
      iVar1 = iVar1 + -1;
    }
    exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar3,*(uint32_t *)(param_2 + 4));
    heap_free_2((void *)pvVar3);
  }
  return;
}

/* @k10d build_exposure_parameter_table_104a66a0 @ 0x104a66a0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a 138-byte buffer and populates it with 17 sets of 4 exposure-related values
 *   derived from object state.
 * summary:
 *   The function allocates a 0x8a (138) byte heap block and initializes it via
 *   write_two_byte_value_104a7246. It then iterates 17 times (0x11), calculating four
 *   16-bit values per iteration using data from param_1's nested structures (offsets 0x20,
 *   0x24, 0x28, 0x2c, 0x38) and scaling factors from param_1+0x60. These values are written
 *   sequentially into the allocated buffer using write_two_byte_value_104a7246. Finally, it
 *   passes the buffer to copy_bytes_to_struct_field and frees it via heap_free_2. The
 *   calculations involve multiplications and divisions typical of exposure or metering
 *   parameter scaling.
 * @end */
/* WARNING: Instruction at (ram,0x104a684e) overlaps instruction at (ram,0x104a684c)
    */

void exif_mn_tag_filler_fill_ae_info2(int param_1,int param_2)

{
  void *pvVar1;
  uint32_t uVar2;
  int iVar3;
  uint uStack_20;
  int iStack_1c;
  int iStack_18;
  int iStack_14;
  int iStack_10;
  
  pvVar1 = (void *)heap_alloc_2(0x8a);
  exif_mn_tag_filler_pack_u16(param_1,pvVar1,0x11,1);
  iStack_10 = 2;
  uStack_20 = 0;
  iStack_1c = 4;
  iStack_18 = 6;
  iStack_14 = 8;
  do {
    iVar3 = uStack_20 * 2;
    uVar2 = exif_mn_tag_filler_encode_obfuscated_u16
                      (param_1,*(uint16_t *)(*(int *)(*(int *)(param_1 + 100) + 0x20) + iVar3));
    exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)((int)pvVar1 + iStack_10),(int)(uVar2),(int)(1));
    exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)((int)pvVar1 + iStack_1c), (int)(*(uint16_t *)(*(int *)(*(int *)(param_1 + 100) + 0x2c) + iVar3)),(int)(1));
    exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)((int)pvVar1 + iStack_18), (int)((uint)*(ushort *)(*(int *)(*(int *)(param_1 + 100) + 0x24) + iVar3) * (uint)*(ushort *)(*(int *)(param_1 + 0x60) + 0x1a)) / (int)(uint)**(ushort **)(*(int *)(param_1 + 100) + 0x38) >> 5 & 0xffff,(int)(1));
    exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)((int)pvVar1 + iStack_14), (int)((uint)*(ushort *)(*(int *)(*(int *)(param_1 + 100) + 0x28) + iVar3) * (uint)*(ushort *)(*(int *)(param_1 + 0x60) + 0x20)) / (int)(uint)*(ushort *)(*(int *)(*(int *)(param_1 + 100) + 0x38) + 6) >> 5 & 0xffff, (int)(1));
    iStack_10 = iStack_10 + 8;
    iStack_14 = iStack_14 + 8;
    iStack_18 = iStack_18 + 8;
    iStack_1c = iStack_1c + 8;
    uStack_20 = uStack_20 + 1 & 0xffff;
  } while (uStack_20 < 0x11);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,*(uint32_t *)(param_2 + 4));
  heap_free_2((void *)pvVar1);
  return;
}

/* @k10d collect_eight_values_and_send @ 0x104a6872
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads eight 16-bit values from a struct, calls a helper for each, then sends the
 *   collected data to a destination.
 * summary:
 *   The function iterates over eight consecutive 16-bit fields (offsets 0x10-0x1e) within a
 *   sub-structure pointed to by *(param_1 + 100). For each field, it calls
 *   write_two_byte_value_104a7246 with the value and a flag of 1, storing results in local
 *   stack variables. It then calls two additional helpers (query_status_by_index,
 *   query_parameter_by_index) to get two more bytes, and finally calls
 *   copy_bytes_to_struct_field with param_2, the first collected value, and a size of 0x12
 *   (18). The specific subsystem is not identifiable from the available callee names.
 * @end */
void exif_mn_tag_filler_fill_color_matrix(int param_1,int param_2)

{
  uint8_t auStack_1a [2];
  uint8_t auStack_18 [2];
  uint8_t auStack_16 [2];
  uint8_t auStack_14 [2];
  uint8_t auStack_12 [2];
  uint8_t auStack_10 [2];
  uint8_t auStack_e [2];
  struct {   /* stock frame layout: the callee reads past auStack_c */
    uint8_t auStack_c[2];
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_c;
  
  exif_mn_tag_filler_pack_u16(param_1,auStack_1a,*(uint16_t *)(*(int *)(param_1 + 100) + 0x10),1);
  exif_mn_tag_filler_pack_u16(param_1,auStack_18,*(uint16_t *)(*(int *)(param_1 + 100) + 0x12),1);
  exif_mn_tag_filler_pack_u16(param_1,auStack_16,*(uint16_t *)(*(int *)(param_1 + 100) + 0x14),1);
  exif_mn_tag_filler_pack_u16(param_1,auStack_14,*(uint16_t *)(*(int *)(param_1 + 100) + 0x16),1);
  exif_mn_tag_filler_pack_u16(param_1,auStack_12,*(uint16_t *)(*(int *)(param_1 + 100) + 0x18),1);
  exif_mn_tag_filler_pack_u16(param_1,auStack_10,*(uint16_t *)(*(int *)(param_1 + 100) + 0x1a),1);
  exif_mn_tag_filler_pack_u16(param_1,auStack_e,*(uint16_t *)(*(int *)(param_1 + 100) + 0x1c),1);
  exif_mn_tag_filler_pack_u16(param_1,_cfg_c.auStack_c,*(uint16_t *)(*(int *)(param_1 + 100) + 0x1e),1);
  _cfg_c.uStack_a = exif_mn_tag_filler_get_wb_shift_ab(param_1);
  _cfg_c.uStack_9 = exif_mn_tag_filler_get_wb_shift_gm(param_1);
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),auStack_1a,0x12);
  return;
}

/* @k10d call_if_pointer_at_offset_0x68 @ 0x104a6960
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a pointer stored at offset 0x68 of param_1 if that pointer is non-
 *   null.
 * summary:
 *   Checks the pointer at param_1 + 0x68. If it is not NULL, it calls
 *   copy_bytes_to_struct_field with param_2, that pointer, and the constant 0xc6. The
 *   function has no other side effects. The role of the pointer and the helper is not
 *   determinable from the provided context.
 * @end */
void exif_mn_tag_filler_fill_raw_dev_info(int param_1,int param_2)

{
  if (*(void **)(param_1 + 0x68) != 0) {
    exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),*(void **)(param_1 + 0x68),0xc6);
  }
  return;
}

/* @k10d copy_three_values_from_struct @ 0x104a697c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads three values from a struct at offsets 0x44, 0x45, and 0x46 and writes them to
 *   indices 0, 1, and 2 of a destination array.
 * summary:
 *   The function calls settings_getter three times with the same base pointer (param_1 +
 *   0x44) but different second arguments (0xb2, 0xb3, 99). The results are passed to
 *   write_byte_to_struct_offset_104a8be2 with indices 0, 1, and 2 respectively. This
 *   pattern suggests extracting three consecutive or related fields from a structure and
 *   storing them in an array or list.
 * @end */
void exif_mn_tag_filler_fill_tone_curves(int param_1,int param_2)

{
  uint8_t uVar1;
  
  uVar1 = settings_getter(*(int *)(param_1 + 0x44),0xb2);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),0,uVar1);
  uVar1 = settings_getter(*(int *)(param_1 + 0x44),0xb3);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),1,uVar1);
  uVar1 = settings_getter(*(int *)(param_1 + 0x44),99);
  exif_tag_entry_set_u8((ExifTagEntry *)(uintptr_t)(param_2),2,uVar1);
  return;
}

/* @k10d copy_buffer_at_offset @ 0x104a69de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_fill_unknown_3ff(int param_1,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),(char *)(*(int *)(param_1 + 0x58) + 0x510),0x20);
  return;
}

/* @k10d call_if_pointer_at_offset_0x4f0 @ 0x104a69fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Dereferences a pointer at offset 0x4f0 from a sub-object and calls a helper if non-
 *   null.
 * summary:
 *   The function loads a pointer from *(param_1 + 0x58) + 0x4f0. If that pointer is not
 *   NULL, it calls copy_bytes_to_struct_field with param_2, the loaded pointer, and the
 *   value at offset 0x4f4. This appears to be a conditional dispatch or callback invocation
 *   based on the presence of a specific object member.
 * @end */
void exif_mn_tag_filler_fill_sensor_info(int param_1,int param_2)

{
  void *pvVar1;
  
  pvVar1 = *(void **)(*(int *)(param_1 + 0x58) + 0x4f0);
  if (pvVar1 != 0) {
    exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,*(uint32_t *)(*(int *)(param_1 + 0x58) + 0x4f4));
  }
  return;
}

/* @k10d call_handler_if_present @ 0x104a6a22
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads a function pointer and argument from a struct and calls the handler if the
 *   pointer is non-null.
 * summary:
 *   Dereferences param_1 at offset 0x58 to get a sub-struct, then reads a function pointer
 *   at offset 0x4f8 and an argument at offset 0x4fc. If the function pointer is not null,
 *   it calls copy_bytes_to_struct_field with param_2, the function pointer, and the
 *   argument. The specific role of the handler is unknown as the callee is not named.
 * @end */
void exif_mn_tag_filler_fill_debug_info(int param_1,int param_2)

{
  void *pvVar1;
  
  pvVar1 = *(void **)(*(int *)(param_1 + 0x58) + 0x4f8);
  if (pvVar1 != 0) {
    exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),pvVar1,*(uint32_t *)(*(int *)(param_1 + 0x58) + 0x4fc));
  }
  return;
}

/* @k10d query_object_slot_three_104a6a48 @ 0x104a6a48
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 3 of an object referenced at offset 0x10 and returns whether the
 *   result is non-zero.
 * summary:
 *   The function performs a Cfront-style virtual call on the object pointer stored at
 *   param_1 + 0x10. It uses the vtable entry at offset 0x1c and applies the this-adjustment
 *   from offset 0x18, passing the constant 3 as an argument. The boolean result indicates
 *   whether the virtual method returned a non-zero value. No specific camera subsystem or
 *   MMIO interaction is evident from the pseudocode alone.
 * @end */
bool exif_mn_tag_filler_is_manual_mode(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x10);
  iVar1 = (((vtbl_entry*)(iVar1))[3].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[3].adj,3);
  return iVar1 != 0;
}

/* @k10d query_two_byte_status_flags @ 0x104a6a72
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads two consecutive status bytes from a device and returns a packed 16-bit code.
 * summary:
 *   The function calls settings_getter twice with offsets 0x5b and 0x5c (or 0x5d-0x5f) from
 *   a pointer stored at param_1+0x44. It interprets the returned byte values to set two
 *   local variables (iVar4 and uVar3) and returns them packed as (iVar4 << 8) | uVar3. The
 *   specific meaning of the status bytes and the device at param_1+0x44 is not determinable
 *   from the provided context.
 * @end */
uint exif_mn_tag_filler_get_picture_mode_code(int param_1)

{
  char cVar1;
  uint8_t uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = 0;
  uVar3 = 0;
  cVar1 = settings_getter(*(int *)(param_1 + 0x44),0x5b);
  if (cVar1 != '\x01') {
    cVar1 = settings_getter(*(int *)(param_1 + 0x44),0x5b);
    iVar5 = -1;
    if (cVar1 == '\0') {
      iVar4 = 0;
LAB_104a6afe:
      if (iVar5 < 1) goto switchD_104a6aaa_default;
    }
    else {
      if (cVar1 == '\x02') {
        iVar4 = 4;
        iVar5 = 0x5d;
        goto LAB_104a6afe;
      }
      if (cVar1 == '\x03') {
        iVar4 = 3;
        iVar5 = 0x5e;
        goto LAB_104a6afe;
      }
      if (cVar1 != '\x04') goto LAB_104a6afe;
      iVar4 = 5;
      iVar5 = 0x5f;
    }
    cVar1 = settings_getter(*(int *)(param_1 + 0x44),iVar5);
    if (cVar1 == '\0') goto LAB_104a6b1e;
    if (cVar1 == '\x01') goto LAB_104a6b22;
    if (cVar1 != '\x02') {
      uVar3 = 0;
      goto switchD_104a6aaa_default;
    }
    goto LAB_104a6b26;
  }
  uVar2 = settings_getter(*(int *)(param_1 + 0x44),0x5c);
  switch(uVar2) {
  case 0:
    iVar4 = 2;
    break;
  case 1:
    iVar4 = 2;
    goto LAB_104a6b22;
  case 2:
    iVar4 = 2;
    goto LAB_104a6b1e;
  case 3:
    iVar4 = 1;
    break;
  case 4:
    iVar4 = 1;
LAB_104a6b22:
    uVar3 = 2;
    goto switchD_104a6aaa_default;
  case 5:
    iVar4 = 1;
LAB_104a6b1e:
    uVar3 = 1;
  default:
    goto switchD_104a6aaa_default;
  }
LAB_104a6b26:
  uVar3 = 3;
switchD_104a6aaa_default:
  return iVar4 << 8 | uVar3;
}

/* @k10d check_mode_status_flags @ 0x104a6b38
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Queries a virtual object and two status flags to determine if a specific mode condition
 *   is met.
 * summary:
 *   The function performs a virtual call on an object pointer stored at param_1+0x10, using
 *   slot 2 (offset 0x14). It checks the return value against 0xd, 0xe, or 0xf. Based on
 *   this result, it calls settings_getter with parameters from param_1+0x44 and constants
 *   0xb2 or 0xb3 to check status flags. It returns 1 if the specific combination of virtual
 *   call result and flag checks is satisfied, otherwise 0.
 * @end */
/* WARNING: Instruction at (ram,0x104a6b64) overlaps instruction at (ram,0x104a6b62)
    */

uint32_t exif_mn_tag_filler_get_drive_mode_flags(int param_1)

{
  char cVar1;
  uint32_t uVar2;
  int iVar3;
  
  uVar2 = 0;
  iVar3 = **(int **)(param_1 + 0x10);
  iVar3 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar3))[2].adj,0);
  if (((iVar3 == 0xd) || (iVar3 == 0xe)) || (iVar3 == 0xf)) {
    cVar1 = settings_getter(*(int *)(param_1 + 0x44),0xb2);
    uVar2 = 1;
    if (cVar1 != '\0') {
      uVar2 = 0;
    }
  }
  else {
    cVar1 = settings_getter(*(int *)(param_1 + 0x44),0xb3);
    if (cVar1 != '\0') {
      cVar1 = settings_getter(*(int *)(param_1 + 0x44),0xb2);
      uVar2 = 1;
      if (cVar1 != '\0') {
        uVar2 = 0;
      }
    }
  }
  return uVar2;
}

/* @k10d map_status_code_to_enum @ 0x104a6baa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_mn_tag_filler_map_iso_to_tag(int param_1)

{
  uint8_t uVar1;
  uint32_t uVar2;
  int iVar3;
  
  uVar2 = *(uint32_t *)(param_1 + 0x50);
  iVar3 = **(int **)(param_1 + 0x14);
  uVar1 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar3))[2].adj,2);
  iVar3 = lookup_two_byte_table_entry_1045a690(uVar2,uVar1,1,0);
  if (iVar3 == 400) {
    uVar2 = 0x108;
  }
  else if (iVar3 < 0x191) {
    if (iVar3 == 0x46) {
      uVar2 = 0x103;
    }
    else if (iVar3 < 0x47) {
      if (iVar3 == 0x19) {
        uVar2 = 0x100;
      }
      else if (iVar3 == 0x23) {
        uVar2 = 0x101;
      }
      else if (iVar3 == 0x32) {
        uVar2 = 0x102;
      }
      else {
        uVar2 = 0;
      }
    }
    else if (iVar3 == 100) {
      uVar2 = 0x104;
    }
    else if (iVar3 == 0x8c) {
      uVar2 = 0x105;
    }
    else if (iVar3 == 200) {
      uVar2 = 0x106;
    }
    else if (iVar3 == 0x118) {
      uVar2 = 0x107;
    }
    else {
      uVar2 = 0;
    }
  }
  else if (iVar3 == 0x640) {
    uVar2 = 0x10c;
  }
  else if (iVar3 < 0x641) {
    if (iVar3 == 0x230) {
      uVar2 = 0x109;
    }
    else if (iVar3 == 800) {
      uVar2 = 0x10a;
    }
    else if (iVar3 == 0x44c) {
      uVar2 = 0x10b;
    }
    else {
      uVar2 = 0;
    }
  }
  else if (iVar3 == 0x898) {
    uVar2 = 0x10d;
  }
  else if (iVar3 == 0xc80) {
    uVar2 = 0x10e;
  }
  else if (iVar3 == 0x1194) {
    uVar2 = 0x10f;
  }
  else if (iVar3 == 0x1900) {
    uVar2 = 0x110;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d map_iso_code_to_index @ 0x104a6d00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_mn_tag_filler_map_iso_to_index(int param_1)

{
  uint8_t uVar1;
  uint32_t uVar2;
  int iVar3;
  
  uVar2 = *(uint32_t *)(param_1 + 0x50);
  iVar3 = **(int **)(param_1 + 0x14);
  uVar1 = (((vtbl_entry*)(iVar3))[2].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar3))[2].adj,2);
  iVar3 = lookup_two_byte_table_entry_1045a690(uVar2,uVar1,1,1);
  if (iVar3 == 400) {
    uVar2 = 0xc;
  }
  else if (iVar3 < 0x191) {
    if (iVar3 == 0x50) {
      uVar2 = 5;
    }
    else if (iVar3 < 0x51) {
      if (iVar3 == 0x28) {
        uVar2 = 2;
      }
      else if (iVar3 < 0x29) {
        if (iVar3 == 0x20) {
          uVar2 = 1;
        }
        else {
          uVar2 = 0;
        }
      }
      else if (iVar3 == 0x32) {
        uVar2 = 3;
      }
      else if (iVar3 == 0x40) {
        uVar2 = 4;
      }
      else {
        uVar2 = 0;
      }
    }
    else if (iVar3 == 0xa0) {
      uVar2 = 8;
    }
    else if (iVar3 < 0xa1) {
      if (iVar3 == 100) {
        uVar2 = 6;
      }
      else if (iVar3 == 0x7d) {
        uVar2 = 7;
      }
      else {
        uVar2 = 0;
      }
    }
    else if (iVar3 == 200) {
      uVar2 = 9;
    }
    else if (iVar3 == 0xfa) {
      uVar2 = 10;
    }
    else if (iVar3 == 0x140) {
      uVar2 = 0xb;
    }
    else {
      uVar2 = 0;
    }
  }
  else if (iVar3 == 0x640) {
    uVar2 = 0x12;
  }
  else if (iVar3 < 0x641) {
    if (iVar3 == 800) {
      uVar2 = 0xf;
    }
    else if (iVar3 < 0x321) {
      if (iVar3 == 500) {
        uVar2 = 0xd;
      }
      else if (iVar3 == 0x280) {
        uVar2 = 0xe;
      }
      else {
        uVar2 = 0;
      }
    }
    else if (iVar3 == 1000) {
      uVar2 = 0x10;
    }
    else if (iVar3 == 0x4e2) {
      uVar2 = 0x11;
    }
    else {
      uVar2 = 0;
    }
  }
  else if (iVar3 == 0xc80) {
    uVar2 = 0x15;
  }
  else if (iVar3 < 0xc81) {
    if (iVar3 == 2000) {
      uVar2 = 0x13;
    }
    else if (iVar3 == 0x9c4) {
      uVar2 = 0x14;
    }
    else {
      uVar2 = 0;
    }
  }
  else if (iVar3 == 4000) {
    uVar2 = 0x16;
  }
  else if (iVar3 == 5000) {
    uVar2 = 0x17;
  }
  else if (iVar3 == 0x1900) {
    uVar2 = 0x18;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d query_status_by_index @ 0x104a6ea0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Queries a status value from an object at a computed index and returns its negated
 *   result.
 * summary:
 *   The function reads a value from the object pointed to by param_1 at offset 0x44 using
 *   settings_getter with an initial index of 0xd. It then uses a switch statement to map
 *   this initial value to a new index (ranging from 0x12 to 0x30). If the initial value is
 *   0, it performs additional checks with indices 0xbb and 0x5b; if specific conditions are
 *   met, it returns 0. Otherwise, it queries the object again with the mapped index and
 *   passes the result to compute_bitwise_not_offset, returning the negated result of that
 *   call.
 * @end */
int exif_mn_tag_filler_get_wb_shift_ab(int param_1)

{
  bool bVar1;
  uint8_t uVar2;
  signed char cVar3;
  int iVar4;
  
  iVar4 = 0;
  uVar2 = settings_getter(*(int *)(param_1 + 0x44),0xd);
  bVar1 = false;
  switch(uVar2) {
  case 0:
    cVar3 = settings_getter(*(int *)(param_1 + 0x44),0xbb);
    iVar4 = 0x12;
    if ((cVar3 == '\0') && (cVar3 = settings_getter(*(int *)(param_1 + 0x44),0x5b), cVar3 != '\x01')
       ) {
      bVar1 = true;
    }
    break;
  case 1:
    iVar4 = 0x14;
    break;
  case 2:
    iVar4 = 0x16;
    break;
  case 3:
    iVar4 = 0x18;
    break;
  case 4:
    iVar4 = 0x1a;
    break;
  case 5:
    iVar4 = 0x1c;
    break;
  case 6:
    iVar4 = 0x1e;
    break;
  case 7:
    iVar4 = 0x20;
    break;
  case 8:
    iVar4 = 0x22;
    break;
  case 9:
    iVar4 = 0x24;
    break;
  case 10:
    iVar4 = 0x26;
    break;
  case 0xb:
    iVar4 = 0x28;
    break;
  case 0xc:
    iVar4 = 0x2a;
    break;
  case 0xd:
    iVar4 = 0x2d;
    break;
  case 0xe:
    iVar4 = 0x30;
  default:
    break;
  }
  if (bVar1) {
    iVar4 = 0;
  }
  else {
    uVar2 = settings_getter(*(int *)(param_1 + 0x44),iVar4);
    cVar3 = exif_mn_tag_filler_map_signed_ev_step(param_1,uVar2);
    iVar4 = (int)(signed char)(-cVar3);
  }
  return iVar4;
}

/* @k10d query_parameter_by_index @ 0x104a6f52
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads a parameter value from an object via settings_getter and passes it to
 *   compute_bitwise_not_offset.
 * summary:
 *   The function calls settings_getter with an object pointer (param_1 + 0x44) and a key
 *   (0xd) to determine a case. It then selects a specific sub-key (ranging from 0x11 to
 *   0x2f) based on that result, with special handling for case 0 that checks additional
 *   keys (0xbb, 0x5b). Finally, it reads the value for the selected sub-key using
 *   settings_getter and passes it to compute_bitwise_not_offset, returning the result. The
 *   role of settings_getter and compute_bitwise_not_offset is unknown, preventing specific
 *   subsystem identification.
 * @end */
uint32_t exif_mn_tag_filler_get_wb_shift_gm(int param_1)

{
  bool bVar1;
  uint8_t uVar3;
  char cVar4;
  uint32_t uVar2;
  int iVar5;
  
  iVar5 = 0;
  uVar3 = settings_getter(*(int *)(param_1 + 0x44),0xd);
  bVar1 = false;
  switch(uVar3) {
  case 0:
    cVar4 = settings_getter(*(int *)(param_1 + 0x44),0xbb);
    iVar5 = 0x11;
    if ((cVar4 == '\0') && (cVar4 = settings_getter(*(int *)(param_1 + 0x44),0x5b), cVar4 != '\x01')
       ) {
      bVar1 = true;
    }
    break;
  case 1:
    iVar5 = 0x13;
    break;
  case 2:
    iVar5 = 0x15;
    break;
  case 3:
    iVar5 = 0x17;
    break;
  case 4:
    iVar5 = 0x19;
    break;
  case 5:
    iVar5 = 0x1b;
    break;
  case 6:
    iVar5 = 0x1d;
    break;
  case 7:
    iVar5 = 0x1f;
    break;
  case 8:
    iVar5 = 0x21;
    break;
  case 9:
    iVar5 = 0x23;
    break;
  case 10:
    iVar5 = 0x25;
    break;
  case 0xb:
    iVar5 = 0x27;
    break;
  case 0xc:
    iVar5 = 0x29;
    break;
  case 0xd:
    iVar5 = 0x2c;
    break;
  case 0xe:
    iVar5 = 0x2f;
  default:
    break;
  }
  uVar2 = 0;
  if (!bVar1) {
    uVar3 = settings_getter(*(int *)(param_1 + 0x44),iVar5);
    uVar2 = exif_mn_tag_filler_map_signed_ev_step(param_1,uVar3);
  }
  return uVar2;
}

/* @k10d compute_bitwise_not_offset @ 0x104a6ffa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns the two's-complement negation of param_2 for values 0-7, or the value itself
 *   for 8-14.
 * summary:
 *   The function uses a switch statement on param_2 to return a specific constant. For
 *   inputs 0 through 7, it returns the two's-complement negation of the input (e.g.,
 *   0xfffffff9 for 1). For inputs 8 through 14, it returns the input value unchanged. Input
 *   0 returns 0. No memory accesses or callees are involved.
 * @end */
uint32_t exif_mn_tag_filler_map_signed_ev_step(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
    uVar1 = 0xfffffff9;
    break;
  case 1:
    uVar1 = 0xfffffffa;
    break;
  case 2:
    uVar1 = 0xfffffffb;
    break;
  case 3:
    uVar1 = 0xfffffffc;
    break;
  case 4:
    uVar1 = 0xfffffffd;
    break;
  case 5:
    uVar1 = 0xfffffffe;
    break;
  case 6:
    uVar1 = 0xffffffff;
    break;
  case 7:
    uVar1 = 0;
    break;
  case 8:
    uVar1 = 1;
    break;
  case 9:
    uVar1 = 2;
    break;
  case 10:
    uVar1 = 3;
    break;
  case 0xb:
    uVar1 = 4;
    break;
  case 0xc:
    uVar1 = 5;
    break;
  case 0xd:
    uVar1 = 6;
    break;
  case 0xe:
    uVar1 = 7;
  default:
    break;
  }
  return uVar1;
}

/* @k10d FUN_104a7056 @ 0x104a7056
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 206_settings_registry (address-natural: after compute_bitwise_not_offset 0x104a6ffa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t exif_mn_tag_filler_get_cal_table_a(int param_1,int param_2)

{
  return *(uint16_t *)(*(int *)(*(int *)(param_1 + 100) + 0x30) + param_2 * 2);
}

/* @k10d FUN_104a7066 @ 0x104a7066
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 206_settings_registry (address-natural: after compute_bitwise_not_offset 0x104a6ffa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t exif_mn_tag_filler_get_cal_table_b(int param_1,int param_2)

{
  return *(uint16_t *)(*(int *)(*(int *)(param_1 + 100) + 0x34) + param_2 * 2);
}

/* @k10d FUN_104a7076 @ 0x104a7076
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 206_settings_registry (address-natural: after compute_bitwise_not_offset 0x104a6ffa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ushort exif_mn_tag_filler_encode_obfuscated_u16(uint32_t param_1,short param_2)

{
  return param_2 + 0x3039U ^ 0xffff;
}

/* @k10d initialize_two_entry_table @ 0x104a7086
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a 0xc6-byte buffer and populates it with two entries of 0x30 ushort values
 *   each via a helper.
 * summary:
 *   Allocates 0xc6 bytes using heap_alloc_2 and stores the pointer at param_1 + 0x68. It
 *   calls write_two_byte_value_104a7246 to initialize the header and then loops twice,
 *   calling get_field_from_struct_at_offset to retrieve a source pointer and
 *   write_two_byte_value_104a7246 to copy 0x30 ushort values into the allocated buffer. The
 *   function appears to be a constructor or initialization routine for a data structure
 *   containing two fixed-size arrays.
 * @end */
void exif_mn_tag_filler_init_raw_dev_table(int param_1)

{
  ushort uVar1;
  uint32_t uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  
  uVar2 = heap_alloc_2(0xc6);
  *(uint32_t *)(param_1 + 0x68) = uVar2;
  exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(uVar2),(int)(2),(int)(1));
  iVar5 = 2;
  uVar1 = 0;
  do {
    exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(*(int *)(param_1 + 0x68) + iVar5),(int)(8),(int)(1));
    iVar3 = exif_mn_tag_filler_get_cal_word(param_1,uVar1);
    iVar5 = iVar5 + 2;
    if (iVar3 != 0) {
      uVar4 = 0;
      do {
        exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(*(int *)(param_1 + 0x68) + iVar5),(int)(*(uint16_t *)(iVar3 + uVar4 * 2)),(int)(1));
        uVar4 = uVar4 + 1 & 0xffff;
        iVar5 = iVar5 + 2;
      } while (uVar4 < 0x30);
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 2);
  return;
}

/* @k10d initialize_parameter_table @ 0x104a7102
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x26-byte buffer and populates it with a sequence of 16-bit values via a
 *   helper function.
 * summary:
 *   The function allocates a 0x26-byte heap block and stores the pointer in the object at
 *   offset 0x6c. It then calls write_two_byte_value_104a7246 repeatedly to write specific
 *   16-bit constants (5, 1, 2, 3, 0x80, 0x81, 2) and a loop-generated sequence of values
 *   from a stack array into the allocated buffer. The caller is a virtual method of class
 *   cls_105b6554.
 * @end */
void exif_mn_tag_filler_init_custom_table(int param_1)

{
  int ptrs[2];
  int p_idx;
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  uVar1 = heap_alloc_2(0x26);
  *(uint32_t *)(param_1 + 0x6c) = uVar1;
  exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(uVar1),(int)(5),(int)(1));
  exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(*(int *)(param_1 + 0x6c) + 2),(int)(1),(int)(1));
  exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(*(int *)(param_1 + 0x6c) + 4),(int)(2),(int)(1));
  exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(*(int *)(param_1 + 0x6c) + 6),(int)(3),(int)(1));
  exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(*(int *)(param_1 + 0x6c) + 8),(int)(0x80),(int)(1));
  exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(*(int *)(param_1 + 0x6c) + 10),(int)(0x81),(int)(1));
  exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(*(int *)(param_1 + 0x6c) + 0xc),(int)(2),(int)(1));
  /* Stock 0x104a7176..0x104a7186: loads *(param_1+0x64), then stores its +0x60
   * and +0x64 pointer fields into @(r14,-8) and @(r14,-4). Ghidra dropped both
   * stores and read uninitialized stack garbage as iVar4. */
  iVar5 = *(int *)(param_1 + 0x64);
  ptrs[0] = *(int *)(iVar5 + 0x60);
  ptrs[1] = *(int *)(iVar5 + 0x64);
  iVar3 = 0xe;
  for (p_idx = 0; p_idx < 2; p_idx++) {
    int rep = 1;
    iVar4 = ptrs[p_idx];
    iVar2 = 0;
    do {
      exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(*(int *)(param_1 + 0x6c) + iVar3),(int)(*(uint16_t *)(iVar4 + iVar2)),(int)(1));
      exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(*(int *)(param_1 + 0x6c) + iVar3 + 2),(int)(*(uint16_t *)(iVar4 + iVar2 + 2)),(int)(1));
      exif_mn_tag_filler_pack_u16((uint32_t)(param_1),(uint8_t *)(*(int *)(param_1 + 0x6c) + iVar3 + 4),(int)(*(uint16_t *)(iVar4 + iVar2 + 4)),(int)(1));
      iVar2 = iVar2 + 6;
      rep = rep + -1;
      iVar3 = iVar3 + 6;
    } while (-1 < rep);
  }
  return;
}

/* @k10d FUN_104a71fe @ 0x104a71fe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 206_settings_registry (address-natural: after initialize_parameter_table 0x104a7102)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_mn_tag_filler_get_sensor_dim(int param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0) {
    uVar1 = *(uint32_t *)(*(int *)(param_1 + 0x60) + 0x202c);
  }
  else if (param_2 == 1) {
    uVar1 = *(uint32_t *)(*(int *)(param_1 + 0x60) + 0x2030);
  }
  return uVar1;
}

/* @k10d get_field_from_struct_at_offset @ 0x104a7224
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns a 32-bit value from a sub-structure pointed to by a field at offset 100 in
 *   param_1, selecting between offsets 8 and 0xc based on param_2.
 * summary:
 *   The function dereferences the pointer stored at param_1 + 100 and then reads a 32-bit
 *   value from either offset 8 or 0xc of that target structure, depending on whether
 *   param_2 is 0 or 1. If param_2 is neither 0 nor 1, it returns 0. There are no callees,
 *   and the specific meaning of the data or the structure layout is not determinable from
 *   the pseudocode alone.
 * @end */
uint32_t exif_mn_tag_filler_get_cal_word(int param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0) {
    uVar1 = *(uint32_t *)(*(int *)(param_1 + 100) + 8);
  }
  else if (param_2 == 1) {
    uVar1 = *(uint32_t *)(*(int *)(param_1 + 100) + 0xc);
  }
  return uVar1;
}

/* @k10d write_two_byte_value_104a7246 @ 0x104a7246
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_mn_tag_filler_pack_u16(uint32_t param_1,uint8_t *param_2,int param_3,int param_4)

{
  int iVar1;
  
  iVar1 = param_3 >> 8;
  if (param_4 == 0) {
    *param_2 = (char)param_3;
  }
  else {
    *param_2 = (char)((uint)param_3 >> 8);
    iVar1 = param_3;
  }
  param_2[1] = (char)iVar1;
  return;
}

/* @k10d FUN_104a725c @ 0x104a725c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 206_settings_registry (address-natural: after write_two_byte_value_104a7246 0x104a7246)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void exif_mn_tag_filler_pack_u32(uint32_t param_1,uint8_t *param_2,uint param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  
  if (param_4 == 0) {
    *param_2 = (char)param_3;
    param_2[1] = (char)(param_3 >> 8);
    iVar1 = 0x10;
    uVar2 = param_3 >> 0x18;
  }
  else {
    *param_2 = (char)(param_3 >> 0x18);
    param_2[1] = (char)(param_3 >> 0x10);
    iVar1 = 8;
    uVar2 = param_3;
  }
  param_2[2] = (char)(param_3 >> iVar1);
  param_2[3] = (char)uVar2;
  return;
}
