/* @k10d key_event_decoder_is_newly_pressed @ 0x10496aa2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "key_record.h"

bool key_event_decoder_is_newly_pressed(cls_105b5410 *param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  uint32_t uVar4;
  bool bVar5;
  
  if (param_2 == 0x1a) {
    iVar1 = status_item_asserted((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), iRam105b532c);
    iVar3 = iRam80010534;
    if (iVar1 == 0) {
      return false;
    }
    if (iRam80010534 == 0) {
      return false;
    }
    iRam80010534 = 0;
    uVar2 = get_or_init_sram_block_105342fe();
    uVar4 = 0x1a;
  }
  else {
    if (param_2 == 0x1e) {
      iVar3 = status_item_asserted((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), iRam105b533c);
      if (iVar3 == 0) {
        return false;
      }
      if (iRam80010538 == 0) {
        return false;
      }
      bVar5 = iRam80010538 != 0xffff;
      iRam80010538 = 0;
      return bVar5;
    }
    if (param_2 != 0xb) {
      bVar5 = status_item_newly_asserted((KeyRecord *)(uintptr_t)((cls_105a8a1c *)&param_1->field_0x4), *(uint32_t *)(param_2 * 4 + 0x105b52c4/*ROM*/));
      return bVar5;
    }
    iVar1 = status_item_asserted((KeyRecord *)(uintptr_t)(&param_1->sub_105a8a1c), iRam105b52f0);
    iVar3 = iRam80010544;
    if (iVar1 == 0) {
      return false;
    }
    if (iRam80010544 == 0) {
      return false;
    }
    iRam80010544 = 0;
    uVar2 = get_or_init_sram_block_105342fe();
    uVar4 = 0xb;
  }
  write_field_by_id((uint32_t *)(uVar2),(int)(uVar4),(uint32_t)(1));
  return iVar3 != 0xffff;
}
