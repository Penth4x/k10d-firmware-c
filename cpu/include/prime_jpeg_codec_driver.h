/* ---------------------------------------------------------------------------
 * prime_jpeg_codec_driver.h — PrimeJpegCodecDriver (cls_105a2450, 0x14 B, 52 methods)
 *
 * Fujitsu Milbeaut PRIME JPEG codec hardware driver (ServiceRegistry ID 0xc0):
 *   - Base +0x00: IrqSourceDriverBase (vtables 0x105a2450 / 0x105a2480) + JPEG DMA (0x40030f00..0x40030f28)
 *   - Subobject +0x10: PrimeJpegIfCtrl (0x40030400 JPEG codec interface control)
 *   - Subobject +0x11: PrimeJpegCore   (0x40030000..0x400301ff JPEG core & quant/Huffman SRAM)
 * --------------------------------------------------------------------------- */
#ifndef K10D_PRIME_JPEG_CODEC_DRIVER_H
#define K10D_PRIME_JPEG_CODEC_DRIVER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "irq_driver_base.h"

typedef struct PrimeJpegIfCtrl {
    uint8_t _empty; /* +0x00: stateless C++ subobject for 0x40030400 JPEG I/F control */
} PrimeJpegIfCtrl;

typedef struct PrimeJpegCore {
    uint8_t _empty; /* +0x00: stateless C++ subobject for 0x40030000..0x400301ff JPEG core */
} PrimeJpegCore;

typedef struct PrimeJpegCodecDriver {
    IrqSourceDriverBase base;        /* +0x00..+0x0f: service_id@0, vtable@4, irq_slot@8 */
    PrimeJpegIfCtrl     if_ctrl;     /* +0x10: JPEG interface control subobject */
    PrimeJpegCore       core;        /* +0x11: JPEG core & tables subobject */
    uint8_t             _pad_0x12[2];/* +0x12..+0x13 */
} PrimeJpegCodecDriver;

_Static_assert(sizeof(PrimeJpegIfCtrl) == 1, "PrimeJpegIfCtrl size");
_Static_assert(sizeof(PrimeJpegCore) == 1, "PrimeJpegCore size");
_Static_assert(offsetof(PrimeJpegCodecDriver, base) == 0x00, "PrimeJpegCodecDriver.base");
_Static_assert(offsetof(PrimeJpegCodecDriver, base.base.service_id) == 0x00, "PrimeJpegCodecDriver.service_id");
_Static_assert(offsetof(PrimeJpegCodecDriver, base.base.vtable) == 0x04, "PrimeJpegCodecDriver.vtable");
_Static_assert(offsetof(PrimeJpegCodecDriver, base.irq_slot) == 0x08, "PrimeJpegCodecDriver.irq_slot");
_Static_assert(offsetof(PrimeJpegCodecDriver, base.irq_slot.vtable) == 0x08, "PrimeJpegCodecDriver.irq_slot.vtable");
_Static_assert(offsetof(PrimeJpegCodecDriver, if_ctrl) == 0x10, "PrimeJpegCodecDriver.if_ctrl");
_Static_assert(offsetof(PrimeJpegCodecDriver, core) == 0x11, "PrimeJpegCodecDriver.core");
_Static_assert(sizeof(PrimeJpegCodecDriver) == 0x14, "PrimeJpegCodecDriver size");

PrimeJpegCodecDriver *prime_jpeg_codec_driver_new(PrimeJpegCodecDriver *self);
void prime_jpeg_codec_driver_delete(PrimeJpegCodecDriver *self, uint flags);
uint32_t prime_jpeg_codec_driver_vslot_ret1_a(void);
uint32_t prime_jpeg_codec_driver_vslot_ret1_b(void);
uint32_t prime_jpeg_codec_driver_vslot_nop(uint32_t arg);
void prime_jpeg_codec_driver_on_irq(PrimeJpegCodecDriver *self, uint32_t irq_arg);
void prime_jpeg_dma_10452b14(PrimeJpegCodecDriver *param_1, int param_2);
void prime_jpeg_dma_10452bc4(PrimeJpegCodecDriver *param_1, int param_2);
void prime_jpeg_dma_10452c52(PrimeJpegCodecDriver *param_1, int param_2);
void prime_jpeg_dma_10452ce6(PrimeJpegCodecDriver *param_1, int param_2);
uint32_t prime_jpeg_dma_10452d50(PrimeJpegCodecDriver *param_x0);
void prime_jpeg_dma_10452d86(PrimeJpegCodecDriver *param_1, int param_2);
void prime_jpeg_dma_10452e22(PrimeJpegCodecDriver *param_1, int param_2);
void prime_jpeg_dma_10452eae(PrimeJpegCodecDriver *param_1, int param_2);
void prime_jpeg_dma_10452f4a(PrimeJpegCodecDriver *param_1, int param_2);
void prime_jpeg_dma_10452f92(PrimeJpegCodecDriver *param_1, ushort param_2);
void prime_jpeg_dma_10452fb4(PrimeJpegCodecDriver *param_1, ushort param_2);
void prime_jpeg_dma_10452fd6(PrimeJpegCodecDriver *param_1, ushort param_2);
void prime_jpeg_dma_10452ff8(PrimeJpegCodecDriver *param_1, ushort param_2);
void prime_jpeg_dma_1045302c(PrimeJpegCodecDriver *param_1, uint param_2);
void prime_jpeg_dma_10453050(PrimeJpegCodecDriver *param_1, uint param_2);
void prime_jpeg_dma_10453074(PrimeJpegCodecDriver *param_1, uint param_2);
void prime_jpeg_dma_10453098(PrimeJpegCodecDriver *param_1, ushort param_2);
ushort prime_jpeg_dma_104530a8(PrimeJpegCodecDriver *param_x0);
void prime_jpeg_dma_104530cc(PrimeJpegCodecDriver *param_1, uint param_2);
void prime_jpeg_if_set_bit14(PrimeJpegIfCtrl *param_1, int param_2);
uint32_t prime_jpeg_if_1045312e(PrimeJpegIfCtrl *param_x0);
void prime_jpeg_if_10453156(PrimeJpegIfCtrl *param_1, int param_2);
bool prime_jpeg_if_1045318c(PrimeJpegIfCtrl *param_x0);
void prime_jpeg_if_104531a2(PrimeJpegIfCtrl *param_1, int param_2);
void prime_jpeg_core_104532f4(PrimeJpegCore *param_1, uint32_t param_2);
uint32_t prime_jpeg_core_1045334e(PrimeJpegCore *param_x0);
void prime_jpeg_core_10453384(PrimeJpegCore *param_1, int param_2);
void prime_jpeg_core_104533bc(PrimeJpegCore *param_1, int param_2);
void prime_jpeg_core_104533f4(PrimeJpegCore *param_1, int param_2);
void prime_jpeg_core_1045342e(PrimeJpegCore *param_1, int param_2);
void prime_jpeg_core_set_start_flag(PrimeJpegCore *param_1, int param_2);
void prime_jpeg_core_10453492(PrimeJpegCore *param_1, int param_2);
void prime_jpeg_core_104534a8(PrimeJpegCore *param_1, int param_2);
void prime_jpeg_core_104534d2(PrimeJpegCore *param_1, byte param_2, byte param_3, byte param_4, char param_5);
void prime_jpeg_core_1045350a(PrimeJpegCore *param_1, byte param_2, byte param_3, byte param_4, byte param_5);
void prime_jpeg_core_10453546(PrimeJpegCore *param_1, byte param_2, byte param_3, byte param_4, char param_5);
void prime_jpeg_core_104535dc(PrimeJpegCore *param_1, uint32_t param_2);
void prime_jpeg_core_10453606(PrimeJpegCore *param_1, uint32_t param_2);
uint16_t prime_jpeg_core_1045361a(PrimeJpegCore *param_x0);
void prime_jpeg_core_10453630(PrimeJpegCore *param_1, uint32_t param_2);
uint16_t prime_jpeg_core_10453644(PrimeJpegCore *param_x0);
uint prime_jpeg_core_1045365a(PrimeJpegCore *param_x0);
byte prime_jpeg_core_10453676(PrimeJpegCore *param_x0);
void prime_jpeg_core_10453698(PrimeJpegCore *param_1, int param_2);
uint8_t prime_jpeg_core_104536d8(PrimeJpegCore *param_x0);
volatile void * prime_jpeg_core_104536e2(PrimeJpegCore *param_1, uint32_t param_2);

#endif /* K10D_PRIME_JPEG_CODEC_DRIVER_H */
