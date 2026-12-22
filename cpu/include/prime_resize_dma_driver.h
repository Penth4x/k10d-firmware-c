/* ---------------------------------------------------------------------------
 * prime_resize_dma_driver.h — PrimeResizeDmaDriver (cls_105a29b4, 0x10 B, 46 methods)
 *
 * PRIME Resize/Scaler DMA & 3-bank 10-bit LUT/coefficient driver (MMIO 0x400a0000..0x400a08ff).
 * Pure IrqSourceDriverBase subclass (primary vtable 0x105a29b4, secondary
 * IrqSourceSlot vtable 0x105a29e4).
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_RESIZE_DMA_DRIVER_H
#define K10D_PRIME_RESIZE_DMA_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

typedef struct PrimeResizeDmaDriver {
    IrqSourceDriverBase base; /* +0x00..+0x0f: vtables 0x105a29b4 / 0x105a29e4 */
} PrimeResizeDmaDriver;

_Static_assert(sizeof(PrimeResizeDmaDriver) == 0x10, "PrimeResizeDmaDriver size");
_Static_assert(offsetof(PrimeResizeDmaDriver, base) == 0x00, "PrimeResizeDmaDriver.base");

/* Lifecycle & vtable slots */
PrimeResizeDmaDriver *prime_resize_dma_driver_new(PrimeResizeDmaDriver *self);
void     prime_resize_dma_driver_delete(PrimeResizeDmaDriver *self, uint32_t flags);
uint32_t prime_resize_dma_driver_vslot2_ret1(void);
uint32_t prime_resize_dma_driver_vslot3_ret1(void);
uint32_t prime_resize_dma_driver_vslot_noop_104583c0(uint32_t self_raw);
void     prime_resize_dma_driver_handle_irq(PrimeResizeDmaDriver *self, uint32_t arg);

/* Control & DMA geometry registers (0x400a0000..0x400a0020) */
void prime_resize_dma_set_run(PrimeResizeDmaDriver *self, int32_t enable);
void prime_resize_dma_set_channel_bits(PrimeResizeDmaDriver *self, uint16_t channel_bits);
void prime_resize_dma_set_mode_bits(PrimeResizeDmaDriver *self, uint16_t mode_bits);
void prime_resize_dma_set_mode_flag_bit14(PrimeResizeDmaDriver *self, int32_t enable);
void prime_resize_dma_set_src_stride(PrimeResizeDmaDriver *self, uint16_t val);
void prime_resize_dma_set_src_width(PrimeResizeDmaDriver *self, uint16_t val);
void prime_resize_dma_set_src_height(PrimeResizeDmaDriver *self, uint16_t val);
void prime_resize_dma_set_src_addr(PrimeResizeDmaDriver *self, uint32_t addr);
void prime_resize_dma_set_dst_stride(PrimeResizeDmaDriver *self, uint16_t val);
void prime_resize_dma_set_dst_addr(PrimeResizeDmaDriver *self, uint32_t addr);

/* Filter LUT Bank A (0x400a0100/300/500/700, 64 x 10-bit words) */
void prime_resize_dma_write_lut_a(PrimeResizeDmaDriver *self, int32_t channel, const uint16_t *table);
void prime_resize_dma_read_lut_a(PrimeResizeDmaDriver *self, int32_t channel, uint16_t *table);
void prime_resize_dma_write_lut_a_ch0(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_write_lut_a_ch1(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_write_lut_a_ch2(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_write_lut_a_ch3(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_read_lut_a_ch0(PrimeResizeDmaDriver *self, uint16_t *table);
void prime_resize_dma_read_lut_a_ch1(PrimeResizeDmaDriver *self, uint16_t *table);
void prime_resize_dma_read_lut_a_ch2(PrimeResizeDmaDriver *self, uint16_t *table);
void prime_resize_dma_read_lut_a_ch3(PrimeResizeDmaDriver *self, uint16_t *table);

/* Filter LUT Bank B (0x400a0180/380/580/780, 17 x 10-bit words) */
void prime_resize_dma_write_lut_b(PrimeResizeDmaDriver *self, int32_t channel, const uint16_t *table);
void prime_resize_dma_read_lut_b(PrimeResizeDmaDriver *self, int32_t channel, uint16_t *table);
void prime_resize_dma_write_lut_b_ch0(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_write_lut_b_ch1(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_write_lut_b_ch2(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_write_lut_b_ch3(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_read_lut_b_ch0(PrimeResizeDmaDriver *self, uint16_t *table);
void prime_resize_dma_read_lut_b_ch1(PrimeResizeDmaDriver *self, uint16_t *table);
void prime_resize_dma_read_lut_b_ch2(PrimeResizeDmaDriver *self, uint16_t *table);
void prime_resize_dma_read_lut_b_ch3(PrimeResizeDmaDriver *self, uint16_t *table);

/* Filter LUT Bank C (0x400a0200/400/600/800, 64 x 10-bit words) */
void prime_resize_dma_write_lut_c(PrimeResizeDmaDriver *self, int32_t channel, const uint16_t *table);
void prime_resize_dma_read_lut_c(PrimeResizeDmaDriver *self, int32_t channel, uint16_t *table);
void prime_resize_dma_write_lut_c_ch0(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_write_lut_c_ch1(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_write_lut_c_ch2(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_write_lut_c_ch3(PrimeResizeDmaDriver *self, const uint16_t *table);
void prime_resize_dma_read_lut_c_ch0(PrimeResizeDmaDriver *self, uint16_t *table);
void prime_resize_dma_read_lut_c_ch1(PrimeResizeDmaDriver *self, uint16_t *table);
void prime_resize_dma_read_lut_c_ch2(PrimeResizeDmaDriver *self, uint16_t *table);
void prime_resize_dma_read_lut_c_ch3(PrimeResizeDmaDriver *self, uint16_t *table);

#endif /* K10D_PRIME_RESIZE_DMA_DRIVER_H */
