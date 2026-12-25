/* @k10d init_state_and_notify_zero @ 0x1036b382
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 018_settings_block_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
#include "imaging_ctx_ops.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_state_and_notify_zero(void)

{
  uint32_t *singleton_obj;

  if (_DAT_8000439c/*SDRAM*/ == 0) {
    singleton_obj = (uint32_t *)imaging_ctx_get_or_create_singleton();
    _DAT_8000439c/*SDRAM*/ = singleton_obj[1]; /* word at offset 4 of the singleton */
  }
  if (iRam80018088 == 0) {
    rtos_event_flag_create_auto((RtosEventFlag *)(void *)((void *)0x80018088/*SDRAM*/), 0);
  }
  copy_word_from_struct_at_offset_0x14((void *)0x800158d4/*SDRAM*/, 0);
  return;
}
