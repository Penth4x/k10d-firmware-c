/* @k10d dcf_ext_registry_register @ 0x1047de5c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates an event type and parameters, allocates an 8-byte payload, and enqueues it
 *   via ptr_vec_push_back.
 * summary:
 *   Checks the result of count_string_bytes(param_3) for a value of 3 and ensures param_2
 *   is not -1. It then calls dcf_ext_registry_find_by_ext and dcf_ext_registry_find_by_type
 *   for further validation. If successful, it allocates 8 bytes on the heap, stores param_2
 *   in the first word, copies param_3 into the second word via copy_null_terminated_string,
 *   and passes the pointer to ptr_vec_push_back along with a pointer derived
 *   from param_1. The return value of ptr_vec_push_back is returned.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ptr_vec.h"

uint32_t dcf_ext_registry_register(void *param_1,int param_2,char *param_3)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  int *piStack_c;
  
  iVar1 = count_string_bytes(param_3);
  uVar3 = 0;
  if ((((iVar1 == 3) && (param_2 != -1)) && (iVar1 = dcf_ext_registry_find_by_ext(param_1,param_3), iVar1 == -1)) &&
     (iVar1 = (int)dcf_ext_registry_find_by_type((int)(param_1),(int)(param_2)), iVar1 == 0)) {
    piVar2 = (int *)heap_alloc((void *)8);
    *piVar2 = param_2;
    copy_null_terminated_string(piVar2 + 1,param_3);
    piStack_c = piVar2;
    uVar3 = ptr_vec_push_back((PtrVec *)((int)param_1 + 4),&piStack_c);
  }
  return uVar3;
}
