/* @k10d mbr_sector_has_signature @ 0x1047f494
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t mbr_sector_has_signature(int *buffer_ptr)

{
  uint32_t match;
  int buf;

  buf = *buffer_ptr;
  match = 0;
  if ((*(char *)(buf + 0x1fe) == DAT_105aaf38/*ROM*/) &&
      (*(char *)(buf + 0x1ff) == DAT_105aaf39/*ROM*/)) {
    match = 1;
  }
  return match;
}
