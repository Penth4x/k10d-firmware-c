/* @k10d modset_parser_on_event @ 0x104872ca
 * name: verified (ROM-verified: MODSET.TXT Parser vtable slot 2 — event handler)
 * unit: 182_settings_context
 * purpose:
 *   Virtual method (slot 2) for class cls_105b2fd8 (MODSET.TXT Parser).
 *   arg2==2 checks done_flag +0x6c -> returns next_screen +0x84; arg2==1 sets exit_flag +0x31=1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "modset_parser.h"

int modset_parser_on_event(int raw_self,int arg2)

{
  ModsetParser *self = (ModsetParser *)(void *)raw_self;

  if (arg2 == 2) {
    if (self->done_flag != '\0') {
      raw_self = self->next_screen;
    }
  }
  else if (arg2 == 1) {
    self->exit_flag = 1;
  }
  return raw_self;
}
