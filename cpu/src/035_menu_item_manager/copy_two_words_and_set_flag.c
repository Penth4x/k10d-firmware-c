/* @k10d copy_two_words_and_set_flag @ 0x103739b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_two_words_and_set_flag(cls_105584bc *obj)

{
  *(uint16_t *)((int)obj + 0x30) = *(uint16_t *)(*(int *)((int)obj + 0x34) + 4);
  *(uint16_t *)((int)obj + 0x32) = *(uint16_t *)(*(int *)((int)obj + 0x34) + 6);
  *(uint8_t *)((int)obj + 0x1f) = 1;
  return;
}
