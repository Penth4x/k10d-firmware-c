#ifndef K10D_BASE_TIMER_CHANNEL_H
#define K10D_BASE_TIMER_CHANNEL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"
#include "gpio_pin_driver.h"
#include "reload_timer_channel.h"

/*
 * BaseTimerChannel (cls_105a04cc, 0x28 bytes, 46 methods) — Fujitsu FR30 on-chip
 * 16-bit base reload timer channel driver (channels[0..1], MMIO 0x50..0x5e,
 * service IDs 0x8a..0x8b, IRQs 9..10).
 *
 * Inherits TimerDriverBase (+0x00..+0x0f; primary vtable 0x105a04cc, secondary
 * IrqSourceSlot vtable 0x105a054c at +0x08).
 *
 * Clock scaling (33 MHz PCLK, 16-bit reload register):
 *   - microsecond mode: 33 ticks/us (0x21; max 0x7c1 = 1985 us)
 *   - millisecond mode: 1031 ticks/ms (0x407, prescaler 0xa00; max 0x3f = 63 ms)
 *
 * Consolidated from cpu/src/126_companion_spi_driver/ (0x1043bc1e..0x1043c1b4).
 */
typedef struct BaseTimerChannel {
    TimerDriverBase    base;        /* +0x00..+0x0f: ServiceBase(+0x00) + IrqSourceSlot(+0x08) */
    GpioPinDriver     *pin_a;       /* +0x10: cfg->pin_a (service 0x42+i) */
    GpioPinDriver     *pin_b;       /* +0x14: cfg->pin_b (service 0x45+i) */
    volatile uint16_t *tmcsr_reg;   /* +0x18: 16-bit TMCSR control/status (reg_base + 6) */
    volatile uint16_t *tmrlr_reg;   /* +0x1c: 16-bit TMRLR reload register (reg_base + 0) */
    volatile uint16_t *tmr_reg;     /* +0x20: 16-bit TMR counter register (cfg->tmr_addr, reg_base + 2) */
    volatile uint16_t *aux_reg;     /* +0x24: 16-bit aux register (cfg->aux_addr, reg_base + 4) */
} BaseTimerChannel;

_Static_assert(sizeof(BaseTimerChannel) == 0x28, "BaseTimerChannel size");
_Static_assert(offsetof(BaseTimerChannel, base)                      == 0x00, "BaseTimerChannel.base");
_Static_assert(offsetof(BaseTimerChannel, base.base.base.service_id) == 0x00, "BaseTimerChannel.service_id");
_Static_assert(offsetof(BaseTimerChannel, base.base.base.vtable)     == 0x04, "BaseTimerChannel.vtable");
_Static_assert(offsetof(BaseTimerChannel, base.base.irq_slot)        == 0x08, "BaseTimerChannel.irq_slot");
_Static_assert(offsetof(BaseTimerChannel, base.base.irq_slot.vtable) == 0x08, "BaseTimerChannel.irq_slot.vtable");
_Static_assert(offsetof(BaseTimerChannel, pin_a)                     == 0x10, "BaseTimerChannel.pin_a");
_Static_assert(offsetof(BaseTimerChannel, pin_b)                     == 0x14, "BaseTimerChannel.pin_b");
_Static_assert(offsetof(BaseTimerChannel, tmcsr_reg)                 == 0x18, "BaseTimerChannel.tmcsr_reg");
_Static_assert(offsetof(BaseTimerChannel, tmrlr_reg)                 == 0x1c, "BaseTimerChannel.tmrlr_reg");
_Static_assert(offsetof(BaseTimerChannel, tmr_reg)                   == 0x20, "BaseTimerChannel.tmr_reg");
_Static_assert(offsetof(BaseTimerChannel, aux_reg)                   == 0x24, "BaseTimerChannel.aux_reg");

/* Lifecycle & vtable methods (0x1043bc1e..0x1043be9a) */
BaseTimerChannel *base_timer_channel_new(BaseTimerChannel *self, const BaseTimerChannelConfig *cfg);
void     base_timer_channel_delete(BaseTimerChannel *self, uint32_t flags);
uint32_t base_timer_channel_init(void);
uint32_t base_timer_channel_start(BaseTimerChannel *self);
uint32_t base_timer_channel_stop_noop(uint32_t arg);
uint32_t base_timer_channel_irq_handler(BaseTimerChannel *self, uint32_t irq_arg);
void     base_timer_channel_stop(BaseTimerChannel *self);
bool     base_timer_channel_delay_us(BaseTimerChannel *self, uint32_t us);
bool     base_timer_channel_delay_ms(BaseTimerChannel *self, uint32_t ms);
bool     base_timer_channel_start_us(BaseTimerChannel *self, uint32_t us, uint32_t irq_en, uint32_t reload_mode);
bool     base_timer_channel_start_ms(BaseTimerChannel *self, uint32_t ms, uint32_t irq_en, uint32_t reload_mode);
bool     base_timer_channel_is_underflow(BaseTimerChannel *self);
uint32_t base_timer_channel_clear_underflow(BaseTimerChannel *self);
uint32_t base_timer_channel_disable_irq(BaseTimerChannel *self);
uint32_t base_timer_channel_get_max_ms(void);
uint32_t base_timer_channel_get_max_us(void);

/* External-clock / trigger & GPIO pin control methods (0x1043bea0..0x1043bfd0) */
void     base_timer_channel_start_ext_mode_1(BaseTimerChannel *self, uint16_t reload_val, uint32_t irq_en, uint8_t reload_mode);
void     base_timer_channel_start_ext_mode_2(BaseTimerChannel *self, uint16_t reload_val, uint32_t irq_en, uint8_t reload_mode);
void     base_timer_channel_start_ext_mode_3(BaseTimerChannel *self, uint16_t reload_val, uint32_t irq_en, uint8_t reload_mode);
void     base_timer_channel_vcall_disable_irq(BaseTimerChannel *self);
void     base_timer_channel_pin_a_clear_data(BaseTimerChannel *self);
void     base_timer_channel_pin_a_set_data(BaseTimerChannel *self);
void     base_timer_channel_pin_a_set_input(BaseTimerChannel *self);
void     base_timer_channel_pin_a_set_output(BaseTimerChannel *self);
void     base_timer_channel_pin_b_clear_data(BaseTimerChannel *self);
void     base_timer_channel_pin_b_set_data(BaseTimerChannel *self);
void     base_timer_channel_pin_b_set_input(BaseTimerChannel *self);
void     base_timer_channel_pin_b_set_output(BaseTimerChannel *self);
void     base_timer_channel_pin_b_set_gpio_mode(BaseTimerChannel *self);
void     base_timer_channel_pin_b_set_periph_mode(BaseTimerChannel *self);

/* Low-level 16-bit TMCSR bitfield & polling helpers (0x1043bfe6..0x1043c1b4) */
void     base_timer_channel_set_reload_bit(BaseTimerChannel *self, int enable);
void     base_timer_channel_set_mode_bits(BaseTimerChannel *self, uint16_t mode_bits);
void     base_timer_channel_set_prescaler_bits(BaseTimerChannel *self, uint16_t prescaler_bits);
void     base_timer_channel_set_irq_enable(BaseTimerChannel *self, int enable);
void     base_timer_channel_set_outl_bit(BaseTimerChannel *self, int enable);
void     base_timer_channel_set_oute_bit(BaseTimerChannel *self, int enable);
void     base_timer_channel_set_trge_bit(BaseTimerChannel *self, int enable);
void     base_timer_channel_clear_uf_bit(BaseTimerChannel *self);
void     base_timer_channel_clear_uf_and_irq_bits(BaseTimerChannel *self);
void     base_timer_channel_set_cnte_bit(BaseTimerChannel *self, int enable);
void     base_timer_channel_set_trg_bit(BaseTimerChannel *self, int enable);
bool     base_timer_channel_test_uf_bit(BaseTimerChannel *self);
void     base_timer_channel_set_ext_clk_bits(BaseTimerChannel *self, uint16_t clk_bits);
void     base_timer_channel_configure_ext_clock(BaseTimerChannel *self, uint16_t reload_val, uint32_t clk_bits, uint32_t irq_en, uint8_t reload_mode);
void     base_timer_channel_poll_delay(BaseTimerChannel *self, uint16_t reload_val, uint16_t prescaler_bits);
void     base_timer_channel_update_tmcsr_bits(BaseTimerChannel *self, uint16_t val, uint16_t mask);

#endif /* K10D_BASE_TIMER_CHANNEL_H */
