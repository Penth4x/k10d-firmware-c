/* @k10d init_object_with_two_ids_104b02ba @ 0x104b02ba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a new object instance and registers it with a parent container using two
 *   identifier values.
 * summary:
 *   The function allocates a new object via cls_105b7994_new and stores the pointer in
 *   param_1. It calls a virtual method on an object obtained from
 *   get_or_create_singleton_object_104ea7f6, passing param_2. It then invokes two functions
 *   at 0x104afcb2 with arguments 1 and 2, respectively, passing values derived from puVar1
 *   and piVar2. Finally, it calls call_helper_on_field_at_offset_0x40 on piVar2.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_session.h"

void usb_task_mgr_init(int *param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int *piVar2;
  int iVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  
  puVar1 = (uint32_t *)usb_msc_session_get_instance();
  piVar2 = (int *)get_or_create_singleton_object_104ea7f6();
  usb_msc_session_init((UsbMscSession *)(uintptr_t)(puVar1),param_2);
  (((vtbl_entry*)(*piVar2))[2].fn)((int)((vtbl_entry*)(*piVar2))[2].adj + (int)piVar2,param_2);
  usb_task_mgr_init_vendor_ctx(param_1);
  iVar3 = usb_event_task_new((uint32_t *)0x0,2);
  *param_1 = iVar3;
  (((vtbl_entry*)(*(int *)(iVar3 + 0x10)))[3].fn)(iVar3 + ((vtbl_entry*)(*(int *)(iVar3 + 0x10)))[3].adj,0);
  usb_event_task_register_mode((int)(*param_1), (uint32_t)(1), (uint32_t)(*puVar1), (uint32_t)(0));
  iVar3 = *param_1;
  uVar4 = FUN_104eac02((int)(piVar2));
  uVar5 = FUN_104eabfc((int)(piVar2));
  usb_event_task_register_mode((int)(iVar3), (uint32_t)(2), (uint32_t)(uVar4), (uint32_t)(uVar5));
  get_or_init_sram_block_104b3d52();
  uVar4 = call_two_helpers_and_return_104b3df8();
  usb_msc_session_set_transport((UsbMscSession *)(uintptr_t)(puVar1),(void *)(uintptr_t)uVar4);
  if (*param_1 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = *param_1 + 0x1c;
  }
  FUN_104eab7a((int)(piVar2), (uint32_t)(iVar3));
  call_helper_on_field_at_offset_0x40(piVar2,param_2);
  return;
}
