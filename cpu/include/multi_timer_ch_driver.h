/* ---------------------------------------------------------------------------
 * multi_timer_ch_driver.h — MultiTimerChDriver (cls_105a09fc, 0x60 B)
 *                           & MultiTimerChConfig (0x50 B)
 *
 * FR30 / PRIME 12-channel multi-timer / PWM channel driver (3 groups x 4 ch
 * at 0x5c003000 + group*0x80; services 0x90..0x9b, IRQs 0x31..0x3c).
 * 39 functions (-39 funcs.h prototypes).
 * --------------------------------------------------------------------------- */
#ifndef K10D_MULTI_TIMER_CH_DRIVER_H
#define K10D_MULTI_TIMER_CH_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"
#include "multi_timer_irq_mux.h"
#include "gpio_pin_driver.h"
#include "rtos_mutex.h"

typedef struct MultiTimerChConfig {
    GpioPinDriver     *pin_in;        /* +0x00: input/trigger GPIO pin (or NULL) */
    GpioPinDriver     *pin_out;       /* +0x04: output GPIO pin (or NULL) */
    volatile uint16_t *reg_clk_sel;   /* +0x08: group +0x00 clock select register */
    volatile uint16_t *reg_ch_enable; /* +0x0c: group +0x02 channel enable register */
    volatile uint16_t *reg_ch_04;     /* +0x10: group +0x04 + ch*8 */
    volatile uint16_t *reg_period;    /* +0x14: group +0x06 + ch*8 (16-bit full-mask RMW) */
    volatile uint16_t *reg_duty;      /* +0x18: group +0x08 + ch*8 (16-bit full-mask RMW) */
    volatile uint16_t *reg_ctrl;      /* +0x1c: group +0x0a + ch*8 control/status reg */
    volatile uint8_t  *reg_mode_27;   /* +0x20: group +0x27 2-bit/ch mode byte */
    volatile uint16_t *reg_ch_28;     /* +0x24: group +0x28 + ch*4 */
    volatile uint16_t *reg_ch_2a;     /* +0x28: group +0x2a + ch*4 */
    volatile uint16_t *reg_ch_40;     /* +0x2c: group +0x40 + ch*4 */
    volatile uint16_t *reg_ch_42;     /* +0x30: group +0x42 + ch*4 */
    volatile uint16_t *reg_grp_50;    /* +0x34: group +0x50 control register */
    uint32_t           channel_idx;   /* +0x38: channel index within group (0..3) */
    int32_t            group_idx;     /* +0x3c: timer group index (0..2) */
    int32_t            service_id;    /* +0x40: ServiceRegistry ID (0x90..0x9b) */
    uint32_t           irq_channel;   /* +0x44: MultiTimerIrqMux channel (0x31..0x3c) */
    RtosMutex         *lock;          /* +0x48: per-group shared-register mutex */
    MultiTimerIrqMux  *irq_mux;       /* +0x4c: MultiTimerIrqMux (service 0x0d) */
} MultiTimerChConfig;

_Static_assert(sizeof(MultiTimerChConfig) == 0x50, "MultiTimerChConfig size");
_Static_assert(offsetof(MultiTimerChConfig, pin_in)      == 0x00, "pin_in");
_Static_assert(offsetof(MultiTimerChConfig, reg_clk_sel) == 0x08, "reg_clk_sel");
_Static_assert(offsetof(MultiTimerChConfig, reg_period)  == 0x14, "reg_period");
_Static_assert(offsetof(MultiTimerChConfig, reg_ctrl)    == 0x1c, "reg_ctrl");
_Static_assert(offsetof(MultiTimerChConfig, reg_mode_27) == 0x20, "reg_mode_27");
_Static_assert(offsetof(MultiTimerChConfig, reg_grp_50)  == 0x34, "reg_grp_50");
_Static_assert(offsetof(MultiTimerChConfig, channel_idx) == 0x38, "channel_idx");
_Static_assert(offsetof(MultiTimerChConfig, group_idx)   == 0x3c, "group_idx");
_Static_assert(offsetof(MultiTimerChConfig, service_id)  == 0x40, "service_id");
_Static_assert(offsetof(MultiTimerChConfig, irq_channel) == 0x44, "irq_channel");
_Static_assert(offsetof(MultiTimerChConfig, lock)        == 0x48, "lock");
_Static_assert(offsetof(MultiTimerChConfig, irq_mux)     == 0x4c, "irq_mux");

typedef struct MultiTimerChDriver {
    IrqSourceDriverBase  base;          /* +0x00..+0x0f: ServiceBase + IrqSourceSlot (vtbl 0x105a09fc / 0x105a0a2c) */
    GpioPinDriver       *pin_in;        /* +0x10 */
    GpioPinDriver       *pin_out;       /* +0x14 */
    volatile uint16_t   *reg_clk_sel;   /* +0x18 */
    volatile uint16_t   *reg_ch_enable; /* +0x1c */
    volatile uint16_t   *reg_ch_04;     /* +0x20 */
    volatile uint16_t   *reg_period;    /* +0x24 */
    volatile uint16_t   *reg_duty;      /* +0x28 */
    volatile uint16_t   *reg_ctrl;      /* +0x2c */
    volatile uint8_t    *reg_mode_27;   /* +0x30 */
    volatile uint16_t   *reg_ch_28;     /* +0x34 */
    volatile uint16_t   *reg_ch_2a;     /* +0x38 */
    volatile uint16_t   *reg_ch_40;     /* +0x3c */
    volatile uint16_t   *reg_ch_42;     /* +0x40 */
    volatile uint16_t   *reg_grp_50;    /* +0x44 */
    uint32_t             channel_idx;   /* +0x48: 0..3 */
    uint32_t             shift_2x;      /* +0x4c: channel_idx << 1 */
    uint32_t             shift_4x;      /* +0x50: channel_idx << 2 */
    int32_t              group_idx;     /* +0x54: 0..2 */
    RtosMutex           *lock;          /* +0x58 */
    MultiTimerIrqMux    *irq_mux;       /* +0x5c */
} MultiTimerChDriver;

_Static_assert(sizeof(MultiTimerChDriver) == 0x60, "MultiTimerChDriver size");
_Static_assert(offsetof(MultiTimerChDriver, base)          == 0x00, "base");
_Static_assert(offsetof(MultiTimerChDriver, pin_in)        == 0x10, "pin_in");
_Static_assert(offsetof(MultiTimerChDriver, pin_out)       == 0x14, "pin_out");
_Static_assert(offsetof(MultiTimerChDriver, reg_clk_sel)   == 0x18, "reg_clk_sel");
_Static_assert(offsetof(MultiTimerChDriver, reg_ch_enable) == 0x1c, "reg_ch_enable");
_Static_assert(offsetof(MultiTimerChDriver, reg_period)    == 0x24, "reg_period");
_Static_assert(offsetof(MultiTimerChDriver, reg_duty)      == 0x28, "reg_duty");
_Static_assert(offsetof(MultiTimerChDriver, reg_ctrl)      == 0x2c, "reg_ctrl");
_Static_assert(offsetof(MultiTimerChDriver, reg_mode_27)   == 0x30, "reg_mode_27");
_Static_assert(offsetof(MultiTimerChDriver, reg_grp_50)    == 0x44, "reg_grp_50");
_Static_assert(offsetof(MultiTimerChDriver, channel_idx)   == 0x48, "channel_idx");
_Static_assert(offsetof(MultiTimerChDriver, shift_2x)      == 0x4c, "shift_2x");
_Static_assert(offsetof(MultiTimerChDriver, shift_4x)      == 0x50, "shift_4x");
_Static_assert(offsetof(MultiTimerChDriver, group_idx)     == 0x54, "group_idx");
_Static_assert(offsetof(MultiTimerChDriver, lock)          == 0x58, "lock");
_Static_assert(offsetof(MultiTimerChDriver, irq_mux)       == 0x5c, "irq_mux");

/* Lifecycle & vtable slots */
MultiTimerChDriver *multi_timer_ch_driver_new(MultiTimerChDriver *self, const MultiTimerChConfig *cfg);
void     multi_timer_ch_driver_delete(MultiTimerChDriver *self, uint32_t flags);
uint32_t multi_timer_ch_driver_is_ready(void);
uint32_t multi_timer_ch_driver_init(MultiTimerChDriver *self);
uint32_t multi_timer_ch_driver_vslot_noop_1043ebd2(uint32_t self_raw);
void     multi_timer_ch_driver_handle_irq(MultiTimerChDriver *self, uint32_t arg);

/* Timer / PWM configuration & control */
bool     multi_timer_ch_driver_start_pwm(MultiTimerChDriver *self, uint32_t clk_div, int32_t period, int32_t duty);
void     multi_timer_ch_driver_reset_regs(MultiTimerChDriver *self);
void     multi_timer_ch_driver_stop(MultiTimerChDriver *self);
void     multi_timer_ch_driver_start(MultiTimerChDriver *self);
void     multi_timer_ch_driver_stop_alias(MultiTimerChDriver *self);
void     multi_timer_ch_driver_trigger(MultiTimerChDriver *self);
void     multi_timer_ch_driver_write_period(MultiTimerChDriver *self, uint16_t period);
void     multi_timer_ch_driver_write_duty(MultiTimerChDriver *self, uint16_t duty);
void     multi_timer_ch_driver_disable_irq_bit(MultiTimerChDriver *self);
void     multi_timer_ch_driver_enable_irq_bit(MultiTimerChDriver *self);
void     multi_timer_ch_driver_disable_output(MultiTimerChDriver *self);
void     multi_timer_ch_driver_enable_output(MultiTimerChDriver *self);
void     multi_timer_ch_driver_set_polarity(MultiTimerChDriver *self, int32_t high);
void     multi_timer_ch_driver_clear_irq_flag(MultiTimerChDriver *self);
void     multi_timer_ch_driver_pin_in_write_data(MultiTimerChDriver *self, uint32_t val);
void     multi_timer_ch_driver_pin_in_write_dir(MultiTimerChDriver *self, uint32_t val);
void     multi_timer_ch_driver_pin_in_write_func(MultiTimerChDriver *self, uint32_t val);
void     multi_timer_ch_driver_pin_out_write_data(MultiTimerChDriver *self, uint32_t val);
void     multi_timer_ch_driver_pin_out_write_dir(MultiTimerChDriver *self, uint32_t val);
void     multi_timer_ch_driver_pin_out_write_func(MultiTimerChDriver *self, uint32_t val);
void     multi_timer_ch_driver_set_clk_div(MultiTimerChDriver *self, uint16_t div_bits);
void     multi_timer_ch_driver_set_mode_bits(MultiTimerChDriver *self, uint16_t mode_bits);
void     multi_timer_ch_driver_set_clk_sel(MultiTimerChDriver *self, uint32_t sel);
void     multi_timer_ch_driver_set_mode_27(MultiTimerChDriver *self, uint32_t mode);
void     multi_timer_ch_driver_set_reload_bits(MultiTimerChDriver *self, uint16_t bits);
void     multi_timer_ch_driver_lock(MultiTimerChDriver *self);
void     multi_timer_ch_driver_unlock(MultiTimerChDriver *self);
void     multi_timer_ch_driver_update_ctrl(MultiTimerChDriver *self, uint16_t val, uint16_t mask);

/* MultiTimerChConfig lifecycle */
void     multi_timer_ch_config_new(MultiTimerChConfig *cfg);
void     multi_timer_ch_config_delete(MultiTimerChConfig *cfg, uint32_t flags);

/* Companion trailing vtable stubs */
uint32_t multi_timer_ch_vslot_ret1_1043fafc(void);
uint32_t multi_timer_ch_vslot_ret1_1043fb00(void);
uint32_t multi_timer_ch_vslot_noop_1043fb04(uint32_t self_raw);

#endif /* K10D_MULTI_TIMER_CH_DRIVER_H */
