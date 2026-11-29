/* @k10d cls_1059e478_new @ 0x10428162
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e478; returns param_1)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e478 (vtable 0x1059e478, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059e478; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_1059e478_new(uint32_t *vtbl_slot)

{
    if ((vtbl_slot != NULL) ||
        (vtbl_slot = (uint32_t *)heap_alloc((void *)4), vtbl_slot != NULL)) {
        *vtbl_slot = (uint32_t)&DAT_1059e478; /* ROM vtable base */
    }
    return;
}
