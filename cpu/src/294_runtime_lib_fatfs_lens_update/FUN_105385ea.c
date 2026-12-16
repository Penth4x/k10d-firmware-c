/* @k10d FUN_105385ea @ 0x105385ea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 328 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after allocate_and_link_event_node_105382e4 0x105382e4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x105386fa) overlaps instruction at (ram,0x105386f8)
    */

uint32_t FUN_105385ea(int param_1,int param_2,int *param_3,int *param_4)

{
  int iVar1;
  int r3_in = -2;
  uint32_t uVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 100);
  iVar1 = 0;
  if ((*(ushort *)(iVar3 + 0xe) & 0x100) == 0) {
    switch(param_2) {
    case 2:
    case 4:
    case 5:
    case 0x17:
      r3_in = 0;
      break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xe:
    case 0x11:
    case 0x12:
      r3_in = 2;
      break;
    case 0xc:
    case 0xd:
    case 0x10:
      r3_in = -1;
      break;
    case 0xf:
    case 0x13:
    case 0x14:
    case 0x16:
      r3_in = 1;
    default:
      break;
    }
    *param_4 = 0;
    if (r3_in == 0) {
      for (iVar1 = *(int *)(iVar3 + 4);
          (iVar1 != 0 && ((*(int *)(iVar1 + 8) != 0 || (*(int *)(iVar1 + 0xc) != param_1))));
          iVar1 = *(int *)(iVar1 + 4)) {
      }
    }
    else if (param_2 == 0x16) {
      for (iVar1 = *(int *)(iVar3 + 4);
          (iVar1 != 0 &&
          ((((*(int *)(iVar1 + 8) != r3_in || (*(int *)(iVar1 + 0xc) != param_1)) ||
            (*(int *)(iVar1 + 0x10) != *param_3)) ||
           ((*(int *)(iVar1 + 0x14) != param_3[1] || (*(short *)(iVar1 + 0x2a) == 0))))));
          iVar1 = *(int *)(iVar1 + 4)) {
      }
    }
    else if ((r3_in == 2) || (r3_in == 1)) {
      for (iVar1 = *(int *)(iVar3 + 4);
          (iVar1 != 0 &&
          ((((*(int *)(iVar1 + 8) != r3_in || (*(int *)(iVar1 + 0xc) != param_1)) ||
            (*(int *)(iVar1 + 0x10) != *param_3)) ||
           ((*(int *)(iVar1 + 0x14) != param_3[1] || (*(short *)(iVar1 + 0x2a) != 0))))));
          iVar1 = *(int *)(iVar1 + 4)) {
      }
    }
    else if (r3_in == -1) {
      for (iVar1 = *(int *)(iVar3 + 4);
          (iVar1 != 0 &&
          (((*(int *)(iVar1 + 8) != 2 && (*(int *)(iVar1 + 8) != 1)) ||
           ((*(int *)(iVar1 + 0xc) != param_1 ||
            ((*(int *)(iVar1 + 0x10) != *param_3 || (*(int *)(iVar1 + 0x14) != param_3[1]))))))));
          iVar1 = *(int *)(iVar1 + 4)) {
      }
    }
    if (iVar1 == 0) {
      uVar2 = 0xfffffffe;
    }
    else {
      *param_4 = iVar1;
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0xfffffff0;
  }
  return uVar2;
}
