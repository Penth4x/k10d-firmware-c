/* @k10d lens_eeprom_send_opcode_and_addr @ 0x000f2870
 * name: verified (ROM-verified: UART0 0x60/0x61, send SPI opcode + 9-bit 25C040 or 16-bit 25C160 addr based on BITS8(0x3c140).b7)
 * purpose:
 *   Sends a SPI EEPROM opcode and address via UART0 (0x60/0x61). If bit 7 of the cap flags
 *   (0x3c140) is clear (25C040), the high bit of the address is folded into the opcode byte.
 *   If set (25C160), a separate upper-address byte is sent before the lower byte.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void lens_eeprom_send_opcode_and_addr(byte param_1,uint param_2)

{
  byte bVar1;
  
  wait_if_flag_is_two();
  if ((BITS8(0x3c140).b7 == 0)) {
    /* 25C040: fold address bit 8 into opcode */
    param_1 = param_1 | (byte)((param_2 & 0x100) >> 5);
  }
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x61) = param_1;
  wait_if_flag_is_two();
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  if ((BITS8(0x3c140).b7 != 0)) {
    /* 25C160: send upper address byte */
    IO8(0x61) = (signed char)(param_2 >> 8);
    wait_if_flag_is_two();
    bVar1 = IO8(0x60);
    while ((bVar1 & 0x10) == 0) {
      bVar1 = IO8(0x60);
    }
  }
  IO8(0x3c215) = IO8(0x61);
  /* Send lower address byte */
  IO8(0x61) = (signed char)param_2;
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  wait_if_flag_is_two();
}

