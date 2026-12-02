/* @k10d allocate_event_record @ 0x1000dade
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_event_record(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  ushort *caller_r8;
  int caller_r9;
  short *caller_r10;
  uint uVar4;
  int caller_r14;
  
  if (((((short)caller_r8[6] < 1) || (DAT_10011d4c/*ROM*/ < (short)caller_r8[6])) ||
      (uVar4 = *(uint *)(caller_r8 + 10), *(uint *)(caller_r14 + -4) = uVar4, (uVar4 & 3) != 0)) ||
     ((*(uint *)(caller_r8 + 8) < 0x60 || ((*(uint *)(caller_r8 + 8) & 3) != 0)))) {
    caller_r9 = E_PAR;
  }
  else {
    sVar1 = *caller_r10;
    iVar3 = 1;
    if (0 < sVar1) {
      iVar2 = 0x44;
      do {
        if (*(short *)(iVar2 + 0x6a001be8) == -2) {
          caller_r9 = (int)(short)iVar3;
          break;
        }
        iVar2 = iVar2 + 0x44;
        iVar3 = iVar3 + 1;
      } while (iVar2 <= sVar1 * 0x44);
    }
    if (sVar1 < iVar3) {
      caller_r9 = E_NOID;
    }
    else if ((*(int *)(caller_r14 + -4) == 0) &&
            (iVar3 = allocate_kernel_memory_block(*(uint *)(caller_r8 + 8),(uint32_t *)(caller_r14 + -4)),
            iVar3 != 1)) {
      caller_r9 = E_NOMEM;
    }
    else {
      initialize_task_control_block_1000f994((short)caller_r9,caller_r8,*(uint32_t *)(caller_r14 + -4));
      if ((*caller_r8 & 2) == 0) {
        *(uint8_t *)(caller_r9 * 0x44 + 0x6a001c06) = 0x10;
      }
      else {
        cre_tsk_insert_setup();
      }
    }
  }
  return caller_r9;
}
