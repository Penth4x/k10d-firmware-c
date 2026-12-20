/* @k10d exif_ifd_tag_filler_base_on_exif_tag @ 0x104a1a96
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of ~26 handler functions based on a 16-bit event code in param_2.
 * summary:
 *   Reads the first ushort of param_2 and performs a binary-search-style comparison against
 *   a set of hardcoded event codes (0x829a through 0xa500). For each matching code, it
 *   calls a corresponding handler function and returns 1. If no code matches, it returns 0.
 *   The callees are all unnamed, so the specific subsystem (e.g., UI, sensor, lens) cannot
 *   be determined from the code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Instruction at (ram,0x104a1aac) overlaps instruction at (ram,0x104a1aaa)
    */

uint32_t exif_ifd_tag_filler_base_on_exif_tag(uint32_t param_1,ushort *param_2)

{
  ushort uVar1;
  
  uVar1 = *param_2;
  if (uVar1 == 0xa001) {
    exif_ifd_fill_color_space((uint32_t)param_1, (uint32_t)param_2);
    return 1;
  }
  if (uVar1 < 0xa002) {
    if (uVar1 == 0x9004) {
      exif_ifd_fill_datetime_digitized((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 < 0x9005) {
      if (uVar1 == 0x8822) {
        exif_ifd_fill_exposure_program((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0x8823) {
        if (uVar1 == 0x829a) {
          exif_ifd_fill_exposure_time((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x829d) {
          exif_ifd_fill_fnumber((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
      else {
        if (uVar1 == 0x8827) {
          exif_ifd_fill_iso_speed((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x9000) {
          exif_ifd_fill_exif_version((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x9003) {
          exif_ifd_fill_datetime_orig((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
    }
    else {
      if (uVar1 == 0x9209) {
        exif_ifd_fill_flash((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0x920a) {
        if (uVar1 == 0x9204) {
          exif_ifd_fill_exposure_bias((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x9207) {
          exif_ifd_fill_metering_mode((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
      else {
        if (uVar1 == 0x920a) {
          exif_ifd_fill_focal_length((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0x927c) {
          exif_ifd_fill_makernote_noop(0);
          return 1;
        }
        if (uVar1 == 0xa000) {
          exif_ifd_fill_flashpix_version((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
    }
  }
  else {
    if (uVar1 == 0xa405) {
      exif_ifd_fill_focal_len_35mm((uint32_t)param_1, (uint32_t)param_2);
      return 1;
    }
    if (uVar1 < 0xa406) {
      if (uVar1 == 0xa301) {
        exif_ifd_fill_scene_type((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0xa302) {
        if (uVar1 == 0xa217) {
          exif_ifd_fill_sensing_method((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa300) {
          exif_ifd_fill_file_source((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
      else {
        if (uVar1 == 0xa401) {
          exif_ifd_fill_custom_rendered((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa402) {
          exif_ifd_fill_exposure_mode((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa403) {
          exif_ifd_fill_white_balance((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
    }
    else {
      if (uVar1 == 0xa409) {
        exif_ifd_fill_saturation((uint32_t)param_1, (uint32_t)param_2);
        return 1;
      }
      if (uVar1 < 0xa40a) {
        if (uVar1 == 0xa406) {
          exif_ifd_fill_scene_capture_type((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa408) {
          exif_ifd_fill_contrast((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
      else {
        if (uVar1 == 0xa40a) {
          exif_ifd_fill_sharpness((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa40c) {
          exif_ifd_fill_subject_dist_range((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
        if (uVar1 == 0xa500) {
          exif_ifd_fill_gamma((uint32_t)param_1, (uint32_t)param_2);
          return 1;
        }
      }
    }
  }
  return 0;
}
