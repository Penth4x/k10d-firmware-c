/* Target #109 Phase B: ImgpEngineScheduler (cls_105d48e4, 0x90 bytes) &
 * JpegQualityController (24 functions, -24 protos).
 * 0x104fe10e..0x104ff2f1 — Milbeaut M-4 2D IMGP Engine A/B/C job scheduler
 * and JPEG fit-to-size quality controller.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_mgr_277.h"
#include "ae_ev_offset_control_ops.h"
#include "rtos_semaphore.h"
#include "service_registry.h"
#include "imgp_engine_scheduler.h"

/* @k10d imgp_sched_new @ 0x104fe10e
 * name: verified (ImgpEngineScheduler ctor: heap_alloc(0x90) when NULL; vtables 0x105d48e4/0x105d4914)
 * unit: hardware
 * @end */
ImgpEngineScheduler *imgp_sched_new(ImgpEngineScheduler *self)
{
    if ((self != (ImgpEngineScheduler *)0) ||
        (self = (ImgpEngineScheduler *)heap_alloc((void *)sizeof(ImgpEngineScheduler)),
         self != (ImgpEngineScheduler *)0)) {
        subsystem_base_new(&self->base);
        irq_source_slot_new(&self->irq_slot);
        self->base.vtable          = 0x105d48e4U/*ROM*/;
        self->irq_slot.vtable      = 0x105d4914U/*ROM*/;
        self->imgp_a               = (PrimeImgpADriver *)0;
        self->imgp_b               = (PrimeImgpBDriver *)0;
        self->imgp_c               = (PrimeImgpCDriver *)0;
        self->irq_ctrl             = 0U;
        async_listener_slot_new(&self->slot_a);
        async_listener_slot_new(&self->slot_b);
        async_listener_slot_new(&self->slot_c);
        self->cached_a_job.op_mode  = 6U;
        self->cached_a_job.src_addr = 0U;
        self->cached_a_job.dst_addr = 0U;
        self->cached_a_job.size0    = 0U;
        self->cached_a_job.size1    = 0U;
        self->cached_a_job.stride0  = 0U;
        self->cached_a_job.stride1  = 0U;
        self->cached_a_job.src_x    = 0U;
        self->cached_a_job.src_y    = 0U;
        self->cached_a_job.dst_x    = 0U;
        self->cached_a_job.dst_y    = 0U;
        self->cached_a_job.ctrl_low = 0U;
        self->cached_a_job.f82_hi   = 0x20U;
        self->cached_a_job.f82_lo   = 0x20U;
        self->cached_a_job.w84      = 0xffffffffU;
        self->cached_a_job.w88      = 0xffffffffU;
    }
    return self;
}

/* @k10d imgp_sched_delete @ 0x104fe1da
 * name: verified (ImgpEngineScheduler deleting dtor: resets vtables, destroys slots/bases, heap_free under flags&1)
 * unit: hardware
 * @end */
void imgp_sched_delete(ImgpEngineScheduler *self, uint32_t flags)
{
    if (self != (ImgpEngineScheduler *)0) {
        self->base.vtable     = 0x105d48e4U/*ROM*/;
        self->irq_slot.vtable = 0x105d4914U/*ROM*/;
        async_listener_slot_delete(&self->slot_c, 2U);
        async_listener_slot_delete(&self->slot_b, 2U);
        async_listener_slot_delete(&self->slot_a, 2U);
        irq_source_slot_delete(&self->irq_slot, 0U);
        subsystem_base_delete(&self->base, 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d imgp_sched_init @ 0x104fe252
 * name: verified (ImgpEngineScheduler vslot[2]: resolve services 0xbd..0xbf, register IRQ 0x80000002, create 3 sems)
 * unit: hardware
 * @end */
uint32_t imgp_sched_init(ImgpEngineScheduler *self)
{
    void *reg = (void *)service_registry_get_instance();
    int32_t vtbl;

    self->imgp_a = (PrimeImgpADriver *)(uintptr_t)service_registry_lookup(reg, 0xbd);
    self->imgp_b = (PrimeImgpBDriver *)(uintptr_t)service_registry_lookup(reg, 0xbe);
    self->imgp_c = (PrimeImgpCDriver *)(uintptr_t)service_registry_lookup(reg, 0xbf);
    vtbl = *(int32_t *)(self->irq_ctrl + 4U);
    (((vtbl_entry *)(uintptr_t)vtbl)[3].fn)(
        (char *)(self->irq_ctrl + 4U) + (int)((vtbl_entry *)(uintptr_t)vtbl)[3].adj,
        &self->irq_slot, &SUB_80000002);
    rtos_semaphore_create_auto(&self->slot_a.sem, 1, 1);
    rtos_semaphore_create_auto(&self->slot_b.sem, 1, 1);
    rtos_semaphore_create_auto(&self->slot_c.sem, 1, 1);
    return 1U;
}

/* @k10d imgp_sched_start @ 0x104fe2f0
 * name: verified (ImgpEngineScheduler vslot[3]: reset camera state flag 7 -> 0, return 1)
 * unit: hardware
 * @end */
uint32_t imgp_sched_start(void)
{
    void *state_mgr = (void *)get_or_init_singleton_object_1051d40e();
    update_camera_state_flags(state_mgr, 7, 0);
    return 1U;
}

/* @k10d imgp_sched_stop @ 0x104fe30c
 * name: verified (ImgpEngineScheduler vslot[4]: unregister IRQ listener from irq_ctrl)
 * unit: hardware
 * @end */
void imgp_sched_stop(ImgpEngineScheduler *self)
{
    int32_t vtbl = *(int32_t *)(self->irq_ctrl + 4U);
    (((vtbl_entry *)(uintptr_t)vtbl)[4].fn)(
        (char *)(self->irq_ctrl + 4U) + (int)((vtbl_entry *)(uintptr_t)vtbl)[4].adj,
        &self->irq_slot);
}

/* @k10d imgp_sched_on_irq @ 0x104fe330
 * name: verified (translate IRQ 0x80000002 bits 0x20/0x04/0x08 -> events 0x400001/0x400002/0x400003)
 * unit: hardware
 * @end */
uint32_t imgp_sched_on_irq(ImgpEngineScheduler *self, uint8_t *event_id, uint32_t mask)
{
    if (event_id == (uint8_t *)&SUB_80000002) {
        if ((mask & 0x20U) != 0U) {
            async_listener_slot_notify(&self->slot_a, 0x400001U, 0U);
        }
        if ((mask & 4U) != 0U) {
            async_listener_slot_notify(&self->slot_b, 0x400002U, 0U);
        }
        if ((mask & 8U) != 0U) {
            async_listener_slot_notify(&self->slot_c, 0x400003U, 0U);
        }
    }
    return 0U;
}

/* @k10d imgp_sched_a_program_hw @ 0x104fe398
 * name: verified (program IMGP Engine A registers from descriptor, enable IRQ bit 0x20, start engine A)
 * unit: hardware
 * @end */
void imgp_sched_a_program_hw(ImgpEngineScheduler *self, uint32_t *desc)
{
    uint32_t op_mode;

    switch (*desc) {
    case 0:
        op_mode = 0U;
        break;
    case 1:
        op_mode = 0x100U;
        break;
    case 2:
        op_mode = 0x200U;
        break;
    case 3:
        op_mode = 0x300U;
        break;
    case 4:
        op_mode = 0x400U;
        break;
    case 5:
        op_mode = 0x500U;
        break;
    case 6:
        op_mode = 0x600U;
        break;
    case 7:
        op_mode = 0x700U;
        break;
    default:
        goto switchD_104fe3b0_default;
    }
    prime_imgp_a_set_op_mode(self->imgp_a, op_mode);
switchD_104fe3b0_default:
    prime_imgp_a_set_ctrl_low(self->imgp_a, *(uint16_t *)(desc + 7));
    prime_imgp_a_set_f82_hi(self->imgp_a, *(uint16_t *)((uintptr_t)desc + 0x1e));
    prime_imgp_a_set_f82_lo(self->imgp_a, *(uint16_t *)(desc + 8));
    prime_imgp_a_set_w84(self->imgp_a, desc[9]);
    prime_imgp_a_set_w88(self->imgp_a, desc[10]);
    prime_imgp_a_set_stride0(self->imgp_a, *(uint16_t *)(desc + 4));
    prime_imgp_a_set_stride1(self->imgp_a, *(uint16_t *)((uintptr_t)desc + 0x12));
    prime_imgp_a_set_size0(self->imgp_a, *(uint16_t *)(desc + 3));
    prime_imgp_a_set_size1(self->imgp_a, *(uint16_t *)((uintptr_t)desc + 0xe));
    prime_imgp_a_set_addr0(self->imgp_a,
                           (uint32_t)*(ushort *)(desc + 4) * (uint32_t)*(ushort *)((uintptr_t)desc + 0x16) +
                           desc[1] + (uint32_t)*(ushort *)(desc + 5));
    prime_imgp_a_set_addr1(self->imgp_a,
                           (uint32_t)*(ushort *)((uintptr_t)desc + 0x12) * (uint32_t)*(ushort *)((uintptr_t)desc + 0x1a) +
                           desc[2] + (uint32_t)*(ushort *)(desc + 6));
    prime_imgp_a_set_opt(self->imgp_a, 0);
    aeev_set_irq_enable_bit((int)self->irq_ctrl, -0x7ffffffe, 0x20);
    prime_imgp_a_start(self->imgp_a, 1);
}

/* @k10d imgp_sched_a_get_opt @ 0x104fe502
 * name: verified (read IMGP-A option/status byte from imgp_a driver)
 * unit: hardware
 * @end */
uint32_t imgp_sched_a_get_opt(ImgpEngineScheduler *self)
{
    return prime_imgp_a_get_opt(self->imgp_a);
}

/* @k10d imgp_sched_a_get_lut_base @ 0x104fe514
 * name: verified (read IMGP-A histogram/LUT base address from imgp_a driver)
 * unit: hardware
 * @end */
uint32_t imgp_sched_a_get_lut_base(ImgpEngineScheduler *self)
{
    return prime_imgp_a_get_lut_base(self->imgp_a);
}

/* @k10d imgp_sched_a_start @ 0x104fe526
 * name: verified (attach slot_a listener, set state bit 0, program & start IMGP-A)
 * unit: hardware
 * @end */
void imgp_sched_a_start(ImgpEngineScheduler *self, void *listener, uint32_t *desc)
{
    void *state_mgr;
    uint32_t flags;

    async_listener_slot_attach(&self->slot_a, listener);
    state_mgr = (void *)get_or_init_singleton_object_1051d40e();
    flags = read_bounded_array_element_1051d696(state_mgr, 7);
    update_camera_state_flags(state_mgr, 7, flags | 1U);
    imgp_sched_a_program_hw(self, desc);
}

/* @k10d imgp_sched_a_stop @ 0x104fe56c
 * name: verified (mask IRQ bit 0x20, stop IMGP-A, clear state bit 0, detach slot_a)
 * unit: hardware
 * @end */
void imgp_sched_a_stop(ImgpEngineScheduler *self)
{
    void *state_mgr;
    uint32_t flags;

    aeev_set_irq_mask_by_channel((int)self->irq_ctrl, -0x7ffffffe, 0x20);
    prime_imgp_a_start(self->imgp_a, 0);
    state_mgr = (void *)get_or_init_singleton_object_1051d40e();
    flags = read_bounded_array_element_1051d696(state_mgr, 7);
    update_camera_state_flags(state_mgr, 7, flags & 0xfffffffeU);
    async_listener_slot_detach(&self->slot_a);
}

/* @k10d imgp_sched_a_blit_start @ 0x104fe5ce
 * name: verified (build mode-6 2D blit descriptor in cached_a_job & start IMGP-A)
 * unit: hardware
 * @end */
void imgp_sched_a_blit_start(ImgpEngineScheduler *self, void *listener, uint32_t *req)
{
    void *state_mgr;
    uint32_t flags;

    async_listener_slot_attach(&self->slot_a, listener);
    state_mgr = (void *)get_or_init_singleton_object_1051d40e();
    flags = read_bounded_array_element_1051d696(state_mgr, 7);
    update_camera_state_flags(state_mgr, 7, flags | 1U);
    self->cached_a_job.op_mode  = 6U;
    self->cached_a_job.src_addr = req[0];
    self->cached_a_job.dst_addr = req[1];
    self->cached_a_job.size0    = *(uint16_t *)(req + 2);
    self->cached_a_job.size1    = *(uint16_t *)((uintptr_t)req + 10);
    self->cached_a_job.stride0  = *(uint16_t *)(req + 3);
    self->cached_a_job.stride1  = *(uint16_t *)((uintptr_t)req + 0xe);
    self->cached_a_job.src_x    = *(uint16_t *)(req + 4);
    self->cached_a_job.src_y    = *(uint16_t *)((uintptr_t)req + 0x12);
    self->cached_a_job.dst_x    = *(uint16_t *)(req + 5);
    self->cached_a_job.dst_y    = *(uint16_t *)((uintptr_t)req + 0x16);
    self->cached_a_job.ctrl_low = 0U;
    self->cached_a_job.f82_hi   = 0x20U;
    self->cached_a_job.f82_lo   = 0x20U;
    self->cached_a_job.w84      = 0xffffffffU;
    self->cached_a_job.w88      = 0xffffffffU;
    imgp_sched_a_program_hw(self, &self->cached_a_job.op_mode);
}

/* @k10d imgp_sched_a_fill_start @ 0x104fe680
 * name: verified (build mode-7 2D fill descriptor in cached_a_job & start IMGP-A)
 * unit: hardware
 * @end */
void imgp_sched_a_fill_start(ImgpEngineScheduler *self, void *listener, uint32_t *req)
{
    void *state_mgr;
    uint32_t flags;

    async_listener_slot_attach(&self->slot_a, listener);
    state_mgr = (void *)get_or_init_singleton_object_1051d40e();
    flags = read_bounded_array_element_1051d696(state_mgr, 7);
    update_camera_state_flags(state_mgr, 7, flags | 1U);
    self->cached_a_job.op_mode  = 7U;
    self->cached_a_job.src_addr = 0U;
    self->cached_a_job.dst_addr = req[0];
    self->cached_a_job.size0    = *(uint16_t *)(req + 1);
    self->cached_a_job.size1    = *(uint16_t *)((uintptr_t)req + 6);
    self->cached_a_job.stride0  = 0U;
    self->cached_a_job.stride1  = *(uint16_t *)(req + 2);
    self->cached_a_job.src_x    = 0U;
    self->cached_a_job.src_y    = 0U;
    self->cached_a_job.dst_x    = *(uint16_t *)((uintptr_t)req + 10);
    self->cached_a_job.dst_y    = *(uint16_t *)(req + 3);
    self->cached_a_job.ctrl_low = *(uint16_t *)((uintptr_t)req + 0xe);
    self->cached_a_job.f82_hi   = 0x20U;
    self->cached_a_job.f82_lo   = 0x20U;
    self->cached_a_job.w84      = 0xffffffffU;
    self->cached_a_job.w88      = 0xffffffffU;
    imgp_sched_a_program_hw(self, &self->cached_a_job.op_mode);
}

/* @k10d imgp_sched_b_start @ 0x104fe72c
 * name: verified (attach slot_b, program IMGP Engine B rotation/mirror job, enable IRQ bit 4, start engine B)
 * unit: hardware
 * @end */
void imgp_sched_b_start(ImgpEngineScheduler *self, void *listener, uint32_t *req)
{
    int32_t iVar1;
    void *state_mgr;
    uint32_t uVar3;
    uint32_t uVar4;
    int32_t iVar5;
    int32_t iVar6;
    int32_t iVar7;
    int32_t iVar8;

    async_listener_slot_attach(&self->slot_b, listener);
    state_mgr = (void *)get_or_init_singleton_object_1051d40e();
    uVar3 = read_bounded_array_element_1051d696(state_mgr, 7);
    update_camera_state_flags(state_mgr, 7, uVar3 | 2U);
    iVar6 = (int32_t)((uint32_t)*(ushort *)(req + 4) * (uint32_t)*(ushort *)((uintptr_t)req + 0x16) +
                      req[1] + (uint32_t)*(ushort *)(req + 5));
    iVar1 = (int32_t)*(ushort *)((uintptr_t)req + 0xe) - 1;
    iVar7 = (int32_t)((uint32_t)*(ushort *)(req + 4) * (uint32_t)iVar1) + iVar6;
    uVar3 = (uint32_t)*(ushort *)((uintptr_t)req + 0x12);
    iVar5 = (int32_t)(uVar3 * (uint32_t)*(ushort *)((uintptr_t)req + 0x1a) +
                      req[2] + (uint32_t)*(ushort *)(req + 6));
    iVar8 = (int32_t)(uVar3 * (uint32_t)(*(ushort *)(req + 3) - 1)) + iVar5;
    switch (*req) {
    case 0:
        uVar4 = 0U;
        break;
    case 1:
        uVar4 = 1U;
        break;
    case 2:
        uVar4 = 2U;
        break;
    case 3:
        uVar4 = 4U;
        goto LAB_104fe7fc;
    case 4:
        uVar4 = 5U;
        goto LAB_104fe7fc;
    case 5:
        uVar4 = 6U;
    LAB_104fe7fc:
        prime_imgp_b_set_mode(self->imgp_b, uVar4);
    LAB_104fe7e6:
        prime_imgp_b_set_addr0(self->imgp_b, (uint32_t)iVar7);
        goto LAB_104fe8a0;
    case 6:
        uVar4 = 8U;
        goto LAB_104fe816;
    case 7:
        uVar4 = 9U;
        goto LAB_104fe816;
    case 8:
        uVar4 = 10U;
    LAB_104fe816:
        prime_imgp_b_set_mode(self->imgp_b, uVar4);
        iVar7 = iVar6;
        goto LAB_104fe7e6;
    case 9:
        uVar4 = 0xcU;
        goto LAB_104fe830;
    case 10:
        uVar4 = 0xdU;
        goto LAB_104fe830;
    case 0xb:
        uVar4 = 0xeU;
    LAB_104fe830:
        prime_imgp_b_set_mode(self->imgp_b, uVar4);
        goto LAB_104fe7ca;
    case 0xc:
        iVar8 = (int32_t)(uVar3 * (uint32_t)iVar1) + iVar5;
        prime_imgp_b_set_mode(self->imgp_b, 0x10U);
        prime_imgp_b_set_addr0(self->imgp_b, (uint32_t)iVar6);
        goto LAB_104fe8a0;
    case 0xd:
        uVar4 = 0x14U;
        break;
    case 0xe:
        prime_imgp_b_set_mode(self->imgp_b, 0x18U);
        prime_imgp_b_set_addr0(self->imgp_b, (uint32_t)iVar6);
        iVar8 = (int32_t)(uVar3 * (uint32_t)iVar1) + iVar5;
        goto LAB_104fe8a0;
    default:
        goto LAB_104fe8ac;
    }
    prime_imgp_b_set_mode(self->imgp_b, uVar4);
    iVar7 = iVar6;
LAB_104fe7ca:
    prime_imgp_b_set_addr0(self->imgp_b, (uint32_t)iVar7);
    iVar8 = iVar5;
LAB_104fe8a0:
    prime_imgp_b_set_addr1(self->imgp_b, (uint32_t)iVar8);
LAB_104fe8ac:
    prime_imgp_b_set_stride0(self->imgp_b, *(uint16_t *)(req + 4));
    prime_imgp_b_set_stride1(self->imgp_b, *(uint16_t *)((uintptr_t)req + 0x12));
    prime_imgp_b_set_width(self->imgp_b, *(uint16_t *)(req + 3));
    prime_imgp_b_set_height(self->imgp_b, *(uint16_t *)((uintptr_t)req + 0xe));
    aeev_set_irq_enable_bit((int)self->irq_ctrl, -0x7ffffffe, 4);
    prime_imgp_b_start(self->imgp_b, 1);
}

/* @k10d imgp_sched_b_stop @ 0x104fe914
 * name: verified (mask IRQ bit 4, stop IMGP-B, clear state bit 1, detach slot_b)
 * unit: hardware
 * @end */
void imgp_sched_b_stop(ImgpEngineScheduler *self)
{
    void *state_mgr;
    uint32_t flags;

    aeev_set_irq_mask_by_channel((int)self->irq_ctrl, -0x7ffffffe, 4);
    prime_imgp_b_start(self->imgp_b, 0);
    state_mgr = (void *)get_or_init_singleton_object_1051d40e();
    flags = read_bounded_array_element_1051d696(state_mgr, 7);
    update_camera_state_flags(state_mgr, 7, flags & 0xfffffffdU);
    async_listener_slot_detach(&self->slot_b);
}

/* @k10d imgp_sched_c_start @ 0x104fe976
 * name: verified (attach slot_c, program IMGP Engine C filter/blend job, enable IRQ bit 8, start engine C)
 * unit: hardware
 * @end */
void imgp_sched_c_start(ImgpEngineScheduler *self, void *listener, int32_t *req)
{
    ushort uVar1;
    ushort uVar2;
    ushort uVar3;
    int32_t iVar4;
    void *state_mgr;
    uint32_t uVar6;
    uint32_t uVar7;
    uint16_t *puVar8_h;
    uint32_t auStack_14[1];

    puVar8_h = (uint16_t *)auStack_14;
    async_listener_slot_attach(&self->slot_c, listener);
    state_mgr = (void *)get_or_init_singleton_object_1051d40e();
    uVar6 = read_bounded_array_element_1051d696(state_mgr, 7);
    update_camera_state_flags(state_mgr, 7, uVar6 | 4U);
    switch (*req) {
    case 0:
        uVar7 = 0U;
        break;
    case 1:
        uVar7 = 1U;
        break;
    case 2:
        uVar7 = 0x81U;
        break;
    case 3:
        uVar7 = 2U;
        break;
    case 4:
        uVar7 = 3U;
        break;
    case 5:
        uVar7 = 0x83U;
        break;
    case 6:
        uVar7 = 4U;
        break;
    case 7:
        uVar7 = 0x84U;
        break;
    case 8:
        uVar7 = 5U;
        break;
    case 9:
        uVar7 = 6U;
        break;
    default:
        goto switchD_104fe9c2_default;
    }
    prime_imgp_c_driver_set_mode_bits(self->imgp_c, uVar7);
switchD_104fe9c2_default:
    prime_imgp_c_driver_set_reg_c2(self->imgp_c, *(uint16_t *)(req + 1));
    prime_imgp_c_driver_set_reg_c4(self->imgp_c, *(uint16_t *)((uintptr_t)req + 6));
    prime_imgp_c_driver_set_reg_c6(self->imgp_c, *(uint16_t *)(req + 2));
    prime_imgp_c_driver_set_reg_c8(self->imgp_c, *(uint16_t *)((uintptr_t)req + 10));
    prime_imgp_c_driver_set_reg_ca(self->imgp_c, *(uint16_t *)(req + 3));
    prime_imgp_c_driver_set_addr_cc(self->imgp_c, (uint32_t)req[4]);
    prime_imgp_c_driver_set_addr_d0(self->imgp_c, (uint32_t)req[5]);
    prime_imgp_c_driver_set_addr_d4(self->imgp_c, (uint32_t)req[6]);
    prime_imgp_c_driver_set_mode_d8(self->imgp_c, (uint32_t)req[7]);
    iVar4 = *req;
    if ((iVar4 == 0) || (iVar4 == 1)) {
        PrimeImgpCDriver *drv = self->imgp_c;
        uVar1 = *(ushort *)(req + 9);
        uVar2 = *(ushort *)((uintptr_t)req + 0x26);
        uVar3 = *(ushort *)(req + 10);
        puVar8_h[1] = *(uint16_t *)((uintptr_t)req + 0x2a);
        prime_imgp_c_driver_set_quad_da(drv, uVar1, uVar2, uVar3, puVar8_h[1]);
        drv = self->imgp_c;
        uVar1 = *(ushort *)(req + 0xb);
        uVar2 = *(ushort *)((uintptr_t)req + 0x2e);
        uVar3 = *(ushort *)(req + 0xc);
        puVar8_h[1] = *(uint16_t *)((uintptr_t)req + 0x32);
        prime_imgp_c_driver_set_quad_e2(drv, uVar1, uVar2, uVar3, puVar8_h[1]);
    } else if (iVar4 == 2) {
        prime_imgp_c_driver_set_reg_da(self->imgp_c, *(uint16_t *)(req + 8));
        prime_imgp_c_driver_set_reg_e2(self->imgp_c, *(uint16_t *)((uintptr_t)req + 0x22));
    }
    prime_imgp_c_driver_set_reg_ea(self->imgp_c, *(uint16_t *)(req + 0xd));
    prime_imgp_c_driver_set_reg_ec(self->imgp_c, *(uint16_t *)((uintptr_t)req + 0x36));
    prime_imgp_c_driver_set_flag_f0(self->imgp_c, *(uint8_t *)(req + 0xe));
    prime_imgp_c_driver_set_flag_f2(self->imgp_c, *(uint8_t *)((uintptr_t)req + 0x39));
    prime_imgp_c_driver_set_coeffs_f8(self->imgp_c, (const uint16_t *)(uintptr_t)req[0xf]);
    aeev_set_irq_enable_bit((int)self->irq_ctrl, -0x7ffffffe, 8);
    prime_imgp_c_driver_set_run(self->imgp_c, 1);
}

/* @k10d imgp_sched_c_stop @ 0x104feb70
 * name: verified (mask IRQ bit 8, stop IMGP-C, clear state bit 2, detach slot_c)
 * unit: hardware
 * @end */
void imgp_sched_c_stop(ImgpEngineScheduler *self)
{
    void *state_mgr;
    uint32_t flags;

    aeev_set_irq_mask_by_channel((int)self->irq_ctrl, -0x7ffffffe, 8);
    prime_imgp_c_driver_set_run(self->imgp_c, 0);
    state_mgr = (void *)get_or_init_singleton_object_1051d40e();
    flags = read_bounded_array_element_1051d696(state_mgr, 7);
    update_camera_state_flags(state_mgr, 7, flags & 0xfffffffbU);
    async_listener_slot_detach(&self->slot_c);
}

/* @k10d imgp_sched_c_read_reg_f4 @ 0x104febd2
 * name: verified (forward read of IMGP-C reg 0xf4 to imgp_c driver)
 * unit: hardware
 * @end */
void imgp_sched_c_read_reg_f4(ImgpEngineScheduler *self)
{
    prime_imgp_c_driver_read_reg_f4(self->imgp_c);
}

/* @k10d imgp_sched_c_read_flag_f6 @ 0x104febe4
 * name: verified (forward read of IMGP-C flag 0xf6 to imgp_c driver)
 * unit: hardware
 * @end */
void imgp_sched_c_read_flag_f6(ImgpEngineScheduler *self)
{
    prime_imgp_c_driver_read_flag_f6(self->imgp_c);
}

/* @k10d jpeg_quality_ctrl_new @ 0x104febf6
 * name: verified (JpegQualityController ctor: heap_alloc(1) when NULL)
 * unit: hardware
 * @end */
void jpeg_quality_ctrl_new(void *self)
{
    if (self == (void *)0) {
        heap_alloc((void *)1);
    }
}

/* @k10d jpeg_quality_ctrl_delete @ 0x104fec0a
 * name: verified (JpegQualityController deleting dtor: heap_free under flags&1)
 * unit: hardware
 * @end */
void jpeg_quality_ctrl_delete(void *self, uint32_t flags)
{
    if ((self != (void *)0) && ((flags & 1U) != 0U)) {
        heap_free(self);
    }
}

/* @k10d jpeg_quality_ctrl_fit_poly_or_table @ 0x104fedc4
 * name: verified (JPEG fit-to-size quality predictor: 6th-order polynomial or 101-entry table @ 0x80010ff4)
 * unit: hardware
 * @end */
void jpeg_quality_ctrl_fit_poly_or_table(uint32_t self_raw, uint32_t target_sz, uint32_t actual_sz, uint32_t *quality_x100)
{
    double x;
    double x2;
    double t;
    double w;
    double a;
    uint32_t pct;
    uint32_t y;
    uint32_t lo;
    uint32_t hi;
    uint32_t mid;
    uint32_t v;

    (void)self_raw;
    x = (double)target_sz / (double)actual_sz;
    pct = (uint32_t)(int)(x * 100.0);
    if ((pct <= 0x6eU) && (0x5aU <= pct)) {
        return;
    }
    if (x > 2.0) {
        *quality_x100 = 10000U;
        return;
    }
    if ((0x2eU < pct) && ((target_sz >> 1) < actual_sz)) {
        if (0xc1U < pct) {
            *quality_x100 = 10000U;
            return;
        }
        x2 = x * x;
        t = 630.06 * x - 49.384;
        w = 1238.6 * x * x2 - 1198.0 * x * x;
        a = (-27.893 * x + 220.75) * x * x2;
        a = (a - 719.19 * x * x) * x2;
        v = (uint32_t)(int)(((a + w) + t) * 100.0);
        *quality_x100 = v;
        if ((100U < v) && (v < 10000U)) {
            return;
        }
        *quality_x100 = (v < 10000U) ? 100U : 10000U;
        return;
    }
    y = (uint32_t)(int)(x * 1000.0);
    lo = 0U;
    hi = 100U;
    do {
        mid = (uint32_t)((int)(lo + hi) / 2);
        *quality_x100 = mid;
        if (mid == 0U) {
            *quality_x100 = 1U;
            break;
        }
        if (mid == 100U) {
            break;
        }
        v = ((uint32_t *)0x80010ff4)[mid];
        if (v < y) {
            lo = (mid + 1U) & 0xffU;
        } else {
            if (v <= y) {
                break;
            }
            hi = (mid - 1U) & 0xffU;
        }
    } while ((int)lo < (int)hi);
    *quality_x100 = *quality_x100 * 100U;
}

/* @k10d jpeg_quality_ctrl_fit_under_table @ 0x104ff07a
 * name: verified (JPEG fit-to-size quality predictor for far-under encode via table @ 0x80011188)
 * unit: hardware
 * @end */
void jpeg_quality_ctrl_fit_under_table(uint32_t self_raw, uint32_t target_sz, uint32_t actual_sz, uint32_t *quality_x100)
{
    uint32_t y;
    uint32_t lo;
    uint32_t hi;
    uint32_t mid;
    uint32_t v;

    (void)self_raw;
    y = (uint32_t)(int)(((double)target_sz / (double)actual_sz) * 1000.0);
    lo = 0U;
    hi = 100U;
    *quality_x100 = *quality_x100 / 100U;
    do {
        mid = (uint32_t)((int)(lo + hi) / 2);
        *quality_x100 = mid;
        if (mid == 0U) {
            *quality_x100 = 1U;
            break;
        }
        if (mid == 100U) {
            break;
        }
        v = ((uint32_t *)0x80011188)[mid];
        if (v < y) {
            lo = (mid + 1U) & 0xffU;
        } else {
            if (v <= y) {
                break;
            }
            hi = (mid - 1U) & 0xffU;
        }
    } while ((int)lo < (int)hi);
    *quality_x100 = *quality_x100 * 100U;
}

/* @k10d jpeg_quality_ctrl_step_adjust @ 0x104ff166
 * name: verified (JPEG fit-to-size coarse/fine quality stepper, clamped 100..10000)
 * unit: hardware
 * @end */
#define QMIN_(v) (((v) < 100U) ? 100U : (v))
#define QMAX_(v) (((v) > 10000U) ? 10000U : (v))

void jpeg_quality_ctrl_step_adjust(uint32_t self_raw, uint32_t target_sz, uint32_t actual_sz, uint32_t *quality_x100)
{
    uint32_t pct;
    uint32_t q;

    (void)self_raw;
    pct = (uint32_t)(int)(((double)target_sz / (double)actual_sz) * 100.0);
    q = *quality_x100;
    if ((pct > 0x6eU) || (pct < 0x5aU)) {
        if (pct > 0x6eU) {
            if (q >= 0x251cU) {
                *quality_x100 = QMAX_(q + 50U);
            } else {
                *quality_x100 = QMAX_(q + ((pct > 0x8cU) ? 200U : 100U));
            }
        } else if (q < 0x1f40U) {
            *quality_x100 = QMIN_(q - 200U);
        } else if (q < 0x2328U) {
            *quality_x100 = QMIN_(q - 50U);
        } else if (q < 0x251cU) {
            *quality_x100 = QMIN_(q - 30U);
        } else {
            *quality_x100 = QMIN_(q - 100U);
        }
    } else if ((pct > 0x69U) || (pct < 0x5fU)) {
        if (q < 0x1f40U) {
            *quality_x100 = (pct > 0x69U) ? QMIN_(q + 70U) : QMAX_(q - 70U);
        } else if (q < 0x2328U) {
            *quality_x100 = (pct > 0x69U) ? QMIN_(q + 50U) : QMAX_(q - 50U);
        } else {
            *quality_x100 = (pct > 0x69U) ? QMIN_(q + 5U) : QMAX_(q - 5U);
        }
    }
    q = *quality_x100;
    if ((100U < q) && (q < 10000U)) {
        return;
    }
    *quality_x100 = (q < 10000U) ? 100U : 10000U;
}
