/* @k10d poll_until_flag_clears @ 0x103696a8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0x2be and repeatedly calls a helper until a condition at offset
 *   0x2c2 clears or the flag is reset.
 * summary:
 *   The function sets byte 0x2be of the object to 1. If byte 0x2c0 is initially zero, it
 *   enters a loop calling check_and_invoke_virtual_slot while byte 0x2be is non-zero, the
 *   helper returns non-zero, and byte 0x2c2 is zero. If byte 0x2c0 is non-zero, it calls
 *   the helper once and clears byte 0x2c0. Returns the last return value from the helper.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int poll_until_flag_clears(cls_10557b38 *obj, uint32_t sub_id)

{
  char flag_byte;
  int slot_result;

  /* byte store to 0x2be; cast form kept so fcc does not forward the constant
     into the subsequent byte loads (preserves all 4 ldub) */
  *(uint8_t *)((int)obj + 0x2be) = 1;
  slot_result = 0;
  if (*(char *)((int)obj + 0x2c0) == '\0') {
    flag_byte = *(char *)((int)obj + 0x2be);
    while (((flag_byte != '\0' &&
            (slot_result = check_and_invoke_virtual_slot(obj, sub_id), slot_result != 0)) &&
           (*(char *)((int)obj + 0x2c2) == '\0'))) {
      flag_byte = *(char *)((int)obj + 0x2be);
    }
  }
  else {
    slot_result = check_and_invoke_virtual_slot(obj, sub_id);
    *(uint8_t *)((int)obj + 0x2c0) = 0;
  }
  return slot_result;
}
