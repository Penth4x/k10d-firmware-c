/* @k10d ui_screen_test_flag @ 0x10491ee8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool ui_screen_test_flag(int param_1,uint param_2)

{
  return (*(uint *)(param_1 + 8) & param_2) != 0;
}
