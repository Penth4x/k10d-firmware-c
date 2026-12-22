#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "prime_sys_irq_driver.h"
#include "apex_mode_ctrl.h"
#include "prime_imgp_c_driver.h"
#include "prime_resize_dma_driver.h"
#include "prime_isp_sub_28b4_driver.h"
#include "prime_imgp_a_driver.h"
#include "prime_isp_sub_2524_driver.h"
#include "prime_isp_sub_2820_driver.h"
#include "prime_isp_sub_27a8_driver.h"
#include "prime_imgp_b_driver.h"
#include "prime_isp_sub_20cc_driver.h"
#include "prime_isp_sub_2260_driver.h"
#include "prime_ccd_dma_driver.h"
#include "prime_jpeg_codec_driver.h"
#include "img_engine_400d_driver.h"
#include "prime_sensor_fe_driver.h"
#include "prime_b2y_lut_driver.h"
#include "object_base.h"
#include "camera_hw_subsystem_mgr.h"

static inline void service_base_vcall_init(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[2].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[2].adj, 0U);
}

static inline void service_base_vcall_start(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[3].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[3].adj, 0U);
}

static inline void service_base_vcall_stop(ServiceBase *drv)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[4].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[4].adj);
}

static inline void service_base_vcall_delete(ServiceBase *drv, uint32_t flags)
{
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)drv->vtable;
    vt[1].fn((uint32_t)(uintptr_t)drv + (uint32_t)(int32_t)vt[1].adj, flags);
}

/* @k10d get_or_init_sram_object_1042189c @ 0x1042189c
 * name: verified (CameraHwSubsystemMgr singleton accessor at SDRAM 0x8001d098)
 * unit: hardware
 * @end */
CameraHwSubsystemMgr *camera_hw_subsystem_mgr_get_instance(void)
{
    if (_DAT_8001d0e8/*SDRAM*/ == 0U) {
        _DAT_8001d0e8/*SDRAM*/ = 1U;
        camera_hw_subsystem_mgr_new((CameraHwSubsystemMgr *)(void *)0x8001d098/*SDRAM*/);
        prepend_to_singly_linked_list((uint32_t *)(void *)0x8000fba0/*SDRAM*/);
    }
    return (CameraHwSubsystemMgr *)(void *)0x8001d098/*SDRAM*/;
}

/* @k10d initialize_camera_subsystem_objects @ 0x104218d4
 * name: verified (CameraHwSubsystemMgr vslot[2]: allocate, register 0xb8..0xca, and init 19 HW drivers)
 * unit: hardware
 * @end */
void camera_hw_subsystem_mgr_init_drivers(CameraHwSubsystemMgr *self)
{
    PrimeSensorFeDriver *d0  = (PrimeSensorFeDriver *)heap_alloc((void *)sizeof(PrimeSensorFeDriver));
    PrimeB2yLutDriver *d1;
    PrimeIspSub20ccDriver *d2;
    PrimeIspSub2260Driver *d3;
    cls_105a22e4 *d4;
    cls_105a2388 *d5;
    PrimeJpegCodecDriver *d6;
    PrimeIspSub2524Driver *d7;
    ImgEngine400dDriver *d8;
    PrimeCcdDmaDriver *d9;
    PrimeIspSub27a8Driver *d10;
    PrimeIspSub2820Driver *d11;
    PrimeIspSub28b4Driver *d12;
    PrimeIspSub2820Driver *d13;
    PrimeIspSub28b4Driver *d14;
    PrimeImgpBDriver *d15;
    PrimeResizeDmaDriver *d16;
    PrimeImgpADriver *d17;
    cls_1059be70 *d18;

    if (d0 != (PrimeSensorFeDriver *)0) {
        prime_sensor_fe_new(d0);
    }
    self->drivers[0] = (ServiceBase *)(void *)d0;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d0, 0xb9);
    if (self->drivers[0] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[0]);
    }

    d1 = (PrimeB2yLutDriver *)heap_alloc((void *)sizeof(PrimeB2yLutDriver));
    if (d1 != (PrimeB2yLutDriver *)0) {
        prime_b2y_lut_new(d1);
    }
    self->drivers[1] = (ServiceBase *)(void *)d1;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d1, 0xba);
    if (self->drivers[1] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[1]);
    }

    d2 = (PrimeIspSub20ccDriver *)heap_alloc((void *)sizeof(PrimeIspSub20ccDriver));
    if (d2 != (PrimeIspSub20ccDriver *)0) {
        prime_isp_sub20cc_new(d2);
    }
    self->drivers[2] = (ServiceBase *)(void *)d2;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d2, 0xbc);
    if (self->drivers[2] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[2]);
    }

    d3 = (PrimeIspSub2260Driver *)heap_alloc((void *)sizeof(PrimeIspSub2260Driver));
    if (d3 != (PrimeIspSub2260Driver *)0) {
        prime_isp_sub2260_new(d3);
    }
    self->drivers[3] = (ServiceBase *)(void *)d3;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d3, 200);
    if (self->drivers[3] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[3]);
    }

    d4 = (cls_105a22e4 *)heap_alloc((void *)0x10);
    if (d4 != (cls_105a22e4 *)0) {
        prime_imgp_c_driver_new((PrimeImgpCDriver *)d4);
    }
    self->drivers[4] = (ServiceBase *)(void *)d4;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d4, 0xbf);
    if (self->drivers[4] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[4]);
    }

    d5 = (cls_105a2388 *)heap_alloc((void *)0x10);
    if (d5 != (cls_105a2388 *)0) {
        prime_sys_irq_driver_new((PrimeSysIrqDriver *)(uintptr_t)(d5));
    }
    self->drivers[5] = (ServiceBase *)(void *)d5;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d5, 0xbb);
    if (self->drivers[5] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[5]);
    }

    d6 = (PrimeJpegCodecDriver *)heap_alloc((void *)sizeof(PrimeJpegCodecDriver));
    if (d6 != (PrimeJpegCodecDriver *)0) {
        prime_jpeg_codec_driver_new(d6);
    }
    self->drivers[6] = (ServiceBase *)(void *)d6;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d6, 0xc0);
    if (self->drivers[6] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[6]);
    }

    d7 = (PrimeIspSub2524Driver *)heap_alloc((void *)sizeof(PrimeIspSub2524Driver));
    if (d7 != (PrimeIspSub2524Driver *)0) {
        prime_isp_sub2524_new(d7);
    }
    self->drivers[7] = (ServiceBase *)(void *)d7;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d7, 0xc9);
    if (self->drivers[7] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[7]);
    }

    d8 = (ImgEngine400dDriver *)heap_alloc((void *)sizeof(ImgEngine400dDriver));
    if (d8 != (ImgEngine400dDriver *)0) {
        img_engine_400d_new(d8);
    }
    self->drivers[8] = (ServiceBase *)(void *)d8;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d8, 0xc2);
    if (self->drivers[8] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[8]);
    }

    d9 = (PrimeCcdDmaDriver *)heap_alloc((void *)sizeof(PrimeCcdDmaDriver));
    if (d9 != (PrimeCcdDmaDriver *)0) {
        prime_ccd_dma_new(d9);
    }
    self->drivers[9] = (ServiceBase *)(void *)d9;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d9, 0xc1);
    if (self->drivers[9] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[9]);
    }

    d10 = (PrimeIspSub27a8Driver *)heap_alloc((void *)sizeof(PrimeIspSub27a8Driver));
    if (d10 != (PrimeIspSub27a8Driver *)0) {
        prime_isp_sub27a8_new(d10);
    }
    self->drivers[10] = (ServiceBase *)(void *)d10;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d10, 0xca);
    if (self->drivers[10] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[10]);
    }

    d11 = (PrimeIspSub2820Driver *)heap_alloc((void *)sizeof(PrimeIspSub2820Driver));
    self->drivers[11] = (ServiceBase *)(void *)d11;
    if (d11 != (PrimeIspSub2820Driver *)0) {
        prime_isp_sub2820_new(d11);
        d11->regs = 0x40020000U;
        irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)self->drivers[11], 0xc3);
        service_base_vcall_init(self->drivers[11]);
    }

    d12 = (PrimeIspSub28b4Driver *)heap_alloc((void *)sizeof(PrimeIspSub28b4Driver));
    self->drivers[12] = (ServiceBase *)(void *)d12;
    if (d12 != (PrimeIspSub28b4Driver *)0) {
        prime_isp_sub28b4_new(d12);
        d12->regs = 0x40020000U;
        irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)self->drivers[12], 0xc4);
        service_base_vcall_init(self->drivers[12]);
    }

    d13 = (PrimeIspSub2820Driver *)heap_alloc((void *)sizeof(PrimeIspSub2820Driver));
    self->drivers[13] = (ServiceBase *)(void *)d13;
    if (d13 != (PrimeIspSub2820Driver *)0) {
        prime_isp_sub2820_new(d13);
        d13->regs = 0x400f0000U;
        irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)self->drivers[13], 0xc5);
        service_base_vcall_init(self->drivers[13]);
    }

    d14 = (PrimeIspSub28b4Driver *)heap_alloc((void *)sizeof(PrimeIspSub28b4Driver));
    self->drivers[14] = (ServiceBase *)(void *)d14;
    if (d14 != (PrimeIspSub28b4Driver *)0) {
        prime_isp_sub28b4_new(d14);
        d14->regs = 0x400f0000U;
        irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)self->drivers[14], 0xc6);
        service_base_vcall_init(self->drivers[14]);
    }

    d15 = (PrimeImgpBDriver *)heap_alloc((void *)sizeof(PrimeImgpBDriver));
    if (d15 != (PrimeImgpBDriver *)0) {
        prime_imgp_b_new(d15);
    }
    self->drivers[15] = (ServiceBase *)(void *)d15;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d15, 0xbe);
    if (self->drivers[15] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[15]);
    }

    d16 = (PrimeResizeDmaDriver *)heap_alloc((void *)sizeof(PrimeResizeDmaDriver));
    if (d16 != (PrimeResizeDmaDriver *)0) {
        prime_resize_dma_driver_new(d16);
    }
    self->drivers[16] = (ServiceBase *)(void *)d16;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d16, 199);
    if (self->drivers[16] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[16]);
    }

    d17 = (PrimeImgpADriver *)heap_alloc((void *)sizeof(PrimeImgpADriver));
    if (d17 != (PrimeImgpADriver *)0) {
        prime_imgp_a_new(d17);
    }
    self->drivers[17] = (ServiceBase *)(void *)d17;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d17, 0xbd);
    if (self->drivers[17] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[17]);
    }

    d18 = (cls_1059be70 *)heap_alloc((void *)0x288);
    if (d18 != (cls_1059be70 *)0) {
        apex_mode_ctrl_new((ApexModeCtrl *)(void *)d18);
    }
    self->drivers[18] = (ServiceBase *)(void *)d18;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(void *)d18, 0xb8);
    if (self->drivers[18] != (ServiceBase *)0) {
        service_base_vcall_init(self->drivers[18]);
    }
}

/* @k10d invoke_virtual_slot_two_on_array @ 0x10421e3e
 * name: verified (CameraHwSubsystemMgr vslot[3]: start all 19 owned HW drivers)
 * unit: hardware
 * @end */
uint32_t camera_hw_subsystem_mgr_start_drivers(CameraHwSubsystemMgr *self)
{
    uint32_t i;
    for (i = 0U; i < CAMERA_HW_DRIVER_COUNT; i++) {
        service_base_vcall_start(self->drivers[i]);
    }
    return 1U;
}

/* @k10d release_twelve_object_slots @ 0x10421fee
 * name: verified (CameraHwSubsystemMgr vslot[4]: stop, delete, and clear all 19 owned HW drivers)
 * unit: hardware
 * @end */
void camera_hw_subsystem_mgr_stop_drivers(CameraHwSubsystemMgr *self)
{
    uint32_t i;
    for (i = 0U; i < CAMERA_HW_DRIVER_COUNT; i++) {
        if (self->drivers[i] != (ServiceBase *)0) {
            service_base_vcall_stop(self->drivers[i]);
        }
        if (self->drivers[i] != (ServiceBase *)0) {
            service_base_vcall_delete(self->drivers[i], 3U);
        }
        self->drivers[i] = (ServiceBase *)0;
    }
}

/* @k10d empty_virtual_slot5_104224d0 @ 0x104224d0
 * name: verified (CameraHwSubsystemMgr vslot[5]: no-op hook, bare ret preserves r4)
 * unit: hardware
 * @end */
uint32_t camera_hw_subsystem_mgr_on_reset(CameraHwSubsystemMgr *self)
{
    return (uint32_t)(uintptr_t)self;
}

/* @k10d cls_1059d568_new @ 0x104224d2
 * name: verified (CameraHwSubsystemMgr ctor; SubsystemBase + 19 NULL driver slots, vtable 0x1059d568)
 * unit: hardware
 * @end */
CameraHwSubsystemMgr *camera_hw_subsystem_mgr_new(CameraHwSubsystemMgr *self)
{
    if ((self != (CameraHwSubsystemMgr *)0) ||
        (self = (CameraHwSubsystemMgr *)heap_alloc((void *)sizeof(CameraHwSubsystemMgr)),
         self != (CameraHwSubsystemMgr *)0)) {
        uint32_t i;
        object_base_new((ObjectBase *)(void *)((cls_1059e380 *)(void *)self));
        self->vtable = (uint32_t)(void *)0x1059d568/*ROM*/;
        for (i = 0U; i < CAMERA_HW_DRIVER_COUNT; i++) {
            self->drivers[i] = (ServiceBase *)0;
        }
    }
    return self;
}

/* @k10d cls_1059d568_delete @ 0x10422554
 * name: verified (CameraHwSubsystemMgr deleting dtor; deletes all 19 owned HW drivers and SubsystemBase)
 * unit: hardware
 * @end */
void camera_hw_subsystem_mgr_delete(CameraHwSubsystemMgr *self, uint32_t flags)
{
    if (self != (CameraHwSubsystemMgr *)0) {
        uint32_t i;
        self->vtable = (uint32_t)(void *)0x1059d568/*ROM*/;
        for (i = 0U; i < CAMERA_HW_DRIVER_COUNT; i++) {
            if (self->drivers[i] != (ServiceBase *)0) {
                service_base_vcall_delete(self->drivers[i], 3U);
            }
        }
        object_base_delete((ObjectBase *)(void *)(&self->vtable), 0U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}
