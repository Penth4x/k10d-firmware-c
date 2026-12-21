/* @k10d set_status_flag_by_code @ 0x10507458
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Maps a numeric code to a specific bit in a status word within a sub-object array and
 *   sets it.
 * summary:
 *   The function first calls dispatch_mode_update_request_10507fb0 to determine an index or
 *   validity. It then calculates a pointer to a sub-object (stride 0x34) based on a count
 *   at offset 0x8c. Depending on the value of param_2 (e.g., 0x10000, 0x10002, 0x10008,
 *   0x42000), it sets a specific bit (1, 2, 4, 8, 0x10, 0x20, 0x40) in the word at offset
 *   0x30 of that sub-object. Finally, it calls set_flg_obj on a flag object at offset
 *   0x328.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
uint32_t set_status_flag_by_code(cls_105d51fc *param_1,int param_2,int *param_3)

{
  uint32_t *status;
  uint32_t bit;
  int iVar3;

  iVar3 = dispatch_mode_update_request_10507fb0((int)(param_1),(int *)(param_3));
  status = (uint32_t *)0x0;
  if ((int)param_1->field_0x8c < 2) {
    status = &param_1->field_0x24 + param_1->field_0x8c * 0xd;
  }
  if ((iVar3 == 0) && (status != (uint32_t *)0x0)) {
    status[0xc] = 0;
  }
  /* stock: every case jumps into one shared tail with its own bit in r5 (set in the branch delay
     slot), whether or not the request succeeded; an unknown code returns without raising a flag */
  switch (param_2) {
  case 0x10000: bit = 0x01; break;
  case 0x10002: bit = 0x02; break;
  case 0x10003: bit = 0x04; break;
  case 0x42000: bit = 0x08; break;
  case 0x10036: bit = 0x10; break;
  case 0x1000f: bit = 0x20; break;
  case 0x10008: bit = 0x40; break;
  default: return 0;
  }
  if ((iVar3 != 0) && (status != (uint32_t *)0x0)) {
    status[0xc] |= bit;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)(&param_1->field_0x328), bit);
  return 0;
}
