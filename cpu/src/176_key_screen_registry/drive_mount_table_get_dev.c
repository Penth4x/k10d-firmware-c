/* @k10d drive_mount_table_get_dev @ 0x10482026
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* key_out is the caller's r5, forwarded to drive_mount_table_find_slot (qemu FRN_ARITY: arity 2). */
uint32_t drive_mount_table_get_dev(void *reg, uint8_t *key_out)
{
  int idx;
  uint32_t result;

  idx = drive_mount_table_find_slot(reg, key_out);
  if (idx < 0) {
    /* fallback: read the default entry stored at registry+0x10 */
    result = *(uint32_t *)((int)reg + 0x10);
  }
  else {
    /* table_base at registry+0xc; each entry is 8 bytes wide */
    uint32_t table_base = *(uint32_t *)((int)reg + 0xc);
    result = *(uint32_t *)(table_base + idx * 8);
  }
  return result;
}
