/* @k10d fat32_bpb_init_defaults @ 0x1047f846
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 171_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fat32_bpb_init_defaults(cls_105aaf90 *param_1)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  initialize_object_header((cls_105aaf60 *)param_1);
  fat32_bpb_set_ext_flags(param_1,0);
  fat32_bpb_set_fs_ver(param_1,0,0);
  fat32_bpb_set_root_clus(param_1,2);
  fat32_bpb_set_fsinfo_sec(param_1,1);
  fat32_bpb_set_bk_boot_sec(param_1,6);
  fat32_bpb_set_drv_num(param_1,0x80);
  fat32_bpb_set_boot_sig(param_1,0x29);
  fat32_bpb_set_vol_id(param_1,0);
  fat32_bpb_set_vol_label(param_1,0x105aaf54/*ROM*/);
  iVar3 = param_1->field_0x0;
  uVar1 = get_or_init_global_buffer();
  iVar2 = get_ram_value_by_index(uVar1,0x20);
  iVar4 = 8;
  do {
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar4 + iVar3 + 0x52) = *(uint8_t *)(iVar4 + iVar2);
  } while (iVar4 != 0);
  return;
}
