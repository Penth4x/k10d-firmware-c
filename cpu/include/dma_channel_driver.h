/* ---------------------------------------------------------------------------
 * dma_channel_driver.h — DmaChannelDriver (cls_105a0cd0, 0x34 B) &
 *                        DmaChannelInitCfg (0x2c B), 32 methods
 *
 * FR30 4-channel DMA controller driver (MMIO 0x0d00..0x0d7c, 0x20 B/ch).
 * Subclass of IrqSourceDriverBase (primary vtable 0x105a0cd0, secondary
 * IrqSourceSlot vtable 0x105a0d00).
 * --------------------------------------------------------------------------- */
#ifndef K10D_DMA_CHANNEL_DRIVER_H
#define K10D_DMA_CHANNEL_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct DmaChannelInitCfg {
    uintptr_t reg_ctrl0;      /* +0x00: base + 0x00 (16-bit ctrl0) */
    uintptr_t reg_status;     /* +0x04: base + 0x02 (16-bit status) */
    uintptr_t reg_ctrl1;      /* +0x08: base + 0x04 (16-bit ctrl1) */
    uintptr_t reg_src_addr;   /* +0x0c: base + 0x08 (32-bit src addr) */
    uintptr_t reg_dst_addr;   /* +0x10: base + 0x0c (32-bit dst addr) */
    uintptr_t reg_src_stride; /* +0x14: base + 0x10 (32-bit src stride) */
    uintptr_t reg_dst_stride; /* +0x18: base + 0x14 (32-bit dst stride) */
    uintptr_t reg_count;      /* +0x1c: base + 0x18 (32-bit xfer count) */
    uintptr_t reg_1c;         /* +0x20: base + 0x1c (32-bit reg +0x1c) */
    uint32_t  service_id;     /* +0x24: service registry ID (0x9c..0x9f) */
    uint32_t  irq_vec;        /* +0x28: IRQ vector (0x27..0x2a) */
} DmaChannelInitCfg;

_Static_assert(sizeof(DmaChannelInitCfg) == 0x2c, "DmaChannelInitCfg size");
_Static_assert(offsetof(DmaChannelInitCfg, reg_ctrl0) == 0x00, "DmaChannelInitCfg.reg_ctrl0");
_Static_assert(offsetof(DmaChannelInitCfg, reg_status) == 0x04, "DmaChannelInitCfg.reg_status");
_Static_assert(offsetof(DmaChannelInitCfg, reg_ctrl1) == 0x08, "DmaChannelInitCfg.reg_ctrl1");
_Static_assert(offsetof(DmaChannelInitCfg, reg_src_addr) == 0x0c, "DmaChannelInitCfg.reg_src_addr");
_Static_assert(offsetof(DmaChannelInitCfg, reg_dst_addr) == 0x10, "DmaChannelInitCfg.reg_dst_addr");
_Static_assert(offsetof(DmaChannelInitCfg, reg_src_stride) == 0x14, "DmaChannelInitCfg.reg_src_stride");
_Static_assert(offsetof(DmaChannelInitCfg, reg_dst_stride) == 0x18, "DmaChannelInitCfg.reg_dst_stride");
_Static_assert(offsetof(DmaChannelInitCfg, reg_count) == 0x1c, "DmaChannelInitCfg.reg_count");
_Static_assert(offsetof(DmaChannelInitCfg, reg_1c) == 0x20, "DmaChannelInitCfg.reg_1c");
_Static_assert(offsetof(DmaChannelInitCfg, service_id) == 0x24, "DmaChannelInitCfg.service_id");
_Static_assert(offsetof(DmaChannelInitCfg, irq_vec) == 0x28, "DmaChannelInitCfg.irq_vec");

typedef struct DmaChannelDriver {
    IrqSourceDriverBase  base;           /* +0x00..+0x0f: vtables 0x105a0cd0 / 0x105a0d00 */
    volatile uint16_t   *reg_ctrl0;      /* +0x10: channel ctrl0 MMIO ptr */
    volatile uint16_t   *reg_status;     /* +0x14: channel status MMIO ptr */
    volatile uint16_t   *reg_ctrl1;      /* +0x18: channel ctrl1 MMIO ptr */
    volatile uint32_t   *reg_src_addr;   /* +0x1c: src address MMIO ptr */
    volatile uint32_t   *reg_dst_addr;   /* +0x20: dst address MMIO ptr */
    volatile uint32_t   *reg_src_stride; /* +0x24: src stride MMIO ptr */
    volatile uint32_t   *reg_dst_stride; /* +0x28: dst stride MMIO ptr */
    volatile uint32_t   *reg_count;      /* +0x2c: xfer count MMIO ptr */
    volatile uint32_t   *reg_1c;         /* +0x30: reg +0x1c MMIO ptr */
} DmaChannelDriver;

_Static_assert(sizeof(DmaChannelDriver) == 0x34, "DmaChannelDriver size");
_Static_assert(offsetof(DmaChannelDriver, base) == 0x00, "DmaChannelDriver.base");
_Static_assert(offsetof(DmaChannelDriver, reg_ctrl0) == 0x10, "DmaChannelDriver.reg_ctrl0");
_Static_assert(offsetof(DmaChannelDriver, reg_status) == 0x14, "DmaChannelDriver.reg_status");
_Static_assert(offsetof(DmaChannelDriver, reg_ctrl1) == 0x18, "DmaChannelDriver.reg_ctrl1");
_Static_assert(offsetof(DmaChannelDriver, reg_src_addr) == 0x1c, "DmaChannelDriver.reg_src_addr");
_Static_assert(offsetof(DmaChannelDriver, reg_dst_addr) == 0x20, "DmaChannelDriver.reg_dst_addr");
_Static_assert(offsetof(DmaChannelDriver, reg_src_stride) == 0x24, "DmaChannelDriver.reg_src_stride");
_Static_assert(offsetof(DmaChannelDriver, reg_dst_stride) == 0x28, "DmaChannelDriver.reg_dst_stride");
_Static_assert(offsetof(DmaChannelDriver, reg_count) == 0x2c, "DmaChannelDriver.reg_count");
_Static_assert(offsetof(DmaChannelDriver, reg_1c) == 0x30, "DmaChannelDriver.reg_1c");

/* DmaChannelInitCfg lifecycle */
void dma_channel_init_cfg_new(DmaChannelInitCfg *cfg);
void dma_channel_init_cfg_delete(DmaChannelInitCfg *cfg, uint32_t flags);

/* DmaChannelDriver lifecycle & vtable slots */
DmaChannelDriver *dma_channel_driver_new(DmaChannelDriver *self, const DmaChannelInitCfg *cfg);
void     dma_channel_driver_delete(DmaChannelDriver *self, uint32_t flags);
uint32_t dma_channel_driver_vslot2_ret1(void);
uint32_t dma_channel_driver_vslot3_ret0(void);
uint32_t dma_channel_driver_vslot_noop_10441b66(uint32_t self_raw);
uint32_t dma_channel_driver_handle_irq(DmaChannelDriver *self, uint32_t arg);

/* High-level DMA transfers */
uint32_t dma_channel_memcpy_sync(DmaChannelDriver *self, uint32_t src, uint32_t dst, uint32_t len);
uint32_t dma_channel_start_async(DmaChannelDriver *self, uint32_t src, uint32_t dst, uint32_t len, uint8_t irq_en);
uint32_t dma_channel_run_sync(DmaChannelDriver *self, uint32_t src, uint32_t dst, uint32_t len, uint32_t width_code);

/* Low-level register helpers */
void     dma_channel_reset_regs(DmaChannelDriver *self);
void     dma_channel_set_ctrl0_bits_10_11(DmaChannelDriver *self, uint16_t val);
void     dma_channel_set_ctrl0_bits_8_9(DmaChannelDriver *self, uint16_t val);
void     dma_channel_set_ctrl0_bits_4_6(DmaChannelDriver *self, uint16_t val);
void     dma_channel_set_ctrl0_low_nibble(DmaChannelDriver *self, uint16_t val);
void     dma_channel_start_trigger(DmaChannelDriver *self);
void     dma_channel_set_ctrl1_irq_en(DmaChannelDriver *self, int32_t enable);
void     dma_channel_set_ctrl1_bit11(DmaChannelDriver *self, int32_t enable);
void     dma_channel_set_ctrl1_src_mode(DmaChannelDriver *self, uint16_t val);
void     dma_channel_set_ctrl1_src_width(DmaChannelDriver *self, uint16_t val);
void     dma_channel_set_ctrl1_dst_mode(DmaChannelDriver *self, uint16_t val);
void     dma_channel_set_ctrl1_dst_width(DmaChannelDriver *self, uint16_t val);
void     dma_channel_set_src_addr(DmaChannelDriver *self, uint32_t addr);
void     dma_channel_set_dst_addr(DmaChannelDriver *self, uint32_t addr);
void     dma_channel_set_src_stride(DmaChannelDriver *self, uint32_t val);
void     dma_channel_set_dst_stride(DmaChannelDriver *self, uint32_t val);
void     dma_channel_set_count(DmaChannelDriver *self, uint32_t val);
void     dma_channel_set_reg_1c(DmaChannelDriver *self, uint32_t val);
bool     dma_channel_is_busy(DmaChannelDriver *self);
void     dma_channel_ack_status(DmaChannelDriver *self);
bool     dma_channel_is_done(DmaChannelDriver *self);

#endif /* K10D_DMA_CHANNEL_DRIVER_H */
