/* @k10d lens_eeprom_query_cap @ 0x000f29e8
 * Query EEPROM capability: DI, select 0xC1, P0.3 high, read 2 cap bytes into
 * LENS_CAP_FLAGS_ADDR / LENS_CAP_EXTRA_ADDR.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

void lens_eeprom_query_cap(void)

{
  uint32_t saved_ps;
  byte saved_420;
  byte port0;

  /* Disable interrupts, save state */
  saved_ps = companion_read_ps();
  __DI();
  saved_420 = IO8(LENS_BUS_SAVED_REG);

  /* Select CAP query mode (0xC1) */
  lens_eeprom_select_mode(LENS_BUS_QUERY_CAP);

  /* Pull P0.3 high (CS inactive for cap query) */
  port0 = IO8(PORT0_DR);
  IO8(PORT0_DR) = port0 | PORT0_LENS_CS_BIT;

  /* Read 2 capability bytes */
  IO8(LENS_CAP_FLAGS_ADDR) = wait_and_write_byte_000e0fec(0xff);
  IO8(LENS_CAP_EXTRA_ADDR) = wait_and_write_byte_000e0fec(0xff);
  configure_two_parameter_state(1, 0);

  /* Restore state */
  IO8(LENS_BUS_SAVED_REG) = saved_420;
  companion_write_ps(saved_ps);
}

