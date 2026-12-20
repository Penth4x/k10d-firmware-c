/* @k10d key_event_decoder_is_changed_and_pressed @ 0x104971d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "key_record.h"

uint32_t key_event_decoder_is_changed_and_pressed(int param_1,int param_2)

{
  bool bVar2;
  int iVar1;
  uint32_t uVar3;
  
  bVar2 = status_item_changed((KeyRecord *)(uintptr_t)((cls_105a8a1c *)(param_1 + 4)), param_2);
  uVar3 = 0;
  if ((bVar2) && (iVar1 = status_item_asserted((KeyRecord *)(uintptr_t)((cls_105a8a1c *)(param_1 + 4)), param_2), iVar1 != 0)) {
    uVar3 = 1;
  }
  return uVar3;
}
