/* @k10d call_helper_with_object_field_104f2eda @ 0x104f2eda
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 257_sr_debug_interface (unit names are model-proposed)
 * purpose:
 *   Constructs a temporary object, passes a field from param_1 to a helper, and returns the
 *   helper's result.
 * summary:
 *   The function allocates a stack-based object via cpucom_ae_ram_dump_new. It then calls
 *   cpucom_status_get_pkt_j, passing the value at offset 8 of param_1 and the new
 *   object as arguments. The return value of cpucom_status_get_pkt_j is captured, the
 *   object is destroyed via cpucom_ae_ram_dump_delete, and the captured value is returned. The
 *   specific role of the helper and the object is unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_ae_ram_dump.h"
#include "cpucom_status_channel.h"

uint32_t call_helper_with_object_field_104f2eda(int param_1)

{
  uint32_t uVar1;
  cls_105a6d44 acStack_1c [5];
  
  cpucom_ae_ram_dump_new((CpucomAeRamDump *)(uintptr_t)(acStack_1c));
  cpucom_status_get_pkt_j((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_1c);
  uVar1 = (uint32_t)(uintptr_t)cpucom_ae_ram_dump_data_ptr((CpucomAeRamDump *)(uintptr_t)((int)(acStack_1c)));
  cpucom_ae_ram_dump_delete((CpucomAeRamDump *)(uintptr_t)(acStack_1c), 2);
  return uVar1;
}
