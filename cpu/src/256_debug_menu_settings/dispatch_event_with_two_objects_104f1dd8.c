/* @k10d dispatch_event_with_two_objects_104f1dd8 @ 0x104f1dd8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 256_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Constructs two temporary objects from a context pointer and dispatches them to a
 *   handler with event parameters.
 * summary:
 *   The function allocates two stack-based objects (cls_105a6d8c and cls_105a6ef4) and
 *   initializes them using data from param_1+8. It retrieves a handler pointer via
 *   get_or_init_heap_block and a virtual method slot via
 *   cpucom_body_status_get_field. It then calls validate_and_lookup_pair, passing the
 *   handler, a masked byte from the virtual call, the original parameters, and the two
 *   object pointers. Finally, it deletes the temporary objects.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "cpucom_strobe_info.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"

void dispatch_event_with_two_objects_104f1dd8(int param_1,uint param_2,int param_3,void *param_4,uint32_t param_5)

{
  uint32_t uVar1;
  uint uVar2;
  uint32_t *puVar3;
  uint32_t auStack_68[3];
  cls_105a6d8c acStack_44 [7];
  cls_105a6ef4 acStack_28 [8];
  
  puVar3 = (uint32_t *)auStack_68;
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_44));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_44);
  cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(acStack_28));
  cpucom_status_get_pkt_gi((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_28);
  uVar1 = get_or_init_heap_block();
  uVar2 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_44), 0x2e);
  *puVar3 = (uintptr_t)(param_4);
  puVar3[1] = param_5;
  puVar3[2] = (uintptr_t)(acStack_28);
  validate_and_lookup_pair(uVar1,uVar2 & 0xff,param_2,param_3,(uint16_t *)*puVar3,(uint16_t *)puVar3[1],
               (int *)puVar3[2]);
  cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)(acStack_28), 2);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_44), 2);
  return;
}
