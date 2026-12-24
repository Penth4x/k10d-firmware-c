/* Companion RAM Flasher — UART3 Main-CPU Reflash Link Protocol (stock 0x0F8734..0x0F8832). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "mb91f362_io.h"
#include "ram_flasher_impl.h"
#include "bits8.h"

/* @k10d FUN_000f8734 @ 0x000f8734
 * name: ram_flasher_uart3_init (configure UART3 in clock-sync mode for main-CPU reflash)
 * @end */
void ram_flasher_uart3_init(void)
{
  byte bVar1;

  IO8(UART3_ECCR) = 0;
  IO16(UART3_BGR) = 7;
  bVar1 = IO8(UART3_ECCR);
  IO8(UART3_ECCR) = bVar1 | 2;
  IO8(FLASHER_CHUNK_BUF_ADDR) = IO8(UART3_DATA);
  IO8(UART3_SSR) = 0;
  IO8(UART3_SMR) = 0x82;
  IO8(UART3_SCR) = 0x13;
  IO8(PFR3) = 3;
  return;
}

/* @k10d FUN_000f876c @ 0x000f876c
 * name: ram_flasher_uart3_deinit (disable UART3 and return Port 3 pins to GPIO)
 * @end */
void ram_flasher_uart3_deinit(void)
{
  byte bVar1;

  IO8(UART3_SCR) = 0x10;
  IO8(UART3_SSR) = 0;
  IO8(UART3_SMR) = 0x82;
  IO8(UART3_ECCR) = 0;
  bVar1 = IO8(PDR3);
  IO8(PDR3) = bVar1 & 0xfe | 2;
  bVar1 = IO8(DDR3);
  IO8(DDR3) = bVar1 | 3;
  IO8(PFR3) = 0;
  return;
}

/* @k10d FUN_000f87aa @ 0x000f87aa
 * name: ram_flasher_uart3_recv_chunk (sync on 0xF0 and receive byte_len bytes into dst_buf)
 * @end */
undefined4 ram_flasher_uart3_recv_chunk(int dst_buf, uint byte_len)
{
  byte bVar1;
  signed char sync_byte;
  undefined1 rx_byte;
  uint idx;
  undefined4 status;

  status = FLASHER_OK;
  bVar1 = IO8(PDR5);
  while ((bVar1 & 1) == 0) {
    bVar1 = IO8(PDR5);
  }
  BITS8(PDRA).b6 = 1;
  IO8(UART3_DATA) = 0;
  BITS8(PDRA).b6 = 0;
  bVar1 = IO8(UART3_SSR);
  while ((bVar1 & UART_SSR_RDRF) == 0) {
    bVar1 = IO8(UART3_SSR);
  }
  sync_byte = IO8(UART3_DATA);
  bVar1 = IO8(PDR5);
  while ((bVar1 & 1) != 0) {
    bVar1 = IO8(PDR5);
  }
  if (sync_byte == -0x10) {
    idx = 0;
    if (byte_len != 0) {
      do {
        BITS8(PDRA).b6 = 1;
        bVar1 = IO8(PDR5);
        while ((bVar1 & 1) == 0) {
          bVar1 = IO8(PDR5);
        }
        IO8(UART3_DATA) = 0;
        BITS8(PDRA).b6 = 0;
        bVar1 = IO8(UART3_SSR);
        while ((bVar1 & UART_SSR_RDRF) == 0) {
          bVar1 = IO8(UART3_SSR);
        }
        rx_byte = IO8(UART3_DATA);
        *(undefined1 *)(idx + dst_buf) = rx_byte;
        bVar1 = IO8(PDR5);
        while ((bVar1 & 1) != 0) {
          bVar1 = IO8(PDR5);
        }
        idx = idx + 1;
      } while (idx < byte_len);
    }
  }
  else {
    status = FLASHER_ERR_SYNC;
  }
  return status;
}

/* @k10d FUN_000f8832 @ 0x000f8832
 * name: ram_flasher_uart3_send_flash (send 0xF0 sync + 256 KiB internal flash readback)
 * @end */
undefined4 ram_flasher_uart3_send_flash(void)
{
  byte bVar1;
  int rem;
  signed char *flash_ptr;

  BITS8(PDRA).b6 = 1;
  bVar1 = IO8(PDR5);
  while ((bVar1 & 1) == 0) {
    bVar1 = IO8(PDR5);
  }
  IO8(UART3_DATA) = FLASHER_UART3_SYNC_BYTE;
  BITS8(PDRA).b6 = 0;
  bVar1 = IO8(UART3_SSR);
  while ((bVar1 & UART_SSR_RDRF) == 0) {
    bVar1 = IO8(UART3_SSR);
  }
  (void)IO8(UART3_DATA);
  bVar1 = IO8(PDR5);
  while ((bVar1 & 1) != 0) {
    bVar1 = IO8(PDR5);
  }
  flash_ptr = (signed char *)FLASH_BASE_ADDR;
  rem = FLASH_TOTAL_LEN;
  do {
    rem = rem + -1;
    BITS8(PDRA).b6 = 1;
    bVar1 = IO8(PDR5);
    while ((bVar1 & 1) == 0) {
      bVar1 = IO8(PDR5);
    }
    IO8(UART3_DATA) = *flash_ptr;
    BITS8(PDRA).b6 = 0;
    bVar1 = IO8(UART3_SSR);
    while ((bVar1 & UART_SSR_RDRF) == 0) {
      bVar1 = IO8(UART3_SSR);
    }
    (void)IO8(UART3_DATA);
    bVar1 = IO8(PDR5);
    while ((bVar1 & 1) != 0) {
      bVar1 = IO8(PDR5);
    }
    flash_ptr = flash_ptr + 1;
  } while (rem != 0);
  return FLASHER_OK;
}
