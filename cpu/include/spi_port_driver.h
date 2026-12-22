/* ---------------------------------------------------------------------------
 * spi_port_driver.h — SpiPortDriver (cls_105a0b0c, 0x34 B, 30 methods)
 *
 * Fujitsu FR synchronous serial / SPI channel driver (0x5c004000 / 0x5c004020 /
 * 0x5c004040, services 0xb4 / 0xb5 / 0xb6) created by SpiBusSubsysMgr.
 * Inherits IrqSourceDriverBase (+0x00, vtables 0x105a0b0c / 0x105a0b3c).
 * --------------------------------------------------------------------------- */
#ifndef K10D_SPI_PORT_DRIVER_H
#define K10D_SPI_PORT_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"
#include "gpio_pin_driver.h"

typedef struct SpiPortConfig {
    GpioPinDriver    *pin0;            /* +0x00: GPIO pin 0 (SCK/CS/control) */
    GpioPinDriver    *pin1;            /* +0x04: GPIO pin 1 (TX/data) */
    GpioPinDriver    *pin2;            /* +0x08: GPIO pin 2 (RX/clock) */
    IrqMuxDriverBase *irq_mux;         /* +0x0c: IRQ mux service (0x10) */
    volatile uint16_t *ctrl_status_reg;/* +0x10: 16-bit serial control/status reg */
    volatile uint8_t  *data_reg;       /* +0x14: 8-bit TX/RX data reg (+0x03) */
    volatile uint8_t  *baud_ctrl_reg;  /* +0x18: 8-bit baud/mode reg (+0x04) */
    uint32_t           service_id;     /* +0x1c: ServiceRegistry ID (0xb4..0xb6) */
    uint32_t           irq_channel;    /* +0x20: IRQ channel index (0x41..0x43) */
} SpiPortConfig;

_Static_assert(sizeof(SpiPortConfig)                     == 0x24, "SpiPortConfig size");
_Static_assert(offsetof(SpiPortConfig, pin0)             == 0x00, "SpiPortConfig.pin0");
_Static_assert(offsetof(SpiPortConfig, pin1)             == 0x04, "SpiPortConfig.pin1");
_Static_assert(offsetof(SpiPortConfig, pin2)             == 0x08, "SpiPortConfig.pin2");
_Static_assert(offsetof(SpiPortConfig, irq_mux)          == 0x0c, "SpiPortConfig.irq_mux");
_Static_assert(offsetof(SpiPortConfig, ctrl_status_reg)  == 0x10, "SpiPortConfig.ctrl_status_reg");
_Static_assert(offsetof(SpiPortConfig, data_reg)         == 0x14, "SpiPortConfig.data_reg");
_Static_assert(offsetof(SpiPortConfig, baud_ctrl_reg)    == 0x18, "SpiPortConfig.baud_ctrl_reg");
_Static_assert(offsetof(SpiPortConfig, service_id)       == 0x1c, "SpiPortConfig.service_id");
_Static_assert(offsetof(SpiPortConfig, irq_channel)      == 0x20, "SpiPortConfig.irq_channel");

typedef struct SpiPortDriver {
    IrqSourceDriverBase  base;            /* +0x00..+0x0f: ServiceBase + IrqSourceSlot */
    GpioPinDriver       *pin0;            /* +0x10: GPIO pin 0 */
    GpioPinDriver       *pin1;            /* +0x14: GPIO pin 1 */
    GpioPinDriver       *pin2;            /* +0x18: GPIO pin 2 */
    IrqMuxDriverBase    *irq_mux;         /* +0x1c: IRQ mux service */
    volatile uint16_t   *ctrl_status_reg; /* +0x20: 16-bit serial control/status reg */
    volatile uint8_t    *data_reg;        /* +0x24: 8-bit TX/RX data reg */
    volatile uint8_t    *baud_ctrl_reg;   /* +0x28: 8-bit baud/mode reg */
    uint32_t             irq_channel;     /* +0x2c: IRQ channel index */
    uint16_t             mode;            /* +0x30: cached mode word */
    uint16_t             _pad_32;         /* +0x32: tail alignment padding */
} SpiPortDriver;

_Static_assert(sizeof(SpiPortDriver)                     == 0x34, "SpiPortDriver size");
_Static_assert(offsetof(SpiPortDriver, base)             == 0x00, "SpiPortDriver.base");
_Static_assert(offsetof(SpiPortDriver, pin0)             == 0x10, "SpiPortDriver.pin0");
_Static_assert(offsetof(SpiPortDriver, pin1)             == 0x14, "SpiPortDriver.pin1");
_Static_assert(offsetof(SpiPortDriver, pin2)             == 0x18, "SpiPortDriver.pin2");
_Static_assert(offsetof(SpiPortDriver, irq_mux)          == 0x1c, "SpiPortDriver.irq_mux");
_Static_assert(offsetof(SpiPortDriver, ctrl_status_reg)  == 0x20, "SpiPortDriver.ctrl_status_reg");
_Static_assert(offsetof(SpiPortDriver, data_reg)         == 0x24, "SpiPortDriver.data_reg");
_Static_assert(offsetof(SpiPortDriver, baud_ctrl_reg)    == 0x28, "SpiPortDriver.baud_ctrl_reg");
_Static_assert(offsetof(SpiPortDriver, irq_channel)      == 0x2c, "SpiPortDriver.irq_channel");
_Static_assert(offsetof(SpiPortDriver, mode)             == 0x30, "SpiPortDriver.mode");

uint32_t       spi_port_driver_init(void);
uint32_t       spi_port_driver_start(void);
uint32_t       spi_port_driver_stop_noop(uint32_t arg);
SpiPortDriver *spi_port_driver_new(SpiPortDriver *self, const SpiPortConfig *cfg);
void           spi_port_driver_delete(SpiPortDriver *self, uint32_t flags);
uint32_t       spi_port_driver_on_irq(SpiPortDriver *self, uint32_t irq_arg);

void           spi_port_driver_reset_regs(SpiPortDriver *self);
void           spi_port_driver_configure_mode(SpiPortDriver *self, int mode);
void           spi_write_byte(SpiPortDriver *self, uint8_t value);
uint8_t        spi_read_byte(const SpiPortDriver *self);
void           spi_port_driver_clear_rx_flag(SpiPortDriver *self);
bool           spi_port_driver_is_rx_ready(const SpiPortDriver *self);
bool           gpio_dsp_ack_check(const SpiPortDriver *self);
void           spi_start_xfer(SpiPortDriver *self);
void           spi_port_driver_stop_xfer(SpiPortDriver *self);
void           spi_port_driver_set_bit_order(SpiPortDriver *self, int op);
void           spi_port_driver_enable_clock(SpiPortDriver *self);
void           spi_port_driver_disable_clock(SpiPortDriver *self);
void           spi_port_driver_clear_ctrl_bit2(SpiPortDriver *self);
void           spi_port_driver_set_ctrl_bit2(SpiPortDriver *self);
void           spi_port_driver_enable_baud(SpiPortDriver *self);

void           spi_port_driver_pin0_set_gpio_mode(SpiPortDriver *self);
void           spi_port_driver_pin0_set_periph_mode(SpiPortDriver *self);
void           spi_port_driver_pin0_write_data(SpiPortDriver *self, uint32_t level);
void           spi_port_driver_pin0_clear_data(SpiPortDriver *self);
void           spi_port_driver_pin0_set_data(SpiPortDriver *self);
void           spi_port_driver_pin0_is_low(const SpiPortDriver *self);
void           spi_port_driver_pin0_is_high(const SpiPortDriver *self);
void           spi_port_driver_pin0_write_dir(SpiPortDriver *self, uint32_t dir);
void           spi_port_driver_pin0_set_input(SpiPortDriver *self);

void           spi_port_driver_pin0_set_output(SpiPortDriver *self);

void           spi_port_driver_pin1_set_gpio_mode(SpiPortDriver *self);
void           spi_port_driver_pin1_set_periph_mode(SpiPortDriver *self);
void           spi_port_driver_pin1_write_data(SpiPortDriver *self, uint32_t level);
void           spi_port_driver_pin1_clear_data(SpiPortDriver *self);
void           spi_port_driver_pin1_set_data(SpiPortDriver *self);
void           spi_port_driver_pin1_is_low(const SpiPortDriver *self);
bool           spi_port_driver_pin1_is_high(const SpiPortDriver *self);
void           spi_port_driver_pin1_write_dir(SpiPortDriver *self, uint32_t dir);
void           spi_port_driver_pin1_set_input(SpiPortDriver *self);
void           spi_port_driver_pin1_set_output(SpiPortDriver *self);

void           spi_port_driver_pin2_set_gpio_mode(SpiPortDriver *self);
void           spi_port_driver_pin2_set_periph_mode(SpiPortDriver *self);
void           spi_port_driver_pin2_write_data(SpiPortDriver *self, uint32_t level);
void           spi_port_driver_pin2_clear_data(SpiPortDriver *self);
void           spi_port_driver_pin2_set_data(SpiPortDriver *self);
void           spi_port_driver_pin2_is_low(const SpiPortDriver *self);
void           spi_port_driver_pin2_is_high(const SpiPortDriver *self);
void           spi_port_driver_pin2_write_dir(SpiPortDriver *self, uint32_t dir);
void           spi_port_driver_pin2_set_input(SpiPortDriver *self);
void           spi_port_driver_pin2_set_output(SpiPortDriver *self);

void           spi_port_config_new(SpiPortConfig *cfg);
void           spi_port_config_delete(SpiPortConfig *cfg, uint32_t flags);

#endif /* K10D_SPI_PORT_DRIVER_H */
