/* @k10d modset_parse_and_post @ 0x104872ea
 * name: verified (ROM-verified: MODSET.TXT Parser vtable slot 3 — on_enter)
 * unit: 183_settings_registry
 * purpose:
 *   MODSET.TXT parse entry: reads and tokenises the card file into the flag array at
 *   taskobj+0x6d, then posts the task flag (taskobj+0x19) so the task body applies them.
 *   NEVER INVOKED on stock 1.31 (the trigger that would call this does not fire).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "modset_parser.h"

int modset_parse_and_post(uint32_t *raw_self)

{
  ModsetParser *self = (ModsetParser *)(void *)raw_self;
  int tokenise_result;

  enable_display_output(raw_self);
  self->next_screen = 0;
  tokenise_result = modset_tokenise(raw_self, self->token_flags);
  if (tokenise_result == 0) {
    raw_self = (uint32_t *)0x0;
  }
  else {
    self->done_flag = 0;
    self->exit_flag = 0;
    set_flg_obj(self->wake_flg, 0x1);
  }
  return (int)raw_self;
}
