/* @k10d read_byte_at_offset_9_10494778 @ 0x10494778
 * name: recovered by hand (uncatalogued leaf; stock: ldi:8 #9,r13 / ret:d / ldub @(r13,r4),r4)
 * unit: 199_settings_menu_manager (address-natural: between set_flag_if_callee_nonzero 0x1049475a
 *       and call_virtual_slot_if_flag_set_1049477e)
 * purpose:
 *   Returns the byte at offset 9 of the object (the flag set_flag_if_callee_nonzero sets and
 *   call_virtual_slot_if_flag_set_1049477e clears). Reached only through vtables: it was the
 *   most-called stock function left in the candidate's boot (854 of 1910 stock-code calls).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t read_byte_at_offset_9_10494778(int param_1)

{
  return *(uint8_t *)(param_1 + 9);
}
