/* @k10d lens_com_check_screen_get_instance @ 0x10486ff6
 * name: verified (ROM-verified: Lens Communication Check Screen singleton getter)
 * unit: 181_test_mode_init
 * purpose:
 *   Lazily initializes a singleton Lens Communication Check Screen object at 0x80048a18 using a flag at 0x80048a84.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t lens_com_check_screen_get_instance(void)

{
  if (_DAT_80048a84/*SDRAM*/ == 0) {
    _DAT_80048a84/*SDRAM*/ = 1;
    lens_com_check_screen_new((cls_105b2f68 *)0x80048a18/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)(0x80010324/*SDRAM*/));
  }
  return 0x80048a18/*SDRAM*/;
}
