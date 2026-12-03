/* @k10d get_entry_status_word @ 0x1000e924
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_entry_status_word(int entry_index, uint16_t *status_out)
{
  int entry_offset;
  uint32_t status_code;

  if (entry_index == 0) {
    if (check_kernel_flag_bit5() != 0) {
      return E_ID;
    }
    entry_index = (int)_DAT_6a003758;
  }
  else if ((entry_index < 0) || (DAT_10011d4a/*ROM*/ < entry_index)) {
    return E_ID;
  }

  entry_offset = (short)entry_index * 0x44;

  if (*(short *)(entry_offset + 0x6a001be8) == -2) {
    status_code = E_NOEXS;
  }
  else if (*(char *)(entry_offset + 0x6a001c06) == '\x10') {
    status_code = E_OBJ;
  }
  else {
    *status_out = *(uint16_t *)(entry_offset + 0x6a001c00);
    status_code = 0;
  }
  return status_code;
}
