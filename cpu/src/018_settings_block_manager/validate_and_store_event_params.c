/* @k10d validate_and_store_event_params @ 0x1036b3cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 018_settings_block_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
uint32_t validate_and_store_event_params(cls_10599c24 *event_rec, int event_id, int sub_id)
{
  uint32_t n;
  int ok;

  event_rec->field_0x4 = event_id;
  event_rec->field_0x8 = sub_id;
  n = event_id - 0xc0001U;
  if (0x16 < n) {
    return 0;
  }
  /* stock: jump table 0x10557cf8; event 0xc0001+n raises bit n in the event flag at 0x80018088 when
     sub_id is one it accepts (table from scripts/sim_case_table.py) */
  switch (event_id) {
  case 0xc0006:
  case 0xc0009:
    ok = 1;
    break;
  case 0xc000d: case 0xc000e: case 0xc000f: case 0xc0010:
    ok = ((uint)sub_id <= 3) || (sub_id == 11);
    break;
  case 0xc0014: case 0xc0016:
    ok = ((uint)sub_id <= 5) || (sub_id == 10);
    break;
  default:
    ok = ((uint)sub_id <= 3);
    break;
  }
  if (ok) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)0x80018088/*SDRAM*/), 1u << n);
  }
  return 0;
}
