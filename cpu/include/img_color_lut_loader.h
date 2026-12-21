#ifndef K10D_IMG_COLOR_LUT_LOADER_H
#define K10D_IMG_COLOR_LUT_LOADER_H

#include <stddef.h>
#include <stdint.h>

/*
 * AeStateBlock (cls_105d6d90, 0x70 bytes) — AE/camera state singleton block
 * located at SDRAM 0x8005a164 (vtable &DAT_105d6d90 at +0x6c).
 */
typedef struct AeStateBlock {
    uint32_t words[25];    /* +0x00..+0x63: zero-initialized state words */
    uint32_t sentinel;     /* +0x64: initialized to 0xfffffffe */
    uint16_t state_id;     /* +0x68: initialized to 0xffff */
    uint8_t  sub_state;    /* +0x6a: initialized to 0xff */
    uint8_t  _pad_6b;      /* +0x6b */
    uint32_t vtable;       /* +0x6c: ROM vtable pointer (&DAT_105d6d90) */
} AeStateBlock;

_Static_assert(sizeof(AeStateBlock) == 0x70, "AeStateBlock size");
_Static_assert(offsetof(AeStateBlock, sentinel)  == 0x64, "AeStateBlock.sentinel");
_Static_assert(offsetof(AeStateBlock, state_id)  == 0x68, "AeStateBlock.state_id");
_Static_assert(offsetof(AeStateBlock, sub_state) == 0x6a, "AeStateBlock.sub_state");
_Static_assert(offsetof(AeStateBlock, vtable)    == 0x6c, "AeStateBlock.vtable");

/*
 * ImgColorLutLoader (cls_105d6da0, 0x1d4 bytes) — inherits cls_1059e4e0; holds
 * NV block 0 pointer, SDRAM calibration/LUT target pointer (0x8001dedc),
 * 3x3x4 16-bit coefficient matrices (+0x0c..+0x53), and 3x128-byte RGB LUT
 * tables (+0x54..+0x1d3).
 */
typedef struct ImgColorLutLoader {
    uint32_t vtable;                  /* +0x00: ROM vtable pointer (0x105d6da0) */
    void    *nv_block0;               /* +0x04: NvSettingsMgr block 0 pointer */
    void    *calib_target;            /* +0x08: SDRAM 0x8001dedc target pointer */
    uint16_t coeff_matrix[3][3][4];   /* +0x0c..+0x53: 3 banks x 3 ch x 4 u16 */
    uint8_t  rgb_lut[3][0x80];        /* +0x54..+0x1d3: 3 channels x 128 bytes */
} ImgColorLutLoader;

_Static_assert(sizeof(ImgColorLutLoader) == 0x1d4, "ImgColorLutLoader size");
_Static_assert(offsetof(ImgColorLutLoader, nv_block0)    == 0x004, "ImgColorLutLoader.nv_block0");
_Static_assert(offsetof(ImgColorLutLoader, calib_target) == 0x008, "ImgColorLutLoader.calib_target");
_Static_assert(offsetof(ImgColorLutLoader, coeff_matrix) == 0x00c, "ImgColorLutLoader.coeff_matrix");
_Static_assert(offsetof(ImgColorLutLoader, rgb_lut)      == 0x054, "ImgColorLutLoader.rgb_lut");

void               ae_state_block_new(AeStateBlock *self);
void               ae_state_block_delete(AeStateBlock *self, uint32_t flags);

ImgColorLutLoader *img_color_lut_loader_new(ImgColorLutLoader *self);
void               img_color_lut_loader_delete(ImgColorLutLoader *self, uint32_t flags);
uint32_t           img_color_lut_loader_init(ImgColorLutLoader *self);
uint32_t           img_color_lut_loader_start(ImgColorLutLoader *self);
uint32_t           img_color_lut_loader_stop_noop(uint32_t self_raw);
void               img_color_lut_loader_upload(ImgColorLutLoader *self);

#endif /* K10D_IMG_COLOR_LUT_LOADER_H */
