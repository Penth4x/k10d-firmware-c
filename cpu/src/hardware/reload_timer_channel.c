/* ---------------------------------------------------------------------------
 * reload_timer_channel.c — ReloadTimerChannel (cls_105a05a0, 0x28 B, 20 funcs)
 * 0x1043c1d4..0x1043c4d8 (Target #93 Phase B typed consolidation).
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "reload_timer_channel.h"

static inline void reload_timer_vcall_stop(ReloadTimerChannel *self)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)self->base.base.base.vtable;
    vt[5].fn((uint32_t)(uintptr_t)self + (uint32_t)(int32_t)vt[5].adj);
}

static inline void irq_dispatcher_vcall_add_listener(IrqDispatcher *disp,
                                                     IrqSourceSlot *slot,
                                                     uint32_t irq_num)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)disp->vtable;
    vt[3].fn((uint32_t)(uintptr_t)disp + (uint32_t)(int32_t)vt[3].adj,
             (uint32_t)(uintptr_t)slot,
             irq_num);
}

/* @k10d cpucom_ctx_init @ 0x1043c1d4
 * name: verified (BaseTimerChannelConfig 0x20-byte zero-initializing ctor)
 * unit: hardware
 * @end */
void base_timer_channel_config_new(BaseTimerChannelConfig *cfg)
{
    if ((cfg != (BaseTimerChannelConfig *)0) ||
        (cfg = (BaseTimerChannelConfig *)heap_alloc((void *)sizeof(BaseTimerChannelConfig)),
         cfg != (BaseTimerChannelConfig *)0)) {
        cfg->pin_a = 0U;
        cfg->pin_b = 0U;
        cfg->tmcsr_addr = 0U;
        cfg->tmrlr_addr = 0U;
        cfg->aux_addr = 0U;
        cfg->tmr_addr = 0U;
        cfg->service_id = 0;
        cfg->irq_num = 0U;
    }
}

/* @k10d free_if_flag_set_1043c20c @ 0x1043c20c
 * name: verified (BaseTimerChannelConfig deleting dtor)
 * unit: hardware
 * @end */
void base_timer_channel_config_delete(BaseTimerChannelConfig *cfg, uint32_t flags)
{
    if ((cfg != (BaseTimerChannelConfig *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)cfg);
    }
}

/* @k10d cls_105a05a0_new @ 0x1043c224
 * name: verified (ReloadTimerChannel constructor; 0x28 B, vtables 0x105a05a0/0x105a0620)
 * unit: hardware
 * @end */
ReloadTimerChannel *reload_timer_channel_new(ReloadTimerChannel *self,
                                             const ReloadTimerChannelConfig *cfg)
{
    if ((self != (ReloadTimerChannel *)0) ||
        (self = (ReloadTimerChannel *)heap_alloc((void *)sizeof(ReloadTimerChannel)),
         self != (ReloadTimerChannel *)0)) {
        timer_driver_base_new(&self->base);
        self->base.base.base.vtable = (uint32_t)(void *)0x105a05a0/*ROM*/;
        self->base.base.irq_slot.vtable = (uint32_t)(void *)0x105a0620/*ROM*/;
        self->pin_a = cfg->pin_a;
        self->pin_b = cfg->pin_b;
        self->tmcsr_reg = cfg->tmcsr_reg;
        self->tmrlr_reg = cfg->tmrlr_reg;
        self->tmr_reg = cfg->tmr_reg;
        self->aux_reg = cfg->aux_reg;
        irq_source_driver_base_register_service(&self->base.base, cfg->service_id);
        irq_dispatcher_vcall_add_listener(&cfg->irq_mux->irq_mux,
                                          &self->base.base.irq_slot,
                                          cfg->irq_num);
    }
    return self;
}

/* @k10d cls_105a05a0_delete @ 0x1043c2c2
 * name: verified (ReloadTimerChannel deleting destructor)
 * unit: hardware
 * @end */
void reload_timer_channel_delete(ReloadTimerChannel *self, uint32_t flags)
{
    if (self != (ReloadTimerChannel *)0) {
        self->base.base.base.vtable = (uint32_t)(void *)0x105a05a0/*ROM*/;
        self->base.base.irq_slot.vtable = (uint32_t)(void *)0x105a0620/*ROM*/;
        timer_driver_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d return_true_stub_1043c304 @ 0x1043c304
 * name: verified (ReloadTimerChannel vslot[2]: init, returns 1)
 * unit: hardware
 * @end */
uint32_t reload_timer_channel_init(void)
{
    return 1U;
}

/* @k10d invoke_virtual_slot_5_1043c308 @ 0x1043c308
 * name: verified (ReloadTimerChannel vslot[3]: start, stops channel via vslot[5] and returns 1)
 * unit: hardware
 * @end */
uint32_t reload_timer_channel_start(ReloadTimerChannel *self)
{
    reload_timer_vcall_stop(self);
    return 1U;
}

/* @k10d empty_stub_1043c324 @ 0x1043c324
 * name: verified (ReloadTimerChannel vslot[4]: stop no-op, bare ret preserving r4)
 * unit: hardware
 * @end */
uint32_t reload_timer_channel_stop_noop(uint32_t arg)
{
    /* Bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it. */
    return arg;
}

/* @k10d call_two_object_methods @ 0x1043c326
 * name: verified (ReloadTimerChannel IRQ handler: clear UF bit 2 and dispatch IrqSourceSlot)
 * unit: hardware
 * @end */
void reload_timer_channel_irq_handler(ReloadTimerChannel *self, uint32_t irq_arg)
{
    clear_bit_2_of_word_at_offset_0x18_1043c6d8((int)(uintptr_t)self);
    irq_source_slot_dispatch(&self->base.base.irq_slot, irq_arg);
}

/* @k10d clear_offset_0x18_field @ 0x1043c348
 * name: verified (ReloadTimerChannel vslot[5]: stop timer by clearing TMCSR to 0)
 * unit: hardware
 * @end */
void reload_timer_channel_stop(ReloadTimerChannel *self)
{
    *self->tmcsr_reg = 0U;
}

/* @k10d virtual_call_then_delay_1043c352 @ 0x1043c352
 * name: verified (ReloadTimerChannel vslot[6]: busy-wait delay in microseconds, 33 ticks/us)
 * unit: hardware
 * @end */
uint32_t reload_timer_channel_delay_us(ReloadTimerChannel *self, uint32_t us)
{
    if (us < 0x7c1f07cU) {
        reload_timer_vcall_stop(self);
        timer_delay_busywait((void *)self, ((us & 0xffffU) * 0x21U) - 1U, 0U);
    }
    return 1U;
}

/* @k10d virtual_call_then_delay_1043c38c @ 0x1043c38c
 * name: verified (ReloadTimerChannel vslot[7]: busy-wait delay in milliseconds, 2062 ticks/ms)
 * unit: hardware
 * @end */
uint32_t reload_timer_channel_delay_ms(ReloadTimerChannel *self, uint32_t ms)
{
    if (ms < 0x1fc668U) {
        reload_timer_vcall_stop(self);
        timer_delay_busywait((void *)self, ((ms & 0xffffU) * 0x80eU) - 1U, 0x800U);
    }
    return 1U;
}

/* @k10d configure_object_with_virtual_call @ 0x1043c3ca
 * name: verified (ReloadTimerChannel vslot[8]: start timer in microseconds)
 * unit: hardware
 * @end */
uint32_t reload_timer_channel_start_us(ReloadTimerChannel *self,
                                       uint32_t us,
                                       int32_t reload_mode,
                                       int32_t irq_en)
{
    if (us < 0x7c1f07cU) {
        reload_timer_vcall_stop(self);
        update_status_word_bits_1043c816((void *)self, 0x1002U, 0xffffU);
        *self->tmrlr_reg = (uint32_t)(((int32_t)((us & 0xffffU) * 0x42U) >> 1) - 1);
        update_status_word_bits_1043c816((void *)self, 0U, 0x1000U);
        set_flag_with_default((void *)self, irq_en);
        clear_or_set_flag_18((void *)self, reload_mode);
        set_flag_on_object_1043c6fc((void *)self, 1);
    }
    return 1U;
}

/* @k10d dispatch_event_if_below_threshold @ 0x1043c430
 * name: verified (ReloadTimerChannel vslot[9]: start timer in milliseconds)
 * unit: hardware
 * @end */
uint32_t reload_timer_channel_start_ms(ReloadTimerChannel *self,
                                       uint32_t ms,
                                       int32_t reload_mode,
                                       int32_t irq_en)
{
    if (ms < 0x1fc668U) {
        reload_timer_vcall_stop(self);
        update_status_word_bits_1043c816((void *)self, 0x1802U, 0xffffU);
        *self->tmrlr_reg = ((ms & 0xffffU) * 0x80eU) - 1U;
        update_status_word_bits_1043c816((void *)self, 0U, 0x1000U);
        set_flag_with_default((void *)self, irq_en);
        clear_or_set_flag_18((void *)self, reload_mode);
        set_flag_on_object_1043c6fc((void *)self, 1);
    }
    return 1U;
}

/* @k10d forward_bool_to_helper @ 0x1043c496
 * name: verified (ReloadTimerChannel vslot[10]: query underflow flag bit 2)
 * unit: hardware
 * @end */
bool reload_timer_channel_is_underflow(ReloadTimerChannel *self)
{
    return check_bit2_of_vtable_offset_0x18((void *)self);
}

/* @k10d call_helper_and_return_one_1043c49e @ 0x1043c49e
 * name: verified (ReloadTimerChannel vslot[11]: clear underflow flag bit 2, returns 1)
 * unit: hardware
 * @end */
uint32_t reload_timer_channel_clear_underflow(ReloadTimerChannel *self)
{
    clear_bit_2_of_word_at_offset_0x18_1043c6c8((int)(uintptr_t)self);
    return 1U;
}

/* @k10d call_helper_with_zero_arg_1043c4a8 @ 0x1043c4a8
 * name: verified (ReloadTimerChannel vslot[12]: disable underflow IRQ bit 1, returns 1)
 * unit: hardware
 * @end */
uint32_t reload_timer_channel_disable_irq(ReloadTimerChannel *self)
{
    set_two_byte_state_flag((void *)self, 0);
    return 1U;
}

/* @k10d return_0x1fc667_stub_1043c4b4 @ 0x1043c4b4
 * name: verified (ReloadTimerChannel vslot[13]: max millisecond interval 0x1fc667)
 * unit: hardware
 * @end */
uint32_t reload_timer_channel_get_max_ms(void)
{
    return 0x1fc667U;
}

/* @k10d return_0x7c1f07b_stub_1043c4bc @ 0x1043c4bc
 * name: verified (ReloadTimerChannel vslot[14]: max microsecond interval 0x7c1f07b)
 * unit: hardware
 * @end */
uint32_t reload_timer_channel_get_max_us(void)
{
    return 0x7c1f07bU;
}

/* @k10d set_bit0_in_word_at_offset_0x18 @ 0x1043c4c4
 * name: verified (ReloadTimerChannel trigger: clear UF bit 2 and set TRG bit 0 in TMCSR)
 * unit: hardware
 * @end */
void reload_timer_channel_trigger(ReloadTimerChannel *self)
{
    *self->tmcsr_reg = (uint16_t)((*self->tmcsr_reg & 0xfffaU) | 1U);
}

/* @k10d write_offset_to_object_field @ 0x1043c4d8
 * name: verified (ReloadTimerChannel set TMRLR reload count in microseconds, 33 ticks/us)
 * unit: hardware
 * @end */
void reload_timer_channel_set_reload_us(ReloadTimerChannel *self, uint32_t us)
{
    if (us < 0x7c1f07cU) {
        *self->tmrlr_reg = (uint32_t)(((int32_t)((us & 0xffffU) * 0x42U) >> 1) - 1);
    }
}
