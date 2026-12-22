#ifndef K10D_RGB_PIPELINE_CONTROLLER_H
#define K10D_RGB_PIPELINE_CONTROLLER_H

#include <stddef.h>
#include <stdint.h>
#include "object_base.h"
#include "irq_dispatcher.h"

/*
 * RgbPipelineController (cls_105d4d68, 0x44 bytes) — image-pipeline R/G/B
 * channel controller inheriting SubsystemBase (+0x00, vtable 0x105d4d68) and
 * IrqSourceSlot (+0x04, secondary vtable 0x105d4d98).
 */
typedef struct RgbPipelineController {
    SubsystemBase base;        /* +0x00: primary vtable (0x105d4d68) */
    IrqSourceSlot irq_slot;    /* +0x04..+0x0b: secondary vtable (0x105d4d98) + listener */
    uint8_t       state_flag;  /* +0x0c */
    uint8_t       _pad_0d[3];  /* +0x0d..+0x0f */
    void         *parent_mgr;  /* +0x10: parent ImgProcSubsysMgr context */
    uint32_t      hw_base;     /* +0x14: service 0xc1 base address */
    uint32_t      reg_10;      /* +0x18: hw_base + 0x10 */
    uint32_t      ch_r;        /* +0x1c: hw_base + 0x14 (R channel) */
    uint32_t      ch_g;        /* +0x20: hw_base + 0x30 (G channel) */
    uint32_t      ch_b;        /* +0x24: hw_base + 0x4c (B channel) */
    uint32_t      reg_68;      /* +0x28: hw_base + 0x68 */
    uint32_t      reg_6c;      /* +0x2c: hw_base + 0x6c */
    uint32_t      reg_70;      /* +0x30: hw_base + 0x70 */
    uint32_t      reg_74;      /* +0x34: hw_base + 0x74 */
    uint32_t      reg_78;      /* +0x38: hw_base + 0x78 */
    uint32_t      reg_7c;      /* +0x3c: hw_base + 0x7c */
    uint32_t      reg_80;      /* +0x40: hw_base + 0x80 */
} RgbPipelineController;

_Static_assert(sizeof(RgbPipelineController) == 0x44, "RgbPipelineController size");
_Static_assert(offsetof(RgbPipelineController, base)       == 0x00, "RgbPipelineController.base");
_Static_assert(offsetof(RgbPipelineController, irq_slot)   == 0x04, "RgbPipelineController.irq_slot");
_Static_assert(offsetof(RgbPipelineController, state_flag) == 0x0c, "RgbPipelineController.state_flag");
_Static_assert(offsetof(RgbPipelineController, parent_mgr) == 0x10, "RgbPipelineController.parent_mgr");
_Static_assert(offsetof(RgbPipelineController, hw_base)    == 0x14, "RgbPipelineController.hw_base");
_Static_assert(offsetof(RgbPipelineController, ch_r)       == 0x1c, "RgbPipelineController.ch_r");
_Static_assert(offsetof(RgbPipelineController, ch_g)       == 0x20, "RgbPipelineController.ch_g");
_Static_assert(offsetof(RgbPipelineController, ch_b)       == 0x24, "RgbPipelineController.ch_b");
_Static_assert(offsetof(RgbPipelineController, reg_80)     == 0x40, "RgbPipelineController.reg_80");

RgbPipelineController *rgb_pipeline_controller_new(RgbPipelineController *self);
void                   rgb_pipeline_controller_delete(RgbPipelineController *self, uint32_t flags);
uint32_t               rgb_pipeline_controller_init(RgbPipelineController *self);
uint32_t               rgb_pipeline_controller_reset_channels(RgbPipelineController *self);
uint32_t               rgb_pipeline_controller_stop_noop(uint32_t self_raw);
uint32_t               rgb_pipeline_controller_stub_zero(void);
void set_bit15_of_first_word(uint32_t *param_1,int param_2);

#endif /* K10D_RGB_PIPELINE_CONTROLLER_H */
