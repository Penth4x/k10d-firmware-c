/* @k10d modset_parser_delete @ 0x10487222
 * name: verified (ROM-verified: MODSET.TXT Parser destructor, vtable 0x105b2fd8)
 * unit: 182_settings_context
 * purpose:
 *   Deleting destructor of class cls_105b2fd8 (MODSET.TXT Parser).
 *   Resets the vtable, destroys members/base, frees the object when flags&1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "modset_parser.h"

void modset_parser_delete(cls_105b2fd8 *param_1, uint param_2)

{
  ModsetParser *self = (ModsetParser *)(void *)param_1;

  if (param_1 != (cls_105b2fd8 *)0x0) {
    self->vtable = MODSET_PARSER_VTABLE;
    self->task_vtable = MODSET_PARSER_TASK_VTABLE;
    self->iface_base.field_0x0 = MODSET_PARSER_IFACE_VTABLE;

    cls_105a2af8_delete((void *)self->wake_flg, 2);
    reset_vtable_and_free_if_flagged_10428182(&self->iface_base, 0);
    cls_105a2c1c_delete(self->task_base, 0);
    classic_menu_reg((uintptr_t)param_1, 0);

    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
}
