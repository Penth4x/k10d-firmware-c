/* @k10d write_four_bytes_to_rodata @ 0x1051a31a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"

void write_four_bytes_to_rodata(uint32_t param_1,int param_2)

{
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),(void *)0x105d6480/*ROM*/,4);
  return;
}
