/* @k10d get_task_status_info @ 0x10010504
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_task_status_info(int task_id, ushort *status_out)
{
  short next_id;
  int cur_id;
  int prio_sum;
  int entry_off;
  uint32_t ret_code;
  ushort status_val;

  if (task_id == 0) {
    if (check_kernel_flag_bit5() != 0) {
      return E_ID;
    }
    task_id = (int)_DAT_6a003758;
  }
  else if (task_id < 0 || DAT_10011d4a/*ROM*/ < task_id) {
    return E_ID;
  }

  entry_off = (short)task_id * 0x44;

  if (*(short *)(entry_off + 0x6a001be8) == -2) {
    ret_code = E_NOEXS;
  }
  else {
    if (task_id == _DAT_6a003758) {
      status_val = 1;
    }
    else {
      status_val = (ushort)*(byte *)(entry_off + 0x6a001c06);
    }
    *status_out = status_val;
    status_out[1] = *(ushort *)(entry_off + 0x6a001c00);
    status_out[2] = *(ushort *)(entry_off + 0x6a001c04);
    status_val = (*(code *)0x100119d4/*ROM*/)(*(uint8_t *)(entry_off + 0x6a001c07));
    status_out[3] = status_val;
    status_out[4] = *(ushort *)(entry_off + 0x6a001c08);

    if ((*status_out & 4) != 0) {
      if (*(int *)(entry_off + 0x6a001c1c) == -1) {
        status_out[6] = 0xffff;
        status_out[7] = 0xffff;
      }
      else {
        prio_sum = 0;
        next_id = _DAT_6a0036c4;
        while (cur_id = (int)next_id, cur_id != task_id) {
          prio_sum += *(int *)(cur_id * 0x44 + 0x6a001c1c);
          next_id = *(short *)(cur_id * 0x44 + 0x6a001bec);
        }
        *(int *)(status_out + 6) = *(int *)(cur_id * 0x44 + 0x6a001c1c) + prio_sum;
      }
    }

    *(int *)(status_out + 8) = (int)*(short *)(entry_off + 0x6a001c14);
    prio_sum = (int)*(short *)(entry_off + 0x6a001c16);
    if (prio_sum < 0) {
      prio_sum = 0;
    }
    *(int *)(status_out + 10) = prio_sum;
    *(int *)(status_out + 0xc) = (int)*(short *)(entry_off + 0x6a001c18);
    get_task_state_or_current(task_id, (uint32_t *)(status_out + 0xe));
    *(uint32_t *)(status_out + 0x10) = *(uint32_t *)(entry_off + 0x6a001bf8);
    ret_code = 0;
  }
  return ret_code;
}
