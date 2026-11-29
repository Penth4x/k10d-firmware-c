/* @k10d get_timeout_queue_entry @ 0x10010498
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Retrieves a timeout queue entry by index, returning its value and associated data.
 * summary:
 *   Validates the index param_1 against the bounds stored in DAT_10011d48. If valid, it
 *   reads a short value from an array at DAT_10011d14. If the value is -2, it returns an
 *   error code (0xffffffd6). If the value is -1, it is treated as 0. The function writes
 *   the value to *param_2 and a 16-bit data field to *(param_2 + 2), returning 0 on
 *   success. The module context suggests this is part of the RTOS kernel's timeout queue
 *   management.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t get_timeout_queue_entry(int index, short *out_entry)
{
  int slot_offset;
  short status;
  uint32_t result;

  if ((index < 1) || (DAT_10011d48/*ROM*/ < index)) {
    result = E_ID;
  }
  else {
    slot_offset = (short)index * 10;
    status = *(short *)(DAT_10011d14/*ROM*/ + slot_offset - 10);
    if (status == -2) {
      result = E_NOEXS;
    }
    else {
      if (status == -1) {
        status = 0;
      }
      *out_entry = status;
      *(uint *)(out_entry + 2) = (uint)*(ushort *)(DAT_10011d14/*ROM*/ + slot_offset - 4);
      result = 0;
    }
  }
  return result;
}
