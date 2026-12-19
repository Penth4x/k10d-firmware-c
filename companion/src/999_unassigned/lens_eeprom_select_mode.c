/* @k10d lens_eeprom_select_mode @ 0x000f3046
 * name: verified (ROM-verified: setup bus, P0.1=1, P0.3=0, send 0xC0 or 0xC1)
 * purpose:
 *   Selects the lens EEPROM bus mode: sets up the bus, drives P0.1 high and P0.3 low,
 *   sends the mode byte (0xC0 for EEPROM pass-through, 0xC1 for CAP query), and configures
 *   the two-parameter state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void lens_eeprom_select_mode(uint32_t param_1)

{
  byte bVar1;
  
  FUN_000f3072();
  BITS8(0x0).b1 = 1;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf7;
  wait_and_write_byte_000e0fec(param_1);
  configure_two_parameter_state(0,1);
}

