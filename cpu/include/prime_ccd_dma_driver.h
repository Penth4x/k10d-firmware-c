/* ---------------------------------------------------------------------------
 * prime_ccd_dma_driver.h — PrimeCcdDmaDriver (cls_105a2728, 0x84 bytes, 284 methods)
 *
 * Milbeaut PRIME CCD / SRO / Direct-DMA MMIO driver (0x40000000..0x4000efff).
 * Inherits IrqSourceDriverBase (0x10 B, vtable 0x105a2728 / irq 0x105a2758)
 * + 3 x 0x1c-byte PrimeCcdChCtrl (+0x14, +0x30, +0x4c)
 * + 4 x 4-byte DMA channel handles (+0x68..+0x74)
 * + 3 x 4-byte readout channel handles (+0x78..+0x80: 0x4000c600/c700/c800).
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_CCD_DMA_DRIVER_H
#define K10D_PRIME_CCD_DMA_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "irq_driver_base.h"

typedef struct PrimeCcdChCtrl {
    uint32_t mmio_base;     /* +0x00: 0x40000000 / 0x40004000 / 0x40008000 */
    uint32_t sub_wb_base;   /* +0x04: WB/gain sub-block base */
    uint32_t sub_lut_base;  /* +0x08: LUT/gamma sub-block base */
    uint32_t sub_flt_base;  /* +0x0c: filter/defect sub-block base */
    uint32_t sub_stat_base; /* +0x10: stats/AE sub-block base */
    uint32_t clamp_base;    /* +0x14: FE clamp base (prime_fe_clamp_base_init) */
    uint32_t ob_base;       /* +0x18: FE optical-black base (prime_fe_ob_base_init) */
} PrimeCcdChCtrl;

_Static_assert(sizeof(PrimeCcdChCtrl) == 0x1c, "PrimeCcdChCtrl size");

typedef struct PrimeCcdDmaDriver {
    IrqSourceDriverBase base;       /* +0x00..+0x0f: service_id@0, vtable@4, irq_slot@8 */
    uint32_t            _pad_0x10;  /* +0x10..+0x13: 4-byte alignment gap */
    PrimeCcdChCtrl      ch_ctrl[3]; /* +0x14..+0x67: 3 x 0x1c-byte CCD/SRO channel controllers */
    uint32_t            dma_ch[4];  /* +0x68..+0x77: 4 x 4-byte CCD DMA channel handles */
    uint32_t            rd_ch[3];   /* +0x78..+0x83: 3 x 4-byte readout channel bases */
} PrimeCcdDmaDriver;

_Static_assert(offsetof(PrimeCcdDmaDriver, base) == 0x00, "PrimeCcdDmaDriver.base");
_Static_assert(offsetof(PrimeCcdDmaDriver, base.base.service_id) == 0x00, "PrimeCcdDmaDriver.service_id");
_Static_assert(offsetof(PrimeCcdDmaDriver, base.base.vtable) == 0x04, "PrimeCcdDmaDriver.vtable");
_Static_assert(offsetof(PrimeCcdDmaDriver, base.irq_slot) == 0x08, "PrimeCcdDmaDriver.irq_slot");
_Static_assert(offsetof(PrimeCcdDmaDriver, base.irq_slot.vtable) == 0x08, "PrimeCcdDmaDriver.irq_slot.vtable");
_Static_assert(offsetof(PrimeCcdDmaDriver, ch_ctrl) == 0x14, "PrimeCcdDmaDriver.ch_ctrl[0]");
_Static_assert(offsetof(PrimeCcdDmaDriver, ch_ctrl[1]) == 0x30, "PrimeCcdDmaDriver.ch_ctrl[1]");
_Static_assert(offsetof(PrimeCcdDmaDriver, ch_ctrl[2]) == 0x4c, "PrimeCcdDmaDriver.ch_ctrl[2]");
_Static_assert(offsetof(PrimeCcdDmaDriver, dma_ch) == 0x68, "PrimeCcdDmaDriver.dma_ch[0]");
_Static_assert(offsetof(PrimeCcdDmaDriver, dma_ch[3]) == 0x74, "PrimeCcdDmaDriver.dma_ch[3]");
_Static_assert(offsetof(PrimeCcdDmaDriver, rd_ch) == 0x78, "PrimeCcdDmaDriver.rd_ch[0]");
_Static_assert(offsetof(PrimeCcdDmaDriver, rd_ch[2]) == 0x80, "PrimeCcdDmaDriver.rd_ch[2]");
_Static_assert(sizeof(PrimeCcdDmaDriver) == 0x84, "PrimeCcdDmaDriver size");

/* Lifecycle & vtable slots */
PrimeCcdDmaDriver *prime_ccd_dma_new(PrimeCcdDmaDriver *self);
void               prime_ccd_dma_delete(PrimeCcdDmaDriver *self, uint flags);
uint32_t           prime_ccd_dma_init_noop(void);
uint32_t           prime_ccd_dma_start_noop(void);
uint32_t           prime_ccd_dma_stop_noop(uint32_t self_raw);
void               prime_ccd_dma_dispatch_irq(PrimeCcdDmaDriver *self, uint32_t irq_arg);

/* Sub-object constructors / destructors */
PrimeCcdChCtrl *prime_ccd_ch_ctrl_new(PrimeCcdChCtrl *self, int ch_idx);
void            prime_ccd_ch_ctrl_delete(PrimeCcdChCtrl *self, uint flags);
void            prime_ccd_sub_wb_init(uint32_t *slot, int ch_idx);
void            prime_ccd_sub_lut_init(uint32_t *slot, int ch_idx);
void            prime_ccd_sub_flt_init(uint32_t *slot, int ch_idx);
void            prime_ccd_sub_stat_init(uint32_t *slot, int ch_idx);
void            prime_ccd_rd_ch_init(uint32_t *slot, int ch_idx);

/* PRIME CCD / SRO / DMA MMIO register accessors */
void prime_ccd_dma_reg_c010(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c010_3d0e(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c010_3d5a(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c010_3da2(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c010_3dea(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c010_3e32(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c010_3e7a(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c012(uint32_t param_1,short param_2);
void prime_ccd_dma_reg_c012_3efc(uint32_t param_1,short param_2);
void prime_ccd_dma_reg_c012_3f36(uint32_t param_1,short param_2);
void prime_ccd_dma_reg_c012_3f6e(uint32_t param_1,ushort param_2);
void prime_ccd_dma_reg_c014(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c014_3fee(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c014_403a(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c014_4086(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c014_40d2(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c014_411e(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c014_416a(uint32_t param_1,short param_2);
void prime_ccd_dma_reg_c014_4192(uint32_t param_1,short param_2);
void prime_ccd_dma_reg_c014_41ba(uint32_t param_1,short param_2);
void prime_ccd_dma_reg_c014_41e2(uint32_t param_1,ushort param_2);
void prime_ccd_dma_reg_e000(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c100(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c102(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c102_430c(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c102_434a(uint32_t param_1,int param_2);
void prime_ccd_dma_reg_c104(uint32_t param_1,ushort param_2);
void prime_ccd_dma_reg_c106(uint32_t param_1,ushort param_2);
void prime_ccd_dma_reg_c108(uint32_t param_1,ushort param_2,ushort param_3,ushort param_4,ushort param_5);
bool prime_ccd_ch_op_4562(uint32_t *param_1);
void prime_ccd_ch_op_45a8(int *param_1,ushort param_2);
void prime_ccd_ch_op_45cc(int *param_1,int param_2);
void prime_ccd_ch_op_460e(int *param_1,int param_2);
void prime_ccd_ch_op_4650(int *param_1,int param_2);
void prime_ccd_ch_op_4692(int *param_1,ushort param_2);
void prime_ccd_ch_op_46c0(int *param_1,int param_2,int param_3,int param_4,char param_5);
void prime_ccd_ch_op_4728(int *param_1);
void prime_ccd_ch_op_4796(int *param_1,ushort param_2);
void prime_ccd_ch_op_47c2(int *param_1,int param_2);
void prime_ccd_ch_op_4802(int *param_1,int param_2);
void prime_ccd_ch_op_4842(int *param_1,int param_2);
void prime_ccd_ch_op_4880(int *param_1,int param_2);
void prime_ccd_ch_op_48be(int *param_1,int param_2);
void prime_ccd_ch_op_48fe(int *param_1,int param_2);
void prime_ccd_ch_op_493e(int *param_1,ushort param_2);
void prime_ccd_ch_op_4968(int *param_1,int param_2);
void prime_ccd_ch_reg_c_49be(int *param_1,int param_2);
void prime_ccd_ch_reg_c_49f2(int *param_1,int param_2);
void prime_ccd_ch_reg_c_4a2c(int *param_1,int param_2);
void prime_ccd_ch_reg_c_4a66(int *param_1,int param_2);
void prime_ccd_ch_reg_c_4aa0(int *param_1,int param_2);
void prime_ccd_ch_reg_e_4ada(int *param_1,ushort param_2,ushort param_3);
void prime_ccd_ch_reg_d2_4b0a(int *param_1,ushort param_2);
void prime_ccd_ch_reg_104_4b20(int *param_1,ushort param_2);
void prime_ccd_ch_reg_106_4b38(int *param_1,ushort param_2);
void prime_ccd_ch_reg_108_4b50(int *param_1,ushort param_2);
void prime_ccd_ch_op_4bae(int *param_1,ushort param_2);
void prime_ccd_ch_reg_ca_4bc4(int *param_1,ushort param_2);
void prime_ccd_ch_reg_cc_4bda(int *param_1,ushort param_2);
void prime_ccd_ch_reg_ce_4bf0(int *param_1,ushort param_2);
void prime_ccd_ch_reg_d4_4c46(int *param_1,ushort param_2);
void prime_ccd_ch_reg_d6_4c54(int *param_1,ushort param_2);
void prime_ccd_ch_reg_d8_4c62(int *param_1,ushort param_2);
void prime_ccd_ch_reg_da_4c70(int *param_1,ushort param_2);
void prime_ccd_ch_reg_110_4cc8(int *param_1,int param_2,int param_3);
void prime_ccd_ch_reg_110_4d22(int *param_1,int param_2);
void prime_ccd_ch_reg_110_4d66(int *param_1,int param_2);
void prime_ccd_ch_reg_110_4daa(int *param_1,int param_2);
void prime_ccd_ch_reg_110_4dee(int *param_1,int param_2);
void prime_ccd_ch_reg_110_4e32(int *param_1,int param_2);
void prime_ccd_ch_reg_110_4e76(int *param_1,ushort param_2);
void prime_ccd_ch_reg_112_4ea2(int *param_1,ushort param_2);
void prime_ccd_ch_reg_114_4ec4(int *param_1,ushort param_2);
void prime_ccd_ch_reg_116_4ee6(int *param_1,ushort param_2);
void prime_ccd_ch_reg_118_4f08(int *param_1,ushort param_2);
void prime_ccd_ch_reg_11a_4f2a(int *param_1,ushort param_2);
void prime_ccd_ch_reg_11c_4f4c(int *param_1,ushort param_2);
void prime_ccd_ch_reg_318a_5034(int *param_1,ushort param_2);
void prime_ccd_ch_reg_12_50ca(int *param_1,ushort param_2);
void prime_ccd_ch_reg_10_50e8(int *param_1,ushort param_2);
void prime_ccd_ch_reg_16_5106(int *param_1,ushort param_2);
void prime_ccd_ch_reg_14_5120(int *param_1,ushort param_2);
void prime_ccd_ch_reg_18_513a(int *param_1,ushort param_2);
void prime_ccd_ch_reg_18_5164(int *param_1,short param_2);
void prime_ccd_ch_reg_1a_5192(int *param_1,uint param_2,uint param_3,uint param_4,ushort param_5);
void prime_ccd_ch_reg_1e0_5200(int *param_1,ushort param_2);
void prime_ccd_ch_reg_1e0_522e(int *param_1,short param_2);
void prime_ccd_ch_reg_1e2_5260(int *param_1,ushort param_2);
void prime_ccd_ch_reg_1e2_528e(int *param_1,short param_2);
void prime_ccd_ch_reg_38_54c6(int *param_1,ushort param_2);
void prime_ccd_ch_reg_3a_54d4(int *param_1,ushort param_2);
void prime_ccd_ch_reg_3c_54e2(int *param_1,ushort param_2);
void prime_ccd_ch_reg_3e_54f0(int *param_1,ushort param_2);
void prime_ccd_ch_reg_3000_55da(int *param_1,ushort param_2);
void prime_ccd_ch_reg_3008_55ea(int *param_1,ushort param_2);
void prime_ccd_ch_reg_3002_561e(int *param_1,ushort param_2);
void prime_ccd_ch_reg_300a_562e(int *param_1,ushort param_2);
void prime_ccd_ch_reg_3004_5662(int *param_1,ushort param_2);
void prime_ccd_ch_reg_300c_5672(int *param_1,ushort param_2);
void prime_ccd_ch_reg_3006_56a6(int *param_1,ushort param_2);
void prime_ccd_ch_reg_300e_56b6(int *param_1,ushort param_2);
void prime_ccd_ch_reg_3010_56e6(int *param_1,uint16_t param_2);
void prime_ccd_ch_reg_3012_56fe(int *param_1,uint16_t param_2);
void prime_ccd_ch_reg_3014_5716(int *param_1,ushort param_2);
void prime_ccd_ch_reg_3016_5726(int *param_1,ushort param_2);
uint32_t prime_ccd_ch_reg_3018_575a(int *param_1);
uint32_t prime_ccd_ch_reg_301c_5764(int *param_1);
uint32_t prime_ccd_ch_reg_3020_576e(int *param_1);
uint32_t prime_ccd_ch_reg_3024_5778(int *param_1);
uint32_t prime_ccd_ch_reg_3028_5782(int *param_1);
uint32_t prime_ccd_ch_reg_302c_578c(int *param_1);
uint32_t prime_ccd_ch_reg_3030_5796(int *param_1);
uint32_t prime_ccd_ch_reg_3034_57a0(int *param_1);
uint16_t prime_ccd_ch_reg_3038_57aa(int *param_1);
uint16_t prime_ccd_ch_reg_303a_57b4(int *param_1);
uint16_t prime_ccd_ch_reg_303c_57be(int *param_1);
uint16_t prime_ccd_ch_reg_303e_57c8(int *param_1);
void prime_ccd_ch_reg_60_582e(int *param_1,ushort param_2);
void prime_ccd_ch_reg_62_583c(int *param_1,ushort param_2);
void prime_ccd_ch_op_584a(int *param_1,ushort param_2);
void prime_ccd_ch_reg_66_5858(int *param_1,ushort param_2);
void prime_ccd_ch_reg_68_5866(int *param_1,ushort param_2);
void prime_ccd_ch_reg_120_5874(int *param_1,ushort param_2);
void prime_ccd_ch_reg_122_5884(int *param_1,ushort param_2);
void prime_ccd_ch_reg_124_5894(int *param_1,ushort param_2);
void prime_ccd_ch_reg_126_58a4(int *param_1,ushort param_2);
void prime_ccd_ch_reg_128_58b4(int *param_1,ushort param_2);
void prime_ccd_ch_reg_5a_58c4(int *param_1,ushort param_2);
void prime_ccd_ch_reg_6a_598c(int *param_1,ushort param_2);
void prime_ccd_ch_reg_6c_599a(int *param_1,ushort param_2);
void prime_ccd_ch_reg_6e_59a8(int *param_1,ushort param_2);
void prime_ccd_ch_reg_70_59b6(int *param_1,ushort param_2);
void prime_ccd_ch_reg_72_59c4(int *param_1,ushort param_2);
void prime_ccd_ch_reg_12a_59d2(int *param_1,ushort param_2);
void prime_ccd_ch_op_59e2(int *param_1,ushort param_2);
void prime_ccd_ch_reg_12e_59f2(int *param_1,ushort param_2);
void prime_ccd_ch_reg_130_5a02(int *param_1,ushort param_2);
void prime_ccd_ch_reg_132_5a12(int *param_1,ushort param_2);
void prime_ccd_ch_reg_5c_5a22(int *param_1,ushort param_2);
void prime_ccd_ch_reg_74_5aea(int *param_1,ushort param_2);
void prime_ccd_ch_reg_86_5b04(int *param_1,ushort param_2);
void prime_ccd_ch_reg_134_5b1e(int *param_1,ushort param_2);
void prime_ccd_ch_reg_146_5b3c(int *param_1,ushort param_2);
void prime_ccd_ch_reg_5e_5b5a(int *param_1,short param_2);
void prime_ccd_ch_reg_5e_5b80(int *param_1,ushort param_2);
void prime_ccd_ch_reg_76_5ba6(int *param_1,ushort param_2);
void prime_ccd_ch_reg_136_5bc0(int *param_1,ushort param_2);
void prime_ccd_ch_reg_78_5bde(int *param_1,ushort param_2);
void prime_ccd_ch_reg_138_5bf4(int *param_1,ushort param_2);
void prime_ccd_ch_reg_7a_5c0e(int *param_1,ushort param_2);
void prime_ccd_ch_reg_13a_5c28(int *param_1,ushort param_2);
void prime_ccd_ch_reg_7c_5c46(int *param_1,ushort param_2);
void prime_ccd_ch_reg_13c_5c5c(int *param_1,ushort param_2);
void prime_ccd_ch_reg_7e_5c76(int *param_1,ushort param_2);
void prime_ccd_ch_reg_13e_5c90(int *param_1,ushort param_2);
void prime_ccd_ch_reg_80_5cae(int *param_1,ushort param_2);
void prime_ccd_ch_reg_140_5cc4(int *param_1,ushort param_2);
void prime_ccd_ch_reg_82_5cde(int *param_1,ushort param_2);
void prime_ccd_ch_reg_142_5cf4(int *param_1,ushort param_2);
void prime_ccd_ch_reg_84_5d0e(int *param_1,short param_2);
void prime_ccd_ch_reg_84_5d2a(int *param_1,ushort param_2);
void prime_ccd_ch_reg_144_5d4a(int *param_1,short param_2);
void prime_ccd_ch_reg_144_5d6a(int *param_1,ushort param_2);
void prime_ccd_ch_op_5d8e(int *param_1,ushort param_2);
void prime_ccd_ch_reg_192_5d9a(int *param_1,ushort param_2);
void prime_ccd_ch_reg_194_5da6(int *param_1,ushort param_2);
void prime_ccd_ch_reg_196_5db2(int *param_1,ushort param_2);
void prime_ccd_ch_reg_198_5dbe(int *param_1,ushort param_2);
void prime_ccd_ch_reg_19e_5dca(int *param_1,ushort param_2);
void prime_ccd_ch_reg_1a0_5dd6(int *param_1,ushort param_2);
void prime_ccd_ch_reg_1a2_5de2(int *param_1,ushort param_2);
void prime_ccd_ch_reg_1a4_5dee(int *param_1,ushort param_2);
void prime_ccd_ch_reg_1a6_5dfa(int *param_1,ushort param_2);
void prime_ccd_ch_reg_19a_5e92(int *param_1,ushort param_2);
void prime_ccd_ch_reg_1a8_5eac(int *param_1,ushort param_2);
void prime_ccd_ch_reg_19c_5ec6(int *param_1,ushort param_2);
void prime_ccd_ch_reg_1aa_5ee0(int *param_1,ushort param_2);
uint32_t prime_ccd_ch_reg_88_5efa(int *param_1);
uint32_t prime_ccd_ch_reg_8c_5f02(int *param_1);
uint32_t prime_ccd_ch_reg_90_5f0a(int *param_1);
uint32_t prime_ccd_ch_reg_94_5f12(int *param_1);
uint32_t prime_ccd_ch_reg_98_5f1a(int *param_1);
uint32_t prime_ccd_ch_reg_148_5f22(int *param_1);
uint32_t prime_ccd_ch_reg_14c_5f2c(int *param_1);
uint32_t prime_ccd_ch_reg_150_5f36(int *param_1);
uint32_t prime_ccd_ch_reg_154_5f40(int *param_1);
uint32_t prime_ccd_ch_reg_158_5f4a(int *param_1);
uint32_t prime_ccd_ch_reg_9c_5f54(int *param_1);
uint32_t prime_ccd_ch_reg_a0_5f5c(int *param_1);
uint32_t prime_ccd_ch_reg_a4_5f64(int *param_1);
uint32_t prime_ccd_ch_reg_a8_5f6c(int *param_1);
uint32_t prime_ccd_ch_reg_ac_5f74(int *param_1);
uint32_t prime_ccd_ch_reg_15c_5f7c(int *param_1);
uint32_t prime_ccd_ch_reg_160_5f86(int *param_1);
uint32_t prime_ccd_ch_reg_164_5f90(int *param_1);
uint32_t prime_ccd_ch_reg_168_5f9a(int *param_1);
uint32_t prime_ccd_ch_reg_16c_5fa4(int *param_1);
uint32_t prime_ccd_ch_reg_1b0_5fae(int *param_1);
uint32_t prime_ccd_ch_reg_1b4_5fb8(int *param_1);
uint32_t prime_ccd_ch_reg_1b8_5fc2(int *param_1);
uint32_t prime_ccd_ch_reg_1bc_5fcc(int *param_1);
uint32_t prime_ccd_ch_reg_1c0_5fd6(int *param_1);
uint32_t prime_ccd_ch_reg_1c4_5fe0(int *param_1);
uint32_t prime_ccd_ch_reg_1c8_5fea(int *param_1);
uint32_t prime_ccd_ch_reg_1cc_5ff4(int *param_1);
uint32_t prime_ccd_ch_reg_1d0_5ffe(int *param_1);
uint32_t prime_ccd_ch_reg_1d4_6008(int *param_1);
uint32_t prime_ccd_ch_reg_b0_6012(int *param_1);
uint32_t prime_ccd_ch_reg_b4_601a(int *param_1);
uint32_t prime_ccd_ch_reg_b8_6022(int *param_1);
uint32_t prime_ccd_ch_reg_bc_602a(int *param_1);
uint32_t prime_ccd_ch_reg_c0_6032(int *param_1);
uint32_t prime_ccd_ch_reg_c4_603a(int *param_1);
uint32_t prime_ccd_ch_reg_174_6042(int *param_1);
uint32_t prime_ccd_ch_reg_178_604c(int *param_1);
uint32_t prime_ccd_ch_reg_17c_6056(int *param_1);
uint32_t prime_ccd_ch_reg_180_6060(int *param_1);
uint32_t prime_ccd_ch_reg_184_606a(int *param_1);
void prime_ccd_ch_reg_28_60d0(int *param_1,ushort param_2);
void prime_ccd_ch_reg_2a_60ee(int *param_1,ushort param_2);
void prime_ccd_ch_reg_2c_610c(int *param_1,ushort param_2);
void prime_ccd_ch_reg_36_612a(int *param_1,ushort param_2);
void prime_ccd_ch_reg_2e_6148(int *param_1,ushort param_2);
void prime_ccd_ch_reg_2e_616c(int *param_1,int param_2);
void prime_ccd_ch_reg_58_61a8(int *param_1,short param_2);
void prime_ccd_ch_reg_58_61bc(int *param_1,short param_2);
void prime_ccd_ch_reg_58_61d0(int *param_1,short param_2);
void prime_ccd_ch_reg_58_61e4(int *param_1,ushort param_2);
void prime_ccd_ch_reg_10a_6226(int *param_1,ushort param_2);
void prime_ccd_ch_reg_10c_624c(int *param_1,ushort param_2);
void prime_ccd_ch_reg_10a_6272(int *param_1,ushort param_2);
void prime_ccd_ch_reg_10c_6298(int *param_1,ushort param_2);
int prime_ccd_ch_reg_2000_62be(int *param_1);
void prime_ccd_ch_reg_40_67be(int *param_1,int param_2,int param_3);
void prime_ccd_ch_reg_40_6860(int *param_1,int param_2);
void prime_ccd_ch_reg_40_68a6(int *param_1,short param_2);
void prime_ccd_ch_reg_40_68dc(int *param_1,int param_2);
void prime_ccd_ch_reg_40_691c(int *param_1,int param_2);
void prime_ccd_ch_reg_40_695c(int *param_1,int param_2);
void prime_ccd_ch_reg_40_699e(int *param_1,int param_2);
void prime_ccd_ch_reg_40_69e0(int *param_1,ushort param_2);
void prime_ccd_ch_reg_40_6a10(int *param_1,int param_2);
void prime_ccd_ch_reg_42_6a52(int *param_1,ushort param_2);
void prime_ccd_ch_reg_44_6a70(int *param_1,ushort param_2);
void prime_ccd_ch_reg_48_6a8e(int *param_1,uint param_2);
void prime_ccd_ch_reg_4c_6aae(int *param_1,ushort param_2);
void prime_ccd_ch_reg_4e_6acc(int *param_1,ushort param_2);
void prime_ccd_ch_reg_50_6aea(int *param_1,ushort param_2);
void prime_ccd_ch_reg_74_6b08(int *param_1,uint param_2);
void prime_ccd_ch_reg_54_6b24(int *param_1,ushort param_2,ushort param_3);
void prime_ccd_ch_reg_56_6b64(int *param_1,ushort param_2,ushort param_3);
void prime_ccd_ch_reg_5a_6b96(int *param_1,ushort param_2,ushort param_3);
void prime_ccd_ch_reg_5c_6bd6(int *param_1,uint32_t *param_2,uint32_t param_3);
void prime_ccd_ch_reg_68_6c10(int *param_1,uint param_2);
void prime_ccd_ch_reg_6c_6c30(int *param_1,uint param_2);
void prime_ccd_ch_reg_20_6cc8(int *param_1,int param_2);
bool prime_ccd_ch_reg_20_6cf4(int *param_1);
void prime_ccd_ch_reg_20_6d0a(int *param_1,int param_2);
bool prime_ccd_ch_reg_20_6d36(int *param_1);
void prime_ccd_ch_reg_20_6d4c(int *param_1,int param_2);
void prime_ccd_ch_reg_20_6d8c(int *param_1,int param_2);
void prime_ccd_ch_reg_20_6dc6(int *param_1,int param_2);
void prime_ccd_ch_reg_22_6e00(int *param_1,ushort param_2);
void prime_ccd_ch_reg_24_6e1e(int *param_1,ushort param_2);
void prime_ccd_ch_reg_26_6e3c(int *param_1,ushort param_2);
void prime_ccd_ch_reg_28_6e5a(int *param_1,ushort param_2);
void prime_ccd_ch_reg_2a_6e78(int *param_1,ushort param_2);
void prime_ccd_ch_reg_2c_6e96(int *param_1,uint param_2);
void prime_ccd_ch_reg_30_6eb6(int *param_1,uint param_2);
uint prime_ccd_ch_reg_34_6ed6(int *param_1);
uint prime_ccd_ch_reg_38_6ee6(int *param_1);

#endif /* K10D_PRIME_CCD_DMA_DRIVER_H */
