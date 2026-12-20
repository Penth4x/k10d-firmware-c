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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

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
