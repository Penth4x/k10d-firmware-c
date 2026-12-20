/* @k10d fat_bpb_init_defaults @ 0x1047f57e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat16_bpb.h"

void fat_bpb_init_defaults(cls_105aaf60 *param_1)

{
  fill_byte_array((void *)param_1->field_0x0,0,0x200);
  fat_bpb_set_jmp_boot((void *)param_1,0x105aaf40/*ROM*/);
  fat_bpb_set_oem_name((void *)param_1,0x105aaf43/*ROM*/);
  fat_bpb_set_media((Fat16Bpb *)(uintptr_t)((void *)param_1), 0xf8);
  *(uint8_t *)((int)param_1->field_0x0 + 0x1fe) = 0x55;
  *(uint8_t *)((int)param_1->field_0x0 + 0x1ff) = 0xaa;
  return;
}
