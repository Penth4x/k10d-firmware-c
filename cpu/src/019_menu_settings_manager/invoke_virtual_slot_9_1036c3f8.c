/* @k10d invoke_virtual_slot_9_1036c3f8 @ 0x1036c3f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void invoke_virtual_slot_9_1036c3f8(void)

{
  vtbl_entry *vt = (vtbl_entry *)iRam80018060;
  vt[9].fn((int)&iRam80018060 + vt[9].adj);
}
