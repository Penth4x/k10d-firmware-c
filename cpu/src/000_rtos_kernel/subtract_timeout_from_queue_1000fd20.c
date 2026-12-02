/* @k10d subtract_timeout_from_queue @ 0x1000fd20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void subtract_timeout_from_queue(int param_1)

{
  int iVar1;
  short sVar2;
  int iVar3;
  short sVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = -1;
  sVar2 = _DAT_6a0036c4;
  do {
    iVar3 = (int)sVar2;
    if (iVar3 == -1) {
store_event_queue_entry:
      if (iVar3 == -1) {
        _DAT_6a0036c6 = _DAT_6a003758;
      }
      else {
        *(short *)(iVar3 * 0x44 + 0x6a001bee) = _DAT_6a003758;
      }
      if (iVar5 == -1) {
        _DAT_6a0036c4 = _DAT_6a003758;
      }
      else {
        *(short *)(iVar5 * 0x44 + 0x6a001bec) = _DAT_6a003758;
      }
      sVar4 = _DAT_6a003758;
      iVar3 = (int)_DAT_6a003758;
      *(short *)(_DAT_6a003758 * 0x44 + 0x6a001bec) = sVar2;
      *(short *)(iVar3 * 0x44 + 0x6a001bee) = (short)iVar5;
      *(int *)(sVar4 * 0x44 + 0x6a001c1c) = param_1;
      return;
    }
    iVar1 = iVar3 * 0x44;
    iVar6 = *(int *)(iVar1 + 0x6a001c1c);
    if (param_1 < iVar6) {
      iVar5 = (int)*(short *)(iVar1 + 0x6a001bee);
      *(int *)(iVar1 + 0x6a001c1c) = iVar6 - param_1;
      goto store_event_queue_entry;
    }
    sVar2 = *(short *)(iVar1 + 0x6a001bec);
    param_1 = param_1 - iVar6;
    iVar5 = iVar3;
  } while( true );
}
