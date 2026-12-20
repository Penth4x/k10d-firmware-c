/* @k10d write_four_inverted_status_bytes @ 0x104a5414
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"
#include "cpucom_pkt_n.h"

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
