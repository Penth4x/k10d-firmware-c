/*
 * Pentax K10D NuCORE NDX-2240 TG Microcode Uploader RAM Kernel (Zero NOR Flash)
 *
 * Build with:
 *   python3 custom/build_ram_kernel.py custom/kernels/nucore_tg_upload.c -o /tmp/nucore_tg_upload.bin
 *
 * Direct build-independent SPI Ch2 MMIO (0x5c004020 / 0x5c004023) + Chip 0 CS0
 * (GPIO 0x50000101 bit 4 active-low). NEVER asserts Chip 1 CS1 (0x5000010c bit 4)
 * so Chip 1's TG readback latch (0xDEAD) can never be triggered, and NEVER writes
 * AFE hazard register 0x0801.
 *
 * Entry ABI:
 *   int32_t kernel_entry(api, op, a1, a2, a3)
 *
 * Operations (op):
 *   0 = UPLOAD_PRESET : a1 = preset id (0=stock, 1=single_field, 2=vbin2x,
 *                       3=vbin4x, 4=roi_center); a2 bit0 = skip readback verify
 *   1 = RESTORE_ROM   : a1 = 0 -> Bank B1 ROM 0x1059ba42 (289w, Body #1)
 *                       a1 = 1 -> Bank B0 ROM 0x1059b2b8 (399w)
 *                       a1 = 2 -> Bank A  ROM 0x1059b76c (363w)
 *                       a2 bit0 = skip readback verify
 *   2 = UPLOAD_STAGE  : upload a1 words (1..512, big-endian u16) from api->stage_buf
 *                       a2 bit0 = 0 -> Bank B (0x1200), 1 -> Bank A (0x1000)
 *                       a2 bit1 = skip readback verify
 *   3 = READBACK_DUMP : read a1 words (1..512) from Chip 0 TG SRAM into api->stage_buf
 *                       a2 bit0 = 0 -> Bank B (0x1200), 1 -> Bank A (0x1000)
 *                       a3 != 0 -> stop/restart TG around readback
 *   4 = VERIFY_PRESET : read-only compare Chip 0 Bank B against preset a1 (0..4)
 *
 * Return value:
 *   0   : success (and 0 readback mismatches when verify enabled)
 *   > 0 : readback mismatch count (first mismatch in out_regs[2]/[3])
 *   < 0 : parameter or SPI timeout error
 *
 * out_regs[0..7]:
 *   [0] words processed       [1] mismatch count
 *   [2] first mismatch (idx<<16)|got   [3] expected word
 *   [4] 0x1400 readback after [5] elapsed ms
 *   [6] op | (a1 << 8)        [7] SPI timeout count (0 = clean)
 */

#include <stdint.h>
#include "k10d_ram_kernel.h"
#include "tg/nucore_tg_programs.h"

#define SPI2_CTRL_STATUS  ((volatile uint16_t *)0x5c004020U)
#define SPI2_DATA_REG     ((volatile uint8_t  *)0x5c004023U)
#define GPIO_CS0_PORT     ((volatile uint8_t  *)0x50000101U)
#define GPIO_CS1_PORT     ((volatile uint8_t  *)0x5000010cU)
#define GPIO_CS_MASK      ((uint8_t)0x10U)

#define ROM_BANK_B1_ADDR  0x1059ba42U
#define ROM_BANK_B1_WORDS 289U
#define ROM_BANK_B0_ADDR  0x1059b2b8U
#define ROM_BANK_B0_WORDS 399U
#define ROM_BANK_A_ADDR   0x1059b76cU
#define ROM_BANK_A_WORDS  363U

#define SPI_TIMEOUT_LOOPS 200000U

static uint32_t g_unused_avoid_bss_check(void) { return 0U; } /* no .bss/.data */

static void spi2_cs0_low(void) {
    /* Always keep Chip 1 CS1 deasserted (HIGH) during TG operations! */
    *GPIO_CS1_PORT = (uint8_t)(*GPIO_CS1_PORT | GPIO_CS_MASK);
    *GPIO_CS0_PORT = (uint8_t)(*GPIO_CS0_PORT & (uint8_t)(~GPIO_CS_MASK));
}

static void spi2_cs0_high(void) {
    *GPIO_CS0_PORT = (uint8_t)(*GPIO_CS0_PORT | GPIO_CS_MASK);
}

static uint8_t spi2_xfer_byte(uint8_t tx, uint32_t *timeouts) {
    (void)*SPI2_DATA_REG; /* drain stale RX byte */
    *SPI2_DATA_REG = tx;
    /* spi_start_xfer: clear bit 9, set bit 8 */
    *SPI2_CTRL_STATUS = (uint16_t)(*SPI2_CTRL_STATUS & 0xfdffU);
    *SPI2_CTRL_STATUS = (uint16_t)(*SPI2_CTRL_STATUS | 0x0100U);

    uint32_t spin = 0U;
    while ((*SPI2_CTRL_STATUS & 0x0800U) == 0U) {
        if (++spin >= SPI_TIMEOUT_LOOPS) {
            (*timeouts)++;
            break;
        }
    }
    /* spi_port_driver_clear_rx_flag: clear bit 11 */
    *SPI2_CTRL_STATUS = (uint16_t)(*SPI2_CTRL_STATUS & 0xf7ffU);
    return *SPI2_DATA_REG;
}

static uint16_t spi2_chip0_word_pulse(uint16_t tx16, uint32_t *timeouts) {
    spi2_cs0_low();
    uint8_t rhi = spi2_xfer_byte((uint8_t)(tx16 >> 8), timeouts);
    uint8_t rlo = spi2_xfer_byte((uint8_t)(tx16 & 0xffU), timeouts);
    spi2_cs0_high();
    return (uint16_t)(((uint16_t)rhi << 8) | (uint16_t)rlo);
}

static void tg_chip0_write(uint16_t reg, uint16_t val, uint32_t *timeouts) {
    /* Hazard guard: never write 0x0801 from TG uploader! */
    if (reg == 0x0801U) return;
    (void)spi2_chip0_word_pulse((uint16_t)(reg & 0x7fffU), timeouts);
    (void)spi2_chip0_word_pulse(val, timeouts);
}

static uint16_t tg_chip0_read(uint16_t reg, uint32_t *timeouts) {
    (void)spi2_chip0_word_pulse((uint16_t)(reg | 0x8000U), timeouts);
    return spi2_chip0_word_pulse(0x0000U, timeouts);
}

static const uint16_t *get_preset(int32_t id, uint32_t *out_len) {
    if (id == 0) { *out_len = TG_PROG_STOCK_WORDS;        return k_tg_b1_stock; }
    if (id == 1) { *out_len = TG_PROG_SINGLE_FIELD_WORDS; return k_tg_b1_single_field; }
    if (id == 2) { *out_len = TG_PROG_VBIN2X_WORDS;       return k_tg_b1_vbin2x; }
    if (id == 3) { *out_len = TG_PROG_VBIN4X_WORDS;       return k_tg_b1_vbin4x; }
    if (id == 4) { *out_len = TG_PROG_ROI_CENTER_WORDS;   return k_tg_b1_roi_center; }
    *out_len = 0U;
    return (const uint16_t *)0;
}

static uint16_t read_u16_src(const uint16_t *u16_src, const uint8_t *be_src, uint32_t i) {
    if (u16_src) return u16_src[i];
    return (uint16_t)(((uint16_t)be_src[i * 2U] << 8) | (uint16_t)be_src[i * 2U + 1U]);
}

__attribute__((section(".text.entry")))
int32_t kernel_entry(const k10d_kernel_api_t *api, int32_t op, int32_t a1, int32_t a2, int32_t a3) {
    (void)g_unused_avoid_bss_check;
    uint32_t t0 = (api && api->uptime_ms) ? api->uptime_ms() : 0U;
    uint32_t timeouts = 0U;
    uint32_t mismatches = 0U;
    uint32_t first_mis = 0U;
    uint32_t first_exp = 0U;
    uint32_t n_words = 0U;
    uint16_t reg1400_after = 0U;
    int32_t rc = 0;

    if (api && api->out_regs) {
        for (uint32_t i = 0U; i < 8U; i++) api->out_regs[i] = 0;
        api->out_regs[6] = (op & 0xff) | ((a1 & 0xff) << 8);
    }

    if (op == 0 || op == 1 || op == 2) {
        const uint16_t *u16_src = (const uint16_t *)0;
        const uint8_t  *be_src  = (const uint8_t  *)0;
        uint16_t sram_base = 0x1200U;
        uint16_t sram_end  = 0x13ffU;
        uint16_t bank_sel  = 0x0000U;
        int skip_verify = 0;

        if (op == 0) {
            u16_src = get_preset(a1, &n_words);
            if (!u16_src) { rc = -1; goto done; }
            skip_verify = (a2 & 1);
        } else if (op == 1) {
            if (a1 == 0) {
                u16_src = (const uint16_t *)(uintptr_t)ROM_BANK_B1_ADDR;
                n_words = ROM_BANK_B1_WORDS;
            } else if (a1 == 1) {
                u16_src = (const uint16_t *)(uintptr_t)ROM_BANK_B0_ADDR;
                n_words = ROM_BANK_B0_WORDS;
            } else if (a1 == 2) {
                u16_src = (const uint16_t *)(uintptr_t)ROM_BANK_A_ADDR;
                n_words = ROM_BANK_A_WORDS;
                sram_base = 0x1000U;
                sram_end  = 0x11ffU;
                bank_sel  = 0x1000U;
            } else {
                rc = -2;
                goto done;
            }
            skip_verify = (a2 & 1);
        } else {
            if (!api || !api->stage_buf || a1 < 1 || a1 > 512) { rc = -3; goto done; }
            be_src = api->stage_buf;
            n_words = (uint32_t)a1;
            if (a2 & 1) {
                sram_base = 0x1000U;
                sram_end  = 0x11ffU;
                bank_sel  = 0x1000U;
            }
            skip_verify = (a2 & 2);
        }

        /* 1. Stop TG sequencer cleanly (stock sequence: 0x1400=0, set 0x1429 bank) */
        tg_chip0_write(0x1400U, 0x0000U, &timeouts);
        tg_chip0_write(0x1429U, bank_sel, &timeouts);

        /* 2. Upload program words to Chip 0 TG SRAM + trailing bank end-marker */
        for (uint32_t i = 0U; i < n_words; i++) {
            uint16_t w = read_u16_src(u16_src, be_src, i);
            tg_chip0_write((uint16_t)(sram_base + i), w, &timeouts);
        }
        tg_chip0_write(sram_end, 0x0000U, &timeouts);

        /* 3. Word-for-word readback verification from Chip 0 TG SRAM */
        if (!skip_verify) {
            for (uint32_t i = 0U; i < n_words; i++) {
                uint16_t exp = read_u16_src(u16_src, be_src, i);
                uint16_t got = tg_chip0_read((uint16_t)(sram_base + i), &timeouts);
                if (got != exp) {
                    if (mismatches == 0U) {
                        first_mis = (i << 16) | (uint32_t)got;
                        first_exp = (uint32_t)exp;
                    }
                    mismatches++;
                }
            }
        }

        /* 4. Restore 0x1429=0 and re-enable TG (0x1400=1) matching stock boot tail */
        tg_chip0_write(0x1429U, 0x0000U, &timeouts);
        tg_chip0_write(0x1400U, 0x0001U, &timeouts);
        reg1400_after = tg_chip0_read(0x1400U, &timeouts);
        rc = (timeouts != 0U) ? -10 : (int32_t)mismatches;
    } else if (op == 3) {
        if (!api || !api->stage_buf || a1 < 1 || a1 > 512) { rc = -4; goto done; }
        uint16_t sram_base = (a2 & 1) ? 0x1000U : 0x1200U;
        uint16_t bank_sel  = (a2 & 1) ? 0x1000U : 0x0000U;
        n_words = (uint32_t)a1;
        if (a3 != 0) tg_chip0_write(0x1400U, 0x0000U, &timeouts);
        tg_chip0_write(0x1429U, bank_sel, &timeouts);
        for (uint32_t i = 0U; i < n_words; i++) {
            uint16_t got = tg_chip0_read((uint16_t)(sram_base + i), &timeouts);
            api->stage_buf[i * 2U]      = (uint8_t)(got >> 8);
            api->stage_buf[i * 2U + 1U] = (uint8_t)(got & 0xffU);
        }
        tg_chip0_write(0x1429U, 0x0000U, &timeouts);
        if (a3 != 0) tg_chip0_write(0x1400U, 0x0001U, &timeouts);
        reg1400_after = tg_chip0_read(0x1400U, &timeouts);
        rc = (timeouts != 0U) ? -10 : 0;
    } else if (op == 4) {
        const uint16_t *u16_src = get_preset(a1, &n_words);
        if (!u16_src) { rc = -5; goto done; }
        tg_chip0_write(0x1429U, 0x0000U, &timeouts);
        for (uint32_t i = 0U; i < n_words; i++) {
            uint16_t exp = u16_src[i];
            uint16_t got = tg_chip0_read((uint16_t)(0x1200U + i), &timeouts);
            if (got != exp) {
                if (mismatches == 0U) {
                    first_mis = (i << 16) | (uint32_t)got;
                    first_exp = (uint32_t)exp;
                }
                mismatches++;
            }
        }
        reg1400_after = tg_chip0_read(0x1400U, &timeouts);
        rc = (timeouts != 0U) ? -10 : (int32_t)mismatches;
    } else {
        rc = -99;
    }

done:
    if (api && api->out_regs) {
        uint32_t t1 = (api->uptime_ms) ? api->uptime_ms() : t0;
        api->out_regs[0] = (int32_t)n_words;
        api->out_regs[1] = (int32_t)mismatches;
        api->out_regs[2] = (int32_t)first_mis;
        api->out_regs[3] = (int32_t)first_exp;
        api->out_regs[4] = (int32_t)reg1400_after;
        api->out_regs[5] = (int32_t)(t1 - t0);
        api->out_regs[7] = (int32_t)timeouts;
    }
    return rc;
}
