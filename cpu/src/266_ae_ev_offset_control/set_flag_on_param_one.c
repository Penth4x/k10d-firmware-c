/* @k10d set_flag_on_param_one @ 0x105040d0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0x2c of the object pointed to by param_1 if param_2 matches one
 *   of three specific values.
 * summary:
 *   Checks if param_2 is 0x300001, 0x300002, or 0x400001. If so, it calls set_flg_obj on
 *   the memory location at param_1 + 0x2c. Returns 0 unconditionally. The specific meaning
 *   of the flag or the object structure is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
uint32_t set_flag_on_param_one(cls_105d4ed8 *param_1,int param_2)
{
  uint32_t bit;

  if (param_2 == 0x300001) bit = 1;
  else if (param_2 == 0x300002) bit = 2;
  else if (param_2 == 0x400001) bit = 4;
  else return 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x2c), bit);
  return 0;
}
