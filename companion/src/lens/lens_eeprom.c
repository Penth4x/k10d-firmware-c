/* lens_eeprom.c — K-Mount Lens SPI EEPROM driver (25C040/25C160) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "lens_eeprom.h"

/* @k10d lens_eeprom_read_byte @ 0x000f2714
 * Full lens EEPROM read: query cap, wait for flag, read byte at raw address,
 * finish with RAM flag update.
 * @end */
uint32_t lens_eeprom_read_byte(uint32_t addr)

{
  uint32_t val;

  /* Query capability (sets LENS_CAP_FLAGS_ADDR for 25C040/25C160 mode) */
  lens_eeprom_query_cap();
  cc_wait_if_flag_is_two();

  /* Read byte at raw address */
  val = lens_eeprom_read_byte_raw(addr);

  lens_set_ram_flags_counters();
  return val;
}

/* @k10d lens_eeprom_read_byte_raw @ 0x000f273a
 * Raw lens EEPROM read: DI, select 0xC0, P0.3 low, SPI READ 0x03 + addr,
 * P0.3 high, clock 0x00.
 * @end */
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
  val = wait_and_write_byte(0);
  configure_two_parameter_state(1, 1);

  /* Restore state */
  IO8(LENS_BUS_SAVED_REG) = saved_420;
  companion_write_ps(saved_ps);
  return val;
}

/* @k10d lens_eeprom_write_byte_and_wait @ 0x000f2782
 * Write byte to EEPROM if changed, then wait for WIP clear.
 * Returns true if a write was performed.
 * @end */
bool lens_eeprom_write_byte_and_wait(uint32_t addr, uint32_t val)

{
  int written;

  /* Write only if value has changed (read-before-write optimization) */
  written = lens_eeprom_write_byte_if_changed(addr, val);

  /* Wait for write-in-progress to clear */
  if (written != 0) {
    lens_eeprom_wait_wip_clear();
  }

  return written != 0;
}

/* @k10d lens_eeprom_write_byte_if_changed @ 0x000f279a
 * Read-before-write optimization: if current == val, return 0 (no write needed).
 * Otherwise, write val to addr and return the result of write_byte_raw.
 * @end */
uint32_t lens_eeprom_write_byte_if_changed(uint32_t addr, int val)

{
  int current;
  uint32_t result;

  /* Read current value at addr */
  current = lens_eeprom_read_byte(addr);

  if (current == val) {
    /* No change needed */
    result = 0;
  } else {
    /* Write new value */
    result = lens_eeprom_write_byte_raw(addr, val);
  }

  return result;
}

/* @k10d lens_eeprom_write_byte_raw @ 0x000f27be
 * Raw lens EEPROM write: DI, WREN 0x06, select 0xC0, P0.3 low,
 * SPI WRITE 0x02 + addr + data. Returns 1 on success.
 * @end */
uint32_t lens_eeprom_write_byte_raw(uint32_t addr, uint32_t data)

{
  uint32_t saved_ps;
  byte saved_420;
  byte port0;

  /* Disable interrupts, save state */
  saved_ps = companion_read_ps();
  __DI();
  saved_420 = IO8(LENS_BUS_SAVED_REG);

  /* Issue write-enable (WREN) command */
  lens_eeprom_write_enable();

  /* Select EEPROM pass-through mode (0xC0) */
  lens_eeprom_select_mode(LENS_BUS_PASS_EEPROM);

  /* Pull P0.3 low (CS active) */
  port0 = IO8(PORT0_DR);
  IO8(PORT0_DR) = port0 & ~PORT0_LENS_CS_BIT;

  /* Send SPI WRITE opcode + 16-bit address + data byte */
  lens_eeprom_send_opcode_and_addr(SPI_EEPROM_WRITE, addr);
  wait_and_write_byte(data);
  configure_two_parameter_state(1, 0);

  /* Restore state */
  IO8(LENS_BUS_SAVED_REG) = saved_420;
  companion_write_ps(saved_ps);
  return 1;
}

/* @k10d lens_eeprom_wait_wip_clear @ 0x000f2856
 * Poll RDSR bit 0 (WIP) until clear.
 * @end */
void lens_eeprom_wait_wip_clear(void)

{
  uint32_t status;

  /* Poll status register until WIP bit clears */
  status = lens_eeprom_read_status_reg();
  while ((status & SPI_EEPROM_WIP_BIT) != 0) {
    status = lens_eeprom_read_status_reg();
  }
}

/* @k10d lens_eeprom_send_opcode_and_addr @ 0x000f2870
 * Send SPI EEPROM opcode + address via UART0 (0x60/0x61).
 * If bit 7 of cap flags (LENS_CAP_FLAGS_ADDR) is clear (25C040), fold addr bit 8 into opcode.
 * If set (25C160), send separate upper-address byte before lower byte.
 * @end */
void lens_eeprom_send_opcode_and_addr(byte opcode, uint addr)

{
  byte ssr;

  cc_wait_if_flag_is_two();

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
  cc_wait_if_flag_is_two();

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
    cc_wait_if_flag_is_two();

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

  cc_wait_if_flag_is_two();
}

/* @k10d lens_eeprom_read_status_reg @ 0x000f293a
 * Read EEPROM status register (RDSR): DI, select 0xC0, P0.3 low,
 * SPI RDSR 0x05, P0.3 high, clock 0xFF. Returns status byte.
 * @end */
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

/* @k10d lens_eeprom_write_enable @ 0x000f2978
 * Issue write-enable (WREN) command: DI, select 0xC0, P0.3 low, SPI WREN 0x06.
 * @end */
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

/* @k10d lens_eeprom_query_cap @ 0x000f29e8
 * Query EEPROM capability: DI, select 0xC1, P0.3 high, read 2 cap bytes into
 * LENS_CAP_FLAGS_ADDR / LENS_CAP_EXTRA_ADDR.
 * @end */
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

/* @k10d lens_eeprom_select_mode @ 0x000f3046
 * Select lens EEPROM bus mode: setup bus, P0.1=1, P0.3=0, send mode byte
 * (0xC0 for EEPROM pass-through, 0xC1 for CAP query).
 * @end */
void lens_eeprom_select_mode(uint32_t mode)

{
  byte port0;

  /* Setup bus */
  update_status_flags_and_counters_a();

  /* Drive P0.1 high (bus direction control) */
  BITS8(PORT0_DR).b1 = 1;

  /* Pull P0.3 low (CS active) */
  port0 = IO8(PORT0_DR);
  IO8(PORT0_DR) = port0 & ~PORT0_LENS_CS_BIT;

  /* Send mode byte */
  wait_and_write_byte_000e0fec(mode);
  configure_two_parameter_state(0, 1);
}
