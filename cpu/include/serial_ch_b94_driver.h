/* ---------------------------------------------------------------------------
 * serial_ch_b94_driver.h — SerialChB94Driver (cls_105a0b94, 0x40 B, 47 methods)
 *
 * Fujitsu FR30 on-chip UART/serial channel driver (MMIO 0x60..0x66: SSR/SIDR/
 * SCR/SMR/ESCR, TX IRQ 0x0c, RX IRQ 0x0b, ServiceRegistry ID 0xb2), owned by
 * IoPortASubsysMgr (cls_105a0bec).
 * Inherits IrqSourceDriverBase (+0x00, vtables 0x105a0b94 / 0x105a0bc4).
 * --------------------------------------------------------------------------- */
#ifndef K10D_SERIAL_CH_B94_DRIVER_H
#define K10D_SERIAL_CH_B94_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "irq_driver_base.h"
#include "gpio_pin_driver.h"

typedef struct SerialChB94Config {
    GpioPinDriver    *pin0;       /* +0x00: GPIO pin 0 (ServiceRegistry 0x37) */
    GpioPinDriver    *pin1;       /* +0x04: GPIO pin 1 (ServiceRegistry 0x39) */
    GpioPinDriver    *pin2;       /* +0x08: GPIO pin 2 (ServiceRegistry 0x3b) */
    void             *baud_timer; /* +0x0c: baud reload timer (ServiceRegistry 0xb3) */
    volatile uint8_t *reg_smr;    /* +0x10: FR30 UART SMR  (0x63) */
    volatile uint8_t *reg_scr;    /* +0x14: FR30 UART SCR  (0x62) */
    volatile uint8_t *reg_sidr;   /* +0x18: FR30 UART SIDR (0x61) */
    volatile uint8_t *reg_ssr;    /* +0x1c: FR30 UART SSR  (0x60) */
    volatile uint8_t *reg_escr;   /* +0x20: FR30 UART ESCR (0x66) */
    uint32_t          tx_irq_id;  /* +0x24: TX IRQ ID (0x0c) */
    uint32_t          rx_irq_id;  /* +0x28: RX IRQ ID (0x0b) */
    uint32_t          service_id; /* +0x2c: ServiceRegistry ID (0xb2) */
} SerialChB94Config;

_Static_assert(sizeof(SerialChB94Config) == 0x30, "SerialChB94Config size");
_Static_assert(offsetof(SerialChB94Config, pin0) == 0x00, "SerialChB94Config.pin0");
_Static_assert(offsetof(SerialChB94Config, pin1) == 0x04, "SerialChB94Config.pin1");
_Static_assert(offsetof(SerialChB94Config, pin2) == 0x08, "SerialChB94Config.pin2");
_Static_assert(offsetof(SerialChB94Config, baud_timer) == 0x0c, "SerialChB94Config.baud_timer");
_Static_assert(offsetof(SerialChB94Config, reg_smr) == 0x10, "SerialChB94Config.reg_smr");
_Static_assert(offsetof(SerialChB94Config, reg_scr) == 0x14, "SerialChB94Config.reg_scr");
_Static_assert(offsetof(SerialChB94Config, reg_sidr) == 0x18, "SerialChB94Config.reg_sidr");
_Static_assert(offsetof(SerialChB94Config, reg_ssr) == 0x1c, "SerialChB94Config.reg_ssr");
_Static_assert(offsetof(SerialChB94Config, reg_escr) == 0x20, "SerialChB94Config.reg_escr");
_Static_assert(offsetof(SerialChB94Config, tx_irq_id) == 0x24, "SerialChB94Config.tx_irq_id");
_Static_assert(offsetof(SerialChB94Config, rx_irq_id) == 0x28, "SerialChB94Config.rx_irq_id");
_Static_assert(offsetof(SerialChB94Config, service_id) == 0x2c, "SerialChB94Config.service_id");

typedef struct SerialChB94Driver {
    IrqSourceDriverBase base;         /* +0x00..+0x0f: service_id@0, vtable@4, irq_slot@8 */
    GpioPinDriver      *pin0;         /* +0x10: GPIO pin 0 */
    GpioPinDriver      *pin1;         /* +0x14: GPIO pin 1 */
    GpioPinDriver      *pin2;         /* +0x18: GPIO pin 2 */
    void               *baud_timer;   /* +0x1c: baud reload timer service */
    volatile uint8_t   *reg_smr;      /* +0x20: FR30 UART SMR  (0x63) */
    volatile uint8_t   *reg_scr;      /* +0x24: FR30 UART SCR  (0x62) */
    volatile uint8_t   *reg_sidr;     /* +0x28: FR30 UART SIDR (0x61) */
    volatile uint8_t   *reg_ssr;      /* +0x2c: FR30 UART SSR  (0x60) */
    volatile uint8_t   *reg_escr;     /* +0x30: FR30 UART ESCR (0x66) */
    uint32_t            tx_irq_id;    /* +0x34: TX IRQ ID (0x0c) */
    uint32_t            rx_irq_id;    /* +0x38: RX IRQ ID (0x0b) */
    uint16_t            baud_mode;    /* +0x3c: configured baud mode */
    uint8_t             rx_last_byte; /* +0x3e: last drained SIDR byte */
    uint8_t             _pad_3f;      /* +0x3f */
} SerialChB94Driver;

_Static_assert(offsetof(SerialChB94Driver, base) == 0x00, "SerialChB94Driver.base");
_Static_assert(offsetof(SerialChB94Driver, base.base.service_id) == 0x00, "SerialChB94Driver.service_id");
_Static_assert(offsetof(SerialChB94Driver, base.base.vtable) == 0x04, "SerialChB94Driver.vtable");
_Static_assert(offsetof(SerialChB94Driver, base.irq_slot) == 0x08, "SerialChB94Driver.irq_slot");
_Static_assert(offsetof(SerialChB94Driver, base.irq_slot.vtable) == 0x08, "SerialChB94Driver.irq_slot.vtable");
_Static_assert(offsetof(SerialChB94Driver, pin0) == 0x10, "SerialChB94Driver.pin0");
_Static_assert(offsetof(SerialChB94Driver, pin1) == 0x14, "SerialChB94Driver.pin1");
_Static_assert(offsetof(SerialChB94Driver, pin2) == 0x18, "SerialChB94Driver.pin2");
_Static_assert(offsetof(SerialChB94Driver, baud_timer) == 0x1c, "SerialChB94Driver.baud_timer");
_Static_assert(offsetof(SerialChB94Driver, reg_smr) == 0x20, "SerialChB94Driver.reg_smr");
_Static_assert(offsetof(SerialChB94Driver, reg_scr) == 0x24, "SerialChB94Driver.reg_scr");
_Static_assert(offsetof(SerialChB94Driver, reg_sidr) == 0x28, "SerialChB94Driver.reg_sidr");
_Static_assert(offsetof(SerialChB94Driver, reg_ssr) == 0x2c, "SerialChB94Driver.reg_ssr");
_Static_assert(offsetof(SerialChB94Driver, reg_escr) == 0x30, "SerialChB94Driver.reg_escr");
_Static_assert(offsetof(SerialChB94Driver, tx_irq_id) == 0x34, "SerialChB94Driver.tx_irq_id");
_Static_assert(offsetof(SerialChB94Driver, rx_irq_id) == 0x38, "SerialChB94Driver.rx_irq_id");
_Static_assert(offsetof(SerialChB94Driver, baud_mode) == 0x3c, "SerialChB94Driver.baud_mode");
_Static_assert(offsetof(SerialChB94Driver, rx_last_byte) == 0x3e, "SerialChB94Driver.rx_last_byte");
_Static_assert(sizeof(SerialChB94Driver) == 0x40, "SerialChB94Driver size");

/* Lifecycle & IRQ */
SerialChB94Driver *serial_ch_b94_driver_new(SerialChB94Driver *self, const SerialChB94Config *cfg);
void               serial_ch_b94_driver_delete(SerialChB94Driver *self, uint flags);
uint32_t           serial_ch_b94_driver_on_irq(SerialChB94Driver *self, uint32_t irq_arg);
void               serial_ch_b94_config_new(SerialChB94Config *cfg);
void               serial_ch_b94_config_delete(SerialChB94Config *cfg, uint flags);
uint32_t           serial_ch_b94_driver_vslot_ret1_a(void);
uint32_t           serial_ch_b94_driver_vslot_ret1_b(void);
uint32_t           serial_ch_b94_driver_vslot_nop(uint32_t arg);

/* UART register operations */
void    serial_ch_b94_driver_reset(SerialChB94Driver *self);
void    serial_ch_b94_driver_rx_disable(SerialChB94Driver *self);
void    serial_ch_b94_driver_rx_enable(SerialChB94Driver *self);
uint8_t serial_ch_b94_driver_read_data(const SerialChB94Driver *self);
void    serial_ch_b94_driver_clear_scr_bit2(SerialChB94Driver *self);
void    serial_ch_b94_driver_init_mode(SerialChB94Driver *self, uint baud_mode);
void    serial_ch_b94_driver_init_mode_flags(SerialChB94Driver *self, uint baud_mode,
                                             uint8_t scr_bit4, uint8_t scr_bit5,
                                             uint8_t scr_bits67);
void    serial_ch_b94_driver_ssr_clear_bit1(SerialChB94Driver *self);
void    serial_ch_b94_driver_ssr_set_bit1(SerialChB94Driver *self);

/* Pin 0 GPIO helpers */
void serial_ch_b94_pin0_set_gpio_mode(SerialChB94Driver *self);
void serial_ch_b94_pin0_set_periph_mode(SerialChB94Driver *self);
void serial_ch_b94_pin0_write_data(SerialChB94Driver *self, uint32_t level);
void serial_ch_b94_pin0_clear_data(SerialChB94Driver *self);
void serial_ch_b94_pin0_set_data(SerialChB94Driver *self);
void serial_ch_b94_pin0_is_low(const SerialChB94Driver *self);
void serial_ch_b94_pin0_is_high(const SerialChB94Driver *self);
void serial_ch_b94_pin0_write_dir(SerialChB94Driver *self, uint32_t dir);
void serial_ch_b94_pin0_set_input(SerialChB94Driver *self);
void serial_ch_b94_pin0_set_output(SerialChB94Driver *self);

/* Pin 1 GPIO helpers */
void serial_ch_b94_pin1_set_gpio_mode(SerialChB94Driver *self);
void serial_ch_b94_pin1_set_periph_mode(SerialChB94Driver *self);
void serial_ch_b94_pin1_write_data(SerialChB94Driver *self, uint32_t level);
void serial_ch_b94_pin1_clear_data(SerialChB94Driver *self);
void serial_ch_b94_pin1_set_data(SerialChB94Driver *self);
void serial_ch_b94_pin1_is_low(const SerialChB94Driver *self);
void serial_ch_b94_pin1_is_high(const SerialChB94Driver *self);
void serial_ch_b94_pin1_write_dir(SerialChB94Driver *self, uint32_t dir);
void serial_ch_b94_pin1_set_input(SerialChB94Driver *self);
void serial_ch_b94_pin1_set_output(SerialChB94Driver *self);

/* Pin 2 GPIO helpers */
void serial_ch_b94_pin2_set_gpio_mode(SerialChB94Driver *self);
void serial_ch_b94_pin2_set_periph_mode(SerialChB94Driver *self);
void serial_ch_b94_pin2_write_data(SerialChB94Driver *self, uint32_t level);
void serial_ch_b94_pin2_clear_data(SerialChB94Driver *self);
void serial_ch_b94_pin2_set_data(SerialChB94Driver *self);
void serial_ch_b94_pin2_is_low(const SerialChB94Driver *self);
void serial_ch_b94_pin2_is_high(const SerialChB94Driver *self);
void serial_ch_b94_pin2_write_dir(SerialChB94Driver *self, uint32_t dir);
void serial_ch_b94_pin2_set_input(SerialChB94Driver *self);
void serial_ch_b94_pin2_set_output(SerialChB94Driver *self);

#endif /* K10D_SERIAL_CH_B94_DRIVER_H */
