/* @k10d lens_eeprom_read_status_reg @ 0x000f293a
 * Read EEPROM status register (RDSR): DI, select 0xC0, P0.3 low,
 * SPI RDSR 0x05, P0.3 high, clock 0xFF. Returns status byte.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

uint32_t lens_eeprom_read_status_reg(void)

{
  uint32_t saved_ps;
  byte saved_420;
  byte port0;
  uint32_t status;

  /* Disable interrupts, save state */
  saved_ps = companion_read_ps();
  __DI();
  saved_420 = IO8(LENS_BUS_SAVED_REG);

  /* Select EEPROM pass-through mode (0xC0) */
  lens_eeprom_select_mode(LENS_BUS_PASS_EEPROM);

  /* Pull P0.3 low (CS active) */
  port0 = IO8(PORT0_DR);
  IO8(PORT0_DR) = port0 & ~PORT0_LENS_CS_BIT;

  /* Send SPI RDSR opcode */
  wait_and_write_byte_000e0fec(SPI_EEPROM_RDSR);

  /* Release P0.3 (CS inactive) */
  port0 = IO8(PORT0_DR);
  IO8(PORT0_DR) = port0 | PORT0_LENS_CS_BIT;

  /* Clock out status byte with 0xFF dummy */
  status = wait_and_write_byte_000e0fec(0xff);
  configure_two_parameter_state(1, 0);

  /* Restore state */
  IO8(LENS_BUS_SAVED_REG) = saved_420;
  companion_write_ps(saved_ps);
  return status;
}

