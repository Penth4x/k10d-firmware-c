/* @k10d cpucom_dispatch_cmd_byte @ 0x10461c2a
 * name: verified (ROM-verified: matches cmd byte against 9-entry ROM table 0x105a71f8, clears +0x50/+0x51, notifies listener, signals +0x34 bit 0x2)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Matches command byte param_2 against the 9-entry ROM table at 0x105a71f8
 *   (0x70,0x71,0x72,0x76,0x78,0x79,0x7a,0x7e,0x7f). Based on match index:
 *   - Index 4: clears busy flag +0x50
 *   - Index 5-8: notifies listener at +0x1c and clears flag +0x51
 *   Signals event flag bit 0x2 at +0x34. Returns match index (or 9 if no match).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

char cpucom_dispatch_cmd_byte(int param_1,char param_2)

{
  char cVar1;
  int iVar2;
  char cVar3;
  uint32_t ev;
  
  cVar1 = '\0';
  iVar2 = 0;
  do {
    cVar3 = cVar1;
    if (param_2 == *(char *)(iVar2 + 0x105a71f8/*ROM*/)) break;
    iVar2 = iVar2 + 2;
    cVar1 = cVar1 + '\x01';
    cVar3 = '\t';
  } while (iVar2 < 0x12);
  switch(cVar3) {
  default:
    goto LAB_10461cce;
  case '\x04':
    /* Index 4 (cmd 0x78): clear busy flag +0x50 */
    cpucom_set_busy_flag(param_1, 0);
    ev = 0x01040011;
    break;
  case '\x05':
    /* Index 5 (cmd 0x79): notify listener, clear flag +0x51 */
    invoke_listener_slot_two(cpucom_get_lock_obj(param_1), 0x01040012, 0);
    cpucom_set_flag(param_1, 0);
    goto LAB_10461cce;
  case '\x06':
    /* Index 6 (cmd 0x7a): notify listener, clear flag +0x51 */
    invoke_listener_slot_two(cpucom_get_lock_obj(param_1), 0x01040013, 0);
    cpucom_set_flag(param_1, 0);
    goto LAB_10461cce;
  case '\a':
    /* Index 7 (cmd 0x7e): notify listener */
    ev = 0x01040014;
    break;
  case '\b':
    /* Index 8 (cmd 0x7f): notify listener */
    ev = 0x01040015;
    break;
  }
  invoke_listener_slot_two(cpucom_get_lock_obj(param_1), ev, 0);
 LAB_10461cce:
  /* Signal event flag bit 0x2 at +0x34 */
  set_flg_obj(cpucom_get_event_flg(param_1), 0x2);
  return cVar3;
}
