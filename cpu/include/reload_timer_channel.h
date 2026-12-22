#ifndef K10D_RELOAD_TIMER_CHANNEL_H
#define K10D_RELOAD_TIMER_CHANNEL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

/*
 * BaseTimerChannelConfig (0x20 bytes, 8 words) — stack/heap configuration block
 * used by ReloadTimerSubsysMgr to construct the two base interval timer channels
 * (cls_105a04cc, channels[0..1], MMIO 0x50..0x5e).
 */
typedef struct BaseTimerChannelConfig {
    uint32_t pin_a;       /* +0x00: service 0x42+i */
    uint32_t pin_b;       /* +0x04: service 0x45+i */
    uint32_t tmcsr_addr;  /* +0x08: reg_base + 6 */
    uint32_t tmrlr_addr;  /* +0x0c: reg_base + 0 */
    uint32_t aux_addr;    /* +0x10: reg_base + 4 */
    uint32_t tmr_addr;    /* +0x14: reg_base + 2 */
    int32_t  service_id;  /* +0x18: 0x8a+i */
    uint32_t irq_num;     /* +0x1c: 9+i */
} BaseTimerChannelConfig;
_Static_assert(sizeof(BaseTimerChannelConfig) == 0x20, "BaseTimerChannelConfig size");
_Static_assert(offsetof(BaseTimerChannelConfig, pin_a)      == 0x00, "BaseTimerChannelConfig.pin_a");
_Static_assert(offsetof(BaseTimerChannelConfig, pin_b)      == 0x04, "BaseTimerChannelConfig.pin_b");
_Static_assert(offsetof(BaseTimerChannelConfig, tmcsr_addr) == 0x08, "BaseTimerChannelConfig.tmcsr_addr");
_Static_assert(offsetof(BaseTimerChannelConfig, tmrlr_addr) == 0x0c, "BaseTimerChannelConfig.tmrlr_addr");
_Static_assert(offsetof(BaseTimerChannelConfig, aux_addr)   == 0x10, "BaseTimerChannelConfig.aux_addr");
_Static_assert(offsetof(BaseTimerChannelConfig, tmr_addr)   == 0x14, "BaseTimerChannelConfig.tmr_addr");
_Static_assert(offsetof(BaseTimerChannelConfig, service_id) == 0x18, "BaseTimerChannelConfig.service_id");
_Static_assert(offsetof(BaseTimerChannelConfig, irq_num)    == 0x1c, "BaseTimerChannelConfig.irq_num");

/*
 * ReloadTimerChannelConfig (0x24 bytes, 9 words) — configuration block passed
 * to reload_timer_channel_new() for the 4 hardware reload timer channels
 * (0x5c002000..0x5c00203c, service IDs 0x8c..0x8f, IRQs 0x2c..0x2f).
 */
typedef struct ReloadTimerChannelConfig {
    void              *pin_a;       /* +0x00: service 0x28..0x2a (ch 0..2), NULL (ch 3) */
    void              *pin_b;       /* +0x04: auxiliary pin / NULL */
    volatile uint16_t *tmcsr_reg;   /* +0x08: mmio_base + 0x0 (16-bit TMCSR ctrl/status) */
    volatile uint32_t *tmrlr_reg;   /* +0x0c: mmio_base + 0x8 (32-bit TMRLR reload) */
    volatile uint32_t *aux_reg;     /* +0x10: mmio_base + 0xc (32-bit aux register) */
    volatile uint32_t *tmr_reg;     /* +0x14: mmio_base + 0x4 (32-bit TMR counter) */
    int32_t            service_id;  /* +0x18: ServiceRegistry ID (0x8c..0x8f) */
    uint32_t           irq_num;     /* +0x1c: IRQ mux channel (0x2c..0x2f) */
    IrqMuxDriverBase  *irq_mux;     /* +0x20: service 0x0c (ReloadTimerIrqMux) */
} ReloadTimerChannelConfig;
_Static_assert(sizeof(ReloadTimerChannelConfig) == 0x24, "ReloadTimerChannelConfig size");
_Static_assert(offsetof(ReloadTimerChannelConfig, pin_a)      == 0x00, "ReloadTimerChannelConfig.pin_a");
_Static_assert(offsetof(ReloadTimerChannelConfig, pin_b)      == 0x04, "ReloadTimerChannelConfig.pin_b");
_Static_assert(offsetof(ReloadTimerChannelConfig, tmcsr_reg)  == 0x08, "ReloadTimerChannelConfig.tmcsr_reg");
_Static_assert(offsetof(ReloadTimerChannelConfig, tmrlr_reg)  == 0x0c, "ReloadTimerChannelConfig.tmrlr_reg");
_Static_assert(offsetof(ReloadTimerChannelConfig, aux_reg)    == 0x10, "ReloadTimerChannelConfig.aux_reg");
_Static_assert(offsetof(ReloadTimerChannelConfig, tmr_reg)    == 0x14, "ReloadTimerChannelConfig.tmr_reg");
_Static_assert(offsetof(ReloadTimerChannelConfig, service_id) == 0x18, "ReloadTimerChannelConfig.service_id");
_Static_assert(offsetof(ReloadTimerChannelConfig, irq_num)    == 0x1c, "ReloadTimerChannelConfig.irq_num");
_Static_assert(offsetof(ReloadTimerChannelConfig, irq_mux)    == 0x20, "ReloadTimerChannelConfig.irq_mux");

/*
 * ReloadTimerChannel (cls_105a05a0, 0x28 bytes) — Fujitsu FR 32-bit reload
 * timer channel driver. Inherits TimerDriverBase (+0x00..+0x0f; primary vtable
 * 0x105a05a0, secondary IrqSourceSlot vtable 0x105a0620 at +0x08).
 *
 * Clock scaling (33 MHz PCLK):
 *   - microsecond mode: 33 ticks/us (0x21; max 0x7c1f07b us)
 *   - millisecond mode: 2062 ticks/ms (0x80e, prescaler 0x800; max 0x1fc667 ms)
 */
typedef struct ReloadTimerChannel {
    TimerDriverBase    base;        /* +0x00..+0x0f: ServiceBase(+0x00) + IrqSourceSlot(+0x08) */
    void              *pin_a;       /* +0x10: cfg->pin_a */
    void              *pin_b;       /* +0x14: cfg->pin_b */
    volatile uint16_t *tmcsr_reg;   /* +0x18: 16-bit TMCSR control/status register */
    volatile uint32_t *tmrlr_reg;   /* +0x1c: 32-bit TMRLR reload register */
    volatile uint32_t *tmr_reg;     /* +0x20: 32-bit TMR counter register (from cfg->tmr_reg) */
    volatile uint32_t *aux_reg;     /* +0x24: 32-bit aux MMIO register (from cfg->aux_reg) */
} ReloadTimerChannel;
_Static_assert(sizeof(ReloadTimerChannel) == 0x28, "ReloadTimerChannel size");
_Static_assert(offsetof(ReloadTimerChannel, base)                       == 0x00, "ReloadTimerChannel.base");
_Static_assert(offsetof(ReloadTimerChannel, base.base.base.service_id)  == 0x00, "ReloadTimerChannel.service_id");
_Static_assert(offsetof(ReloadTimerChannel, base.base.base.vtable)      == 0x04, "ReloadTimerChannel.vtable");
_Static_assert(offsetof(ReloadTimerChannel, base.base.irq_slot)         == 0x08, "ReloadTimerChannel.irq_slot");
_Static_assert(offsetof(ReloadTimerChannel, base.base.irq_slot.vtable)  == 0x08, "ReloadTimerChannel.irq_slot.vtable");
_Static_assert(offsetof(ReloadTimerChannel, pin_a)                      == 0x10, "ReloadTimerChannel.pin_a");
_Static_assert(offsetof(ReloadTimerChannel, pin_b)                      == 0x14, "ReloadTimerChannel.pin_b");
_Static_assert(offsetof(ReloadTimerChannel, tmcsr_reg)                  == 0x18, "ReloadTimerChannel.tmcsr_reg");
_Static_assert(offsetof(ReloadTimerChannel, tmrlr_reg)                  == 0x1c, "ReloadTimerChannel.tmrlr_reg");
_Static_assert(offsetof(ReloadTimerChannel, tmr_reg)                    == 0x20, "ReloadTimerChannel.tmr_reg");
_Static_assert(offsetof(ReloadTimerChannel, aux_reg)                    == 0x24, "ReloadTimerChannel.aux_reg");

/* BaseTimerChannelConfig helpers (0x1043c1d4..0x1043c20c) */
void base_timer_channel_config_new(BaseTimerChannelConfig *cfg);
void base_timer_channel_config_delete(BaseTimerChannelConfig *cfg, uint32_t flags);

/* ReloadTimerChannel lifecycle and virtual methods (0x1043c224..0x1043c4d8) */
ReloadTimerChannel *reload_timer_channel_new(ReloadTimerChannel *self, const ReloadTimerChannelConfig *cfg);
void     reload_timer_channel_delete(ReloadTimerChannel *self, uint32_t flags);
uint32_t reload_timer_channel_init(void);
uint32_t reload_timer_channel_start(ReloadTimerChannel *self);
uint32_t reload_timer_channel_stop_noop(uint32_t arg);
void     reload_timer_channel_irq_handler(ReloadTimerChannel *self, uint32_t irq_arg);
void     reload_timer_channel_stop(ReloadTimerChannel *self);
uint32_t reload_timer_channel_delay_us(ReloadTimerChannel *self, uint32_t us);
uint32_t reload_timer_channel_delay_ms(ReloadTimerChannel *self, uint32_t ms);
uint32_t reload_timer_channel_start_us(ReloadTimerChannel *self, uint32_t us, int32_t reload_mode, int32_t irq_en);
uint32_t reload_timer_channel_start_ms(ReloadTimerChannel *self, uint32_t ms, int32_t reload_mode, int32_t irq_en);
bool     reload_timer_channel_is_underflow(ReloadTimerChannel *self);
uint32_t reload_timer_channel_clear_underflow(ReloadTimerChannel *self);
uint32_t reload_timer_channel_disable_irq(ReloadTimerChannel *self);
uint32_t reload_timer_channel_get_max_ms(void);
uint32_t reload_timer_channel_get_max_us(void);
void     reload_timer_channel_trigger(ReloadTimerChannel *self);
void     reload_timer_channel_set_reload_us(ReloadTimerChannel *self, uint32_t us);

/* ReloadTimerChannelConfig helpers (0x1043c836..0x1043c874) */
void reload_timer_channel_config_new(ReloadTimerChannelConfig *cfg);
void reload_timer_channel_config_delete(ReloadTimerChannelConfig *cfg, uint32_t flags);

/* ReloadTimerChannel low-level register & GPIO pin helpers (0x1043c510..0x1043c816) */
void reload_timer_cfg_prescaler_80(ReloadTimerChannel *self, uint32_t reload_val, int32_t irq_en, uint8_t reload_mode);
void reload_timer_cfg_prescaler_100(ReloadTimerChannel *self, uint32_t reload_val, int32_t irq_en, uint8_t reload_mode);
void reload_timer_cfg_prescaler_180(ReloadTimerChannel *self, uint32_t reload_val, int32_t irq_en, uint8_t reload_mode);
void reload_timer_vcall_slot12(ReloadTimerChannel *self);
void reload_timer_pin_a_clear(ReloadTimerChannel *self);
void reload_timer_pin_a_set(ReloadTimerChannel *self);
void reload_timer_pin_a_input(ReloadTimerChannel *self);
void reload_timer_pin_a_output(ReloadTimerChannel *self);
void reload_timer_pin_b_clear(ReloadTimerChannel *self);
void reload_timer_pin_b_set(ReloadTimerChannel *self);
void reload_timer_pin_b_input(ReloadTimerChannel *self);
void reload_timer_pin_b_output(ReloadTimerChannel *self);
void reload_timer_pin_b_gpio_mode(ReloadTimerChannel *self);
void reload_timer_pin_b_periph_mode(ReloadTimerChannel *self);
void reload_timer_set_tmcsr_1000(ReloadTimerChannel *self, uint16_t val);
void reload_timer_set_reload_mode(ReloadTimerChannel *self, int32_t enable);
void reload_timer_set_csl_bits(ReloadTimerChannel *self, uint16_t csl);
void reload_timer_set_mod_bits(ReloadTimerChannel *self, uint16_t mod);
void reload_timer_set_irq_enable(ReloadTimerChannel *self, int32_t enable);
void reload_timer_set_outl(ReloadTimerChannel *self, int32_t enable);
void reload_timer_clear_uf_a(ReloadTimerChannel *self);
void reload_timer_clear_uf_b(ReloadTimerChannel *self);
void reload_timer_set_trg(ReloadTimerChannel *self, int32_t enable);
void reload_timer_set_cnte(ReloadTimerChannel *self, int32_t enable);
bool reload_timer_is_uf_set(ReloadTimerChannel *self);
void reload_timer_set_csl_bits_alt(ReloadTimerChannel *self, uint16_t csl);
void reload_timer_configure(ReloadTimerChannel *self, uint32_t reload_val, uint32_t csl, int32_t irq_en, uint8_t reload_mode);
void reload_timer_delay_busywait(ReloadTimerChannel *self, uint32_t count, uint16_t prescaler);
void reload_timer_rmw_tmcsr(ReloadTimerChannel *self, uint16_t val, uint16_t mask);

#endif /* K10D_RELOAD_TIMER_CHANNEL_H */
