/* @k10d key_event_decoder_copy_record @ 0x104969fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 74 bytes)
 * unit: 200_menu_event_router (address-natural: after key_event_decoder_delete 0x104969b8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void key_event_decoder_copy_record(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 8) = *(uint8_t *)(iVar1 + param_2 + 4);
  } while (iVar1 != 0);
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x17) = *(uint8_t *)(iVar1 + param_2 + 0x13);
  } while (iVar1 != 0);
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x26) = *(uint8_t *)(iVar1 + param_2 + 0x22);
  } while (iVar1 != 0);
  iVar1 = 0xf;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x35) = *(uint8_t *)(iVar1 + param_2 + 0x31);
  } while (iVar1 != 0);
  return;
}
