/* @k10d send_two_channel_block @ 0x1053e2b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 154 bytes)
 * unit: 294_runtime_lib_fatfs_lens_update (address-natural: after write_via_virtual_interface 0x1053e24c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t send_two_channel_block(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x70);
  while( true ) {
    iVar2 = (((vtbl_entry*)(param_1))[11].fn)(*(uint32_t *)(param_1 + 0x60),param_2,1,iVar1 + 4);
    if (iVar2 != 0) {
      if (iVar2 == -1000) {
        *(ushort *)(*(int *)(param_1 + 100) + 0xe) = *(ushort *)(*(int *)(param_1 + 100) + 0xe) | 1;
        return 0xfffffffa;
      }
      return 0xfffffffb;
    }
    iVar2 = (((vtbl_entry*)(param_1))[11].fn)(*(uint32_t *)(param_1 + 0x60),param_3,1,iVar1 + 4);
    if (iVar2 != 0) break;
    param_2 = param_2 + 1;
    param_4 = param_4 + -1;
    param_3 = param_3 + 1;
    if (param_4 == 0) {
      return 0;
    }
  }
  if (iVar2 == -1000) {
    *(ushort *)(*(int *)(param_1 + 100) + 0xe) = *(ushort *)(*(int *)(param_1 + 100) + 0xe) | 1;
    return 0xfffffffa;
  }
  return 0xfffffffb;
}
