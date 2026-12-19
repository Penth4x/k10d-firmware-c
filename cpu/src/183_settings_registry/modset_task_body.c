/* @k10d modset_task_body @ 0x104873c6
 * name: verified (structural evidence: emulator: task 36 parked at 0x104873f0; nothing posts its flag)
 * unit: 183_settings_registry (unit names are model-proposed)
 * purpose:
 *   MODSET parser task body (task 36, live and parked waiting on taskobj+0x19): on wake,
 *   runs the service-op dispatch over the flag array at taskobj+0x6d, sets taskobj+0x21
 *   with the result.
 * summary:
 *   VERIFIED: emulator: task 36 parked at 0x104873f0; nothing posts its flag
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "modset_parser.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void modset_task_body(int *raw_self, uint32_t task_id, uint32_t event_type, uint32_t event_data)
{
  ModsetParser *self = (ModsetParser *)(void *)raw_self;
  int dispatch_result;
  uint wake_mask;

  wake_mask = 0;
  do {
    do {
      eventflag_wai_flg(self->wake_flg, 1, &wake_mask, _DAT_105a2af0/*ROM*/);
      eventflag_clr_flg(self->wake_flg, wake_mask);
    } while ((wake_mask & 1) == 0);

    dispatch_result = service_op_dispatch((int *)raw_self, (char *)self->token_flags,
                                          (void *)(uint32_t)event_type, (void *)(uint32_t)event_data);
    self->next_screen = dispatch_result;
    self->done_flag = 1;
  } while( true );
}
