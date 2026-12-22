/* @k10d get_or_init_singleton_1036e58a @ 0x1036e58a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_init_singleton_1036e58a(void)

{
  /* Lazy singleton: if the init flag at 0x800186b4 is clear, construct the
   * cls_10557f3c object at 0x800185ec and register it in the linked list
   * at 0x8000446c, then set the flag.  Always returns the object address. */
  if (_DAT_800186b4/*SDRAM*/ == 0) {
    _DAT_800186b4/*SDRAM*/ = 1;
    cls_10557f3c_new((cls_10557f3c *)0x800185ec/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000446c/*SDRAM*/);
  }
  return 0x800185ec/*SDRAM*/;
}
