/* @k10d gpio_input_item_2b @ 0x1046be2c
 * name: verified (structural evidence: decomp test_flag_clear(screen mgr +0x68); flag object resolved at runtime: reg 0x50000107 mask 0x20)
 * unit: 149_screen_manager (unit names are model-proposed)
 * purpose:
 *   True when main-CPU input GPIO 0x50000107 bit 0x20 reads 0 (reported as status item
 *   0x2b).
 * summary:
 *   VERIFIED: decomp test_flag_clear(screen mgr +0x68); flag object resolved at runtime:
 *   reg 0x50000107 mask 0x20
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "screen_manager.h"

uint gpio_input_item_2b(int raw_self)
{
  ScreenManager *self = (ScreenManager *)(void *)raw_self;
  bool bval1;

  bval1 = test_flag_clear(self->refs[0]);
  return (uint)bval1;
}
