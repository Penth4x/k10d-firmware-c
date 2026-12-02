/* @k10d clear_flag_in_table_entry @ 0x1000e1f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t clear_flag_in_table_entry(void)

{
  int iVar1;
  uint32_t uVar2;
  short caller_r8;
  uint caller_r9;
  int *caller_r10;
  
  iVar1 = *caller_r10 + caller_r8 * 0xc;
  if (*(short *)(iVar1 + -0xc) == -2) {
    uVar2 = E_NOEXS;
  }
  else if (caller_r9 == 0xffffffff) {
    uVar2 = 0;
  }
  else {
    *(uint *)(iVar1 + -4) = *(uint *)(iVar1 + -4) & caller_r9;
    uVar2 = 0;
  }
  return uVar2;
}
