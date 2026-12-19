/* K-Mount Lens SPI EEPROM Driver — hardware constants (25C040/25C160 on MB91F362 UART0) */
#ifndef LENS_EEPROM_H
#define LENS_EEPROM_H

#include <stdint.h>

/* UART0 registers (MB91F362) */
#define UART0_SSR        0x60    /* Serial Status Register */
#define UART0_DATA       0x61    /* Serial Data Register */
#define UART0_TDRE_BIT   0x08    /* Transmit Data Register Empty (SSR bit 3) */
#define UART0_RDRF_BIT   0x10    /* Receive Data Register Full (SSR bit 4) */

/* Port 0 data register + lens CS gating bits */
#define PORT0_DR         0x0     /* Port 0 Data Register */
#define PORT0_LENS_CS_BIT 0x08   /* P0.3: EEPROM CS (low = selected) */
#define PORT0_LENS_BUS_BIT 0x02  /* P0.1: bus direction control */

/* Lens bus mode select bytes */
#define LENS_BUS_PASS_EEPROM  0xC0  /* Pass-through to SPI EEPROM */
#define LENS_BUS_QUERY_CAP    0xC1  /* Query capability (2 cap bytes) */

/* SPI EEPROM opcodes (25C040/25C160) */
#define SPI_EEPROM_WRITE  0x02   /* WRITE: addr + data */
#define SPI_EEPROM_READ   0x03   /* READ: addr, clock out data */
#define SPI_EEPROM_RDSR   0x05   /* Read Status Register */
#define SPI_EEPROM_WREN   0x06   /* Write Enable */

/* Status register bits */
#define SPI_EEPROM_WIP_BIT 0x01  /* Write In Progress (bit 0) */

/* Capability flags (read by lens_eeprom_query_cap) */
#define LENS_CAP_FLAGS_ADDR  0x3c140  /* Cap byte 0: bit 7 = 25C160 (1) vs 25C040 (0) */
#define LENS_CAP_EXTRA_ADDR  0x3c141  /* Cap byte 1 */

/* Saved register during critical section */
#define LENS_BUS_SAVED_REG   0x420    /* Saved value of DAT_00000420 */

/* CPUCOM lens transfer registers (shared with main CPU) */
#define CPUCOM_LENS_ADDR_REG     0x3c324  /* Source/dest base address (16-bit) */
#define CPUCOM_LENS_LEN_REG      0x3c328  /* Transfer length (clamped to 0x42) */
#define CPUCOM_LENS_MAX_CHUNK    0x42     /* Max bytes per CPUCOM transaction (66) */
#define CPUCOM_LENS_TX_HDR_ADDR  0x3c2ca  /* TX header: [addr(2), len(2)] + data[4..] */
#define CPUCOM_LENS_TX_LEN_ADDR  0x3c2cc  /* TX length (2 bytes at offset 2 of 0x3c2ca) */
#define CPUCOM_LENS_RX_BUF       0x3c284  /* RX buffer: data[4..] for writes */

/* UART0 RX drain staging register (dummy read to clear RDRF) */
#define UART0_RX_DRAIN_REG   0x3c215

/* CPUCOM command handlers (0x000d6894..0x000d68fc) */
void lens_eeprom_cmd_0x67_read(void);
void lens_eeprom_cmd_0x68_write(void);

/* SPI EEPROM driver routines (0x000f2714..0x000f3046) */
uint32_t lens_eeprom_read_byte(uint32_t addr);
uint32_t lens_eeprom_read_byte_raw(uint16_t addr);
bool lens_eeprom_write_byte_and_wait(uint32_t addr, uint32_t val);
uint32_t lens_eeprom_write_byte_if_changed(uint32_t addr, int val);
uint32_t lens_eeprom_write_byte_raw(uint32_t addr, uint32_t data);
void lens_eeprom_wait_wip_clear(void);
void lens_eeprom_send_opcode_and_addr(byte opcode, uint addr);
uint32_t lens_eeprom_read_status_reg(void);
void lens_eeprom_write_enable(void);
void lens_eeprom_query_cap(void);
void lens_eeprom_select_mode(uint32_t mode);

#endif /* LENS_EEPROM_H */
