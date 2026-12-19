/* @k10d lens_eeprom_send_opcode_and_addr @ 0x000f2870
 * Send SPI EEPROM opcode + address via UART0 (0x60/0x61).
 * If bit 7 of cap flags (LENS_CAP_FLAGS_ADDR) is clear (25C040), fold addr bit 8 into opcode.
 * If set (25C160), send separate upper-address byte before lower byte.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

void lens_eeprom_send_opcode_and_addr(byte opcode, uint addr)

{
  byte ssr;

  wait_if_flag_is_two();

  /* 25C040: fold address bit 8 into opcode */
  if (BITS8(LENS_CAP_FLAGS_ADDR).b7 == 0) {
    opcode = opcode | (byte)((addr & 0x100) >> 5);
  }

  /* Drain RX, wait for TDRE */
  IO8(UART0_RX_DRAIN_REG) = IO8(UART0_DATA);
  ssr = IO8(UART0_SSR);
  while ((ssr & UART0_TDRE_BIT) == 0) {
    ssr = IO8(UART0_SSR);
  }

  /* Send opcode */
  IO8(UART0_DATA) = opcode;
  wait_if_flag_is_two();

  /* Wait for RDRF */
  ssr = IO8(UART0_SSR);
  while ((ssr & UART0_RDRF_BIT) == 0) {
    ssr = IO8(UART0_SSR);
  }

  /* Drain RX, wait for TDRE */
  IO8(UART0_RX_DRAIN_REG) = IO8(UART0_DATA);
  ssr = IO8(UART0_SSR);
  while ((ssr & UART0_TDRE_BIT) == 0) {
    ssr = IO8(UART0_SSR);
  }

  /* 25C160: send upper address byte */
  if (BITS8(LENS_CAP_FLAGS_ADDR).b7 != 0) {
    IO8(UART0_DATA) = (signed char)(addr >> 8);
    wait_if_flag_is_two();

    /* Wait for RDRF */
    ssr = IO8(UART0_SSR);
    while ((ssr & UART0_RDRF_BIT) == 0) {
      ssr = IO8(UART0_SSR);
    }
  }

  /* Drain RX, wait for TDRE */
  IO8(UART0_RX_DRAIN_REG) = IO8(UART0_DATA);

  /* Send lower address byte */
  IO8(UART0_DATA) = (signed char)addr;
  ssr = IO8(UART0_SSR);
  while ((ssr & UART0_RDRF_BIT) == 0) {
    ssr = IO8(UART0_SSR);
  }

  wait_if_flag_is_two();
}

