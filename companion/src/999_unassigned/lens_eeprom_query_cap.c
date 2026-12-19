/* @k10d lens_eeprom_query_cap @ 0x000f29e8
 * name: verified (ROM-verified: DI, select 0xC1, P0.3 high, read 2 cap bytes into 0x3c140/0x3c141)
 * purpose:
 *   Queries the lens EEPROM capability: disables interrupts, selects CAP mode (0xC1), pulls
 *   P0.3 high, reads 2 capability bytes into 0x3c140/0x3c141, and restores interrupt state.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void lens_eeprom_query_cap(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined4 uStack_10;
  uStack_10 = companion_read_ps();
  __DI();
  uVar2 = IO8(0x420);
  lens_eeprom_select_mode(0xc1);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 8;
  IO8(0x3c140) = wait_and_write_byte_000e0fec(0xff);
  IO8(0x3c141) = wait_and_write_byte_000e0fec(0xff);
  configure_two_parameter_state(1,0);
  IO8(0x420) = uVar2;
  companion_write_ps(uStack_10);
}

