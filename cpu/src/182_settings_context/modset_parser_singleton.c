/* @k10d modset_parser_singleton @ 0x10487298
 * name: verified (ROM-verified: MODSET.TXT Parser singleton getter)
 * unit: 182_settings_context
 * purpose:
 *   Lazily initializes a singleton MODSET.TXT Parser object at MODSET_SINGLETON_ADDR using a flag.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "modset_parser.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t modset_parser_singleton(void)

{
  if (_DAT_80048b10/*SDRAM*/ == 0) {
    _DAT_80048b10/*SDRAM*/ = 1;
    modset_parser_new((uint32_t *)MODSET_SINGLETON_ADDR);
    prepend_to_singly_linked_list((uint32_t *)MODSET_ATEXIT_NODE_ADDR);
  }
  return MODSET_SINGLETON_ADDR;
}
