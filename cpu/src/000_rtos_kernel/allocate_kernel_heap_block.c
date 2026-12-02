/* @k10d allocate_kernel_heap_block @ 0x1000deb8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

void allocate_kernel_heap_block(void)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  short *psVar6;
  int *piVar7;
  int iVar8;
  int caller_r14;
  
  do {
    do {
      *(uint32_t *)(caller_r14 + -0x14) = *(uint32_t *)(caller_r14 + -8);
      if ((*(int *)(caller_r14 + -8) ==
           **(int **)(caller_r14 + -0x18) + *(int *)(caller_r14 + -0x1c) + *(int *)(caller_r14 + -4))
         || (iVar4 = (int)*(short *)(**(int **)(caller_r14 + -0x18) + *(int *)(caller_r14 + -0x1c) +
                                    -0x20), iVar4 == -1)) {
        return;
      }
      *(uint32_t *)(caller_r14 + -8) = **(uint32_t **)(caller_r14 + -0x14);
    } while (iVar4 == -1);
    do {
      *(uint32_t *)(caller_r14 + -0x20) = 0x44;
      psVar6 = (short *)(iVar4 * 0x44 + *(int *)(caller_r14 + -0x10));
      piVar7 = *(int **)(psVar6 + 0x14);
      sVar1 = *psVar6;
      iVar2 = (int)sVar1;
      iVar5 = allocate_heap_block_1000e82c(piVar7,*(int **)(caller_r14 + -0x14),*(uint *)(psVar6 + 0x12),
                           *(int *)(caller_r14 + -0xc));
      if (iVar5 != 1) break;
      remove_task_from_timeout_queue_1001166c((short)iVar4);
      if (iVar2 == -1) {
        iVar5 = **(int **)(caller_r14 + -0x18);
        iVar3 = *(int *)(caller_r14 + -0x1c);
        iVar8 = -0x1e;
      }
      else {
        iVar8 = 2;
        iVar5 = iVar2 * *(int *)(caller_r14 + -0x20);
        iVar3 = *(int *)(caller_r14 + -0x10);
      }
      *(uint16_t *)(iVar8 + iVar5 + iVar3) = 0xffff;
      *(short *)(**(int **)(caller_r14 + -0x18) + *(int *)(caller_r14 + -0x1c) + -0x20) = sVar1;
      if ((*(byte *)(psVar6 + 0xf) & 8) == 0) {
        *(uint8_t *)(psVar6 + 0xf) = 2;
        ready_list_insert((short)iVar4);
      }
      else {
        *(uint8_t *)(psVar6 + 0xf) = 8;
      }
      if (*piVar7 == *(int *)(caller_r14 + -0x14)) {
        *(uint32_t *)(caller_r14 + -8) =
             *(uint32_t *)(**(int **)(caller_r14 + -0x18) + *(int *)(caller_r14 + -0x1c) + -0x1c);
        break;
      }
      iVar4 = iVar2;
    } while (iVar2 != -1);
  } while( true );
}
