/* @k10d ui_screen_mgr_dispatch @ 0x10492a3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ui_screen_mgr_dispatch(void)

{
  int *piVar1;
  
  piVar1 = (int *)ui_event_task_get_instance();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  return;
}
