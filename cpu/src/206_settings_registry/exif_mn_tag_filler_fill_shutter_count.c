/* @k10d compute_and_store_checksum @ 0x104a5d46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"
#include "cpucom_release_count.h"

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
