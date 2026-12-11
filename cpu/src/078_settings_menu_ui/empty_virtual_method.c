/* @k10d empty_virtual_method @ 0x103d9b28
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 078_settings_menu_ui (unit names are model-proposed)
 * purpose:
 *   An empty function that immediately returns, likely a default virtual method
 *   implementation.
 * summary:
 *   The function contains no instructions other than a return statement. It is called as
 *   virtual method slots 8 and 9 of class cls_1059656c, suggesting it serves as a no-op
 *   default implementation for an interface or base class. No side effects or data
 *   manipulation occur.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t empty_virtual_method(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
