/* @k10d fat_codec_new @ 0x1047f0fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fat_codec_new(int ptr)

{
  if (ptr == 0) {
    heap_alloc((void *)1);
  }
  return;
}
