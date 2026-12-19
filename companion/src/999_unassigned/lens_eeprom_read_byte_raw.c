/* @k10d lens_eeprom_read_byte_raw @ 0x000f273a
 * name: verified (ROM-verified: DI, select 0xC0, P0.3 low, SPI READ 0x03 + addr, P0.3 high, clock 0x00)
 * purpose:
 *   Raw lens EEPROM read: disables interrupts, selects EEPROM mode (0xC0), pulls P0.3 low,
 *   sends SPI READ opcode 0x03 + 16-bit address, releases P0.3, clocks out data with 0x00,
 *   and restores interrupt state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t lens_eeprom_read_byte_raw(uint16_t param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined4 uVar3;
  undefined4 uStack_20;
  uStack_20 = companion_read_ps();
  __DI();
  uVar2 = IO8(0x420);
  lens_eeprom_select_mode(0xc0);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  lens_eeprom_send_opcode_and_addr(3, param_1);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 8;
  uVar3 = wait_and_write_byte_000f2912(0);
  configure_two_parameter_state(1,1);
  IO8(0x420) = uVar2;
  companion_write_ps(uStack_20);
  return uVar3;
}

