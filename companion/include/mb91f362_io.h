/* MB91F362 / MB91F610A Companion MCU + K10D Board Hardware Register Definitions.
 *
 * Every address and bit definition below is verified from:
 *   - companion/src/000_recovered/companion_*.c
 *   - companion/src/ram_flasher/ (stock 0x0F8274..0x0F890C)
 *   - companion/include/lens_eeprom.h
 *   - qemu-frn/hw/frn/k10d_companion.c & Fujitsu FR60 Hardware Manual
 */
#ifndef MB91F362_IO_H
#define MB91F362_IO_H

/* --- GPIO Port Data Registers (PDR, 0x000..0x00F) --- */
#define PDR0            0x000   /* Port 0: 4-bit ASIC bus (b0..3 data, b4 hi/lo, b5 reg latch, b6 wr), 93C86 CLK/DI/DO (b2/1/0), Lens CS (b3) */
#define PDR1            0x001   /* Port 1: power switch (b2 active-low), SD card-slot switch (b5 active-low) */
#define PDR2            0x002   /* Port 2: 93C86 CS (b2), SAFOX AF CS (b3), flasher retry/mode sense (b7) */
#define PDR3            0x003   /* Port 3: UART3 pins (b0..1) */
#define PDR4            0x004   /* Port 4 */
#define PDR5            0x005   /* Port 5: main-CPU req/pwr/busy (b0..2), mirror/shutter motor H-bridge (b3..4), SAFOX AF ready (b7 active-low) */
#define PDR7            0x007   /* Port 7 */
#define PDRA            0x00A   /* Port A: companion->main reflash handshake (b6/b7) & power-rail control (b1/b2) */
#define PDRD            0x00D   /* Port D */

/* --- GPIO Port Direction (DDR, 0x400..0x40F) & Function (PFR, 0x420..0x42F) & Pull-up (PCR, 0x500..0x50F) --- */
#define DDR0            0x400
#define DDR1            0x401
#define DDR3            0x403
#define DDR5            0x405
#define DDRD            0x40D
#define PFR0            0x420   /* Port 0 peripheral function select (cleared during bit-banged ASIC/EEPROM bus access) */
#define PFR3            0x423   /* Port 3 peripheral function select (0x03 = UART3) */
#define PCR1            0x501   /* Port 1 pull-up control (b2 = power switch pull-up) */

/* --- Port 0 Switch-Matrix / Power ASIC 4-bit Bus Bits --- */
#define PDR0_ASIC_NIB_MASK  0x0F
#define PDR0_ASIC_HI_NIB    0x10    /* bit 4: 0 = low nibble, 1 = high nibble */
#define PDR0_ASIC_REG_STB   0x20    /* bit 5: rising edge latches ASIC register index */
#define PDR0_ASIC_WR_STB    0x40    /* bit 6: rising edge writes nibble to latched ASIC register */

/* --- Reload Timers 0..3 (TMRLR +0, TMR +2, TMCSR +6/+7) --- */
#define RLT0_BASE       0x048   /* ch0 (vec 24, unused) */
#define RLT1_TMRLR      0x050   /* ch1 (vec 25) reload register */
#define RLT1_TMCSR      0x056   /* ch1 control/status (16-bit) */
#define RLT1_TMCSRL     0x057   /* ch1 control/status low byte */
#define RLT2_TMRLR      0x058   /* ch2 (vec 42) reload register */
#define RLT2_TMCSR      0x05E   /* ch2 control/status (16-bit) */
#define RLT2_TMCSRL     0x05F   /* ch2 control/status low byte */
#define RLT3_TMRLR      0x0C8   /* ch3 (vec 48) reload register */
#define RLT3_TMCSR      0x0CE   /* ch3 control/status (16-bit) */
#define RLT3_TMCSRL     0x0CF   /* ch3 control/status low byte (bit 2 = UF underflow flag) */
#define RLT_TMCSRL_UF   0x04    /* Underflow flag (bit 2 of TMCSRL) */

/* --- UART0..3 (SSR +0, SIDR/SODR +1, SCR +2, SMR +3, BGR +4/+5, ESCR/ECCR +6/+7) --- */
#define UART0_BASE      0x060   /* Top LCD & K-mount Lens SPI EEPROM */
#define UART1_BASE      0x068   /* SAFOX AF module */
#define UART2_BASE      0x070   /* Auxiliary / unused */
#define UART3_SSR       0x0C0   /* Main-CPU CPUCOM / reflash link Serial Status Register (bit 4 = RDRF, bit 3 = TDRE) */
#define UART3_DATA      0x0C1   /* Main-CPU link SIDR (read) / SODR (write) */
#define UART3_SCR       0x0C2   /* Main-CPU link Serial Control Register */
#define UART3_SMR       0x0C3   /* Main-CPU link Serial Mode Register (0x82 = clock-synchronous) */
#define UART3_BGR       0x0C4   /* Main-CPU link Baud Rate Generator (16-bit) */
#define UART3_ECCR      0x0C7   /* Main-CPU link Extended Communication Control Register */
#define UART_SSR_TDRE   0x08
#define UART_SSR_RDRF   0x10

/* --- A/D Converters 0 & 1 --- */
#define ADC0_BASE       0x078
#define ADC1_BASE       0x084

/* --- On-Chip Segment LCD Controller (0x098..0x0AB, top monochrome LCD) --- */
#define LCDC_CTRL       0x098   /* LCD control (0x0F = enable) */
#define LCDC_CFG0       0x09A   /* LCD config 0 (0x4F) */
#define LCDC_CFG1       0x09B   /* LCD config 1 (0xFF) */
#define LCDC_VRAM_BASE  0x09C   /* 16-byte LCD display RAM (0x09C..0x0AB) */
#define LCDC_VRAM_SEC_L 0x09F   /* Flasher: sector / verify lower glyph byte */
#define LCDC_VRAM_SEC_H 0x0A0   /* Flasher: sector / verify upper glyph byte */
#define LCDC_VRAM_OP    0x0A4   /* Flasher: operation glyph (0xE9 erase, 0xEC write, 0xA7 verify) */
#define LCDC_VRAM_DIG0  0x0A7   /* Flasher: 3-digit 7-seg right digit */
#define LCDC_VRAM_DIG1  0x0A8   /* Flasher: 3-digit 7-seg middle digit */
#define LCDC_VRAM_DIG2  0x0A9   /* Flasher: 3-digit 7-seg left digit */

/* --- 16-bit Free-Running Timer 0, Output Compare (OCU), Input Capture (ICU) --- */
#define FRT0_TCDT       0x0D8   /* Free-running counter */
#define FRT0_TCCS       0x0DA   /* Control/status */
#define ICU1_IPCP       0x0E4   /* Input capture 1 register (vec 60) */
#define ICU0_IPCP       0x0E6   /* Input capture 0 register (vec 59) */
#define OCU1_OCCP       0x0E8   /* Output compare 1 register (vec 62) */
#define OCU0_OCCP       0x0EA   /* Output compare 0 register (period 0x7D00) */
#define OCU_OCS1        0x0EC
#define OCU_OCS0        0x0ED
#define ICU_ICS01       0x0EF   /* Input capture status (b6 = ICP0, b7 = ICP1) */

/* --- PPG Channels 0..5 (0x120 + 8*n) --- */
#define PPG0_BASE       0x120
#define PPG4_PCNL       0x147   /* PPG ch4 low control (vec 54, bit 4 = IRQF) */
#define PPG5_BASE       0x148   /* PPG ch5 (CPUCOM link timeout timer) */

/* --- Clock / Watch Timer / Standby Control (0x480..0x48F) --- */
#define STCR            0x481   /* Standby control register (0x01 = stop mode) */
#define TBCR            0x482   /* Timebase / watchdog timer control (0x11; bit 7 = overflow/status) */
#define CTBR            0x483   /* Timebase counter clear register (write 0xA5 then 0x5A) */
#define CLKR            0x484   /* Clock source control register (0x78) */
#define WPCR            0x48C   /* Watch timer prescaler control (vec 49, 31.25 ms tick) */

/* --- Internal Flash Controller (0x7000..0x7FFF) --- */
#define FLASH_FMCS_ADDR 0x00007000  /* Flash memory control/status register */
#define FLASH_FMWT_ADDR 0x00007004  /* Flash memory wait / mode control register */
#define FLASH_FMCS      (*(volatile unsigned char *)FLASH_FMCS_ADDR)
#define FLASH_FMWT      (*(volatile unsigned char *)FLASH_FMWT_ADDR)

/* Dual-bank 16-bit JEDEC/Fujitsu flash command unlock addresses (word-aligned; stock sth odd addr masks bit 0) */
#define FLASH_CMD_5556  (*(volatile unsigned short *)0x000D5556)
#define FLASH_CMD_AAAA  (*(volatile unsigned short *)0x000CAAAA)
#define FLASH_BASE_ADDR 0x000C0000
#define FLASH_TOTAL_LEN 0x00040000  /* 256 KiB internal flash */

#endif /* MB91F362_IO_H */
