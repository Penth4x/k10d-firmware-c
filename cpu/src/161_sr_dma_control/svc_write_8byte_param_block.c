/* @k10d svc_write_8byte_param_block @ 0x10470334
 * ServiceCtrl: copies 8 bytes from source buffer to stack, passes to handler if flag set.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_write_8byte_param_block(uint32_t param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint8_t auStack_10 [8];
  int iVar3;
  
  iVar1 = get_or_create_singleton_object_1046d20c();
  iVar1 = *(int *)(iVar1 + 4);
  if (param_3 != 0) {
    iVar3 = 8;
    do {
      iVar2 = iVar3 + -1;
      auStack_10[iVar2] = *(uint8_t *)(iVar2 + param_2);
      iVar3 = iVar2;
    } while (iVar2 != 0);
    forward_param_to_helper_1046c8e8(iVar1,auStack_10);
    free_heap_if_flag_set_1045c56c(auStack_10,2);
  }
  call_helper_with_second_arg_1046c8d6(iVar1,(uint16_t *)(param_2));
  return;
}
