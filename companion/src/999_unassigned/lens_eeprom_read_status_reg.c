/* @k10d lens_eeprom_read_status_reg @ 0x000f293a
 * name: verified (ROM-verified: DI, select 0xC0, P0.3 low, SPI RDSR 0x05, P0.3 high, clock 0xFF)
 * purpose:
 *   Reads the lens EEPROM status register (RDSR): disables interrupts, selects EEPROM mode
 *   (0xC0), pulls P0.3 low, sends SPI RDSR opcode 0x05, releases P0.3, clocks out data with
 *   0xFF, and restores interrupt state. Returns the status byte.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t lens_eeprom_read_status_reg(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  undefined4 uStack_18;
  uStack_18 = companion_read_ps();
  __DI();
  uVar2 = IO8(0x420);
  lens_eeprom_select_mode(0xc0);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  wait_and_write_byte_000e0fec(5);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 8;
  uVar3 = wait_and_write_byte_000e0fec(0xff);
  configure_two_parameter_state(1,0);
  IO8(0x420) = uVar2;
  companion_write_ps(uStack_18);
  return uVar3;
}

