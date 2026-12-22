/*
 * RgbPipelineController (cls_105d4d68, 0x44 bytes) — image-pipeline R/G/B
 * channel controller.
 * Consolidated from cpu/src/265_settings_context_manager/ (6 functions).
 */
#include "rgb_pipeline_controller.h"
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_ccd_dma_driver.h"
#include "prime_fe_mmio_regs.h"
#include "service_registry.h"

/* @k10d cls_105d4d68_new @ 0x10501a5c
 * name: verified (structural evidence: heap_alloc(0x44) when NULL; stores vtable 0x105d4d68; returns param_1)
 * unit: hardware
 * @end */
RgbPipelineController *rgb_pipeline_controller_new(RgbPipelineController *self)
{
    if ((self != (RgbPipelineController *)0) ||
        (self = (RgbPipelineController *)heap_alloc((void *)sizeof(RgbPipelineController)),
         self != (RgbPipelineController *)0)) {
        subsystem_base_new(&self->base);
        irq_source_slot_new(&self->irq_slot);
        self->base.vtable = 0x105d4d68U/*ROM*/;
        self->irq_slot.vtable = 0x105d4d98U/*ROM*/;
        self->state_flag = 0U;
        self->parent_mgr = (void *)0;
        self->hw_base = 0U;
        self->reg_10 = 0U;
        self->ch_r = 0U;
        self->ch_g = 0U;
        self->ch_b = 0U;
        self->reg_68 = 0U;
        self->reg_6c = 0U;
        self->reg_70 = 0U;
        self->reg_74 = 0U;
        self->reg_78 = 0U;
        self->reg_7c = 0U;
        self->reg_80 = 0U;
    }
    return self;
}

/* @k10d cls_105d4d68_delete @ 0x10501ae2
 * name: verified (RgbPipelineController deleting destructor, vtables 0x105d4d68 / 0x105d4d98)
 * unit: hardware
 * @end */
void rgb_pipeline_controller_delete(RgbPipelineController *self, uint32_t flags)
{
    if (self != (RgbPipelineController *)0) {
        self->base.vtable = 0x105d4d68U/*ROM*/;
        self->irq_slot.vtable = 0x105d4d98U/*ROM*/;
        irq_source_slot_delete(&self->irq_slot, 0U);
        subsystem_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d initialize_struct_field_offsets @ 0x10501b30
 * name: verified (looks up service 0xc1 and binds R/G/B channel & register pointers)
 * unit: hardware
 * @end */
uint32_t rgb_pipeline_controller_init(RgbPipelineController *self)
{
    void *reg = (void *)service_registry_get_instance();
    uint32_t base = service_registry_lookup(reg, 0xc1);

    self->hw_base = base;
    self->reg_10 = base + 0x10U;
    self->ch_r = self->hw_base + 0x14U;
    self->ch_g = self->hw_base + 0x30U;
    self->ch_b = self->hw_base + 0x4cU;
    self->reg_68 = self->hw_base + 0x68U;
    self->reg_6c = self->hw_base + 0x6cU;
    self->reg_70 = self->hw_base + 0x70U;
    self->reg_74 = self->hw_base + 0x74U;
    self->reg_78 = self->hw_base + 0x78U;
    self->reg_7c = self->hw_base + 0x7cU;
    self->reg_80 = self->hw_base + 0x80U;
    return 1U;
}

/* @k10d reset_rgb_pipeline_channels @ 0x10501bd4
 * name: verified (resets R/G/B pipeline channels and sets 14-bit full-scale saturation 0x3fff)
 * unit: hardware
 * @end */
uint32_t rgb_pipeline_controller_reset_channels(RgbPipelineController *self)
{
    int sub_r;
    int sub_g;
    int sub_b;

    if (prime_ccd_ch_op_4562((uint32_t *)(uintptr_t)self->ch_g) != 0) {
        set_bit15_of_first_word((uint32_t *)(uintptr_t)self->ch_g, 0);
    }
    if (prime_ccd_ch_op_4562((uint32_t *)(uintptr_t)self->ch_b) != 0) {
        set_bit15_of_first_word((uint32_t *)(uintptr_t)self->ch_b, 0);
    }
    prime_ccd_ch_op_48fe((int *)(uintptr_t)self->ch_r, 0);
    prime_ccd_ch_op_48fe((int *)(uintptr_t)self->ch_g, 0);
    prime_ccd_ch_op_48fe((int *)(uintptr_t)self->ch_b, 0);

    sub_r = (int)(self->ch_r + 0x14U);
    sub_g = (int)(self->ch_g + 0x14U);
    sub_b = (int)(self->ch_b + 0x14U);

    prime_fe_set_clamp_f0((int *)(uintptr_t)sub_r, (ushort)0);
    prime_fe_set_clamp_f2((int *)(uintptr_t)sub_r, (ushort)0);
    prime_fe_set_clamp_f0((int *)(uintptr_t)sub_g, (ushort)0);
    prime_fe_set_clamp_f2((int *)(uintptr_t)sub_g, (ushort)0);
    prime_fe_set_clamp_f0((int *)(uintptr_t)sub_b, (ushort)0);
    prime_fe_set_clamp_f2((int *)(uintptr_t)sub_b, (ushort)0);

    prime_fe_set_clamp_f4((int *)(uintptr_t)sub_r, (ushort)0);
    prime_fe_set_clamp_f6((int *)(uintptr_t)sub_r, (ushort)0);
    prime_fe_set_clamp_f4((int *)(uintptr_t)sub_g, (ushort)0);
    prime_fe_set_clamp_f6((int *)(uintptr_t)sub_g, (ushort)0);
    prime_fe_set_clamp_f4((int *)(uintptr_t)sub_b, (ushort)0);
    prime_fe_set_clamp_f6((int *)(uintptr_t)sub_b, (ushort)0);

    prime_fe_set_clamp_f8((int *)(uintptr_t)sub_r, (ushort)0);
    prime_fe_set_clamp_fa((int *)(uintptr_t)sub_r, (ushort)0);
    prime_fe_set_clamp_f8((int *)(uintptr_t)sub_g, (ushort)0);
    prime_fe_set_clamp_fa((int *)(uintptr_t)sub_g, (ushort)0);
    prime_fe_set_clamp_f8((int *)(uintptr_t)sub_b, (ushort)0);
    prime_fe_set_clamp_fa((int *)(uintptr_t)sub_b, (ushort)0);

    prime_ccd_ch_reg_c_49f2((int *)(uintptr_t)self->ch_r, 0);
    prime_ccd_ch_reg_c_4a2c((int *)(uintptr_t)self->ch_r, 0);
    prime_ccd_ch_reg_c_4a66((int *)(uintptr_t)self->ch_r, 0);
    prime_ccd_ch_reg_c_4aa0((int *)(uintptr_t)self->ch_r, 0);
    prime_ccd_ch_reg_318a_5034((int *)(uintptr_t)self->ch_r, (ushort)0x3fff);

    prime_ccd_ch_reg_c_49f2((int *)(uintptr_t)self->ch_g, 0);
    prime_ccd_ch_reg_c_4a2c((int *)(uintptr_t)self->ch_g, 0);
    prime_ccd_ch_reg_c_4a66((int *)(uintptr_t)self->ch_g, 0);
    prime_ccd_ch_reg_c_4aa0((int *)(uintptr_t)self->ch_g, 0);
    prime_ccd_ch_reg_318a_5034((int *)(uintptr_t)self->ch_g, (ushort)0x3fff);

    prime_ccd_ch_reg_c_49f2((int *)(uintptr_t)self->ch_b, 0);
    prime_ccd_ch_reg_c_4a2c((int *)(uintptr_t)self->ch_b, 0);
    prime_ccd_ch_reg_c_4a66((int *)(uintptr_t)self->ch_b, 0);
    prime_ccd_ch_reg_c_4aa0((int *)(uintptr_t)self->ch_b, 0);
    prime_ccd_ch_reg_318a_5034((int *)(uintptr_t)self->ch_b, (ushort)0x3fff);

    return 1U;
}

/* @k10d empty_stub_10501e0c @ 0x10501e0c
 * name: by shape (bare ret vtable stub)
 * unit: hardware
 * @end */
uint32_t rgb_pipeline_controller_stop_noop(uint32_t self_raw)
{
    return self_raw;
}

/* @k10d return_0_stub_10501e0e @ 0x10501e0e
 * name: by shape (returns 0 vtable stub)
 * unit: hardware
 * @end */
uint32_t rgb_pipeline_controller_stub_zero(void)
{
    return 0U;
}

/* @k10d set_bit15_of_first_word @ 0x1045453e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets or clears bit 15 of the 16-bit word pointed to by the first argument based on the
 *   second argument.
 * summary:
 *   Reads the 16-bit value at the address stored in param_1. If param_2 is non-zero, it
 *   sets bit 15 (0x8000) of that value; otherwise, it clears bit 15. The modified value is
 *   written back to the same location. No other bits are modified.
 * @end */

__attribute__((noinline, noipa)) void set_bit15_of_first_word(uint32_t *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = *(ushort *)*param_1 & 0x80;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x8000;
  }
  *(ushort *)*param_1 = uVar1;
  return;
}
