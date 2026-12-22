/* Target #137 Phase B: SerialBaudTimerDriver, SysCtrlIrqDriver, NorFlashIrqBase, RtcI2cDriver (38 methods).
 * 0x10441686..0x10444f92.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_pair_mgr.h"
#include "serial_dev2_driver.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "service_registry.h"
#include "calendar_date.h"
#include "serial_baud_eeprom_drivers.h"

/* @k10d serial_baud_timer_new @ 0x10441686
 * name: verified (constructor of SerialBaudTimerDriver cls_105a0c1c, 0x1c bytes)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

SerialBaudTimerDriver * serial_baud_timer_new(SerialBaudTimerDriver *self,const SerialBaudTimerCfg *cfg)

{
  uint32_t irq_id;
  
  if ((self != (SerialBaudTimerDriver *)0x0) ||
     (self = (SerialBaudTimerDriver *)heap_alloc((void *)0x1c), self != (SerialBaudTimerDriver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a0c1c/*ROM*/;
    self->base.irq_slot.vtable = 0x105a0c4c/*ROM*/;
    self->ctrl_reg = cfg->ctrl_reg;
    self->reload_reg = cfg->reload_reg;
    irq_id = cfg->irq_id;
    self->irq_id = irq_id;
    irq_source_driver_base_register_service(&self->base,cfg->service_id);
    irq_id = self->irq_id;
    irq_source_driver_base_bind_irq(&self->base,irq_id);
  }
  return self;
}

/* @k10d serial_baud_timer_delete @ 0x104416fa
 * name: verified (deleting destructor of SerialBaudTimerDriver cls_105a0c1c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void serial_baud_timer_delete(SerialBaudTimerDriver *self,uint flags)

{
  if (self != (SerialBaudTimerDriver *)0x0) {
    self->base.base.vtable = 0x105a0c1c/*ROM*/;
    self->base.irq_slot.vtable = (uint32_t)((void *)0x105a0c4c/*ROM*/);
    irq_source_driver_base_delete(&self->base,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d serial_baud_timer_on_irq @ 0x1044173c
 * name: verified (dispatches IRQ slot listener and clears timer IRQ flag bit 3)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t serial_baud_timer_on_irq(SerialBaudTimerDriver *self,uint32_t arg)

{
  uint32_t uVar1;
  
  uVar1 = irq_source_slot_dispatch(&self->base.irq_slot,arg);
  serial_baud_timer_ack_irq(self);
  return uVar1;
}

/* @k10d serial_baud_timer_stop @ 0x1044175a
 * name: verified (writes 0 to baud reload timer ctrl_reg)
 * unit: 126_companion_spi_driver (address-natural: after serial_baud_timer_on_irq 0x1044173c)
 * @end */
void serial_baud_timer_stop(SerialBaudTimerDriver *self)

{
  *self->ctrl_reg = 0;
  return;
}

/* @k10d serial_baud_timer_start @ 0x10441774
 * name: verified (sets bit 1 in baud reload timer ctrl_reg)
 * unit: 126_companion_spi_driver (address-natural: after serial_baud_timer_on_irq 0x1044173c)
 * @end */
void serial_baud_timer_start(SerialBaudTimerDriver *self)

{
  *self->ctrl_reg = *self->ctrl_reg | 2;
  return;
}

/* @k10d serial_baud_timer_set_reload @ 0x104417d4
 * name: verified (writes 16-bit reload value to baud reload timer reload_reg)
 * unit: 126_companion_spi_driver (address-natural: after serial_baud_timer_on_irq 0x1044173c)
 * @end */
void serial_baud_timer_set_reload(SerialBaudTimerDriver *self,uint16_t val)

{
  *self->reload_reg = val;
  return;
}

/* @k10d serial_baud_timer_clear_prescale @ 0x10441824
 * name: verified (clears bit 7 in baud reload timer ctrl_reg)
 * unit: 126_companion_spi_driver (address-natural: after serial_baud_timer_on_irq 0x1044173c)
 * @end */
void serial_baud_timer_clear_prescale(SerialBaudTimerDriver *self)

{
  *self->ctrl_reg = *self->ctrl_reg & 0x7f;
  return;
}

/* @k10d serial_baud_timer_set_prescale @ 0x10441836
 * name: verified (sets bit 7 in baud reload timer ctrl_reg)
 * unit: 126_companion_spi_driver (address-natural: after serial_baud_timer_on_irq 0x1044173c)
 * @end */
void serial_baud_timer_set_prescale(SerialBaudTimerDriver *self)

{
  *self->ctrl_reg = *self->ctrl_reg | 0x80;
  return;
}

/* @k10d serial_baud_timer_ack_irq @ 0x10441886
 * name: verified (clears bit 3 in baud reload timer ctrl_reg)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void serial_baud_timer_ack_irq(SerialBaudTimerDriver *self)

{
  *self->ctrl_reg = *self->ctrl_reg & 0xf7;
  return;
}

/* @k10d serial_baud_timer_cfg_new @ 0x104418b8
 * name: verified (allocates/zeroes 0x10-byte SerialBaudTimerCfg)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void serial_baud_timer_cfg_new(SerialBaudTimerCfg *cfg)

{
  if ((cfg != (SerialBaudTimerCfg *)0x0) ||
     (cfg = (SerialBaudTimerCfg *)heap_alloc((void *)0x10), cfg != (SerialBaudTimerCfg *)0x0)) {
    cfg->ctrl_reg = (volatile uint8_t *)0;
    cfg->reload_reg = (volatile uint16_t *)0;
    cfg->service_id = 0;
    cfg->irq_id = 0;
  }
  return;
}

/* @k10d serial_baud_timer_cfg_delete @ 0x104418e0
 * name: verified (deleting destructor of SerialBaudTimerCfg)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void serial_baud_timer_cfg_delete(SerialBaudTimerCfg *cfg,uint flags)

{
  if ((cfg != (SerialBaudTimerCfg *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)cfg);
  }
  return;
}

/* @k10d sys_ctrl_irq_driver_new @ 0x10442712
 * name: verified (constructor of SysCtrlIrqDriver cls_105a0d5c, 0x28 bytes)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

SysCtrlIrqDriver * sys_ctrl_irq_driver_new(SysCtrlIrqDriver *self,const SysCtrlIrqCfg *cfg)

{
  int iVar1;
  
  if ((self != (SysCtrlIrqDriver *)0x0) ||
     (self = (SysCtrlIrqDriver *)heap_alloc((void *)0x28), self != (SysCtrlIrqDriver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a0d5c/*ROM*/;
    self->base.irq_slot.vtable = 0x105a0d8c/*ROM*/;
    self->reg_00 = cfg->reg_00;
    self->enable_reg = cfg->enable_reg;
    self->status_reg = cfg->status_reg;
    self->reg_06 = cfg->reg_06;
    self->reg_16 = cfg->reg_16;
    self->reg_18 = cfg->reg_18;
    irq_source_driver_base_register_service(&self->base,cfg->service_id);
    iVar1 = *(int *)(cfg->parent_irq_ctrl + 8);
    (((vtbl_entry*)(iVar1))[3].fn)
              (cfg->parent_irq_ctrl + 8 + (int)((vtbl_entry*)(iVar1))[3].adj,&self->base.irq_slot,
               cfg->irq_id);
  }
  return self;
}

/* @k10d sys_ctrl_irq_driver_delete @ 0x104427b0
 * name: verified (deleting destructor of SysCtrlIrqDriver cls_105a0d5c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sys_ctrl_irq_driver_delete(SysCtrlIrqDriver *self,uint flags)

{
  if (self != (SysCtrlIrqDriver *)0x0) {
    self->base.base.vtable = 0x105a0d5c/*ROM*/;
    self->base.irq_slot.vtable = 0x105a0d8c/*ROM*/;
    irq_source_driver_base_delete(&self->base,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d sys_ctrl_irq_driver_init @ 0x104427f2
 * name: verified (SysCtrlIrqDriver vslot[2] init stub, returns 1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sys_ctrl_irq_driver_init(void)

{
  return 1;
}

/* @k10d sys_ctrl_irq_driver_reset @ 0x104427f6
 * name: verified (SysCtrlIrqDriver vslot[3] reset stub, returns 1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sys_ctrl_irq_driver_reset(void)

{
  return 1;
}

/* @k10d sys_ctrl_irq_driver_shutdown @ 0x104427fa
 * name: verified (SysCtrlIrqDriver vslot[4] bare-ret stub)
 * unit: 126_companion_spi_driver (address-natural: after sys_ctrl_irq_driver_reset 0x104427f6)
 * @end */
uint32_t sys_ctrl_irq_driver_shutdown(uint32_t arg)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return arg;
}

/* @k10d sys_ctrl_irq_driver_on_irq @ 0x104427fc
 * name: verified (checks 3 enable/status bit-pairs on 0x5c000002/04, dispatches 0x490000..2, acks)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sys_ctrl_irq_driver_on_irq(SysCtrlIrqDriver *self)

{
  ushort uVar1;
  ushort uVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  uVar1 = *self->status_reg;
  uVar2 = *self->enable_reg;
  if (((uVar2 & 0x1000) != 0) && ((uVar1 & 8) != 0)) {
    uVar3 = irq_source_slot_dispatch(&self->base.irq_slot,0x490000);
    sys_ctrl_irq_driver_ack_ch0(self);
  }
  if (((uVar2 & 0x800) != 0) && ((uVar1 & 4) != 0)) {
    uVar3 = irq_source_slot_dispatch(&self->base.irq_slot,0x490001);
    sys_ctrl_irq_driver_ack_ch1(self);
  }
  if (((uVar2 & 0x400) != 0) && ((uVar1 & 2) != 0)) {
    uVar3 = irq_source_slot_dispatch(&self->base.irq_slot,0x490002);
    sys_ctrl_irq_driver_ack_ch2(self);
  }
  return uVar3;
}

/* @k10d sys_ctrl_irq_driver_ack_ch0 @ 0x10442a78
 * name: verified (writes 6 to status_reg to ack channel 0)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sys_ctrl_irq_driver_ack_ch0(SysCtrlIrqDriver *self)

{
  *self->status_reg = 6;
  return;
}

/* @k10d sys_ctrl_irq_driver_ack_ch2 @ 0x10442a9a
 * name: verified (writes 0xc to status_reg to ack channel 2)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sys_ctrl_irq_driver_ack_ch2(SysCtrlIrqDriver *self)

{
  *self->status_reg = 0xc;
  return;
}

/* @k10d sys_ctrl_irq_driver_ack_ch1 @ 0x10442abc
 * name: verified (writes 10 to status_reg to ack channel 1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sys_ctrl_irq_driver_ack_ch1(SysCtrlIrqDriver *self)

{
  *self->status_reg = 10;
  return;
}

/* @k10d sys_ctrl_irq_cfg_new @ 0x10442b44
 * name: verified (allocates/zeroes 0x24-byte SysCtrlIrqCfg)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sys_ctrl_irq_cfg_new(SysCtrlIrqCfg *cfg)

{
  if ((cfg != (SysCtrlIrqCfg *)0x0) ||
     (cfg = (SysCtrlIrqCfg *)heap_alloc((void *)0x24), cfg != (SysCtrlIrqCfg *)0x0)) {
    cfg->parent_irq_ctrl = 0;
    cfg->reg_00 = (volatile uint16_t *)0;
    cfg->enable_reg = (volatile uint16_t *)0;
    cfg->status_reg = (volatile uint16_t *)0;
    cfg->reg_06 = (volatile uint16_t *)0;
    cfg->reg_16 = (volatile uint16_t *)0;
    cfg->reg_18 = (volatile uint16_t *)0;
    cfg->service_id = 0;
    cfg->irq_id = 0;
  }
  return;
}

/* @k10d sys_ctrl_irq_cfg_delete @ 0x10442b80
 * name: verified (deleting destructor of SysCtrlIrqCfg)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sys_ctrl_irq_cfg_delete(SysCtrlIrqCfg *cfg,uint flags)

{
  if ((cfg != (SysCtrlIrqCfg *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)cfg);
  }
  return;
}

/* @k10d nor_flash_irq_base_new @ 0x1044411c
 * name: verified (constructor of NorFlashIrqBase cls_105a13c8, 0x10 bytes)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

NorFlashIrqBase * nor_flash_irq_base_new(NorFlashIrqBase *self)

{
  if ((self != (NorFlashIrqBase *)0x0) ||
     (self = (NorFlashIrqBase *)heap_alloc((void *)0x10), self != (NorFlashIrqBase *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a13c8/*ROM*/;
    self->base.irq_slot.vtable = 0x105a13f0/*ROM*/;
  }
  return self;
}

/* @k10d nor_flash_irq_base_delete @ 0x1044415c
 * name: verified (deleting destructor of NorFlashIrqBase cls_105a13c8)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void nor_flash_irq_base_delete(NorFlashIrqBase *self,uint flags)

{
  if (self != (NorFlashIrqBase *)0x0) {
    self->base.base.vtable = 0x105a13c8/*ROM*/;
    self->base.irq_slot.vtable = 0x105a13f0/*ROM*/;
    irq_source_driver_base_delete(&self->base,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d rtc_i2c_driver_init @ 0x104448fa
 * name: verified (RtcI2cDriver vslot[2] init stub, returns 1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t rtc_i2c_driver_init(void)

{
  return 1;
}

/* @k10d rtc_i2c_driver_reset @ 0x104448fe
 * name: verified (RtcI2cDriver vslot[3] reset: clears tx_buf/rx_buf and returns 1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t rtc_i2c_driver_reset(RtcI2cDriver *self)

{
  rtc_i2c_driver_clear_buffers(self);
  return 1;
}

/* @k10d rtc_i2c_driver_shutdown @ 0x10444908
 * name: verified (RtcI2cDriver vslot[4] bare-ret stub)
 * unit: 126_companion_spi_driver (address-natural: after rtc_i2c_driver_reset 0x104448fe)
 * @end */
uint32_t rtc_i2c_driver_shutdown(uint32_t arg)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return arg;
}

/* @k10d rtc_i2c_driver_new @ 0x1044490a
 * name: verified (constructor of RtcI2cDriver cls_105a1648, 0x38 bytes)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

RtcI2cDriver * rtc_i2c_driver_new(RtcI2cDriver *self)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  uint32_t uVar4;
  
  if ((self != (RtcI2cDriver *)0x0) ||
     (self = (RtcI2cDriver *)heap_alloc((void *)0x38), self != (RtcI2cDriver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a1648/*ROM*/;
    self->base.irq_slot.vtable = 0x105a1670/*ROM*/;
    iVar1 = 0;
    self->last_status_0 = 0;
    self->last_status_1 = 0;
    iVar2 = 3;
    do {
      self->tx_buf[iVar1] = 0;
      self->rx_buf[iVar1] = 0;
      self->tx_buf[iVar1 + 1] = 0;
      self->rx_buf[iVar1 + 1] = 0;
      self->tx_buf[iVar1 + 2] = 0;
      self->rx_buf[iVar1 + 2] = 0;
      self->tx_buf[iVar1 + 3] = 0;
      self->rx_buf[iVar1 + 3] = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 4;
    } while (-1 < iVar2);
    pvVar3 = (void *)service_registry_get_instance();
    uVar4 = service_registry_lookup(pvVar3,0xb0);
    self->i2c_dev = (SerialDev2Driver *)(uintptr_t)uVar4;
    irq_source_driver_base_register_service(&self->base,0xb1);
  }
  return self;
}

/* @k10d rtc_i2c_driver_delete @ 0x104449a8
 * name: verified (deleting destructor of RtcI2cDriver cls_105a1648)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void rtc_i2c_driver_delete(RtcI2cDriver *self,uint flags)

{
  if (self != (RtcI2cDriver *)0x0) {
    self->base.base.vtable = 0x105a1648/*ROM*/;
    self->base.irq_slot.vtable = (uint32_t)((void *)0x105a1670/*ROM*/);
    irq_source_driver_base_delete(&self->base,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d rtc_i2c_driver_write_date @ 0x104449ea
 * name: verified (encodes CalendarDate fields to BCD in tx_buf[16] and writes over I2C)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void rtc_i2c_driver_write_date(RtcI2cDriver *self,void *date)

{
  byte bVar2;
  int iVar1;
  
  self->tx_buf[0] = 0;
  self->tx_buf[1] = 0x28;
  bVar2 = read_byte_at_offset_seven(date);
  self->tx_buf[2] = DAT_105a1448[bVar2];
  bVar2 = read_byte_at_offset_six(date);
  self->tx_buf[3] = DAT_105a1448[bVar2];
  bVar2 = read_byte_at_offset_5(date);
  self->tx_buf[4] = DAT_105a1448[bVar2];
  iVar1 = compute_checksum_byte(date);
  self->tx_buf[5] = DAT_105a1448[iVar1];
  bVar2 = read_byte_at_offset_three(date);
  self->tx_buf[6] = DAT_105a1448[bVar2];
  bVar2 = read_byte_at_offset_two(date);
  self->tx_buf[7] = DAT_105a1448[bVar2];
  iVar1 = read_first_word_1045c66c(date);
  self->tx_buf[8] = DAT_105a0c78[iVar1];
  self->tx_buf[9] = 4;
  self->tx_buf[10] = 0;
  self->tx_buf[11] = 0;
  self->tx_buf[12] = 0;
  self->tx_buf[13] = 0;
  self->tx_buf[14] = 0;
  self->tx_buf[15] = 0;
  rtc_i2c_driver_tx_block(self,self->tx_buf);
  return;
}

/* @k10d rtc_i2c_driver_read_date @ 0x10444ab8
 * name: verified (reads 16 bytes from RTC into rx_buf and decodes BCD into CalendarDate)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

int rtc_i2c_driver_read_date(RtcI2cDriver *self,uint16_t *date)

{
  int iVar1;
  
  iVar1 = rtc_i2c_driver_rx_block(self,self->rx_buf);
  if (iVar1 != 0) {
    if ((self->rx_buf[1] & 0x10) == 0) {
      calendar_date_set_second(date,(uint)DAT_105a1548[self->rx_buf[2]]);
      calendar_date_set_minute(date,(uint)DAT_105a1548[self->rx_buf[3]]);
      calendar_date_set_hour(date,(uint)DAT_105a1548[self->rx_buf[4]]);
      calendar_date_set_day(date,DAT_105a1548[self->rx_buf[6]],0);
      calendar_date_set_month(date,(uint)DAT_105a1548[self->rx_buf[7]]);
      calendar_date_set_year(date,DAT_105a1548[self->rx_buf[8]] + 2000);
    }
    else {
      iVar1 = 0;
    }
  }
  return iVar1;
}

/* @k10d rtc_i2c_driver_init_bus @ 0x10444b5e
 * name: verified (resets i2c_dev registers and sets I2C clock divider)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void rtc_i2c_driver_init_bus(RtcI2cDriver *self,uint32_t clk_div)

{
  serial_dev2_reset_regs(self->i2c_dev);
  serial_dev2_set_clock_div(self->i2c_dev,clk_div);
  return;
}

/* @k10d rtc_i2c_driver_reset_bus @ 0x10444b86
 * name: verified (resets i2c_dev registers)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void rtc_i2c_driver_reset_bus(RtcI2cDriver *self)

{
  serial_dev2_reset_regs(self->i2c_dev);
  return;
}

/* @k10d rtc_i2c_driver_tx_block @ 0x10444b98
 * name: verified (writes 16-byte block to I2C RTC addr 0x64 reg 0xe0)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

int rtc_i2c_driver_tx_block(RtcI2cDriver *self,uint8_t *buf)

{
  int iVar1;
  int iVar2;
  int iVar3;
  volatile int iStack_c;
  
  iVar3 = 0;
  rtc_i2c_driver_init_bus(self,0x1b);
  serial_dev2_clear_ctrl_bit7(self->i2c_dev);
  serial_dev2_enable_bus(self->i2c_dev);
  serial_dev2_send(self->i2c_dev,100);
  serial_dev2_clear_ready(self->i2c_dev);
  serial_dev2_set_ctrl_bit4(self->i2c_dev);
  iStack_c = 0;
  do {
    iStack_c = iStack_c + 1;
  } while (iStack_c < 0x14);
  iVar1 = rtc_i2c_driver_bus_busy(self);
  if (iVar1 == 0) {
    iVar1 = serial_dev2_ready(self->i2c_dev);
    while (iVar1 == 0) {
      iVar1 = serial_dev2_ready(self->i2c_dev);
    }
    iVar1 = rtc_i2c_driver_status_err(self);
    if (iVar1 == 0) {
      serial_dev2_send(self->i2c_dev,0xe0);
      serial_dev2_clear_ready(self->i2c_dev);
      iVar1 = serial_dev2_ready(self->i2c_dev);
      while (iVar1 == 0) {
        iVar1 = serial_dev2_ready(self->i2c_dev);
      }
      iVar1 = rtc_i2c_driver_status_err(self);
      if (iVar1 == 0) {
        iVar1 = 0;
        iVar3 = 1;
        do {
          serial_dev2_send(self->i2c_dev,buf[iVar1]);
          serial_dev2_clear_ready(self->i2c_dev);
          iVar2 = serial_dev2_ready(self->i2c_dev);
          while (iVar2 == 0) {
            iVar2 = serial_dev2_ready(self->i2c_dev);
          }
          iVar2 = rtc_i2c_driver_status_err(self);
          if (iVar2 != 0) {
            iVar3 = 0;
            break;
          }
          iVar1 = iVar1 + 1;
        } while (iVar1 < 0x10);
      }
    }
    if (iVar3 == 1) {
      serial_dev2_clear_ctrl_bit4(self->i2c_dev);
      iVar1 = serial_dev2_is_status_bit7_set(self->i2c_dev);
      while (iVar1 != 0) {
        iVar1 = serial_dev2_is_status_bit7_set(self->i2c_dev);
      }
    }
  }
  serial_dev2_disable_bus(self->i2c_dev);
  rtc_i2c_driver_reset_bus(self);
  self->last_status_0 = *buf;
  self->last_status_1 = buf[1];
  return iVar3;
}

/* @k10d rtc_i2c_driver_rx_block @ 0x10444d1e
 * name: verified (reads 16-byte block from I2C RTC addr 0x64/0x65 reg 0xe0)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t rtc_i2c_driver_rx_block(RtcI2cDriver *self,uint8_t *buf)

{
  int iVar1;
  int iVar2;
  uint8_t uVar3;
  uint32_t uVar4;
  volatile int iStack_c;
  
  uVar4 = 0;
  rtc_i2c_driver_init_bus(self,0x1b);
  serial_dev2_clear_ctrl_bit7(self->i2c_dev);
  serial_dev2_set_ctrl_bit3(self->i2c_dev);
  serial_dev2_enable_bus(self->i2c_dev);
  serial_dev2_send(self->i2c_dev,100);
  serial_dev2_clear_ready(self->i2c_dev);
  serial_dev2_set_ctrl_bit4(self->i2c_dev);
  iStack_c = 0;
  do {
    iStack_c = iStack_c + 1;
  } while (iStack_c < 0x14);
  iVar1 = rtc_i2c_driver_bus_busy(self);
  if (iVar1 == 0) {
    iVar1 = serial_dev2_ready(self->i2c_dev);
    while (iVar1 == 0) {
      iVar1 = serial_dev2_ready(self->i2c_dev);
    }
    iVar1 = rtc_i2c_driver_status_err(self);
    if (iVar1 == 0) {
      serial_dev2_send(self->i2c_dev,0xe0);
      serial_dev2_clear_ready(self->i2c_dev);
      iVar1 = serial_dev2_ready(self->i2c_dev);
      while (iVar1 == 0) {
        iVar1 = serial_dev2_ready(self->i2c_dev);
      }
      iVar1 = rtc_i2c_driver_status_err(self);
      if (iVar1 == 0) {
        serial_dev2_send(self->i2c_dev,0x65);
        serial_dev2_set_ctrl_bit5(self->i2c_dev);
        iVar1 = serial_dev2_ready(self->i2c_dev);
        while (iVar1 == 0) {
          iVar1 = serial_dev2_ready(self->i2c_dev);
        }
        serial_dev2_set_ctrl_bit3(self->i2c_dev);
        iVar1 = rtc_i2c_driver_status_err(self);
        if (iVar1 == 0) {
          iVar1 = 0;
          uVar4 = 1;
          do {
            serial_dev2_clear_ready(self->i2c_dev);
            iVar2 = serial_dev2_ready(self->i2c_dev);
            while (iVar2 == 0) {
              iVar2 = serial_dev2_ready(self->i2c_dev);
            }
            iVar2 = serial_dev2_is_ctrl_bit7_set(self->i2c_dev);
            if (iVar2 != 0) goto code_r0x10444ec6;
            uVar3 = dev2_recv((uint32_t)(uintptr_t)self->i2c_dev);
            buf[iVar1] = uVar3;
            if (iVar1 == 0xe) {
              serial_dev2_clear_ctrl_bit3(self->i2c_dev);
            }
            iVar1 = iVar1 + 1;
          } while (iVar1 < 0x10);
        }
        else {
code_r0x10444ec6:
          uVar4 = 0;
        }
      }
    }
    serial_dev2_clear_ctrl_bit4(self->i2c_dev);
    iVar1 = serial_dev2_is_status_bit7_set(self->i2c_dev);
    while (iVar1 != 0) {
      iVar1 = serial_dev2_is_status_bit7_set(self->i2c_dev);
    }
  }
  serial_dev2_disable_bus(self->i2c_dev);
  rtc_i2c_driver_reset_bus(self);
  self->last_status_0 = *buf;
  self->last_status_1 = buf[1];
  return uVar4;
}

/* @k10d rtc_i2c_driver_clear_buffers @ 0x10444f1a
 * name: verified (zeroes tx_buf[16] and rx_buf[16] in 4-byte groups)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void rtc_i2c_driver_clear_buffers(RtcI2cDriver *self)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 3;
  do {
    self->tx_buf[iVar1] = 0;
    self->rx_buf[iVar1] = 0;
    self->tx_buf[iVar1 + 1] = 0;
    self->rx_buf[iVar1 + 1] = 0;
    self->tx_buf[iVar1 + 2] = 0;
    self->rx_buf[iVar1 + 2] = 0;
    self->tx_buf[iVar1 + 3] = 0;
    self->rx_buf[iVar1 + 3] = 0;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 4;
  } while (-1 < iVar2);
  return;
}

/* @k10d rtc_i2c_driver_status_err @ 0x10444f50
 * name: verified (returns 0 if ctrl bit 7 and status bits 5/4 are all clear, else 1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t rtc_i2c_driver_status_err(RtcI2cDriver *self)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = serial_dev2_is_ctrl_bit7_set(self->i2c_dev);
  uVar2 = 1;
  if (((iVar1 == 0) && (iVar1 = serial_dev2_is_status_bit5_set(self->i2c_dev), iVar1 == 0)) &&
     (iVar1 = serial_dev2_is_status_bit4_set(self->i2c_dev), iVar1 == 0)) {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d rtc_i2c_driver_bus_busy @ 0x10444f92
 * name: verified (returns 1 if status bit 7 is clear and status bit 5 is set, else 0)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t rtc_i2c_driver_bus_busy(RtcI2cDriver *self)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = serial_dev2_is_status_bit7_set(self->i2c_dev);
  uVar2 = 0;
  if ((iVar1 == 0) && (iVar1 = serial_dev2_is_status_bit5_set(self->i2c_dev), iVar1 != 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d dev2_recv @ 0x1043fcdc
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed read_byte_from_object_offset_0x34)
 * purpose:
 *   Returns the byte stored at offset 0x34 of the object pointed to by param_1.
 * summary:
 *   The function takes a single pointer argument and dereferences it twice to fetch an
 *   8-bit value from the memory location at offset 0x34 relative to the object base. It
 *   performs no other operations, side effects, or calls. The specific meaning of the data
 *   at this offset is not determinable from the pseudocode alone.
 * @end */

__attribute__((noinline, noipa)) uint8_t dev2_recv(int param_1)

{
  return **(uint8_t **)(param_1 + 0x34);
}
