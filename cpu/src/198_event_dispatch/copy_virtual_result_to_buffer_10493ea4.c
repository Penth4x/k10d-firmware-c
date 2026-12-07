/* @k10d copy_virtual_result_to_buffer_10493ea4 @ 0x10493ea4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_virtual_result_to_buffer_10493ea4(void *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  uintptr_t sp;
  struct {   /* stock frame layout: SP-0x18 .. SP-0xc (0xc bytes) */
    uint32_t uStack_18;  /* +0x00 */
    uint8_t local_14[8];  /* +0x04 */
  } _cfg_18;
  
  iVar1 = *(int *)(*param_2 + 0x20);
  (((vtbl_entry*)(iVar1))[5].fn)(_cfg_18.local_14,*param_2 + (int)((vtbl_entry*)(iVar1))[5].adj);
  iVar1 = 8;
  do {
    iVar2 = iVar1 + -4;
    *(uint32_t *)(iVar2 + (int)param_1) = *(uint32_t *)((int)&_cfg_18.uStack_18 + iVar1);
    iVar1 = iVar2;
  } while (iVar2 != 0);
  return;
}
