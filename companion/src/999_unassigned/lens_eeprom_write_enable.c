/* @k10d lens_eeprom_write_enable @ 0x000f2978
 * Issue write-enable (WREN) command: DI, select 0xC0, P0.3 low, SPI WREN 0x06.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

void lens_eeprom_write_enable(void)

{
  uint32_t saved_ps;
  byte saved_420;
  byte port0;

  /* Disable interrupts, save state */
  saved_ps = companion_read_ps();
  __DI();
  saved_420 = IO8(LENS_BUS_SAVED_REG);

  /* Select EEPROM pass-through mode (0xC0) */
  lens_eeprom_select_mode(LENS_BUS_PASS_EEPROM);

  /* Pull P0.3 low (CS active) */
  port0 = IO8(PORT0_DR);
  IO8(PORT0_DR) = port0 & ~PORT0_LENS_CS_BIT;

  /* Send SPI WREN opcode */
  wait_and_write_byte_000e0fec(SPI_EEPROM_WREN);
  configure_two_parameter_state(1, 0);

  /* Restore state */
  IO8(LENS_BUS_SAVED_REG) = saved_420;
  companion_write_ps(saved_ps);
}

