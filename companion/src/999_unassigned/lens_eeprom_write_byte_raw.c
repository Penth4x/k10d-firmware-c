/* @k10d lens_eeprom_write_byte_raw @ 0x000f27be
 * name: verified (ROM-verified: DI, WREN 0x06, select 0xC0, P0.3 low, SPI WRITE 0x02 + addr + data)
 * purpose:
 *   Raw lens EEPROM write: disables interrupts, issues WREN (write enable), selects EEPROM
 *   mode (0xC0), pulls P0.3 low, sends SPI WRITE opcode 0x02 + 16-bit address + data byte,
 *   and restores interrupt state. Returns 1 on success.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t lens_eeprom_write_byte_raw(uint32_t param_1,uint32_t param_2)

{
  byte bVar1;
  undefined1 uVar2;
  undefined4 uStack_1c;
  uStack_1c = companion_read_ps();
  __DI();
  uVar2 = IO8(0x420);
  lens_eeprom_write_enable();
  lens_eeprom_select_mode(0xc0);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  lens_eeprom_send_opcode_and_addr(2,param_1);
  wait_and_write_byte_000f2912(param_2);
  configure_two_parameter_state(1,0);
  IO8(0x420) = uVar2;
  companion_write_ps(uStack_1c);
  return 1;
}

