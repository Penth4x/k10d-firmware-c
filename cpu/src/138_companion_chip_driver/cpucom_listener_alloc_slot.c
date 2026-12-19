/* @k10d cpucom_listener_alloc_slot @ 0x10461bde
 * name: verified (ROM-verified: registers listener in void *listeners[9][4] at +0x54)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Registers a listener in the first free slot of the listeners[9][4] array at offset +0x54.
 *   param_2 is the channel index (must be < 9), param_3 is the listener pointer to store.
 *   Returns 1 on success, 0 if no free slot or invalid channel.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_listener_alloc_slot(void *param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_2 < 9) {
    /* listeners[9][4] at +0x54: each channel has 4 slots (16 bytes) */
    iVar2 = 0;
    iVar3 = param_2 * 0x10;
    iVar1 = iVar3;
    do {
      if (*(int *)((int)param_1 + iVar1 + 0x54) == 0) {
        *(uint32_t *)((int)param_1 + iVar2 * 4 + iVar3 + 0x54) = param_3;
        return 1;
      }
      iVar1 = iVar1 + 4;
      iVar2 = iVar2 + 1;
    } while (iVar1 < iVar3 + 0x10);
  }
  return 0;
}
