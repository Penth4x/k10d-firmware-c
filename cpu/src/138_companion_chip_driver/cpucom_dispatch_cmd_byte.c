/* @k10d cpucom_dispatch_cmd_byte @ 0x10461c2a
 * name: verified (ROM-verified: matches cmd byte against 9-entry ROM table 0x105a71f8, clears +0x50/+0x51, notifies listener, signals +0x34 bit 0x2)
 * unit: 138_companion_chip_driver (CPUCOM Service/Memory/EEPROM & Control Command Channel)
 * purpose:
 *   Matches command byte arg2 against the 9-entry ROM table at 0x105a71f8
 *   (0x70,0x71,0x72,0x76,0x78,0x79,0x7a,0x7e,0x7f). Based on match index:
 *   - Index 4: clears busy flag +0x50
 *   - Index 5-8: notifies listener at +0x1c and clears flag +0x51
 *   Signals event flag bit 0x2 at +0x34. Returns match index (or 9 if no match).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

char cpucom_dispatch_cmd_byte(int raw_self,char arg2)

{
  CpucomSvcChannel *self = (CpucomSvcChannel *)(void *)raw_self;
  char ch1;
  int val2;
  char ch3;
  uint32_t ev;
  
  ch1 = '\0';
  val2 = 0;
  do {
    ch3 = ch1;
    if (arg2 == *(char *)(val2 + 0x105a71f8/*ROM*/)) break;
    val2 = val2 + 2;
    ch1 = ch1 + '\x01';
    ch3 = '\t';
  } while (val2 < 0x12);
  switch(ch3) {
  default:
    goto LAB_10461cce;
  case '\x04':
    /* Index 4 (cmd 0x78): clear busy flag +0x50 */
    self->busy_flag = 0;
    ev = 0x01040011;
    break;
  case '\x05':
    /* Index 5 (cmd 0x79): notify listener, clear flag +0x51 */
    invoke_listener_slot_two(self->lock_obj, 0x01040012, 0);
    self->flag = 0;
    goto LAB_10461cce;
  case '\x06':
    /* Index 6 (cmd 0x7a): notify listener, clear flag +0x51 */
    invoke_listener_slot_two(self->lock_obj, 0x01040013, 0);
    self->flag = 0;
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
  invoke_listener_slot_two(self->lock_obj, ev, 0);
 LAB_10461cce:
  /* Signal event flag bit 0x2 at +0x34 */
  set_flg_obj(self->event_flg, 0x2);
  return ch3;
}
