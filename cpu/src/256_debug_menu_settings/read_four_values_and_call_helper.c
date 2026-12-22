/* @k10d read_four_values_and_call_helper @ 0x104f25fe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Extracts four values from a cls_105a6cfc object and passes them to a helper function.
 * summary:
 *   The function creates a temporary cls_105a6cfc object, initializes it with a value from
 *   param_1+8, and then reads four specific fields (at offsets 0x14, 0x36, 1, and 8) using
 *   the virtual method cpucom_lens_info_get_field. It then calls
 *   compute_exposure_value_from_table with these four values (truncated to bytes/shorts)
 *   and a value from get_or_init_heap_block, returning the result. The temporary object is
 *   deleted before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "cpucom_lens_info.h"
#include "cpucom_status_channel.h"

int read_four_values_and_call_helper(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  uint32_t uVar5;
  uint16_t *puVar6_h;
  uint32_t auStack_6c[1];
  cls_105a6cfc acStack_54 [19];
  
  
  puVar6_h = (uint16_t *)auStack_6c;
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(acStack_54));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_54);
  uVar1 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 0x14);
  uVar2 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 0x36);
  uVar3 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 1);
  iVar4 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 8);
  uVar5 = get_or_init_heap_block();
  ((int16_t *)puVar6_h)[1] = (short)iVar4;
  iVar4 = compute_exposure_value_from_table(uVar5,uVar1 & 0xff,uVar2 & 0xff,uVar3 & 0xff,((int16_t *)puVar6_h)[1]);
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(acStack_54), 2);
  return iVar4;
}
