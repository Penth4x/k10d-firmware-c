/* @k10d map_status_to_index_and_write @ 0x104a51ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void exif_mn_tag_filler_fill_contrast(int param_1,int param_2)

{
  char cVar1;
  uint8_t uVar2;
  int iVar3;
  uint16_t uVar4;
  
  cVar1 = settings_getter(*(int *)(param_1 + 0x44),0x50);
  uVar4 = 1;
  if (cVar1 == '\0') {
    iVar3 = 0x5a;
  }
  else {
    iVar3 = 0x57;
  }
  uVar2 = settings_getter(*(int *)(param_1 + 0x44),iVar3);
  switch(uVar2) {
  case 0:
    uVar4 = 5;
    break;
  case 1:
    uVar4 = 0;
    break;
  case 2:
    uVar4 = 3;
    break;
  case 3:
    uVar4 = 1;
    break;
  case 4:
    uVar4 = 4;
    break;
  case 5:
    uVar4 = 2;
    break;
  case 6:
    uVar4 = 6;
  default:
    break;
  }
  exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(param_2),0,uVar4);
  return;
}
