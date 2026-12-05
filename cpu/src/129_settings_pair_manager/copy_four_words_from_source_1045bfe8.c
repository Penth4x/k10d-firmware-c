/* @k10d copy_four_words_from_source_1045bfe8 @ 0x1045bfe8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_four_words_from_source_1045bfe8(uint32_t *dest, uint32_t *src)
{
  int idx;
  int iVar2;
  
  iVar2 = 8;
  do {
    idx = iVar2 + -4;
    *(uint32_t *)(idx + (int)dest) = *(uint32_t *)((int)src + iVar2 + 4);
    iVar2 = idx;
  } while (idx != 0);
  return;
}
