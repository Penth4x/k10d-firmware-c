/* @k10d lens_eeprom_read_byte_raw @ 0x000f273a
 * Raw lens EEPROM read: DI, select 0xC0, P0.3 low, SPI READ 0x03 + addr,
 * P0.3 high, clock 0x00.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

uint32_t lens_eeprom_read_byte_raw(uint16_t addr)

{
  uint32_t saved_ps;
  byte saved_420;
  byte port0;
  uint32_t val;

  /* Disable interrupts, save state */
  saved_ps = companion_read_ps();
  __DI();
  saved_420 = IO8(LENS_BUS_SAVED_REG);

  /* Select EEPROM pass-through mode (0xC0) */
  lens_eeprom_select_mode(LENS_BUS_PASS_EEPROM);

  /* Pull P0.3 low (CS active) */
  port0 = IO8(PORT0_DR);
  IO8(PORT0_DR) = port0 & ~PORT0_LENS_CS_BIT;

  /* Send SPI READ opcode + 16-bit address */
  lens_eeprom_send_opcode_and_addr(SPI_EEPROM_READ, addr);

  /* Release P0.3 (CS inactive) */
  port0 = IO8(PORT0_DR);
  IO8(PORT0_DR) = port0 | PORT0_LENS_CS_BIT;

  /* Clock out data with 0x00 dummy bytes */
  val = wait_and_write_byte_000f2912(0);
  configure_two_parameter_state(1, 1);

  /* Restore state */
  IO8(LENS_BUS_SAVED_REG) = saved_420;
  companion_write_ps(saved_ps);
  return val;
}

