/* ---------------------------------------------------------------------------
 * serial_dev2_driver.h — SerialDev2Driver (cls_105a0a84, 0x44 B, 38 methods)
 *
 * Fujitsu FR two-wire / I2C serial peripheral controller (0x5c005000..0x5c00500a,
 * ServiceRegistry ID 0xb0, IRQ channel 0x47), owned by UartBusSubsysMgr.
 * Inherits IrqSourceDriverBase (+0x00, vtables 0x105a0a84 / 0x105a0ab4).
 * --------------------------------------------------------------------------- */
#ifndef K10D_SERIAL_DEV2_DRIVER_H
#define K10D_SERIAL_DEV2_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "irq_driver_base.h"
#include "gpio_pin_driver.h"

typedef struct SerialDev2Config {
    GpioPinDriver     *pin0;           /* +0x00: GPIO pin 0 (ServiceRegistry 0x3e) */
    GpioPinDriver     *pin1;           /* +0x04: GPIO pin 1 (ServiceRegistry 0x3d) */
    IrqMuxDriverBase  *irq_mux;        /* +0x08: IRQ mux (ServiceRegistry 0x0f) */
    volatile uint8_t  *ctrl_reg;       /* +0x0c: 0x5c005000 */
    volatile uint8_t  *status_reg;     /* +0x10: 0x5c005001 */
    volatile uint16_t *reg_24;         /* +0x14: 0x5c005002 */
    volatile uint16_t *reg_28;         /* +0x18: 0x5c005004 */
    volatile uint8_t  *reg_2c;         /* +0x1c: 0x5c005007 */
    volatile uint8_t  *reg_30;         /* +0x20: 0x5c005006 */
    volatile uint8_t  *data_reg;       /* +0x24: 0x5c005009 */
    volatile uint8_t  *clock_ctrl_reg; /* +0x28: 0x5c00500a */
    uint32_t           service_id;     /* +0x2c: ServiceRegistry ID (0xb0) */
    uint32_t           irq_channel;    /* +0x30: IRQ channel (0x47) */
} SerialDev2Config;

_Static_assert(sizeof(SerialDev2Config) == 0x34, "SerialDev2Config size");
_Static_assert(offsetof(SerialDev2Config, pin0) == 0x00, "SerialDev2Config.pin0");
_Static_assert(offsetof(SerialDev2Config, irq_mux) == 0x08, "SerialDev2Config.irq_mux");
_Static_assert(offsetof(SerialDev2Config, ctrl_reg) == 0x0c, "SerialDev2Config.ctrl_reg");
_Static_assert(offsetof(SerialDev2Config, data_reg) == 0x24, "SerialDev2Config.data_reg");
_Static_assert(offsetof(SerialDev2Config, clock_ctrl_reg) == 0x28, "SerialDev2Config.clock_ctrl_reg");
_Static_assert(offsetof(SerialDev2Config, service_id) == 0x2c, "SerialDev2Config.service_id");
_Static_assert(offsetof(SerialDev2Config, irq_channel) == 0x30, "SerialDev2Config.irq_channel");

typedef struct SerialDev2Driver {
    IrqSourceDriverBase base;           /* +0x00..+0x0f: service_id@0, vtable@4, irq_slot@8 */
    GpioPinDriver      *pin0;           /* +0x10: GPIO pin 0 */
    GpioPinDriver      *pin1;           /* +0x14: GPIO pin 1 */
    IrqMuxDriverBase   *irq_mux;        /* +0x18: IRQ mux service */
    volatile uint8_t   *ctrl_reg;       /* +0x1c: 0x5c005000 control/IRQ reg */
    volatile uint8_t   *status_reg;     /* +0x20: 0x5c005001 status reg */
    volatile uint16_t  *reg_24;         /* +0x24: 0x5c005002 */
    volatile uint16_t  *reg_28;         /* +0x28: 0x5c005004 */
    volatile uint8_t   *reg_2c;         /* +0x2c: 0x5c005007 */
    volatile uint8_t   *reg_30;         /* +0x30: 0x5c005006 */
    volatile uint8_t   *data_reg;       /* +0x34: 0x5c005009 TX/RX data reg */
    volatile uint8_t   *clock_ctrl_reg; /* +0x38: 0x5c00500a clock/enable reg */
    uint32_t            irq_channel;    /* +0x3c: IRQ channel index (0x47) */
    uint8_t             clock_div;      /* +0x40: cached 5-bit clock divisor (init 0x1f) */
    uint8_t             _pad_41[3];     /* +0x41..+0x43 */
} SerialDev2Driver;

_Static_assert(offsetof(SerialDev2Driver, base) == 0x00, "SerialDev2Driver.base");
_Static_assert(offsetof(SerialDev2Driver, base.base.service_id) == 0x00, "SerialDev2Driver.service_id");
_Static_assert(offsetof(SerialDev2Driver, base.base.vtable) == 0x04, "SerialDev2Driver.vtable");
_Static_assert(offsetof(SerialDev2Driver, base.irq_slot) == 0x08, "SerialDev2Driver.irq_slot");
_Static_assert(offsetof(SerialDev2Driver, base.irq_slot.vtable) == 0x08, "SerialDev2Driver.irq_slot.vtable");
_Static_assert(offsetof(SerialDev2Driver, pin0) == 0x10, "SerialDev2Driver.pin0");
_Static_assert(offsetof(SerialDev2Driver, pin1) == 0x14, "SerialDev2Driver.pin1");
_Static_assert(offsetof(SerialDev2Driver, irq_mux) == 0x18, "SerialDev2Driver.irq_mux");
_Static_assert(offsetof(SerialDev2Driver, ctrl_reg) == 0x1c, "SerialDev2Driver.ctrl_reg");
_Static_assert(offsetof(SerialDev2Driver, status_reg) == 0x20, "SerialDev2Driver.status_reg");
_Static_assert(offsetof(SerialDev2Driver, reg_24) == 0x24, "SerialDev2Driver.reg_24");
_Static_assert(offsetof(SerialDev2Driver, reg_28) == 0x28, "SerialDev2Driver.reg_28");
_Static_assert(offsetof(SerialDev2Driver, reg_2c) == 0x2c, "SerialDev2Driver.reg_2c");
_Static_assert(offsetof(SerialDev2Driver, reg_30) == 0x30, "SerialDev2Driver.reg_30");
_Static_assert(offsetof(SerialDev2Driver, data_reg) == 0x34, "SerialDev2Driver.data_reg");
_Static_assert(offsetof(SerialDev2Driver, clock_ctrl_reg) == 0x38, "SerialDev2Driver.clock_ctrl_reg");
_Static_assert(offsetof(SerialDev2Driver, irq_channel) == 0x3c, "SerialDev2Driver.irq_channel");
_Static_assert(offsetof(SerialDev2Driver, clock_div) == 0x40, "SerialDev2Driver.clock_div");
_Static_assert(sizeof(SerialDev2Driver) == 0x44, "SerialDev2Driver size");

/* Lifecycle & IRQ */
SerialDev2Driver *serial_dev2_driver_new(SerialDev2Driver *self, const SerialDev2Config *cfg);
void              serial_dev2_driver_delete(SerialDev2Driver *self, uint flags);
uint32_t          serial_dev2_driver_on_irq(SerialDev2Driver *self, uint32_t irq_arg);
void              serial_dev2_config_new(SerialDev2Config *cfg);
void              serial_dev2_config_delete(SerialDev2Config *cfg, uint flags);

/* Hardware register operations */
void serial_dev2_reset_regs(SerialDev2Driver *self);
void serial_dev2_set_clock_div(SerialDev2Driver *self, uint8_t div);
void serial_dev2_disable_bus(SerialDev2Driver *self);
void serial_dev2_enable_bus(SerialDev2Driver *self);
void serial_dev2_send(SerialDev2Driver *self, uint8_t data);
void serial_dev2_clear_ready(SerialDev2Driver *self);
bool serial_dev2_ready(const SerialDev2Driver *self);
void serial_dev2_clear_ctrl_bit7(SerialDev2Driver *self);
bool serial_dev2_is_ctrl_bit7_set(const SerialDev2Driver *self);
void serial_dev2_set_ctrl_bit5(SerialDev2Driver *self);
void serial_dev2_set_ctrl_bit4(SerialDev2Driver *self);
void serial_dev2_clear_ctrl_bit4(SerialDev2Driver *self);
void serial_dev2_set_ctrl_bit3(SerialDev2Driver *self);
void serial_dev2_clear_ctrl_bit3(SerialDev2Driver *self);
bool serial_dev2_is_status_bit7_set(const SerialDev2Driver *self);
bool serial_dev2_is_status_bit5_set(const SerialDev2Driver *self);
bool serial_dev2_is_status_bit4_set(const SerialDev2Driver *self);

/* Pin 0 & Pin 1 GPIO helpers */
void serial_dev2_pin0_set_gpio_mode(SerialDev2Driver *self);
void serial_dev2_pin0_set_periph_mode(SerialDev2Driver *self);
void serial_dev2_pin0_write_data(SerialDev2Driver *self, uint32_t level);
void serial_dev2_pin0_clear_data(SerialDev2Driver *self);
void serial_dev2_pin0_set_data(SerialDev2Driver *self);
void serial_dev2_pin0_write_dir(SerialDev2Driver *self, uint32_t dir);
void serial_dev2_pin0_set_input(SerialDev2Driver *self);
void serial_dev2_pin0_set_output(SerialDev2Driver *self);
void serial_dev2_pin1_set_gpio_mode(SerialDev2Driver *self);
void serial_dev2_pin1_set_periph_mode(SerialDev2Driver *self);
void serial_dev2_pin1_write_data(SerialDev2Driver *self, uint32_t level);
void serial_dev2_pin1_clear_data(SerialDev2Driver *self);
void serial_dev2_pin1_set_data(SerialDev2Driver *self);
void serial_dev2_pin1_write_dir(SerialDev2Driver *self, uint32_t dir);
void serial_dev2_pin1_set_input(SerialDev2Driver *self);
void serial_dev2_pin1_set_output(SerialDev2Driver *self);

/* SerialChB94Driver (cls_105a0b94) vtable stubs */
uint32_t serial_ch_b94_driver_vslot2_ok(void);
uint32_t serial_ch_b94_driver_vslot3_ok(void);
uint32_t serial_ch_b94_driver_vslot4_noop(uint32_t self_raw);

#endif /* K10D_SERIAL_DEV2_DRIVER_H */
