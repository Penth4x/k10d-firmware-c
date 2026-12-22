/* @k10d get_or_create_singleton_object_1036db70 @ 0x1036db70
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 023_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* Lazily construct the AE settings manager singleton (cls_10557ecc) at 0x80018330
 * on first call, register it in the global object list, and return its address. */
uint32_t get_or_create_singleton_object_1036db70(void)
{
  if (_DAT_800185e8 == 0) {
    _DAT_800185e8 = 1;
    cls_10557ecc_new((cls_10557ecc *)0x80018330);
    prepend_to_singly_linked_list((void *)0x80004458);
  }
  return 0x80018330;
}
