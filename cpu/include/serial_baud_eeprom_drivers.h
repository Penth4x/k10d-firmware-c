/* serial_baud_eeprom_drivers.h - Hardware drivers consolidated in serial_baud_eeprom_drivers.c:
 *   - SerialBaudTimerDriver (cls_105a0c1c, 0x1c B) + SerialBaudTimerCfg (0x10 B)
 *   - SysCtrlIrqDriver      (cls_105a0d5c, 0x28 B) + SysCtrlIrqCfg      (0x24 B)
 *   - NorFlashIrqBase       (cls_105a13c8, 0x10 B)
 *   - RtcI2cDriver          (cls_105a1648, 0x38 B)
 */

#ifndef K10D_SERIAL_BAUD_EEPROM_DRIVERS_H
#define K10D_SERIAL_BAUD_EEPROM_DRIVERS_H

#include "frv_intrinsics.h"
#include "irq_driver_base.h"
#include "serial_dev2_driver.h"
#include <stddef.h>
#include <stdint.h>

/* SerialBaudTimerCfg: 0x10-byte init config for SerialBaudTimerDriver */
typedef struct SerialBaudTimerCfg {
  volatile uint8_t  *ctrl_reg;   /* +0x00: reload timer control register (e.g. 0x67) */
  volatile uint16_t *reload_reg; /* +0x04: reload timer value register (e.g. 0x64) */
  int32_t            service_id; /* +0x08: ServiceRegistry ID (e.g. 0xb3) */
  uint32_t           irq_id;     /* +0x0c: IRQ vector number (e.g. 0x0d) */
} SerialBaudTimerCfg;

_Static_assert(sizeof(SerialBaudTimerCfg) == 0x10, "SerialBaudTimerCfg size");
_Static_assert(offsetof(SerialBaudTimerCfg, ctrl_reg) == 0x00, "SerialBaudTimerCfg.ctrl_reg");
_Static_assert(offsetof(SerialBaudTimerCfg, reload_reg) == 0x04, "SerialBaudTimerCfg.reload_reg");
_Static_assert(offsetof(SerialBaudTimerCfg, service_id) == 0x08, "SerialBaudTimerCfg.service_id");
_Static_assert(offsetof(SerialBaudTimerCfg, irq_id) == 0x0c, "SerialBaudTimerCfg.irq_id");

/* SerialBaudTimerDriver (cls_105a0c1c, vtables 0x105a0c1c / 0x105a0c4c): 0x1c bytes */
typedef struct SerialBaudTimerDriver {
  IrqSourceDriverBase base;       /* +0x00 (0x10 B): ServiceBase + IrqSourceSlot */
  volatile uint8_t   *ctrl_reg;   /* +0x10 (0x04 B): control register pointer */
  volatile uint16_t  *reload_reg; /* +0x14 (0x04 B): 16-bit reload register pointer */
  uint32_t            irq_id;     /* +0x18 (0x04 B): bound IRQ vector number */
} SerialBaudTimerDriver;

_Static_assert(sizeof(SerialBaudTimerDriver) == 0x1c, "SerialBaudTimerDriver size");
_Static_assert(offsetof(SerialBaudTimerDriver, base) == 0x00, "SerialBaudTimerDriver.base");
_Static_assert(offsetof(SerialBaudTimerDriver, ctrl_reg) == 0x10, "SerialBaudTimerDriver.ctrl_reg");
_Static_assert(offsetof(SerialBaudTimerDriver, reload_reg) == 0x14, "SerialBaudTimerDriver.reload_reg");
_Static_assert(offsetof(SerialBaudTimerDriver, irq_id) == 0x18, "SerialBaudTimerDriver.irq_id");

/* SysCtrlIrqCfg: 0x24-byte init config for SysCtrlIrqDriver */
typedef struct SysCtrlIrqCfg {
  uintptr_t          parent_irq_ctrl; /* +0x00: parent IRQ controller object (vtable at +0x08) */
  volatile uint16_t *reg_00;          /* +0x04: system control reg +0x00 (0x5c000000) */
  volatile uint16_t *enable_reg;      /* +0x08: IRQ enable/mask reg +0x02 (0x5c000002) */
  volatile uint16_t *status_reg;      /* +0x0c: IRQ status/ack reg +0x04 (0x5c000004) */
  volatile uint16_t *reg_06;          /* +0x10: system control reg +0x06 (0x5c000006) */
  volatile uint16_t *reg_16;          /* +0x14: system control reg +0x16 (0x5c000016) */
  volatile uint16_t *reg_18;          /* +0x18: system control reg +0x18 (0x5c000018) */
  int32_t            service_id;      /* +0x1c: ServiceRegistry ID (0xa6) */
  uint32_t           irq_id;          /* +0x20: IRQ number (0x49) */
} SysCtrlIrqCfg;

_Static_assert(sizeof(SysCtrlIrqCfg) == 0x24, "SysCtrlIrqCfg size");
_Static_assert(offsetof(SysCtrlIrqCfg, parent_irq_ctrl) == 0x00, "SysCtrlIrqCfg.parent_irq_ctrl");
_Static_assert(offsetof(SysCtrlIrqCfg, reg_00) == 0x04, "SysCtrlIrqCfg.reg_00");
_Static_assert(offsetof(SysCtrlIrqCfg, enable_reg) == 0x08, "SysCtrlIrqCfg.enable_reg");
_Static_assert(offsetof(SysCtrlIrqCfg, status_reg) == 0x0c, "SysCtrlIrqCfg.status_reg");
_Static_assert(offsetof(SysCtrlIrqCfg, reg_06) == 0x10, "SysCtrlIrqCfg.reg_06");
_Static_assert(offsetof(SysCtrlIrqCfg, reg_16) == 0x14, "SysCtrlIrqCfg.reg_16");
_Static_assert(offsetof(SysCtrlIrqCfg, reg_18) == 0x18, "SysCtrlIrqCfg.reg_18");
_Static_assert(offsetof(SysCtrlIrqCfg, service_id) == 0x1c, "SysCtrlIrqCfg.service_id");
_Static_assert(offsetof(SysCtrlIrqCfg, irq_id) == 0x20, "SysCtrlIrqCfg.irq_id");

/* SysCtrlIrqDriver (cls_105a0d5c, vtables 0x105a0d5c / 0x105a0d8c): 0x28 bytes */
typedef struct SysCtrlIrqDriver {
  IrqSourceDriverBase base;       /* +0x00 (0x10 B): ServiceBase + IrqSourceSlot */
  volatile uint16_t  *reg_00;     /* +0x10 (0x04 B): 0x5c000000 */
  volatile uint16_t  *enable_reg; /* +0x14 (0x04 B): 0x5c000002 */
  volatile uint16_t  *status_reg; /* +0x18 (0x04 B): 0x5c000004 */
  volatile uint16_t  *reg_06;     /* +0x1c (0x04 B): 0x5c000006 */
  volatile uint16_t  *reg_16;     /* +0x20 (0x04 B): 0x5c000016 */
  volatile uint16_t  *reg_18;     /* +0x24 (0x04 B): 0x5c000018 */
} SysCtrlIrqDriver;

_Static_assert(sizeof(SysCtrlIrqDriver) == 0x28, "SysCtrlIrqDriver size");
_Static_assert(offsetof(SysCtrlIrqDriver, base) == 0x00, "SysCtrlIrqDriver.base");
_Static_assert(offsetof(SysCtrlIrqDriver, reg_00) == 0x10, "SysCtrlIrqDriver.reg_00");
_Static_assert(offsetof(SysCtrlIrqDriver, enable_reg) == 0x14, "SysCtrlIrqDriver.enable_reg");
_Static_assert(offsetof(SysCtrlIrqDriver, status_reg) == 0x18, "SysCtrlIrqDriver.status_reg");
_Static_assert(offsetof(SysCtrlIrqDriver, reg_06) == 0x1c, "SysCtrlIrqDriver.reg_06");
_Static_assert(offsetof(SysCtrlIrqDriver, reg_16) == 0x20, "SysCtrlIrqDriver.reg_16");
_Static_assert(offsetof(SysCtrlIrqDriver, reg_18) == 0x24, "SysCtrlIrqDriver.reg_18");

/* NorFlashIrqBase (cls_105a13c8, vtables 0x105a13c8 / 0x105a13f0): 0x10 bytes */
typedef struct NorFlashIrqBase {
  IrqSourceDriverBase base; /* +0x00 (0x10 B): ServiceBase + IrqSourceSlot */
} NorFlashIrqBase;

_Static_assert(sizeof(NorFlashIrqBase) == 0x10, "NorFlashIrqBase size");
_Static_assert(offsetof(NorFlashIrqBase, base) == 0x00, "NorFlashIrqBase.base");

/* RtcI2cDriver (cls_105a1648, vtables 0x105a1648 / 0x105a1670): 0x38 bytes */
typedef struct RtcI2cDriver {
  IrqSourceDriverBase base;          /* +0x00 (0x10 B): ServiceBase + IrqSourceSlot */
  SerialDev2Driver   *i2c_dev;       /* +0x10 (0x04 B): FR30 I2C bus driver (ServiceRegistry 0xb0) */
  uint8_t             tx_buf[16];    /* +0x14 (0x10 B): 16-byte RTC I2C TX buffer */
  uint8_t             rx_buf[16];    /* +0x24 (0x10 B): 16-byte RTC I2C RX buffer */
  uint8_t             last_status_0; /* +0x34 (0x01 B): last transferred byte 0 */
  uint8_t             last_status_1; /* +0x35 (0x01 B): last transferred byte 1 */
  uint8_t             _pad_36[2];    /* +0x36 (0x02 B): alignment tail padding */
} RtcI2cDriver;

_Static_assert(sizeof(RtcI2cDriver) == 0x38, "RtcI2cDriver size");
_Static_assert(offsetof(RtcI2cDriver, base) == 0x00, "RtcI2cDriver.base");
_Static_assert(offsetof(RtcI2cDriver, i2c_dev) == 0x10, "RtcI2cDriver.i2c_dev");
_Static_assert(offsetof(RtcI2cDriver, tx_buf) == 0x14, "RtcI2cDriver.tx_buf");
_Static_assert(offsetof(RtcI2cDriver, rx_buf) == 0x24, "RtcI2cDriver.rx_buf");
_Static_assert(offsetof(RtcI2cDriver, last_status_0) == 0x34, "RtcI2cDriver.last_status_0");
_Static_assert(offsetof(RtcI2cDriver, last_status_1) == 0x35, "RtcI2cDriver.last_status_1");

/* SerialBaudTimerDriver (cls_105a0c1c) methods */
SerialBaudTimerDriver *serial_baud_timer_new(SerialBaudTimerDriver *self, const SerialBaudTimerCfg *cfg);
void serial_baud_timer_delete(SerialBaudTimerDriver *self, uint flags);
uint32_t serial_baud_timer_on_irq(SerialBaudTimerDriver *self, uint32_t arg);
void serial_baud_timer_stop(SerialBaudTimerDriver *self);
void serial_baud_timer_start(SerialBaudTimerDriver *self);
void serial_baud_timer_set_reload(SerialBaudTimerDriver *self, uint16_t val);
void serial_baud_timer_clear_prescale(SerialBaudTimerDriver *self);
void serial_baud_timer_set_prescale(SerialBaudTimerDriver *self);
void serial_baud_timer_ack_irq(SerialBaudTimerDriver *self);
void serial_baud_timer_cfg_new(SerialBaudTimerCfg *cfg);
void serial_baud_timer_cfg_delete(SerialBaudTimerCfg *cfg, uint flags);

/* SysCtrlIrqDriver (cls_105a0d5c) methods */
SysCtrlIrqDriver *sys_ctrl_irq_driver_new(SysCtrlIrqDriver *self, const SysCtrlIrqCfg *cfg);
void sys_ctrl_irq_driver_delete(SysCtrlIrqDriver *self, uint flags);
uint32_t sys_ctrl_irq_driver_init(void);
uint32_t sys_ctrl_irq_driver_reset(void);
uint32_t sys_ctrl_irq_driver_shutdown(uint32_t arg);
uint32_t sys_ctrl_irq_driver_on_irq(SysCtrlIrqDriver *self);
void sys_ctrl_irq_driver_ack_ch0(SysCtrlIrqDriver *self);
void sys_ctrl_irq_driver_ack_ch2(SysCtrlIrqDriver *self);
void sys_ctrl_irq_driver_ack_ch1(SysCtrlIrqDriver *self);
void sys_ctrl_irq_cfg_new(SysCtrlIrqCfg *cfg);
void sys_ctrl_irq_cfg_delete(SysCtrlIrqCfg *cfg, uint flags);

/* NorFlashIrqBase (cls_105a13c8) methods */
NorFlashIrqBase *nor_flash_irq_base_new(NorFlashIrqBase *self);
void nor_flash_irq_base_delete(NorFlashIrqBase *self, uint flags);

/* RtcI2cDriver (cls_105a1648) methods */
uint32_t rtc_i2c_driver_init(void);
uint32_t rtc_i2c_driver_reset(RtcI2cDriver *self);
uint32_t rtc_i2c_driver_shutdown(uint32_t arg);
RtcI2cDriver *rtc_i2c_driver_new(RtcI2cDriver *self);
void rtc_i2c_driver_delete(RtcI2cDriver *self, uint flags);
void rtc_i2c_driver_write_date(RtcI2cDriver *self, void *date);
int rtc_i2c_driver_read_date(RtcI2cDriver *self, uint16_t *date);
void rtc_i2c_driver_init_bus(RtcI2cDriver *self, uint32_t clk_div);
void rtc_i2c_driver_reset_bus(RtcI2cDriver *self);
int rtc_i2c_driver_tx_block(RtcI2cDriver *self, uint8_t *buf);
uint32_t rtc_i2c_driver_rx_block(RtcI2cDriver *self, uint8_t *buf);
void rtc_i2c_driver_clear_buffers(RtcI2cDriver *self);
uint32_t rtc_i2c_driver_status_err(RtcI2cDriver *self);
uint32_t rtc_i2c_driver_bus_busy(RtcI2cDriver *self);
uint8_t dev2_recv(int param_1);

#endif /* K10D_SERIAL_BAUD_EEPROM_DRIVERS_H */
