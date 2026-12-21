#ifndef K10D_OSD_LAYER_REGS_DRIVER_H
#define K10D_OSD_LAYER_REGS_DRIVER_H

#include <stddef.h>
#include <stdint.h>
#include "irq_driver_base.h"

/*
 * OsdLayerRegsDriver (cls_105a16c8, sizeof == 0x10, inherits IrqSourceDriverBase)
 * Milbeaut M-4 OSD/Video Layer A/B/C, 16-entry CLUT, alpha blend & output latch
 * MMIO controller (0x40040300..0x400403e0).
 * Consolidated from cpu/src/126_companion_spi_driver/ (67 functions, 0x10445116..0x10445b00).
 */
typedef struct OsdLayerRegsDriver {
    IrqSourceDriverBase base;
} OsdLayerRegsDriver;

_Static_assert(sizeof(OsdLayerRegsDriver) == 0x10, "OsdLayerRegsDriver must be 0x10 bytes");
_Static_assert(offsetof(OsdLayerRegsDriver, base) == 0x00, "OsdLayerRegsDriver.base at 0x00");

/* Lifecycle & vtable slots (0x105a16c8 / 0x105a16f0) */
OsdLayerRegsDriver *osd_layer_regs_driver_new(OsdLayerRegsDriver *self);
void                osd_layer_regs_driver_delete(OsdLayerRegsDriver *self, uint32_t flags);
uint32_t            osd_layer_regs_driver_open(void);
uint32_t            osd_layer_regs_driver_close(void);
uint32_t            osd_layer_regs_driver_irq_noop(uint32_t self_unused);

/* High-level Layer A/B/C configuration & mode helpers (0x104451a2..0x104453e6) */
void osd_layer_reset_defaults(uint32_t self_unused);
void osd_layer_configure_interlaced_640x480(uint32_t self_unused);
void osd_layer_configure_progressive_640x480(uint32_t self_unused);
void osd_layer_disable_layers_ab(uint32_t self_unused);
void osd_layer_a_set_frame(uint32_t self_unused, uint32_t fb_addr);
void display_set_layer_b_frame(uint32_t self_unused, int32_t fb_addr);
void osd_layer_a_set_planes(uint32_t self_unused, uint32_t y_base, uint32_t cb_off, uint32_t cr_off);
void osd_layer_b_set_planes(uint32_t self_unused, uint32_t y_base, uint32_t cb_off, uint32_t cr_off, uint32_t alpha_base);
void osd_layer_b_enable_default_alpha(uint32_t self_unused);
void osd_layer_latch_output_mode_8000(uint32_t self_unused);
void osd_layer_latch_output_mode_4000(uint32_t self_unused);
void osd_layer_latch_output_mode_c000(uint32_t self_unused);

/* Layer A MMIO registers (0x40040300..0x4004031a) */
void     osd_layer_a_write_ctrl(uint32_t self_unused, uint16_t val);
void     osd_layer_a_write_width(uint32_t self_unused, uint16_t val);
void     osd_layer_a_write_height(uint32_t self_unused, uint16_t val);
void     osd_layer_a_write_y_base(uint32_t self_unused, uint32_t val);
void     osd_layer_a_write_cb_offset(uint32_t self_unused, uint32_t val);
void     osd_layer_a_write_cr_offset(uint32_t self_unused, uint32_t val);
void     osd_layer_a_write_pos_x(uint32_t self_unused, uint16_t val);
void     osd_layer_a_write_pos_y(uint32_t self_unused, uint16_t val);
void     osd_layer_a_write_border_color(uint32_t self_unused, uint32_t val);

/* Layer B MMIO registers (0x40040320..0x4004033e) */
void     osd_layer_b_write_ctrl(uint32_t self_unused, uint16_t val);
void     osd_layer_b_write_width(uint32_t self_unused, uint16_t val);
void     osd_layer_b_write_height(uint32_t self_unused, uint16_t val);
void     osd_layer_b_write_stride(uint32_t self_unused, uint16_t val);
void     osd_layer_b_write_pos_x(uint32_t self_unused, uint16_t val);
void     osd_layer_b_write_pos_y(uint32_t self_unused, uint16_t val);
void     osd_layer_b_write_y_base(uint32_t self_unused, uint32_t val);
void     osd_layer_b_write_cb_offset(uint32_t self_unused, uint32_t val);
void     osd_layer_b_write_cr_offset(uint32_t self_unused, uint32_t val);
void     osd_layer_b_write_alpha_base(uint32_t self_unused, uint32_t val);
void     osd_layer_b_write_blend_mask(uint32_t self_unused, uint16_t val);
void     osd_layer_b_write_alpha_mode(uint32_t self_unused, uint16_t val);

/* Layer C & 16-entry CLUT MMIO registers (0x40040380..0x400403ae) */
void     osd_layer_c_write_ctrl(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_0(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_1(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_2(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_3(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_4(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_5(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_6(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_7(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_8(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_9(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_10(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_11(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_12(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_13(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_14(uint32_t self_unused, uint16_t val);
void     osd_layer_write_clut_entry_15(uint32_t self_unused, uint16_t val);
void     osd_layer_c_write_width(uint32_t self_unused, uint16_t val);
void     osd_layer_c_write_height(uint32_t self_unused, uint16_t val);

/* Output latch, global alpha, CSC gains, background colors & getters (0x400403d0..0x400403e0) */
void     osd_layer_write_output_latch(uint32_t self_unused, uint16_t val);
void     osd_layer_write_global_alpha(uint32_t self_unused, uint16_t val);
void     osd_layer_b_write_bg_color(uint32_t self_unused, uint32_t val);
void     osd_layer_a_write_bg_color(uint32_t self_unused, uint32_t val);
void     osd_layer_write_csc_gain_0(uint32_t self_unused, uint16_t val);
void     osd_layer_write_csc_gain_1(uint32_t self_unused, uint16_t val);
void     osd_layer_write_csc_gain_2(uint32_t self_unused, uint16_t val);
uint32_t osd_layer_a_read_y_base(uint32_t self_unused);
uint32_t osd_layer_b_read_y_base(void);
uint16_t osd_layer_read_global_alpha(uint32_t self_unused);

#endif /* K10D_OSD_LAYER_REGS_DRIVER_H */
