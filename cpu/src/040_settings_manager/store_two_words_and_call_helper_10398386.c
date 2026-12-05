/* @k10d store_two_words_and_call_helper_10398386 @ 0x10398386
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 040_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void store_two_words_and_call_helper_10398386(void *param_1,uint16_t param_2,uint16_t param_3)

{
  int *piVar1;
  uintptr_t sp;
  uint8_t *puVar2;
  uint8_t auStackY_14[8];   /* grown: written through an alias up to +8 */
  
  puVar2 = auStackY_14;
  *(uint16_t *)((int)param_1 + 0x5c) = param_2;
  *(uint16_t *)((int)param_1 + 0x5e) = param_3;
  classify_value_and_build_menu(param_1,*(int **)((int)param_1 + 0x38),(ushort *)((int)param_1 + 0x5c),3,1,'\0');
  piVar1 = *(int **)((int)param_1 + 0x3c);
  puVar2[3] = 0;
  puVar2[7] = 0;
  classify_value_and_build_menu(param_1,piVar1,(ushort *)((int)param_1 + 0x5e),4,puVar2[3],puVar2[7]);
  return;
}
