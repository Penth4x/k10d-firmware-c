/* @k10d get_or_create_singleton_object_10443050 @ 0x10443050
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* Get-or-create the companion SPI driver singleton: on first call, set the
 * initialised flag, construct the driver object at 0x8001ef6c, and link its
 * node (0x8000fd6c) onto the global singly-linked list.  Always returns the
 * driver object address. */
void * get_or_create_singleton_object_10443050(void)

{
  if (_DAT_8001ef70/*SDRAM*/ == 0) {
    _DAT_8001ef70/*SDRAM*/ = 1;
    cls_105a0e78_new((cls_105a0e78 *)0x8001ef6c/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x8000fd6c/*SDRAM*/);
  }
  return (void *)0x8001ef6c/*SDRAM*/;
}
