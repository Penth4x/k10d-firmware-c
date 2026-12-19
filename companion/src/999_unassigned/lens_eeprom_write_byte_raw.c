/* @k10d lens_eeprom_write_byte_raw @ 0x000f27be
 * Raw lens EEPROM write: DI, WREN 0x06, select 0xC0, P0.3 low,
 * SPI WRITE 0x02 + addr + data. Returns 1 on success.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

uint32_t lens_eeprom_write_byte_raw(uint32_t addr, uint32_t data)

{
  uint32_t saved_ps;
  byte saved_420;
  byte port0;

  /* Disable interrupts, save state */
  saved_ps = companion_read_ps();
  __DI();
  saved_420 = IO8(LENS_BUS_SAVED_REG);

  /* Issue write-enable (WREN) command */
  lens_eeprom_write_enable();

  /* Select EEPROM pass-through mode (0xC0) */
  lens_eeprom_select_mode(LENS_BUS_PASS_EEPROM);

  /* Pull P0.3 low (CS active) */
  port0 = IO8(PORT0_DR);
  IO8(PORT0_DR) = port0 & ~PORT0_LENS_CS_BIT;

  /* Send SPI WRITE opcode + 16-bit address + data byte */
  lens_eeprom_send_opcode_and_addr(SPI_EEPROM_WRITE, addr);
  wait_and_write_byte_000f2912(data);
  configure_two_parameter_state(1, 0);

  /* Restore state */
  IO8(LENS_BUS_SAVED_REG) = saved_420;
  companion_write_ps(saved_ps);
  return 1;
}

