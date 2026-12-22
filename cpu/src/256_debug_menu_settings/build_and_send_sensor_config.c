/* @k10d build_and_send_sensor_config @ 0x104f1f5a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructs a 20-byte configuration packet from two object instances and passes it to a
 *   transmission function.
 * summary:
 *   The function instantiates two objects (cls_105a6abc and cls_105a6cfc) and populates a
 *   local 20-byte buffer with specific fields extracted from them via virtual method calls
 *   (slots 2, 3, 4 of the first and slots 1, 2, 3 of the second). It then calls
 *   dispatch_rtos_call_with_conditional_args with this buffer and a parameter, likely to
 *   send the configuration to a peripheral or companion chip. The objects are destroyed
 *   before returning the result of the transmission call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "cpucom_lens_info.h"
#include "cpucom_ae_info.h"
#include "cpucom_status_channel.h"

uint32_t build_and_send_sensor_config(int param_1,uint param_2)

{
  uint32_t uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint32_t uVar8;
  uint8_t *puVar9;
  uint16_t *puVar9_h;
  uint32_t auStack_a4[5];
  cls_105a6abc acStack_68 [5];
  cls_105a6cfc acStack_54 [19];
  
  puVar9 = (uint8_t *)auStack_a4;
  
  puVar9_h = (uint16_t *)auStack_a4;
  cpucom_ae_info_new((CpucomAeInfo *)(acStack_68));
  cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_68);
  uVar1 = get_setting_0xb2(param_1);
  uVar2 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_68),0x10);
  iVar3 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_68),0x12);
  iVar4 = cpucom_ae_info_get_field((CpucomAeInfo *)(acStack_68),0x13);
  cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(acStack_54));
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_54);
  iVar5 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 0x29);
  iVar6 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 1);
  iVar7 = cpucom_lens_info_get_field((CpucomLensInfo *)(uintptr_t)(acStack_54), 8);
  uVar8 = get_or_init_heap_block();
  puVar9[3] = (char)iVar3;
  puVar9[7] = (char)iVar5;
  puVar9[0xb] = (char)iVar6;
  ((int16_t *)puVar9_h)[7] = (short)iVar7;
  puVar9[0x13] = (char)iVar4;
  uVar1 = dispatch_rtos_call_with_conditional_args(uVar8,param_2,uVar1,uVar2 & 0xff,puVar9[3],puVar9[7],puVar9[0xb],
                       puVar9_h[7],puVar9[0x13]);
  cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(acStack_54), 2);
  cpucom_ae_info_delete((CpucomAeInfo *)(acStack_68),2);
  return uVar1;
}
