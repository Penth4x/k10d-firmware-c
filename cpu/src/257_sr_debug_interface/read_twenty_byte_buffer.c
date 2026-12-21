/* @k10d read_twenty_byte_buffer @ 0x104f2f22
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Reads a 20-byte buffer from an object and copies it to the output parameter.
 * summary:
 *   The function calls cpucom_status_request_pkt with a length of 10 (likely 20
 *   bytes) to perform a read operation. If successful, it initializes a temporary object
 *   via cpucom_ae_ram_dump_new, calls cpucom_status_get_pkt_j, and then extracts 20
 *   individual bytes (indices 0-19) from the temporary object using a helper at 0x1045fe1e,
 *   storing them sequentially into param_2. It finally cleans up the temporary object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "cpucom_ae_ram_dump.h"
#include "cpucom_status_channel.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int read_twenty_byte_buffer(int param_1,uint8_t *param_2)

{
  int iVar1;
  uint8_t uVar2;
  cls_105a6d44 acStack_20 [5];
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar1 = cpucom_status_request_pkt((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),(char *)(param_1 + 4),10);
  if (iVar1 != 0) {
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x28)), 4, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x28)), uStack_c);
    cpucom_ae_ram_dump_new((CpucomAeRamDump *)(uintptr_t)(acStack_20));
    cpucom_status_get_pkt_j((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_20);
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0));
    *param_2 = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(1));
    param_2[1] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(2));
    param_2[2] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(3));
    param_2[3] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(4));
    param_2[4] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(5));
    param_2[5] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(6));
    param_2[6] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(7));
    param_2[7] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(8));
    param_2[8] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(9));
    param_2[9] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(10));
    param_2[10] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0xb));
    param_2[0xb] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0xc));
    param_2[0xc] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0xd));
    param_2[0xd] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0xe));
    param_2[0xe] = uVar2;
    uVar2 = cpucom_ae_ram_dump_get_field((CpucomAeRamDump *)(uintptr_t)((int)(acStack_20)), (int)(0xf));
    param_2[0xf] = uVar2;
    cpucom_ae_ram_dump_delete((CpucomAeRamDump *)(uintptr_t)(acStack_20), 2);
  }
  return iVar1;
}
