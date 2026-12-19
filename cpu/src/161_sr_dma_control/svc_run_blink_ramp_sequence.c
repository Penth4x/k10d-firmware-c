/* @k10d svc_run_blink_ramp_sequence @ 0x1047059c
 * ServiceCtrl: drives 100-step blink timer +0x4c/+0x50/+0x54 waiting on +0x44 bit 2.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t svc_run_blink_ramp_sequence(int param_1)

{
  void *pvVar1;
  void *pvVar2;
  int iVar3;
  
  pvVar1 = (void *)get_or_init_sram_buffer_104277bc();
  pvVar1 = (void *)read_table_entry_field(pvVar1,0x31);
  set_flag_with_notify(pvVar1);
  check_kernel_call_success_10459fea(0xa);
  pvVar2 = (void *)get_or_init_sram_buffer_104277bc();
  pvVar2 = (void *)read_table_entry_field(pvVar2,0x32);
  set_flag_with_notify(pvVar2);
  check_kernel_call_success_10459fea(0xa);
  set_flag2_with_notify(*(void **)(param_1 + 0x54));
  eventflag_clr_flg((uint32_t *)(param_1 + 0x44),2);
  *(uint32_t *)(param_1 + 0x50) = 0;
  iVar3 = *(int *)(*(int *)(param_1 + 0x4c) + 4);
  (((vtbl_entry*)(iVar3))[8].fn)(*(int *)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar3))[8].adj,0x14,1,0);
  twai_flg_obj((uint32_t *)(param_1 + 0x44),2,(void *)0x0,_DAT_105a2af0/*ROM*/);
  iVar3 = *(int *)(*(int *)(param_1 + 0x4c) + 4);
  (((vtbl_entry*)(iVar3))[5].fn)(*(int *)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar3))[5].adj);
  check_kernel_call_success_10459fea(0x3e8);
  clear_flag_with_notify(*(void **)(param_1 + 0x54));
  check_kernel_call_success_10459fea(0xa);
  clear_flag_with_notify(pvVar2);
  check_kernel_call_success_10459fea(0xa);
  clear_flag_with_notify(pvVar1);
  return 1;
}
