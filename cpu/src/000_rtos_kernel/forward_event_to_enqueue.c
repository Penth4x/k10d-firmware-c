/* @k10d forward_event_to_enqueue @ 0x1000d1c4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t forward_event_to_enqueue(int param_1,ushort *param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uintptr_t sp;
  uint uStack_8;
  
  if ((param_1 < 1) || (DAT_10011d4a/*ROM*/ < param_1)) {
    uVar2 = E_ID;
  }
  else if ((*param_2 & 0xfffd) == 0) {
    if (((((short)param_2[6] < 1) || (DAT_10011d4c/*ROM*/ < (short)param_2[6])) ||
        (uStack_8 = *(uint *)(param_2 + 10), (uStack_8 & 3) != 0)) ||
       ((*(uint *)(param_2 + 8) < 0x60 || ((*(uint *)(param_2 + 8) & 3) != 0)))) {
      uVar2 = E_PAR;
    }
    else {
      iVar1 = (short)param_1 * 0x44;
      if (*(short *)(iVar1 + 0x6a001be8) == -2) {
        if ((uStack_8 == 0) && (iVar3 = allocate_kernel_memory_block(*(uint *)(param_2 + 8),&uStack_8), iVar3 != 1))
        {
          uVar2 = E_NOMEM;
        }
        else {
          initialize_task_control_block_1000f994((short)param_1,param_2,uStack_8);
          if ((*param_2 & 2) == 0) {
            *(uint8_t *)(iVar1 + 0x6a001c06) = 0x10;
            uVar2 = 0;
          }
          else {
            cre_tsk_insert_setup();
            uVar2 = 0;
          }
        }
      }
      else {
        uVar2 = E_OBJ;
      }
    }
  }
  else {
    uVar2 = E_RSATR;
  }
  return uVar2;
}
