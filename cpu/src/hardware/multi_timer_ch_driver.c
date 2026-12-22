/* Target #107 Phase B: MultiTimerChDriver (cls_105a09fc, 0x60 B) & MultiTimerChConfig (0x50 B).
 * 0x1043ea20..0x1043fb05 (FR30/PRIME 12-channel multi-timer/PWM driver, 39 methods).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "multi_timer_ch_driver.h"
#include "irq_driver_base.h"
#include "multi_timer_irq_mux.h"
#include "irq_dispatcher.h"
#include "gpio_pin_driver.h"
#include "rtos_mutex.h"

/* @k10d cls_105a09fc_new @ 0x1043ea20
 * name: verified (structural evidence: heap_alloc(0x60) when NULL; stores vtable 0x105a09fc; returns self)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
MultiTimerChDriver *multi_timer_ch_driver_new(MultiTimerChDriver *self, const MultiTimerChConfig *cfg)
{
  uint32_t ch;
  vtbl_entry *vt;

  if ((self != (MultiTimerChDriver *)0x0) ||
      (self = (MultiTimerChDriver *)heap_alloc((void *)sizeof(MultiTimerChDriver)),
       self != (MultiTimerChDriver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a09fc/*ROM*/;
    self->base.irq_slot.vtable = 0x105a0a2c/*ROM*/;
    self->pin_in = cfg->pin_in;
    self->pin_out = cfg->pin_out;
    self->reg_clk_sel = cfg->reg_clk_sel;
    self->reg_ch_enable = cfg->reg_ch_enable;
    self->reg_ch_04 = cfg->reg_ch_04;
    self->reg_period = cfg->reg_period;
    self->reg_duty = cfg->reg_duty;
    self->reg_ctrl = cfg->reg_ctrl;
    self->reg_mode_27 = cfg->reg_mode_27;
    self->reg_ch_28 = cfg->reg_ch_28;
    self->reg_ch_2a = cfg->reg_ch_2a;
    self->reg_ch_40 = cfg->reg_ch_40;
    self->reg_ch_42 = cfg->reg_ch_42;
    self->reg_grp_50 = cfg->reg_grp_50;
    ch = cfg->channel_idx;
    self->channel_idx = ch;
    self->shift_2x = 0;
    self->shift_4x = 0;
    self->group_idx = cfg->group_idx;
    self->lock = cfg->lock;
    self->irq_mux = cfg->irq_mux;
    self->shift_2x = ch << 1;
    self->shift_4x = ch << 2;
    irq_source_driver_base_register_service(&self->base, cfg->service_id);
    vt = (vtbl_entry *)(uintptr_t)self->irq_mux->base.irq_mux.vtable;
    vt[3].fn((uintptr_t)&self->irq_mux->base.irq_mux + (int32_t)vt[3].adj,
             &self->base.irq_slot, cfg->irq_channel);
  }
  return self;
}

/* @k10d cls_105a09fc_delete @ 0x1043eb36
 * name: verified (structural evidence: stores vtable 0x105a09fc to *this; heap_free(this) under (flags & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_delete(MultiTimerChDriver *self, uint32_t flags)
{
  if (self != (MultiTimerChDriver *)0x0) {
    self->base.base.vtable = 0x105a09fc/*ROM*/;
    self->base.irq_slot.vtable = 0x105a0a2c/*ROM*/;
    irq_source_driver_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d return_constant_one_1043eb78 @ 0x1043eb78
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t multi_timer_ch_driver_is_ready(void)
{
  return 1;
}

/* @k10d dispatch_mode_handler_1043eb7c @ 0x1043eb7c
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t multi_timer_ch_driver_init(MultiTimerChDriver *self)
{
  int32_t grp;

  multi_timer_ch_driver_reset_regs(self);
  grp = self->group_idx;
  if (grp == 0) {
    multi_timer_irq_mux_set_group0_mask(self->irq_mux, 1);
  }
  else if (grp == 1) {
    multi_timer_irq_mux_set_group1_mask(self->irq_mux, 1);
  }
  else if (grp == 2) {
    multi_timer_irq_mux_set_group2_mask(self->irq_mux, 1);
  }
  return 1;
}

/* @k10d empty_stub_1043ebd2 @ 0x1043ebd2
 * unit: 126_companion_spi_driver
 * @end */
uint32_t multi_timer_ch_driver_vslot_noop_1043ebd2(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d call_two_helpers_with_offset @ 0x1043ebd4
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_handle_irq(MultiTimerChDriver *self, uint32_t arg)
{
  multi_timer_ch_driver_clear_irq_flag(self);
  irq_source_slot_dispatch(&self->base.irq_slot, arg);
  return;
}

/* @k10d apply_range_swap_if_inverted @ 0x1043ebf6
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
bool multi_timer_ch_driver_start_pwm(MultiTimerChDriver *self, uint32_t clk_div, int32_t period, int32_t duty)
{
  if (duty < period) {
    multi_timer_ch_driver_set_clk_div(self, (uint16_t)clk_div);
    multi_timer_ch_driver_write_period(self, (uint16_t)period);
    multi_timer_ch_driver_write_duty(self, (uint16_t)duty);
    multi_timer_ch_driver_enable_output(self);
    multi_timer_ch_driver_trigger(self);
  }
  return duty < period;
}

/* @k10d clear_gpio_pin_bits @ 0x1043ec28
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_reset_regs(MultiTimerChDriver *self)
{
  uint8_t sh4;
  uint16_t mask4;
  uint32_t ch;
  uint32_t sh;

  *self->reg_ctrl = *self->reg_ctrl & 0x100;
  ch = self->channel_idx;
  sh4 = (uint8_t)self->shift_4x;
  mask4 = (uint16_t)(0xf << (sh4 & 0x1f));
  multi_timer_ch_driver_lock(self);
  *self->reg_clk_sel =
      (*self->reg_clk_sel & (uint16_t)(mask4 ^ 0xffff)) |
      ((uint16_t)((ch & 0xf) << (sh4 & 0x1f)) & mask4);
  multi_timer_ch_driver_unlock(self);
  sh = self->channel_idx;
  multi_timer_ch_driver_lock(self);
  *self->reg_ch_enable =
      *self->reg_ch_enable & (uint16_t)((uint16_t)(0x1101 << ((uint8_t)sh & 0x1f)) ^ 0xffff);
  multi_timer_ch_driver_unlock(self);
  sh = self->shift_2x;
  multi_timer_ch_driver_lock(self);
  *self->reg_mode_27 =
      *self->reg_mode_27 & (uint8_t)((uint8_t)(3 << ((uint8_t)sh & 0x1f)) ^ 0xff);
  multi_timer_ch_driver_unlock(self);
  sh = self->channel_idx;
  multi_timer_ch_driver_lock(self);
  *self->reg_grp_50 =
      *self->reg_grp_50 & (uint16_t)((uint16_t)(0x100 << ((uint8_t)sh & 0x1f)) ^ 0xffff);
  multi_timer_ch_driver_unlock(self);
  return;
}

/* @k10d call_helper_with_zero_and_0x8000 @ 0x1043ecd6
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_stop(MultiTimerChDriver *self)
{
  multi_timer_ch_driver_update_ctrl(self, 0, 0x8000);
  return;
}

/* @k10d clear_flag_in_object_field_1043ece4 @ 0x1043ece4
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_start(MultiTimerChDriver *self)
{
  uint32_t ch;

  ch = self->channel_idx;
  multi_timer_ch_driver_lock(self);
  *self->reg_ch_enable =
      *self->reg_ch_enable & (uint16_t)((uint16_t)(0x1000 << ((uint8_t)ch & 0x1f)) ^ 0xffff);
  multi_timer_ch_driver_unlock(self);
  multi_timer_ch_driver_update_ctrl(self, 0x8000, 0x8000);
  return;
}

/* @k10d call_single_helper_1043ed1e @ 0x1043ed1e
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_stop_alias(MultiTimerChDriver *self)
{
  multi_timer_ch_driver_stop(self);
  return;
}

/* @k10d call_helper_with_0xc000_args @ 0x1043ed26
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_trigger(MultiTimerChDriver *self)
{
  multi_timer_ch_driver_update_ctrl(self, 0xc000, 0xc000);
  return;
}

/* @k10d write_word_at_offset_0x24 @ 0x1043ed36
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_write_period(MultiTimerChDriver *self, uint16_t period)
{
  /* Bug #17 (d351): Stock FCC emitted a volatile 16-bit full-mask RMW
   * (lduh @r1, r0; and #0xffff0000, r0; or r5, r0; sth r0, @r1) on MMIO 0x5c00301e.
   * Preserve the read+write transaction. */
  volatile uint16_t *reg = self->reg_period;
  (void)*reg;
  *reg = period;
  return;
}

/* @k10d write_word_at_offset_0x28 @ 0x1043ed4a
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_write_duty(MultiTimerChDriver *self, uint16_t duty)
{
  /* Bug #17 (d351): Stock FCC emitted a volatile 16-bit full-mask RMW
   * (lduh @r1, r0; and #0xffff0000, r0; or r5, r0; sth r0, @r1) on MMIO 0x5c003020.
   * Preserve the read+write transaction. */
  volatile uint16_t *reg = self->reg_duty;
  (void)*reg;
  *reg = duty;
  return;
}

/* @k10d call_helper_with_zero_and_4096 @ 0x1043ed5e
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_disable_irq_bit(MultiTimerChDriver *self)
{
  multi_timer_ch_driver_update_ctrl(self, 0, 0x1000);
  return;
}

/* @k10d call_helper_with_two_size_args @ 0x1043ed6c
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_enable_irq_bit(MultiTimerChDriver *self)
{
  multi_timer_ch_driver_update_ctrl(self, 0x1000, 0x1000);
  return;
}

/* @k10d call_helper_with_zero_and_two_1043ed7c @ 0x1043ed7c
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_disable_output(MultiTimerChDriver *self)
{
  multi_timer_ch_driver_update_ctrl(self, 0, 2);
  return;
}

/* @k10d call_helper_with_two_twos @ 0x1043ed88
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_enable_output(MultiTimerChDriver *self)
{
  multi_timer_ch_driver_update_ctrl(self, 2, 2);
  return;
}

/* @k10d call_helper_with_flag_mask_1043ed94 @ 0x1043ed94
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_set_polarity(MultiTimerChDriver *self, int32_t high)
{
  uint16_t val;

  val = 0x20;
  if (high == 0) {
    val = 0;
  }
  multi_timer_ch_driver_update_ctrl(self, val, 0x20);
  return;
}

/* @k10d clear_bit_5_of_word_at_offset_0x2c @ 0x1043eda8
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_clear_irq_flag(MultiTimerChDriver *self)
{
  *self->reg_ctrl = *self->reg_ctrl & 0xffef;
  return;
}

/* @k10d call_helper_if_flag_set_1043ee1a @ 0x1043ee1a
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_pin_in_write_data(MultiTimerChDriver *self, uint32_t val)
{
  if (self->pin_in != (GpioPinDriver *)0x0) {
    gpio_pin_driver_write_data(self->pin_in, val);
  }
  return;
}

/* @k10d call_helper_if_flag_set_1043ee30 @ 0x1043ee30
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_pin_in_write_dir(MultiTimerChDriver *self, uint32_t val)
{
  if (self->pin_in != (GpioPinDriver *)0x0) {
    gpio_pin_driver_write_dir(self->pin_in, val);
  }
  return;
}

/* @k10d call_helper_if_flag_set_1043ee46 @ 0x1043ee46
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_pin_in_write_func(MultiTimerChDriver *self, uint32_t val)
{
  if (self->pin_in != (GpioPinDriver *)0x0) {
    gpio_pin_driver_write_func(self->pin_in, val);
  }
  return;
}

/* @k10d call_helper_if_flag_set_1043ee5c @ 0x1043ee5c
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_pin_out_write_data(MultiTimerChDriver *self, uint32_t val)
{
  if (self->pin_out != (GpioPinDriver *)0x0) {
    gpio_pin_driver_write_data(self->pin_out, val);
  }
  return;
}

/* @k10d call_helper_if_offset_0x14_set @ 0x1043ee72
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_pin_out_write_dir(MultiTimerChDriver *self, uint32_t val)
{
  if (self->pin_out != (GpioPinDriver *)0x0) {
    gpio_pin_driver_write_dir(self->pin_out, val);
  }
  return;
}

/* @k10d call_helper_if_flag_set_1043ee88 @ 0x1043ee88
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_pin_out_write_func(MultiTimerChDriver *self, uint32_t val)
{
  if (self->pin_out != (GpioPinDriver *)0x0) {
    gpio_pin_driver_write_func(self->pin_out, val);
  }
  return;
}

/* @k10d call_helper_with_0xc00 @ 0x1043ee9e
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_set_clk_div(MultiTimerChDriver *self, uint16_t div_bits)
{
  multi_timer_ch_driver_update_ctrl(self, div_bits, 0xc00);
  return;
}

/* @k10d call_helper_with_192 @ 0x1043eeac
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_set_mode_bits(MultiTimerChDriver *self, uint16_t mode_bits)
{
  multi_timer_ch_driver_update_ctrl(self, mode_bits, 0xc0);
  return;
}

/* @k10d set_bitfield_in_word @ 0x1043eeb8
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_set_clk_sel(MultiTimerChDriver *self, uint32_t sel)
{
  uint8_t sh4;
  uint16_t mask4;

  sh4 = (uint8_t)self->shift_4x;
  mask4 = (uint16_t)(0xf << (sh4 & 0x1f));
  multi_timer_ch_driver_lock(self);
  *self->reg_clk_sel =
      (*self->reg_clk_sel & (uint16_t)(mask4 ^ 0xffff)) |
      ((uint16_t)((sel & 0xf) << (sh4 & 0x1f)) & mask4);
  multi_timer_ch_driver_unlock(self);
  return;
}

/* @k10d set_bit_in_byte_field @ 0x1043eef2
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_set_mode_27(MultiTimerChDriver *self, uint32_t mode)
{
  uint8_t sh2;
  uint8_t mask2;

  sh2 = (uint8_t)self->shift_2x;
  mask2 = (uint8_t)(3 << (sh2 & 0x1f));
  multi_timer_ch_driver_lock(self);
  *self->reg_mode_27 =
      (*self->reg_mode_27 & (uint8_t)(mask2 ^ 0xff)) |
      ((uint8_t)((mode & 3) << (sh2 & 0x1f)) & mask2);
  multi_timer_ch_driver_unlock(self);
  return;
}

/* @k10d call_helper_with_constant_twelve @ 0x1043ef2a
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_set_reload_bits(MultiTimerChDriver *self, uint16_t bits)
{
  multi_timer_ch_driver_update_ctrl(self, bits, 0xc);
  return;
}

/* @k10d call_helper_on_field_0x58_1043ef36 @ 0x1043ef36
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_lock(MultiTimerChDriver *self)
{
  rtos_mutex_lock(self->lock);
  return;
}

/* @k10d call_helper_on_field_0x58_1043ef48 @ 0x1043ef48
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_unlock(MultiTimerChDriver *self)
{
  rtos_mutex_unlock(self->lock);
  return;
}

/* @k10d update_flag_bits_in_word @ 0x1043ef5a
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_driver_update_ctrl(MultiTimerChDriver *self, uint16_t val, uint16_t mask)
{
  *self->reg_ctrl =
      (*self->reg_ctrl & (uint16_t)((mask | 0x10) ^ 0xffff)) |
      ((uint16_t)(val | 0x10) & (uint16_t)(mask | 0x10));
  return;
}

/* @k10d alloc_and_zero_struct_1043ef7a @ 0x1043ef7a
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_config_new(MultiTimerChConfig *cfg)
{
  uint32_t *w = (uint32_t *)(void *)cfg;

  if ((w != (uint32_t *)0x0) ||
      (w = (uint32_t *)heap_alloc((void *)sizeof(MultiTimerChConfig)), w != (uint32_t *)0x0)) {
    w[0] = 0;
    w[1] = 0;
    w[2] = 0;
    w[3] = 0;
    w[4] = 0;
    w[5] = 0;
    w[6] = 0;
    w[7] = 0;
    w[8] = 0;
    w[9] = 0;
    w[10] = 0;
    w[0xb] = 0;
    w[0xc] = 0;
    w[0xd] = 0;
    w[0xe] = 0;
    w[0xf] = 0;
    w[0x10] = 0;
    w[0x11] = 0;
    w[0x12] = 0;
    w[0x13] = 0;
  }
  return;
}

/* @k10d free_heap_block_if_flagged_1043efe4 @ 0x1043efe4
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void multi_timer_ch_config_delete(MultiTimerChConfig *cfg, uint32_t flags)
{
  if ((cfg != (MultiTimerChConfig *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)cfg);
  }
  return;
}

/* @k10d return_true_stub_1043fafc @ 0x1043fafc
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t multi_timer_ch_vslot_ret1_1043fafc(void)
{
  return 1;
}

/* @k10d return_one_stub_1043fb00 @ 0x1043fb00
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t multi_timer_ch_vslot_ret1_1043fb00(void)
{
  return 1;
}

/* @k10d empty_stub_1043fb04 @ 0x1043fb04
 * unit: 126_companion_spi_driver
 * @end */
uint32_t multi_timer_ch_vslot_noop_1043fb04(uint32_t self_raw)
{
  return self_raw;
}
