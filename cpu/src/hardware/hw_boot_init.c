/* Target #133 Phase B: HwBootInit + ReloadTimerChannel low-level helpers + ImagingIrqMux49 vtable stubs.
 * 0x104393f2..0x1043cf9e in cpu/src/hardware/hw_boot_init.c (44 functions).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "hw_boot_init.h"
#include "reload_timer_channel.h"
#include "imaging_irq_mux_drivers.h"
#include "app_main_boot_mgr.h"
#include "syscall_traps.h"
#include "gpio_pin_driver.h"

/* @k10d free_object_if_flag_set_104393f2 @ 0x104393f2
 * name: verified (deleting destructor stub setting vtable 0x105a01fc at +0x10)
 * unit: hardware
 * @end */
void hw_boot_obj_105a01fc_delete(void *self, uint32_t flags)
{
    if (self != (void *)0) {
        *(uint32_t *)((uint8_t *)self + 0x10) = 0x105a01fcU/*ROM*/;
        if ((flags & 1U) != 0U) {
            heap_free(self);
        }
    }
}

/* @k10d init_spi_register_table_15 @ 0x10439414
 * name: verified (early board GPIO/pinmux init for ports 0..F at 0x50000100..0x5000030f + board strap check)
 * unit: hardware
 * @end */
void init_spi_register_table_15(void)
{
    uint8_t strap;

    /* slot 0x9 */
    DAT_50000109 = 0;
    DAT_50000209 = 5;
    DAT_50000309 = 4;

    /* slot 0x0 */
    DAT_50000100 = 0;
    DAT_50000200 = 0;
    /* Read hardware board-revision strap pins (bits 4-7 of PDR9; DDR9=0x05 -> inputs),
       matching stock 0x1043944a..0x1043944e. */
    strap = (uint8_t)(DAT_50000109 & 0xf0U);
    DAT_50000301 = 0xf;
    DAT_50000201 = 0x70;
    DAT_50000101 = 0;

    /* slot 0x2 */
    DAT_50000102 = 0;
    DAT_50000202 = 0xef;
    DAT_50000302 = 0xf7;

    /* slot 0x3 */
    DAT_50000103 = 0;
    DAT_50000203 = 0xff;
    DAT_50000303 = 0;

    /* slot 0x4 */
    DAT_50000104 = 0;
    DAT_50000204 = 0x7f;
    DAT_50000304 = 0;

    /* slot 0x5 */
    DAT_50000105 = 0;
    DAT_50000205 = 0xfe;
    DAT_50000305 = 0xec;

    /* slot 0x6 */
    DAT_50000106 = 0;
    DAT_50000206 = 0xe0;
    DAT_50000306 = 0x10;

    /* slot 0x7 */
    DAT_50000107 = 0;
    DAT_50000207 = 0x1f;

    /* slot 0x8 */
    DAT_50000108 = 0;
    DAT_50000208 = 0x7e;
    DAT_50000308 = 0xfe;

    /* slot 0xa */
    DAT_5000010a = 0;
    DAT_5000020a = 0xff;

    /* slot 0xb */
    DAT_5000010b = 0;
    DAT_5000020b = 0xff;

    /* slot 0xc */
    DAT_5000010c = 0;
    DAT_5000020c = 0xf3;
    DAT_5000030c = 0;

    /* slot 0xd: board-revision strap check (stock 0x104394d0..0x104394e8). */
    if ((strap == 0xf0U) || (strap == 0x10U)) {
        DAT_5000010d = 0x40;
    } else {
        DAT_5000010d = 0;
    }
    DAT_5000020d = 0xff;

    /* slot 0xe */
    pdr_e = 4;
    ddr_e = 0xff;

    /* slot 0xf */
    DAT_5000010f = 0;
    DAT_5000020f = 1;
}

/* @k10d init_dma_buffer_pointers @ 0x104394fc
 * name: verified (early SoC bus/DMA base register init at 0x518..0x530)
 * unit: hardware
 * @end */
void init_dma_buffer_pointers(void)
{
    _DAT_00000518 = 0x20000000;
    _DAT_0000051c = 0x1fc0000;
    _DAT_00000520 = 0x1f000000;
    _DAT_00000530 = 0x73200000;
}

/* @k10d init_dma_config_16 @ 0x10439534
 * name: verified (early DMA channel control init at 0x38..0x41 and 0x6b000000..0x6b000014)
 * unit: hardware
 * @end */
void init_dma_config_16(void)
{
    DAT_00000041 = 0;
    DAT_00000040 = 0;
    DAT_00000039 = 0;
    DAT_00000038 = 0;

    _DAT_6b000000 = 0x7000000;
    _DAT_6b000004 = 0x3000000;
    _DAT_6b000008 = 0x3000000;
    _DAT_6b00000c = 0x7000000;
    _DAT_6b000010 = 0x1f000000;
    _DAT_6b000014 = 0x7000000;
}

/* @k10d init_mmio_ctrl_regs @ 0x1043957a
 * name: verified (early MMIO control block 0x40080000..0x40080006 init)
 * unit: hardware
 * @end */
void init_mmio_ctrl_regs(void)
{
    _DAT_40080000 = 0;
    _DAT_40080002 = 0x30;
    _DAT_40080004 = 0;
    _DAT_40080006 = 0;
}

/* @k10d halt_loop_infinite @ 0x10439594
 * name: verified (companion-SPI block 0x40070000 init + ready poll; legacy symbol name kept for asm)
 * unit: hardware
 * @end */
void halt_loop_infinite(void)
{
    volatile unsigned short *spi_regs = (volatile unsigned short *)0x40070000;

    spi_regs[0x10] = 0x0405;  /* +0x20 */
    spi_regs[0x01] = 0x043a;  /* +0x02 */
    spi_regs[0x02] = 0x0400;  /* +0x04 */
    spi_regs[0x03] = 0x0000;  /* +0x06 */
    spi_regs[0x04] = 0x0000;  /* +0x08 */
    spi_regs[0x05] = 0x0090;  /* +0x0a */
    spi_regs[0x06] = 0x0000;  /* +0x0c */
    *(volatile unsigned int *)(spi_regs + 0x0a) = 0x07ffffff;  /* +0x14, 32-bit store */
    spi_regs[0x0d] = 0x554d;  /* +0x1a */
    spi_regs[0x0e] = 0x554f;  /* +0x1c */
    spi_regs[0x0f] = 0x8888;  /* +0x1e */
    spi_regs[0x11] = 0x8888;  /* +0x22 */
    spi_regs[0x08] = 0x6a80;  /* +0x10 */
    spi_regs[0x07] = 0x0080;  /* +0x0e: assert start bit */

    /* wait for companion-SPI ready: poll bit7 of status register at +0x0c */
    while ((spi_regs[0x06] & 0x0080) != 0x0080)
        ;
}

/* @k10d init_dma_status_regs @ 0x10439612
 * name: verified (early ASIC/keypad reset writes to 0x40040000, 0x400403f2, 0x40060000)
 * unit: hardware
 * @end */
void init_dma_status_regs(void)
{
    _DAT_40040000 = 0x8000;
    _DAT_400403f2 = 0;
    _DAT_40060000/*KEYPAD*/ = 0;
}

/* @k10d init_ctrl_block_17 @ 0x10439638
 * name: verified (early clock/watchdog control bytes at 0x3e0, 0x3e7, 0x3e3)
 * unit: hardware
 * @end */
uint32_t init_ctrl_block_17(uint32_t arg)
{
    DAT_000003e0 = 0xc0;
    DAT_000003e7 = 3;
    DAT_000003e3 = 0;
    return arg;
}

/* @k10d noop_stub @ 0x10439672
 * name: verified (bare ret preserving r4, called after ROM init table)
 * unit: hardware
 * @end */
uint32_t noop_stub(uint32_t arg)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return arg;
}

/* @k10d app_main_task1 @ 0x10439674
 * name: verified (Task 1 boot entry: init/start/launch AppMainBootMgr, then release RTOS scheduler)
 * unit: hardware
 * @end */
void app_main_task1(void)
{
    AppMainBootMgr *mgr;
    const vtbl_entry *vt;

    mgr = app_main_boot_mgr_get_instance();
    vt = (const vtbl_entry *)(uintptr_t)mgr->vtable;
    vt[2].fn((int)(uintptr_t)mgr + (int)vt[2].adj, 0);

    mgr = app_main_boot_mgr_get_instance();
    vt = (const vtbl_entry *)(uintptr_t)mgr->vtable;
    vt[3].fn((int)(uintptr_t)mgr + (int)vt[3].adj, 0);

    mgr = app_main_boot_mgr_get_instance();
    vt = (const vtbl_entry *)(uintptr_t)mgr->vtable;
    vt[5].fn((int)(uintptr_t)mgr + (int)vt[5].adj);

    __trap_rtos_sched_start_gate();
}

/* @k10d call_helper_with_fixed_flag @ 0x1043c510
 * name: verified (ReloadTimerChannel: configure with prescaler CSL=0x80)
 * unit: hardware
 * @end */
void reload_timer_cfg_prescaler_80(ReloadTimerChannel *self,
                                   uint32_t reload_val,
                                   int32_t irq_en,
                                   uint8_t reload_mode)
{
    reload_timer_configure(self, reload_val, 0x80U, irq_en, reload_mode);
}

/* @k10d call_helper_with_0x100_arg @ 0x1043c526
 * name: verified (ReloadTimerChannel: configure with prescaler CSL=0x100)
 * unit: hardware
 * @end */
void reload_timer_cfg_prescaler_100(ReloadTimerChannel *self,
                                    uint32_t reload_val,
                                    int32_t irq_en,
                                    uint8_t reload_mode)
{
    reload_timer_configure(self, reload_val, 0x100U, irq_en, reload_mode);
}

/* @k10d call_helper_with_0x180_arg @ 0x1043c53e
 * name: verified (ReloadTimerChannel: configure with prescaler CSL=0x180)
 * unit: hardware
 * @end */
void reload_timer_cfg_prescaler_180(ReloadTimerChannel *self,
                                    uint32_t reload_val,
                                    int32_t irq_en,
                                    uint8_t reload_mode)
{
    reload_timer_configure(self, reload_val, 0x180U, irq_en, reload_mode);
}

/* @k10d call_virtual_slot_12 @ 0x1043c55e
 * name: verified (ReloadTimerChannel: invoke vslot[12] via primary vtable at +0x04)
 * unit: hardware
 * @end */
void reload_timer_vcall_slot12(ReloadTimerChannel *self)
{
    const vtbl_entry *vt = (const vtbl_entry *)(uintptr_t)self->base.base.base.vtable;
    vt[12].fn((int)(uintptr_t)self + (int)vt[12].adj);
}

/* @k10d free_pointer_at_offset_0x10_1043c578 @ 0x1043c578
 * name: verified (ReloadTimerChannel: clear pin_a GPIO data if non-NULL)
 * unit: hardware
 * @end */
void reload_timer_pin_a_clear(ReloadTimerChannel *self)
{
    if (self->pin_a != (void *)0) {
        gpio_pin_driver_clear_data((GpioPinDriver *)self->pin_a);
    }
}

/* @k10d free_pointer_at_offset_0x10_1043c58e @ 0x1043c58e
 * name: verified (ReloadTimerChannel: set pin_a GPIO data if non-NULL)
 * unit: hardware
 * @end */
void reload_timer_pin_a_set(ReloadTimerChannel *self)
{
    if (self->pin_a != (void *)0) {
        gpio_pin_driver_set_data((GpioPinDriver *)self->pin_a);
    }
}

/* @k10d free_pointer_at_offset_0x10_1043c5a4 @ 0x1043c5a4
 * name: verified (ReloadTimerChannel: configure pin_a as GPIO input if non-NULL)
 * unit: hardware
 * @end */
void reload_timer_pin_a_input(ReloadTimerChannel *self)
{
    if (self->pin_a != (void *)0) {
        gpio_pin_driver_set_input((GpioPinDriver *)self->pin_a);
    }
}

/* @k10d free_pointer_at_offset_0x10_1043c5ba @ 0x1043c5ba
 * name: verified (ReloadTimerChannel: configure pin_a as GPIO output if non-NULL)
 * unit: hardware
 * @end */
void reload_timer_pin_a_output(ReloadTimerChannel *self)
{
    if (self->pin_a != (void *)0) {
        gpio_pin_driver_set_output((GpioPinDriver *)self->pin_a);
    }
}

/* @k10d release_object_at_offset_0x14_1043c5d0 @ 0x1043c5d0
 * name: verified (ReloadTimerChannel: clear pin_b GPIO data if non-NULL)
 * unit: hardware
 * @end */
void reload_timer_pin_b_clear(ReloadTimerChannel *self)
{
    if (self->pin_b != (void *)0) {
        gpio_pin_driver_clear_data((GpioPinDriver *)self->pin_b);
    }
}

/* @k10d release_object_at_offset_0x14_1043c5e6 @ 0x1043c5e6
 * name: verified (ReloadTimerChannel: set pin_b GPIO data if non-NULL)
 * unit: hardware
 * @end */
void reload_timer_pin_b_set(ReloadTimerChannel *self)
{
    if (self->pin_b != (void *)0) {
        gpio_pin_driver_set_data((GpioPinDriver *)self->pin_b);
    }
}

/* @k10d free_object_field_at_offset_0x14_1043c5fc @ 0x1043c5fc
 * name: verified (ReloadTimerChannel: configure pin_b as GPIO input if non-NULL)
 * unit: hardware
 * @end */
void reload_timer_pin_b_input(ReloadTimerChannel *self)
{
    if (self->pin_b != (void *)0) {
        gpio_pin_driver_set_input((GpioPinDriver *)self->pin_b);
    }
}

/* @k10d free_object_field_at_offset_0x14_1043c612 @ 0x1043c612
 * name: verified (ReloadTimerChannel: configure pin_b as GPIO output if non-NULL)
 * unit: hardware
 * @end */
void reload_timer_pin_b_output(ReloadTimerChannel *self)
{
    if (self->pin_b != (void *)0) {
        gpio_pin_driver_set_output((GpioPinDriver *)self->pin_b);
    }
}

/* @k10d free_object_at_offset_0x14_1043c628 @ 0x1043c628
 * name: verified (ReloadTimerChannel: switch pin_b to GPIO mode if non-NULL)
 * unit: hardware
 * @end */
void reload_timer_pin_b_gpio_mode(ReloadTimerChannel *self)
{
    if (self->pin_b != (void *)0) {
        gpio_pin_driver_set_gpio_mode((GpioPinDriver *)self->pin_b);
    }
}

/* @k10d free_object_at_offset_0x14_1043c63e @ 0x1043c63e
 * name: verified (ReloadTimerChannel: switch pin_b to peripheral mode if non-NULL)
 * unit: hardware
 * @end */
void reload_timer_pin_b_periph_mode(ReloadTimerChannel *self)
{
    if (self->pin_b != (void *)0) {
        gpio_pin_driver_set_periph_mode((GpioPinDriver *)self->pin_b);
    }
}

/* @k10d call_helper_with_0x1000 @ 0x1043c654
 * name: verified (ReloadTimerChannel: RMW TMCSR bit 12 [mask 0x1000])
 * unit: hardware
 * @end */
void reload_timer_set_tmcsr_1000(ReloadTimerChannel *self, uint16_t val)
{
    reload_timer_rmw_tmcsr(self, val, 0x1000U);
}

/* @k10d set_flag_with_default @ 0x1043c662
 * name: verified (ReloadTimerChannel: RMW TMCSR RELD bit 4 [mask 0x10])
 * unit: hardware
 * @end */
void reload_timer_set_reload_mode(ReloadTimerChannel *self, int32_t enable)
{
    uint16_t bit = (enable == 0) ? 0U : 0x10U;
    reload_timer_rmw_tmcsr(self, bit, 0x10U);
}

/* @k10d call_helper_with_0x380 @ 0x1043c676
 * name: verified (ReloadTimerChannel: RMW TMCSR CSL bits 7..9 [mask 0x380])
 * unit: hardware
 * @end */
void reload_timer_set_csl_bits(ReloadTimerChannel *self, uint16_t csl)
{
    reload_timer_rmw_tmcsr(self, csl, 0x380U);
}

/* @k10d call_helper_with_0xc00_flag @ 0x1043c684
 * name: verified (ReloadTimerChannel: RMW TMCSR MOD bits 10..11 [mask 0xc00])
 * unit: hardware
 * @end */
void reload_timer_set_mod_bits(ReloadTimerChannel *self, uint16_t mod)
{
    reload_timer_rmw_tmcsr(self, mod, 0xc00U);
}

/* @k10d clear_or_set_flag_18 @ 0x1043c692
 * name: verified (ReloadTimerChannel: disable INTE/UF [&= 0xfff3] or set INTE bit 3)
 * unit: hardware
 * @end */
void reload_timer_set_irq_enable(ReloadTimerChannel *self, int32_t enable)
{
    if (enable == 0) {
        *self->tmcsr_reg = (uint16_t)(*self->tmcsr_reg & 0xfff3U);
    } else {
        reload_timer_rmw_tmcsr(self, 8U, 8U);
    }
}

/* @k10d call_helper_with_flag_mask_1043c6b4 @ 0x1043c6b4
 * name: verified (ReloadTimerChannel: RMW TMCSR OUTL bit 5 [mask 0x20])
 * unit: hardware
 * @end */
void reload_timer_set_outl(ReloadTimerChannel *self, int32_t enable)
{
    uint16_t bit = (enable == 0) ? 0U : 0x20U;
    reload_timer_rmw_tmcsr(self, bit, 0x20U);
}

/* @k10d clear_bit_2_of_word_at_offset_0x18_1043c6c8 @ 0x1043c6c8
 * name: verified (ReloadTimerChannel: clear TMCSR underflow bit 2 [&= 0xfffb])
 * unit: hardware
 * @end */
void reload_timer_clear_uf_a(ReloadTimerChannel *self)
{
    *self->tmcsr_reg = (uint16_t)(*self->tmcsr_reg & 0xfffbU);
}

/* @k10d clear_bit_2_of_word_at_offset_0x18_1043c6d8 @ 0x1043c6d8
 * name: verified (ReloadTimerChannel: clear TMCSR underflow bit 2 [&= 0xfffb] in ISR)
 * unit: hardware
 * @end */
void reload_timer_clear_uf_b(ReloadTimerChannel *self)
{
    *self->tmcsr_reg = (uint16_t)(*self->tmcsr_reg & 0xfffbU);
}

/* @k10d set_two_byte_state_flag @ 0x1043c6e8
 * name: verified (ReloadTimerChannel: RMW TMCSR TRG/CNTE bit 1 [mask 0x2])
 * unit: hardware
 * @end */
void reload_timer_set_trg(ReloadTimerChannel *self, int32_t enable)
{
    uint16_t bit = (enable == 0) ? 0U : 2U;
    reload_timer_rmw_tmcsr(self, bit, 2U);
}

/* @k10d set_flag_on_object_1043c6fc @ 0x1043c6fc
 * name: verified (ReloadTimerChannel: RMW TMCSR CNTE bit 0 [mask 0x1])
 * unit: hardware
 * @end */
void reload_timer_set_cnte(ReloadTimerChannel *self, int32_t enable)
{
    reload_timer_rmw_tmcsr(self, (uint16_t)(enable != 0), 1U);
}

/* @k10d check_bit2_of_vtable_offset_0x18 @ 0x1043c712
 * name: verified (ReloadTimerChannel: test TMCSR underflow bit 2)
 * unit: hardware
 * @end */
bool reload_timer_is_uf_set(ReloadTimerChannel *self)
{
    return (*self->tmcsr_reg & 4U) != 0U;
}

/* @k10d call_helper_with_fixed_size @ 0x1043c748
 * name: verified (ReloadTimerChannel: RMW TMCSR CSL bits 7..9 [mask 0x380])
 * unit: hardware
 * @end */
void reload_timer_set_csl_bits_alt(ReloadTimerChannel *self, uint16_t csl)
{
    reload_timer_rmw_tmcsr(self, csl, 0x380U);
}

/* @k10d configure_object_with_five_params @ 0x1043c756
 * name: verified (ReloadTimerChannel: stop, load TMRLR, set MOD/CSL/RELD/TRG/INTE/CNTE)
 * unit: hardware
 * @end */
void reload_timer_configure(ReloadTimerChannel *self,
                            uint32_t reload_val,
                            uint32_t csl,
                            int32_t irq_en,
                            uint8_t reload_mode)
{
    const vtbl_entry *vt = (const vtbl_entry *)(uintptr_t)self->base.base.base.vtable;
    vt[5].fn((int)(uintptr_t)self + (int)vt[5].adj, reload_val, csl, irq_en);
    reload_timer_set_tmcsr_1000(self, 0x1000U);
    *self->tmrlr_reg = reload_val;
    reload_timer_set_tmcsr_1000(self, 0U);
    reload_timer_set_mod_bits(self, 0xc00U);
    reload_timer_set_csl_bits_alt(self, (uint16_t)csl);
    reload_timer_set_reload_mode(self, (int32_t)(uint32_t)reload_mode);
    reload_timer_set_trg(self, 1);
    reload_timer_set_irq_enable(self, irq_en);
    reload_timer_set_cnte(self, 1);
}

/* @k10d timer_delay_busywait @ 0x1043c7b8
 * name: verified (ReloadTimerChannel: blocking delay via TMCSR/TMRLR polling underflow bit 2)
 * unit: hardware
 * @end */
void reload_timer_delay_busywait(ReloadTimerChannel *self, uint32_t count, uint16_t prescaler)
{
    uint16_t tmcsr;
    /* Bug #17 (d351): Stock FCC emitted a volatile 16-bit full-mask RMW
     * (lduh @r1, r0; and #0xffff0000, r0; or r6, r0; sth r0, @r1) before the write. */
    volatile uint16_t *ctrl = self->tmcsr_reg;
    (void)*ctrl;
    *ctrl = (uint16_t)(prescaler | 0x1002U);
    *self->tmrlr_reg = count;
    reload_timer_rmw_tmcsr(self, 0U, 0x1000U);
    reload_timer_rmw_tmcsr(self, 1U, 1U);
    tmcsr = *self->tmcsr_reg;
    while ((tmcsr & 4U) == 0U) {
        tmcsr = *self->tmcsr_reg;
    }
    reload_timer_rmw_tmcsr(self, 0U, 1U);
}

/* @k10d update_status_word_bits_1043c816 @ 0x1043c816
 * name: verified (ReloadTimerChannel: masked TMCSR RMW preserving underflow bit 2 = 1)
 * unit: hardware
 * @end */
void reload_timer_rmw_tmcsr(ReloadTimerChannel *self, uint16_t val, uint16_t mask)
{
    *self->tmcsr_reg = (uint16_t)((*self->tmcsr_reg & ((mask | 4U) ^ 0xffffU)) |
                                  ((val | 4U) & (mask | 4U)));
}

/* @k10d alloc_and_zero_struct_1043c836 @ 0x1043c836
 * name: verified (ReloadTimerChannelConfig constructor: heap_alloc(0x24) if NULL, zero all 9 words)
 * unit: hardware
 * @end */
void reload_timer_channel_config_new(ReloadTimerChannelConfig *cfg)
{
    if ((cfg != (ReloadTimerChannelConfig *)0) ||
        (cfg = (ReloadTimerChannelConfig *)heap_alloc((void *)sizeof(ReloadTimerChannelConfig)),
         cfg != (ReloadTimerChannelConfig *)0)) {
        cfg->pin_a = (void *)0;
        cfg->pin_b = (void *)0;
        cfg->tmcsr_reg = (volatile uint16_t *)0;
        cfg->tmrlr_reg = (volatile uint32_t *)0;
        cfg->aux_reg = (volatile uint32_t *)0;
        cfg->tmr_reg = (volatile uint32_t *)0;
        cfg->service_id = 0;
        cfg->irq_num = 0U;
        cfg->irq_mux = (IrqMuxDriverBase *)0;
    }
}

/* @k10d free_if_flag_set_1043c874 @ 0x1043c874
 * name: verified (ReloadTimerChannelConfig deleting destructor)
 * unit: hardware
 * @end */
void reload_timer_channel_config_delete(ReloadTimerChannelConfig *cfg, uint32_t flags)
{
    if ((cfg != (ReloadTimerChannelConfig *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)cfg);
    }
}

/* @k10d return_true_stub_1043cf96 @ 0x1043cf96
 * name: verified (ImagingIrqMux49Driver vslot[2]: init stub returning 1)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux49_vslot2_ok(void)
{
    return 1U;
}

/* @k10d return_true_stub_1043cf9a @ 0x1043cf9a
 * name: verified (ImagingIrqMux49Driver vslot[3]: start stub returning 1)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux49_vslot3_ok(void)
{
    return 1U;
}

/* @k10d empty_stub_1043cf9e @ 0x1043cf9e
 * name: verified (ImagingIrqMux49Driver vslot[4]: stop no-op returning r4 unchanged)
 * unit: hardware
 * @end */
uint32_t imaging_irq_mux49_vslot4_noop(uint32_t self_raw)
{
    /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
    return self_raw;
}
