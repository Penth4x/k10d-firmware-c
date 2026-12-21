#ifndef K10D_SDHC_REGS_H
#define K10D_SDHC_REGS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "rtos_mutex.h"

/*
 * SdhciMmio (0x44 bytes, base 0x67000000) — standard SD Host Controller
 * Specification v1.0 memory-mapped register block.
 */
typedef struct SdhciMmio {
    uint32_t sdma_addr;           /* +0x00 */
    uint16_t block_size;          /* +0x04: bits 0..11 = transfer block size */
    uint16_t block_count;         /* +0x06 */
    uint32_t argument;            /* +0x08 */
    uint16_t transfer_mode;       /* +0x0c: mask 0x37 */
    uint16_t command;             /* +0x0e: cmd idx + response/CRC/index flags */
    uint32_t response[4];         /* +0x10..+0x1f: response words 0..3 */
    uint32_t buffer_data_port;    /* +0x20 */
    uint32_t present_state;       /* +0x24: CMD/DAT inhibit, card detect, WP, DAT lines */
    uint8_t  host_control;        /* +0x28: bit0=LED, bit1=4-bit, bit2=HS (mutex-guarded) */
    uint8_t  power_control;       /* +0x29: bit0=bus power, bits1..3=voltage */
    uint8_t  block_gap_control;   /* +0x2a */
    uint8_t  wakeup_control;      /* +0x2b */
    uint16_t clock_control;       /* +0x2c: bit0=int clk, bit1=stable, bit2=sdclk, [15:8]=div */
    uint8_t  timeout_control;     /* +0x2e: bits0..3=data timeout */
    uint8_t  software_reset;      /* +0x2f: bit0=all, bit1=cmd, bit2=dat */
    uint16_t normal_int_status;   /* +0x30: mask 0x81ff (bit15=err int) */
    uint16_t error_int_status;    /* +0x32: mask 0x01ff */
    uint16_t normal_int_stat_en;  /* +0x34: mask 0x81ff */
    uint16_t error_int_stat_en;   /* +0x36: mask 0x01ff */
    uint16_t normal_int_sig_en;   /* +0x38: mask 0x81ff */
    uint16_t error_int_sig_en;    /* +0x3a: mask 0x01ff */
    uint16_t auto_cmd12_err_stat; /* +0x3c */
    uint16_t _pad_3e;             /* +0x3e */
    uint16_t capabilities_lo;     /* +0x40: bit7=timeout clk unit */
    uint16_t capabilities_hi;     /* +0x42: bit8=3.3V, bit9=3.0V, bit10=1.8V */
} SdhciMmio;

_Static_assert(sizeof(SdhciMmio) == 0x44, "SdhciMmio size");
_Static_assert(offsetof(SdhciMmio, block_size)         == 0x04, "SdhciMmio.block_size");
_Static_assert(offsetof(SdhciMmio, block_count)        == 0x06, "SdhciMmio.block_count");
_Static_assert(offsetof(SdhciMmio, argument)           == 0x08, "SdhciMmio.argument");
_Static_assert(offsetof(SdhciMmio, transfer_mode)      == 0x0c, "SdhciMmio.transfer_mode");
_Static_assert(offsetof(SdhciMmio, command)            == 0x0e, "SdhciMmio.command");
_Static_assert(offsetof(SdhciMmio, response)           == 0x10, "SdhciMmio.response");
_Static_assert(offsetof(SdhciMmio, buffer_data_port)   == 0x20, "SdhciMmio.buffer_data_port");
_Static_assert(offsetof(SdhciMmio, present_state)      == 0x24, "SdhciMmio.present_state");
_Static_assert(offsetof(SdhciMmio, host_control)       == 0x28, "SdhciMmio.host_control");
_Static_assert(offsetof(SdhciMmio, power_control)      == 0x29, "SdhciMmio.power_control");
_Static_assert(offsetof(SdhciMmio, clock_control)      == 0x2c, "SdhciMmio.clock_control");
_Static_assert(offsetof(SdhciMmio, timeout_control)    == 0x2e, "SdhciMmio.timeout_control");
_Static_assert(offsetof(SdhciMmio, software_reset)     == 0x2f, "SdhciMmio.software_reset");
_Static_assert(offsetof(SdhciMmio, normal_int_status)  == 0x30, "SdhciMmio.normal_int_status");
_Static_assert(offsetof(SdhciMmio, error_int_status)   == 0x32, "SdhciMmio.error_int_status");
_Static_assert(offsetof(SdhciMmio, normal_int_stat_en) == 0x34, "SdhciMmio.normal_int_stat_en");
_Static_assert(offsetof(SdhciMmio, error_int_stat_en)  == 0x36, "SdhciMmio.error_int_stat_en");
_Static_assert(offsetof(SdhciMmio, normal_int_sig_en)  == 0x38, "SdhciMmio.normal_int_sig_en");
_Static_assert(offsetof(SdhciMmio, error_int_sig_en)   == 0x3a, "SdhciMmio.error_int_sig_en");
_Static_assert(offsetof(SdhciMmio, capabilities_lo)    == 0x40, "SdhciMmio.capabilities_lo");
_Static_assert(offsetof(SdhciMmio, capabilities_hi)    == 0x42, "SdhciMmio.capabilities_hi");

/*
 * SdhcRegs (0x0c bytes) — SDHCI Host Controller register HAL wrapper combining
 * an embedded RtosMutex (+0x00..+0x07) and the MMIO base pointer (+0x08).
 */
typedef struct SdhcRegs {
    RtosMutex           lock; /* +0x00..+0x07: protects host_control RMW */
    volatile SdhciMmio *mmio; /* +0x08..+0x0b: SDHCI register base (0x67000000) */
} SdhcRegs;

_Static_assert(sizeof(SdhcRegs) == 0x0c, "SdhcRegs size");
_Static_assert(offsetof(SdhcRegs, lock) == 0x00, "SdhcRegs.lock");
_Static_assert(offsetof(SdhcRegs, mmio) == 0x08, "SdhcRegs.mmio");

uint32_t sdhc_regs_init_lock(SdhcRegs *self);
void     sdhc_set_block_size(SdhcRegs *self, uint16_t block_size);
void     sdhc_set_block_count(SdhcRegs *self, uint16_t block_count);
void     sdhc_write_argument(SdhcRegs *self, uint32_t arg);
void     sdhc_write_transfer_mode(SdhcRegs *self, uint16_t mode);
void     sdhc_write_command(SdhcRegs *self, uint16_t cmd);
uint16_t sdhc_command_response_bits(SdhcRegs *self);
uint32_t sdhc_read_response0(SdhcRegs *self);
uint32_t sdhc_read_response1(SdhcRegs *self);
uint32_t sdhc_read_response2(SdhcRegs *self);
uint32_t sdhc_read_response3(SdhcRegs *self);
int      sdhc_buffer_port_addr(SdhcRegs *self);
bool     sdhc_dat_lines_nonzero(SdhcRegs *self);
bool     sdhc_is_card_state_stable(SdhcRegs *self);
bool     sdhc_is_write_protected(SdhcRegs *self);
bool     sdhc_is_card_inserted(SdhcRegs *self);
bool     sdhc_is_dat_ready(SdhcRegs *self);
bool     sdhc_is_cmd_ready(SdhcRegs *self);
uint32_t sdhc_read_present_state(SdhcRegs *self);
void     sdhc_set_high_speed(SdhcRegs *self, int enable);
void     sdhc_set_data_width(SdhcRegs *self, uint8_t width_bits);
void     sdhc_set_led(SdhcRegs *self, int enable);
uint8_t  sdhc_get_high_speed(SdhcRegs *self);
uint8_t  sdhc_get_data_width(SdhcRegs *self);
uint8_t  sdhc_get_led(SdhcRegs *self);
void     sdhc_set_bus_voltage(SdhcRegs *self, uint8_t volt_bits);
void     sdhc_set_bus_power(SdhcRegs *self, int enable);
void     sdhc_set_clock_divider(SdhcRegs *self, int16_t divider);
void     sdhc_set_sd_clock_enable(SdhcRegs *self, int enable);
bool     sdhc_is_sd_clock_enabled(SdhcRegs *self);
bool     sdhc_is_internal_clock_stable(SdhcRegs *self);
void     sdhc_set_internal_clock_enable(SdhcRegs *self, int enable);
void     sdhc_set_timeout_counter(SdhcRegs *self, uint8_t timeout_val);
void     sdhc_set_reset_dat(SdhcRegs *self, int assert_rst);
bool     sdhc_is_reset_dat_active(SdhcRegs *self);
void     sdhc_set_reset_cmd(SdhcRegs *self, int assert_rst);
bool     sdhc_is_reset_cmd_active(SdhcRegs *self);
void     sdhc_set_reset_all(SdhcRegs *self, int assert_rst);
bool     sdhc_is_reset_all_active(SdhcRegs *self);
uint16_t sdhc_read_int_status(SdhcRegs *self);
void     sdhc_ack_int_status(SdhcRegs *self, uint16_t mask);
bool     sdhc_error_interrupt_pending(SdhcRegs *self);
uint16_t sdhc_read_err_int_status(SdhcRegs *self);
void     sdhc_ack_err_int_status(SdhcRegs *self, uint16_t mask);
void     sdhc_enable_int_status(SdhcRegs *self, uint16_t mask);
void     sdhc_enable_int_signal(SdhcRegs *self, uint16_t mask);
void     sdhc_disable_int_signal(SdhcRegs *self, uint16_t mask);
void     sdhc_enable_err_int_status(SdhcRegs *self, uint16_t mask);
void     sdhc_disable_err_int_status(SdhcRegs *self, uint16_t mask);
void     sdhc_disable_err_int_signal(SdhcRegs *self, uint16_t mask);
bool     sdhc_cap_timeout_clk_mhz(SdhcRegs *self);
bool     sdhc_cap_voltage_1v8(SdhcRegs *self);
bool     sdhc_cap_voltage_3v0(SdhcRegs *self);
bool     sdhc_cap_voltage_3v3(SdhcRegs *self);

#endif /* K10D_SDHC_REGS_H */
