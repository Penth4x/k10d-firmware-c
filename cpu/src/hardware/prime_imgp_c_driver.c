/* Target #116 Phase B: PrimeImgpCDriver (cls_105a22e4, 0x10 B, 28 methods).
 * PRIME Image Processor Engine C MMIO driver (0x400600c0..0x400600fe).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_imgp_c_driver.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"

/* @k10d cls_105a22e4_new @ 0x10451b9e
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a22e4; returns self)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
PrimeImgpCDriver *prime_imgp_c_driver_new(PrimeImgpCDriver *self)
{
  if ((self != (PrimeImgpCDriver *)0x0) ||
      (self = (PrimeImgpCDriver *)heap_alloc((void *)sizeof(PrimeImgpCDriver)),
       self != (PrimeImgpCDriver *)0x0)) {
    irq_source_driver_base_new(&self->base);
    self->base.base.vtable = 0x105a22e4/*ROM*/;
    self->base.irq_slot.vtable = 0x105a2314/*ROM*/;
  }
  return self;
}

/* @k10d cls_105a22e4_delete @ 0x10451bde
 * name: verified (structural evidence: stores vtable 0x105a22e4 to *this; heap_free(this) under (flags & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void prime_imgp_c_driver_delete(PrimeImgpCDriver *self, uint32_t flags)
{
  if (self != (PrimeImgpCDriver *)0x0) {
    self->base.base.vtable = 0x105a22e4/*ROM*/;
    self->base.irq_slot.vtable = 0x105a2314/*ROM*/;
    irq_source_driver_base_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d cls_105a22e4_vslot2_stub @ 0x10451c20
 * unit: 127_rtos_kernel_services
 * @end */
uint32_t prime_imgp_c_driver_vslot2_ret1(void)
{
  return 1;
}

/* @k10d cls_105a22e4_slot3_stub @ 0x10451c24
 * unit: 127_rtos_kernel_services
 * @end */
uint32_t prime_imgp_c_driver_vslot3_ret1(void)
{
  return 1;
}

/* @k10d empty_stub_10451c28 @ 0x10451c28
 * unit: 127_rtos_kernel_services
 * @end */
uint32_t prime_imgp_c_driver_vslot_noop_10451c28(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d call_virtual_slot_two_on_member_10451c2a @ 0x10451c2a
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_handle_irq(PrimeImgpCDriver *self, uint32_t arg)
{
  irq_source_slot_dispatch(&self->base.irq_slot, arg);
  return;
}

/* @k10d imgp_c_start @ 0x10451c3a
 * name: verified (structural evidence: d313: register write; 0x104fe976 enables completion bit 0x08 before calling it)
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_run(PrimeImgpCDriver *self, int32_t enable)
{
  uint16_t uMmio; /* built here, stored once (as stock) */

  (void)self;
  uMmio = _DAT_400600c0 & 199;
  if (enable != 0) {
    uMmio = uMmio | 0x4000;
  }
  _DAT_400600c0 = uMmio;
  return;
}

/* @k10d set_engine_c_mode_bits @ 0x10451c80
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_mode_bits(PrimeImgpCDriver *self, uint16_t mode_bits)
{
  (void)self;
  _DAT_400600c0 = (_DAT_400600c0 & 0xc000) | mode_bits;
  return;
}

/* @k10d write_imgp_c_program_mask @ 0x10451ca6
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_reg_c2(PrimeImgpCDriver *self, uint16_t val)
{
  (void)self;
  _DAT_400600c2 = val & 0x1ff8;
  return;
}

/* @k10d write_engine_c_control_word @ 0x10451cc8
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_reg_c4(PrimeImgpCDriver *self, uint16_t val)
{
  (void)self;
  _DAT_400600c4 = val & 0xffe;
  return;
}

/* @k10d write_engine_c_status_bits @ 0x10451cea
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_reg_c6(PrimeImgpCDriver *self, uint16_t val)
{
  (void)self;
  _DAT_400600c6 = val & 0x1ff0;
  return;
}

/* @k10d write_masked_value_to_mmio_10451cfa @ 0x10451cfa
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_reg_c8(PrimeImgpCDriver *self, uint16_t val)
{
  (void)self;
  _DAT_400600c8 = val & 0x1ff0;
  return;
}

/* @k10d write_masked_value_to_gpio_port_10451d0a @ 0x10451d0a
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_reg_ca(PrimeImgpCDriver *self, uint16_t val)
{
  (void)self;
  _DAT_400600ca = val & 0x1ff0;
  return;
}

/* @k10d write_masked_value_to_gpio_port_10451d1a @ 0x10451d1a
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_addr_cc(PrimeImgpCDriver *self, uint32_t addr)
{
  (void)self;
  _DAT_400600cc = addr & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_gpio_port_10451d3e @ 0x10451d3e
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_addr_d0(PrimeImgpCDriver *self, uint32_t addr)
{
  (void)self;
  _DAT_400600d0 = addr & 0x3ffffff0;
  return;
}

/* @k10d write_masked_value_to_gpio_port_10451d62 @ 0x10451d62
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_addr_d4(PrimeImgpCDriver *self, uint32_t addr)
{
  (void)self;
  _DAT_400600d4 = addr & 0x3ffffff0;
  return;
}

/* @k10d map_mode_index_to_gpio_value @ 0x10451d86
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_mode_d8(PrimeImgpCDriver *self, int32_t mode_idx)
{
  uint16_t uMmio; /* built here, stored once (as stock) */

  (void)self;
  uMmio = 0;
  if (mode_idx == 0) {
    uMmio = 0;
  }
  else if (mode_idx == 1) {
    uMmio = 2;
  }
  else if (mode_idx == 2) {
    uMmio = 3;
  }
  else if (mode_idx == 3) {
    uMmio = 1;
  }
  _DAT_400600d8 = uMmio;
  return;
}

/* @k10d write_12bit_field_to_gpio_port_10451de0 @ 0x10451de0
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_reg_da(PrimeImgpCDriver *self, uint16_t val)
{
  (void)self;
  _DAT_400600da = val & 0xfff;
  return;
}

/* @k10d write_12bit_field_to_gpio_port_10451e02 @ 0x10451e02
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_reg_e2(PrimeImgpCDriver *self, uint16_t val)
{
  (void)self;
  _DAT_400600e2 = val & 0xfff;
  return;
}

/* @k10d write_four_mmio_values @ 0x10451e24
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_quad_da(PrimeImgpCDriver *self, uint16_t v0, uint16_t v1, uint16_t v2, uint16_t v3)
{
  (void)self;
  _DAT_400600da = v0 & 0xfff;
  _DAT_400600dc = v1 & 0xfff;
  _DAT_400600de = v2 & 0xfff;
  _DAT_400600e0 = v3 & 0xfff;
  return;
}

/* @k10d write_four_12bit_fields_to_mmio @ 0x10451e80
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_quad_e2(PrimeImgpCDriver *self, uint16_t v0, uint16_t v1, uint16_t v2, uint16_t v3)
{
  (void)self;
  _DAT_400600e2 = v0 & 0xfff;
  _DAT_400600e4 = v1 & 0xfff;
  _DAT_400600e6 = v2 & 0xfff;
  _DAT_400600e8 = v3 & 0xfff;
  return;
}

/* @k10d write_key_port_low_bits @ 0x10451edc
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_reg_ea(PrimeImgpCDriver *self, uint16_t val)
{
  (void)self;
  _DAT_400600ea = val & 0xfff;
  return;
}

/* @k10d write_keypad_port_low_bits @ 0x10451efe
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_reg_ec(PrimeImgpCDriver *self, uint16_t val)
{
  (void)self;
  _DAT_400600ec = val & 0xfff;
  return;
}

/* @k10d set_gpio_key_port_bit_10451f20 @ 0x10451f20
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_flag_f0(PrimeImgpCDriver *self, int32_t enable)
{
  (void)self;
  _DAT_400600f0 = (uint16_t)(enable != 0);
  return;
}

/* @k10d set_gpio_key_port_bit_10451f46 @ 0x10451f46
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_flag_f2(PrimeImgpCDriver *self, int32_t enable)
{
  (void)self;
  _DAT_400600f2 = (uint16_t)(enable != 0);
  return;
}

/* @k10d FUN_10451f6c @ 0x10451f6c
 * unit: 127_rtos_kernel_services
 * @end */
uint16_t prime_imgp_c_driver_read_reg_f4(PrimeImgpCDriver *self)
{
  uint16_t uVar1;

  (void)self;
  uVar1 = DAT_400600f4;
  return uVar1;
}

/* @k10d FUN_10451f76 @ 0x10451f76
 * unit: 127_rtos_kernel_services
 * @end */
uint16_t prime_imgp_c_driver_read_flag_f6(PrimeImgpCDriver *self)
{
  uint16_t uVar1;

  (void)self;
  uVar1 = DAT_400600f6;
  return uVar1 & 1;
}

/* @k10d write_keypad_port_bytes @ 0x10451f86
 * unit: 127_rtos_kernel_services
 * @end */
void prime_imgp_c_driver_set_coeffs_f8(PrimeImgpCDriver *self, const uint16_t *coeffs)
{
  (void)self;
  if (coeffs != (const uint16_t *)0x0) {
    _DAT_400600f8 = coeffs[0] & 0x7f;
    _DAT_400600fa = coeffs[1] & 0x3f;
    _DAT_400600fc = coeffs[2] & 0x3f;
    _DAT_400600fe = coeffs[3] & 0x3f;
  }
  return;
}
