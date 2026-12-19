/* @k10d lens_eeprom_write_enable @ 0x000f2978
 * name: verified (ROM-verified: DI, select 0xC0, P0.3 low, SPI WREN 0x06)
 * purpose:
 *   Issues a write-enable (WREN) command to the lens EEPROM: disables interrupts, selects
 *   EEPROM mode (0xC0), pulls P0.3 low, sends SPI WREN opcode 0x06, and restores interrupt
 *   state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void lens_eeprom_write_enable(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined4 uStack_10;
  uStack_10 = companion_read_ps();
  __DI();
  uVar2 = IO8(0x420);
  lens_eeprom_select_mode(0xc0);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  wait_and_write_byte_000e0fec(6);
  configure_two_parameter_state(1,0);
  IO8(0x420) = uVar2;
  companion_write_ps(uStack_10);
}

