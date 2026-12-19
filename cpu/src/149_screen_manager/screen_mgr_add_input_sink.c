/* @k10d screen_mgr_add_input_sink @ 0x1046b704
 * name: verified (structural evidence: decomp; one caller (app object graph init 0x104331b2))
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   Registers an input sink in the first free slot of screen manager +0x58..+0x64.
 * summary:
 *   VERIFIED: decomp; one caller (app object graph init 0x104331b2)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

uint32_t screen_mgr_add_input_sink(void *raw_self, uint32_t arg2)
{
  ScreenManager *self = (ScreenManager *)(void *)raw_self;
  int slot;

  for (slot = 0; slot < 4; slot++) {
    if (self->input_sinks[slot] == (int *)0) {
      self->input_sinks[slot] = (int *)arg2;
      return 1;
    }
  }
  return 0;
}
