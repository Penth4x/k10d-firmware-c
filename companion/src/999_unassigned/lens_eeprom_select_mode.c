/* @k10d lens_eeprom_select_mode @ 0x000f3046
 * Select lens EEPROM bus mode: setup bus, P0.1=1, P0.3=0, send mode byte
 * (0xC0 for EEPROM pass-through, 0xC1 for CAP query).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

void lens_eeprom_select_mode(uint32_t mode)

{
  byte port0;

  /* Setup bus */
  FUN_000f3072();

  /* Drive P0.1 high (bus direction control) */
  BITS8(PORT0_DR).b1 = 1;

  /* Pull P0.3 low (CS active) */
  port0 = IO8(PORT0_DR);
  IO8(PORT0_DR) = port0 & ~PORT0_LENS_CS_BIT;

  /* Send mode byte */
  wait_and_write_byte_000e0fec(mode);
  configure_two_parameter_state(0, 1);
}

