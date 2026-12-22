/* ---------------------------------------------------------------------------
 * imgp_engine_scheduler.h — ImgpEngineScheduler (cls_105d48e4, 0x90 bytes)
 *                           & JpegQualityController (24 functions, -24 protos)
 *
 * Milbeaut M-4 2D IMGP Engine A/B/C job scheduler (0x104fe10e..0x104febe4)
 * and JPEG fit-to-size quality controller (0x104febf6..0x104ff166).
 * --------------------------------------------------------------------------- */
#ifndef K10D_IMGP_ENGINE_SCHEDULER_H
#define K10D_IMGP_ENGINE_SCHEDULER_H

#include <stddef.h>
#include <stdint.h>
#include "object_base.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"
#include "prime_imgp_a_driver.h"
#include "prime_imgp_b_driver.h"
#include "prime_imgp_c_driver.h"

typedef struct ImgpAJobDesc {
    uint32_t op_mode;   /* +0x00 (+0x64): IMGP-A op mode (default 6) */
    uint32_t src_addr;  /* +0x04 (+0x68): source buffer address */
    uint32_t dst_addr;  /* +0x08 (+0x6c): destination buffer address */
    uint16_t size0;     /* +0x0c (+0x70): width / size0 */
    uint16_t size1;     /* +0x0e (+0x72): height / size1 */
    uint16_t stride0;   /* +0x10 (+0x74): source stride */
    uint16_t stride1;   /* +0x12 (+0x76): destination stride */
    uint16_t src_x;     /* +0x14 (+0x78): source X offset */
    uint16_t src_y;     /* +0x16 (+0x7a): source Y offset */
    uint16_t dst_x;     /* +0x18 (+0x7c): destination X offset */
    uint16_t dst_y;     /* +0x1a (+0x7e): destination Y offset */
    uint16_t ctrl_low;  /* +0x1c (+0x80): control/fill value */
    uint16_t f82_hi;    /* +0x1e (+0x82): default 0x20 */
    uint16_t f82_lo;    /* +0x20 (+0x84): default 0x20 */
    uint16_t _pad_22;   /* +0x22 (+0x86): alignment padding */
    uint32_t w84;       /* +0x24 (+0x88): default 0xffffffff */
    uint32_t w88;       /* +0x28 (+0x8c): default 0xffffffff */
} ImgpAJobDesc;

_Static_assert(sizeof(ImgpAJobDesc) == 0x2c, "ImgpAJobDesc size");

typedef struct ImgpEngineScheduler {
    SubsystemBase      base;         /* +0x00: vtable 0x105d48e4 */
    IrqSourceSlot      irq_slot;     /* +0x04..+0x0b: vtable 0x105d4914 */
    PrimeImgpADriver  *imgp_a;       /* +0x0c: service 0xbd */
    PrimeImgpBDriver  *imgp_b;       /* +0x10: service 0xbe */
    PrimeImgpCDriver  *imgp_c;       /* +0x14: service 0xbf */
    uintptr_t          irq_ctrl;     /* +0x18: imaging IRQ event source */
    AsyncListenerSlot  slot_a;       /* +0x1c..+0x33: IMGP-A listener (0x400001) */
    AsyncListenerSlot  slot_b;       /* +0x34..+0x4b: IMGP-B listener (0x400002) */
    AsyncListenerSlot  slot_c;       /* +0x4c..+0x63: IMGP-C listener (0x400003) */
    ImgpAJobDesc       cached_a_job; /* +0x64..+0x8f: scratch IMGP-A blit/fill descriptor */
} ImgpEngineScheduler;

_Static_assert(sizeof(ImgpEngineScheduler) == 0x90, "ImgpEngineScheduler size");
_Static_assert(offsetof(ImgpEngineScheduler, base)         == 0x00, "ImgpEngineScheduler.base");
_Static_assert(offsetof(ImgpEngineScheduler, irq_slot)     == 0x04, "ImgpEngineScheduler.irq_slot");
_Static_assert(offsetof(ImgpEngineScheduler, imgp_a)       == 0x0c, "ImgpEngineScheduler.imgp_a");
_Static_assert(offsetof(ImgpEngineScheduler, imgp_b)       == 0x10, "ImgpEngineScheduler.imgp_b");
_Static_assert(offsetof(ImgpEngineScheduler, imgp_c)       == 0x14, "ImgpEngineScheduler.imgp_c");
_Static_assert(offsetof(ImgpEngineScheduler, irq_ctrl)     == 0x18, "ImgpEngineScheduler.irq_ctrl");
_Static_assert(offsetof(ImgpEngineScheduler, slot_a)       == 0x1c, "ImgpEngineScheduler.slot_a");
_Static_assert(offsetof(ImgpEngineScheduler, slot_b)       == 0x34, "ImgpEngineScheduler.slot_b");
_Static_assert(offsetof(ImgpEngineScheduler, slot_c)       == 0x4c, "ImgpEngineScheduler.slot_c");
_Static_assert(offsetof(ImgpEngineScheduler, cached_a_job) == 0x64, "ImgpEngineScheduler.cached_a_job");

ImgpEngineScheduler *imgp_sched_new(ImgpEngineScheduler *self);
void                 imgp_sched_delete(ImgpEngineScheduler *self, uint32_t flags);
uint32_t             imgp_sched_init(ImgpEngineScheduler *self);
uint32_t             imgp_sched_start(void);
void                 imgp_sched_stop(ImgpEngineScheduler *self);
uint32_t             imgp_sched_on_irq(ImgpEngineScheduler *self, uint8_t *event_id, uint32_t mask);

void                 imgp_sched_a_program_hw(ImgpEngineScheduler *self, uint32_t *desc);
uint32_t             imgp_sched_a_get_opt(ImgpEngineScheduler *self);
uint32_t             imgp_sched_a_get_lut_base(ImgpEngineScheduler *self);
void                 imgp_sched_a_start(ImgpEngineScheduler *self, void *listener, uint32_t *desc);
void                 imgp_sched_a_stop(ImgpEngineScheduler *self);
void                 imgp_sched_a_blit_start(ImgpEngineScheduler *self, void *listener, uint32_t *req);
void                 imgp_sched_a_fill_start(ImgpEngineScheduler *self, void *listener, uint32_t *req);

void                 imgp_sched_b_start(ImgpEngineScheduler *self, void *listener, uint32_t *req);
void                 imgp_sched_b_stop(ImgpEngineScheduler *self);

void                 imgp_sched_c_start(ImgpEngineScheduler *self, void *listener, int32_t *req);
void                 imgp_sched_c_stop(ImgpEngineScheduler *self);
void                 imgp_sched_c_read_reg_f4(ImgpEngineScheduler *self);
void                 imgp_sched_c_read_flag_f6(ImgpEngineScheduler *self);

/* JpegQualityController (0x104febf6..0x104ff166, 1-byte helper class) */
void                 jpeg_quality_ctrl_new(void *self);
void                 jpeg_quality_ctrl_delete(void *self, uint32_t flags);
void                 jpeg_quality_ctrl_fit_poly_or_table(uint32_t self_raw, uint32_t target_sz, uint32_t actual_sz, uint32_t *quality_x100);
void                 jpeg_quality_ctrl_fit_under_table(uint32_t self_raw, uint32_t target_sz, uint32_t actual_sz, uint32_t *quality_x100);
void                 jpeg_quality_ctrl_step_adjust(uint32_t self_raw, uint32_t target_sz, uint32_t actual_sz, uint32_t *quality_x100);

#endif /* K10D_IMGP_ENGINE_SCHEDULER_H */
