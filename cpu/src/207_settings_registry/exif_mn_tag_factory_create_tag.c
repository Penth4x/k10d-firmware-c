/* @k10d dispatch_by_range_id @ 0x104a9434
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t exif_mn_tag_factory_create_tag(cls_105b6ac8 *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 < 0x10) {
    uVar1 = exif_mn_tag_factory_create_tag_000x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  else if (param_2 < 0x20) {
    uVar1 = exif_mn_tag_factory_create_tag_001x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  else if (param_2 < 0x30) {
    uVar1 = exif_mn_tag_factory_create_tag_002x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  else if (param_2 < 0x40) {
    uVar1 = exif_mn_tag_factory_create_tag_003x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  else if (param_2 < 0x50) {
    uVar1 = exif_mn_tag_factory_create_tag_004x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  else if ((param_2 < 0x50) || (0x5f < param_2)) {
    if ((param_2 < 0x60) || (0x6f < param_2)) {
      if ((param_2 < 0x200) || (0x20f < param_2)) {
        if ((param_2 < 0x210) || (0x21f < param_2)) {
          if ((param_2 < 0x220) || (0x22f < param_2)) {
            if ((param_2 < 0x3f0) || (0x3ff < param_2)) {
              if ((0x3ff < param_2) && (param_2 < 0x410)) {
                uVar1 = exif_mn_tag_factory_create_tag_040x((int)param_1,param_2);
              }
            }
            else {
              uVar1 = exif_mn_tag_factory_create_tag_03ff((uint32_t)(param_1),(int)(param_2));
            }
          }
          else {
            uVar1 = exif_mn_tag_factory_create_tag_022x((uint32_t)param_1, (uint32_t)param_2);
          }
        }
        else {
          uVar1 = exif_mn_tag_factory_create_tag_021x((uint32_t)(param_1),(uint32_t)(param_2));
        }
      }
      else {
        uVar1 = exif_mn_tag_factory_create_tag_020x((uint32_t)(param_1),(uint32_t)(param_2));
      }
    }
    else {
      uVar1 = exif_mn_tag_factory_create_tag_006x((uint32_t)(param_1),(int)(param_2));
    }
  }
  else {
    uVar1 = exif_mn_tag_factory_create_tag_005x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  return uVar1;
}
