/* @k10d fw_ver_screen_get_instance @ 0x10486db8
 * name: verified (ROM-verified: Firmware Version Splash Screen singleton getter)
 * unit: 181_test_mode_init
 * purpose:
 *   Lazily initializes a singleton Firmware Version Splash Screen object at 0x800489b8 using a flag at 0x80048a14.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t fw_ver_screen_get_instance(void)

{
  if (iRam80048a14 == 0) {
    iRam80048a14 = 1;
    fw_ver_screen_new((cls_105b2f20 *)0x800489b8/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010310/*SDRAM*/);
  }
  return 0x800489b8/*SDRAM*/;
}
