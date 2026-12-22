#ifndef K10D_STRUCTS_H
#define K10D_STRUCTS_H
#include <stdint.h>
#include <stddef.h>

/* === Pure 4-byte interface base classes (vtable-only, stock heap_alloc(4)) === */
typedef struct cls_10557c88_hdr {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t field_0x10;
  uint8_t _pad_0x11[0x3];
} cls_10557c88_hdr;
_Static_assert(sizeof(cls_10557c88_hdr) == 0x14, "cls_10557c88_hdr size");

typedef struct cls_1059e2b8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_1059e2b8;
_Static_assert(sizeof(cls_1059e2b8) == 0x8, "cls_1059e2b8 size");

typedef struct cls_105b7e2c {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t field_0x5;
  uint8_t _pad_0x6[0x2];
  uint32_t field_0x8;
} cls_105b7e2c;
_Static_assert(sizeof(cls_105b7e2c) == 0xc, "cls_105b7e2c size");

typedef struct cls_105bbbb4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
} cls_105bbbb4;
_Static_assert(sizeof(cls_105bbbb4) == 0x18, "cls_105bbbb4 size");

typedef struct cls_1059e100 {
  uint32_t field_0x0;
} cls_1059e100;
_Static_assert(sizeof(cls_1059e100) == 4, "cls_1059e100 size");
typedef struct cls_1059e478 {
  uint32_t field_0x0;
} cls_1059e478;
_Static_assert(sizeof(cls_1059e478) == 4, "cls_1059e478 size");
typedef struct cls_1059e4b0 {
  uint32_t field_0x0;
} cls_1059e4b0;
_Static_assert(sizeof(cls_1059e4b0) == 4, "cls_1059e4b0 size");
typedef struct cls_1059e4e0 {
  uint32_t field_0x0;
} cls_1059e4e0;
_Static_assert(sizeof(cls_1059e4e0) == 4, "cls_1059e4e0 size");
typedef struct cls_1059e458 {
  uint32_t field_0x0;
} cls_1059e458;
_Static_assert(sizeof(cls_1059e458) == 4, "cls_1059e458 size");
typedef struct cls_1059e490 {
  uint32_t field_0x0;
} cls_1059e490;
_Static_assert(sizeof(cls_1059e490) == 4, "cls_1059e490 size");
typedef struct cls_105ab830 {
  uint32_t field_0x0;
} cls_105ab830;
_Static_assert(sizeof(cls_105ab830) == 4, "cls_105ab830 size");
typedef struct cls_105b3830 {
  uint32_t field_0x0;
} cls_105b3830;
_Static_assert(sizeof(cls_105b3830) == 4, "cls_105b3830 size");
typedef struct cls_105b40c4 {
  uint32_t field_0x0;
} cls_105b40c4;
_Static_assert(sizeof(cls_105b40c4) == 4, "cls_105b40c4 size");
typedef struct cls_105b5224 {
  uint32_t field_0x0;
} cls_105b5224;
_Static_assert(sizeof(cls_105b5224) == 4, "cls_105b5224 size");
typedef struct cls_105b6a50 {
  uint32_t field_0x0;
} cls_105b6a50;
_Static_assert(sizeof(cls_105b6a50) == 4, "cls_105b6a50 size");
typedef struct cls_105b7ee0 {
  uint32_t field_0x0;
} cls_105b7ee0;
_Static_assert(sizeof(cls_105b7ee0) == 4, "cls_105b7ee0 size");
typedef struct cls_105c2a40 {
  uint32_t field_0x0;
} cls_105c2a40;
_Static_assert(sizeof(cls_105c2a40) == 4, "cls_105c2a40 size");

/* === Hoisted RTOS / UI base classes (stock-verified heap_alloc sizes, Batch 5d) === */
typedef struct cls_105a2a8c {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_105a2a8c;
_Static_assert(sizeof(cls_105a2a8c) == 0x8, "cls_105a2a8c size");

typedef struct cls_105a2af8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_105a2af8;
_Static_assert(sizeof(cls_105a2af8) == 0x8, "cls_105a2af8 size");

typedef struct cls_105a2b30 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_105a2b30;
_Static_assert(sizeof(cls_105a2b30) == 0x8, "cls_105a2b30 size");

typedef struct cls_105a2be0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_105a2be0;
_Static_assert(sizeof(cls_105a2be0) == 0x8, "cls_105a2be0 size");

typedef struct cls_105a2bf8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_105a2bf8;
_Static_assert(sizeof(cls_105a2bf8) == 0x8, "cls_105a2bf8 size");

typedef struct cls_1059e408 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_1059e408;
_Static_assert(sizeof(cls_1059e408) == 0x8, "cls_1059e408 size");

typedef struct cls_105a2c1c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
} cls_105a2c1c;
_Static_assert(sizeof(cls_105a2c1c) == 0x14, "cls_105a2c1c size");

typedef struct cls_105a2b50 {
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x0;
      uint8_t _pad_0x4[0xc];
      uint32_t field_0x10;
    };
  };
  union {
    cls_105a2b30 base_105a2b30;
    struct {
      uint32_t field_0x14;
      uint8_t _tail[0x4];
    };
  };
} cls_105a2b50;
_Static_assert(offsetof(cls_105a2b50, base_105a2c1c) == 0x0, "cls_105a2b50.base_105a2c1c offset");
_Static_assert(offsetof(cls_105a2b50, base_105a2b30) == 0x14, "cls_105a2b50.base_105a2b30 offset");
_Static_assert(sizeof(cls_105a2b50) == 0x1c, "cls_105a2b50 size");

typedef struct cls_1059e288 {
  uint32_t field_0x0;
  union {
    cls_105a2bf8 base_105a2bf8;
    struct {
      uint32_t field_0x4;
      uint8_t _pad_0x8[0x4];
    };
  };
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
} cls_1059e288;
_Static_assert(offsetof(cls_1059e288, base_105a2bf8) == 0x4, "cls_1059e288.base_105a2bf8 offset");
_Static_assert(sizeof(cls_1059e288) == 0x18, "cls_1059e288 size");

/* === Two-level intermediate base classes (stock-verified heap_alloc sizes) === */
typedef struct cls_1059e87c {
  union { cls_1059e4b0 base_1059e4b0; uint32_t field_0x0; };
  uint32_t field_0x4;
} cls_1059e87c;
_Static_assert(offsetof(cls_1059e87c, base_1059e4b0) == 0x0, "cls_1059e87c.base_1059e4b0 offset");
_Static_assert(sizeof(cls_1059e87c) == 0x8, "cls_1059e87c size");

typedef struct cls_105aacd8 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
} cls_105aacd8;
_Static_assert(offsetof(cls_105aacd8, base_1059e4e0) == 0x0, "cls_105aacd8.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aacd8) == 0x4, "cls_105aacd8 size");

typedef struct cls_105a7bf0 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint8_t _pad_0x8[0x14];
  union { cls_1059e288 base_1059e288; uint8_t _sub_0x1c[0x18]; };
  uint8_t _sub_0x34[0x8];
  uint8_t _tail[0xc];
} cls_105a7bf0;
_Static_assert(offsetof(cls_105a7bf0, base_1059e4e0) == 0x0, "cls_105a7bf0.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105a7bf0, base_1059e478) == 0x4, "cls_105a7bf0.base_1059e478 offset");
_Static_assert(offsetof(cls_105a7bf0, base_1059e288) == 0x1c, "cls_105a7bf0.base_1059e288 offset");
_Static_assert(sizeof(cls_105a7bf0) == 0x48, "cls_105a7bf0 size");

typedef struct cls_1059a3b4 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x4];
  uint8_t _sub_0x8[0x38];
  uint8_t _sub_0x40[0x4];
  uint32_t field_0x44;
  uint8_t _pad_0x48[0x130];
  uint32_t field_0x178;
  uint8_t _pad_0x17c[0xa8];
  uint32_t field_0x224;
  uint8_t _pad_0x228[0xa8];
  uint32_t field_0x2d0;
  uint8_t _pad_0x2d4[0xa8];
  uint32_t field_0x37c;
  uint8_t _tail[0x2b8];
} cls_1059a3b4;
_Static_assert(offsetof(cls_1059a3b4, base_105b5224) == 0x0, "cls_1059a3b4.base_105b5224 offset");
_Static_assert(sizeof(cls_1059a3b4) == 0x638, "cls_1059a3b4 size");


typedef struct cls_105575b0 {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint8_t field_0x16;
  uint8_t _pad_0x17[0x1];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x4c];
  uint8_t field_0x6c;
  uint8_t _pad_6c_field_0x6c[3];
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint8_t _pad_0x78[0x60];
  uint32_t field_0xd8;
  uint8_t _pad_0xdc[0x68];
  uint32_t field_0x144;
  uint8_t _pad_0x148[0x6c];
  uint32_t field_0x1b4;
  uint8_t _pad_0x1b8[0x24];
  uint32_t field_0x1dc;
  uint8_t _pad_0x1e0[0x24];
  uint32_t field_0x204;
  uint32_t field_0x208;
  uint32_t field_0x20c;
  uint32_t field_0x210;
  uint8_t _pad_0x214[0x8];
  uint16_t field_0x21c;
  uint16_t field_0x21e;
  uint8_t field_0x220;
  uint8_t _pad_0x221[0x3];
  uint32_t field_0x224;
  uint8_t _pad_0x228[0x14];
  uint32_t field_0x23c;
} cls_105575b0;
_Static_assert(offsetof(cls_105575b0, base_10557c88) == 0, "cls_105575b0.base_10557c88 offset");

typedef struct cls_105576e0 {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x24];
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x24];
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint8_t field_0x80;
  uint8_t field_0x81;
  uint8_t _pad_0x82[0x2];
  uint32_t field_0x84;
  uint8_t _pad_0x88[0x58];
  uint8_t field_0xe0;
  uint8_t _pad_0xe1[3];
  uint8_t _tail[0x15c];
} cls_105576e0;
_Static_assert(offsetof(cls_105576e0, base_10557c88) == 0, "cls_105576e0.base_10557c88 offset");

typedef struct cls_105577f8 {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint8_t _pad_0x16[0x2];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x28];
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint8_t field_0x54;
  uint8_t field_0x55;
  uint8_t field_0x56;
  uint8_t field_0x57;
  uint8_t field_0x58;
  uint8_t field_0x59;
  uint8_t field_0x5a;
  uint8_t _pad_0x5b[0xd];
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint8_t _pad_0x70[0x210];
  uint32_t field_0x280;
  uint8_t _pad_0x284[0x210];
  uint8_t field_0x494; /* B-12s: stb byte store, not uint32_t */
} cls_105577f8;
_Static_assert(offsetof(cls_105577f8, base_10557c88) == 0, "cls_105577f8.base_10557c88 offset");

typedef struct cls_105579a8 {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x24];
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x58];
  uint32_t field_0x9c;
  uint8_t _pad_0xa0[0x6];
  uint8_t field_0xa6;
  uint8_t _pad_0xa7[0x1];
  uint32_t field_0xa8;
  uint8_t _tail[0x3e9];
} cls_105579a8;
_Static_assert(offsetof(cls_105579a8, base_10557c88) == 0, "cls_105579a8.base_10557c88 offset");

typedef struct cls_10557a18 {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint16_t field_0x16;
  uint16_t field_0x18;
  uint8_t _pad_0x1a[0x2];
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x4c];
  uint32_t field_0x6c;
  uint8_t _pad_0x70[0xa4];
  uint32_t field_0x114;
  uint32_t field_0x118;
  uint8_t _tail[0x379];
} cls_10557a18;
_Static_assert(offsetof(cls_10557a18, base_10557c88) == 0, "cls_10557a18.base_10557c88 offset");

typedef struct cls_10557b38 {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint32_t field_0x14;
  uint8_t _pad_0x18[0x24];
  uint32_t field_0x3c;
  uint8_t _pad_0x40[0x58];
  uint32_t field_0x98;
  uint8_t _pad_0x9c[0x20c];
  uint8_t field_0x2a8;
  uint8_t _pad_0x2a9[0x3];
  uint32_t field_0x2ac;
  uint8_t _pad_0x2b0[0x1];
  uint8_t field_0x2b1;
  uint8_t field_0x2b2;
  uint8_t field_0x2b3;
  uint8_t field_0x2b4;
  uint8_t field_0x2b5;
  uint8_t field_0x2b6;
  uint8_t field_0x2b7;
  uint8_t field_0x2b8;
  uint8_t field_0x2b9;
  uint8_t field_0x2ba;
  uint8_t field_0x2bb;
  uint8_t field_0x2bc;
  uint8_t field_0x2bd;
  uint8_t field_0x2be;
  uint8_t field_0x2bf;
  uint8_t field_0x2c0;
  uint8_t _pad_2c0_field_0x2c0[3];
  uint8_t _tail[0x1d1];
} cls_10557b38;
_Static_assert(offsetof(cls_10557b38, base_10557c88) == 0, "cls_10557b38.base_10557c88 offset");

typedef struct cls_10557ba8 {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint32_t field_0x14;
  uint8_t _pad_0x18[0x24];
  uint32_t field_0x3c;
  uint8_t _tail[0x455];
} cls_10557ba8;
_Static_assert(offsetof(cls_10557ba8, base_10557c88) == 0, "cls_10557ba8.base_10557c88 offset");

typedef struct cls_10557c18 {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint32_t field_0x14;
  uint8_t _tail[0x47d];
} cls_10557c18;
_Static_assert(offsetof(cls_10557c18, base_10557c88) == 0, "cls_10557c18.base_10557c88 offset");

typedef struct cls_10557c88 {
  union { cls_1059e478 base_1059e478; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x10];
  uint8_t field8_0x14;
  uint8_t field_0x15;
  uint8_t field_0x16;
  uint8_t _pad_0x17[0x1];
  uint32_t field_0x18;
  uint8_t field_0x1c;
  uint8_t field13_0x1d;
  uint8_t field14_0x1e;
  uint8_t field15_0x1f;
  uint32_t field_0x20;
  uint32_t field17_0x24;
  uint8_t field18_0x28;
  uint8_t field19_0x29;
  uint8_t field20_0x2a;
  uint8_t field_0x2b;
  uint8_t field22_0x2c;
  uint8_t _pad_0x2d[0x1];
  uint8_t field23_0x2e;
  uint8_t _pad_0x2f[0x1];
  uint8_t field24_0x30;
  uint8_t _pad_0x31[0x1];
  uint8_t field26_0x32;
  uint8_t _pad_0x33[0x1];
  uint32_t field27_0x34;
  uint32_t field28_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x8];
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint8_t field_0x54;
  uint8_t field_0x55;
  uint8_t field_0x56;
  uint8_t field_0x57;
  uint8_t field_0x58;
  uint8_t field_0x59;
  uint8_t field_0x5a;
  uint8_t field48_0x5b;
  uint8_t field_0x5c;
  uint8_t field50_0x5d;
  uint8_t field51_0x5e;
  uint8_t field52_0x5f;
  uint8_t field_0x60;
  uint8_t field54_0x61;
  uint8_t field55_0x62;
  uint8_t field56_0x63;
  uint8_t field_0x64;
  uint8_t field58_0x65;
  uint8_t field59_0x66;
  uint8_t field60_0x67;
  uint8_t field_0x68;
  uint8_t field62_0x69;
  uint8_t field63_0x6a;
  uint8_t field64_0x6b;
  uint8_t field65_0x6c;
  uint8_t field66_0x6d;
  uint8_t field_0x6e;
  uint8_t _pad_0x6f[0x1];
  uint32_t field_0x70;
  uint8_t field_0x74;
  uint8_t field70_0x75;
  uint8_t field71_0x76;
  uint8_t _pad_0x77[0x1];
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint8_t field_0x80;
  uint8_t field_0x81;
  uint8_t _pad_0x82[0x2];
  uint32_t field_0x84;
  uint8_t _pad_0x88[0x10];
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint8_t field_0xa0;
  uint8_t _pad_0xa1[0x1];
  uint8_t field_0xa2;
  uint8_t field_0xa3;
  uint8_t field_0xa4;
  uint8_t field_0xa5;
  uint8_t field_0xa6;
  uint8_t _pad_0xa7[0x1];
  uint32_t field_0xa8;
  uint8_t _pad_0xac[0x4];
  uint32_t field_0xb0;
  uint32_t field110_0xb4;
  uint8_t field111_0xb8;
  uint8_t field112_0xb9;
  uint8_t _pad_0xba[0x2];
  uint32_t field115_0xbc;
  uint8_t _pad_0xc0[0x4];
  uint8_t field123_0xc4;
  uint8_t field124_0xc5;
  uint8_t field125_0xc6;
  uint8_t field126_0xc7;
  uint8_t _pad_0xc8[0xc];
  uint32_t field136_0xd4;
  uint32_t field_0xd8;
  uint8_t _pad_0xdc[0x4];
  uint32_t field_0xe0;
  uint32_t field149_0xe4;
  uint8_t _pad_0xe8[0x2c];
  uint32_t field_0x114;
  uint32_t field_0x118;
  uint8_t _pad_0x11c[0x14];
  uint8_t field_0x130;
  uint8_t _pad_0x131[0x1];
  uint8_t field_0x132;
  uint8_t _pad_0x133[0x1];
  uint32_t field_0x134;
  uint8_t _pad_0x138[0x4];
  uint32_t field_0x13c;
  uint8_t _pad_0x140[0x4];
  uint32_t field_0x144;
  uint8_t _pad_0x148[0x28];
  uint32_t field277_0x170;
  uint8_t _pad_0x174[0x40];
  uint32_t field_0x1b4;
  uint8_t _pad_0x1b8[0x24];
  uint32_t field_0x1dc;
  uint8_t _pad_0x1e0[0x24];
  uint32_t field_0x204;
  uint32_t field_0x208;
  uint32_t field_0x20c;
  uint32_t field_0x210;
  uint32_t field_0x214;
  uint8_t field_0x218;
  uint8_t _pad_0x219[0x1];
  uint8_t field_0x21a;
  uint8_t _pad_0x21b[0x1];
  uint16_t field_0x21c;
  uint16_t field_0x21e;
  uint8_t field_0x220;
  uint8_t _pad_0x221[0x3];
  uint32_t field_0x224;
  uint8_t _pad_0x228[0x14];
  uint32_t field_0x23c;
  uint8_t _pad_0x240[0x4];
  uint32_t field458_0x244;
  uint32_t field459_0x248;
  uint32_t field460_0x24c;
  uint8_t field461_0x250;
  uint8_t _pad_0x251[0x1];
  uint8_t field462_0x252;
  uint8_t _pad_0x253[0x2d];
  uint32_t field_0x280;
  uint8_t _pad_0x284[0x10];
  uint32_t field524_0x294;
  uint8_t _pad_0x298[0x14];
  uint32_t field_0x2ac;
  uint8_t field_0x2b0;
  uint8_t field_0x2b1;
  uint8_t field_0x2b2;
  uint8_t field_0x2b3;
  uint8_t field_0x2b4;
  uint8_t field_0x2b5;
  uint8_t field_0x2b6;
  uint8_t field_0x2b7;
  uint8_t field_0x2b8;
  uint8_t field_0x2b9;
  uint8_t field_0x2ba;
  uint8_t field_0x2bb;
  uint8_t field_0x2bc;
  uint8_t field_0x2bd;
  uint8_t field_0x2be;
  uint8_t field_0x2bf;
  uint8_t field_0x2c0;
  uint8_t field_0x2c1;
  uint8_t field_0x2c2;
  uint8_t _pad_0x2c3[0x1a1];
  uint32_t field985_0x464;
  uint8_t _pad_0x468[0x2c];
  uint32_t field_0x494;
  uint8_t _pad_0x498[0x10];
  uint32_t field1053_0x4a8;
  uint8_t _pad_0x4ac[0x250];
  uint32_t field1649_0x6fc;
} cls_10557c88;
_Static_assert(offsetof(cls_10557c88, base_1059e478) == 0x0, "cls_10557c88.base_1059e478 offset");
_Static_assert(sizeof(cls_10557c88) == 0x700, "cls_10557c88 size");

typedef struct cls_10557d70 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
} cls_10557d70;

typedef struct cls_10557d80 {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint8_t _pad_0x16[0x2];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x4c];
  uint8_t field_0x6c;
  uint8_t _pad_6c_field_0x6c[3];
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint8_t _pad_0x78[0x6c];
  uint32_t field_0xe4;
  uint8_t _pad_0xe8[0x88];
  uint32_t field_0x170;
  uint8_t _pad_0x174[0xa8];
  uint32_t field_0x21c;
  uint8_t _pad_0x220[0x24];
  uint32_t field_0x244;
  uint32_t field_0x248;
  uint32_t _tail;
  uint8_t _pad_24c__tail[581];
} cls_10557d80;
_Static_assert(offsetof(cls_10557d80, base_10557c88) == 0, "cls_10557d80.base_10557c88 offset");

typedef struct cls_10557ecc {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x24];
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x58];
  uint32_t field_0x9c;
  uint8_t _pad_0xa0[0x210];
  uint32_t field_0x2b0;
  uint8_t field_0x2b4;
  uint8_t _pad_2b4_field_0x2b4[3];
  uint8_t _tail[0x1dd];
} cls_10557ecc;
_Static_assert(offsetof(cls_10557ecc, base_10557c88) == 0, "cls_10557ecc.base_10557c88 offset");

typedef struct cls_10557f3c {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x14;
      uint8_t _pad_0x18[0xc];
      uint32_t field_0x24;
    };
  };
  uint8_t _pad_0x28[0x4];
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x24];
  uint32_t field_0x58;
  uint8_t _pad_0x5c[0x24];
  uint32_t field_0x80;
  uint8_t _pad_0x84[0x24];
  uint32_t field_0xa8;
  uint8_t _pad_0xac[0x4];
  uint32_t field_0xb0;
  uint32_t field_0xb4;
  uint8_t field_0xb8;
  uint8_t field_0xb9;
  uint8_t _pad_0xba[0x2];
  uint32_t field_0xbc;
  uint8_t _pad_0xc0[0x5];
  uint8_t field_0xc5;
  uint8_t field_0xc6;
  uint8_t field_0xc7;
  uint8_t _tail[0x3cd];
} cls_10557f3c;
_Static_assert(offsetof(cls_10557f3c, base_10557c88) == 0, "cls_10557f3c.base_10557c88 offset");
_Static_assert(offsetof(cls_10557f3c, base_105a2c1c) == 0x14, "cls_10557f3c.base_105a2c1c offset");

typedef struct cls_10557fec {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x24];
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x24];
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint8_t _pad_0x74[0x1];
  uint8_t field_0x75;
  uint8_t _pad_0x76[0x2];
  uint32_t field_0x78;
  uint8_t _pad_0x7c[0x58];
  uint8_t field_0xd4;
  uint8_t _pad_d4_field_0xd4[3];
  uint8_t _tail[0x3bd];
} cls_10557fec;
_Static_assert(offsetof(cls_10557fec, base_10557c88) == 0, "cls_10557fec.base_10557c88 offset");

typedef struct cls_10558104 {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint8_t _pad_0x16[0x2];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x28];
  uint32_t field_0x4c;
  uint32_t field_0x50;
  union { uint32_t w; struct { uint8_t field_0x54, field_0x55, field_0x56, field_0x57; } b; } field_0x54;
  uint8_t field_0x58;
  uint8_t field_0x59;
  uint8_t field_0x5a;
  uint8_t field_0x5b;
  uint8_t _pad_0x5c[0x8];
  uint8_t field_0x64;
  uint8_t field_0x65;
  uint8_t field_0x66;
  uint8_t field_0x67;
  uint8_t field_0x68;
  uint8_t field_0x69;
  uint8_t field_0x6a;
  uint8_t field_0x6b;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint8_t _pad_0x84[0x210];
  uint32_t field_0x294;
  uint8_t _pad_0x298[0x210];
  uint32_t field_0x4a8;
  uint8_t _pad_0x4ac[0x250];
  uint8_t field_0x6fc;
  uint8_t _pad_0x6fd[0x3];
} cls_10558104;
_Static_assert(offsetof(cls_10558104, base_10557c88) == 0, "cls_10558104.base_10557c88 offset");

typedef struct cls_105584bc {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    };
  };
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint8_t _pad_0x16[0x2];
  uint32_t field_0x18;
  uint8_t field_0x1c;
  uint8_t field_0x1d;
  uint8_t field_0x1e;
  uint8_t field_0x1f;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint8_t field_0x28;
  uint8_t field_0x29;
  uint8_t field_0x2a;
  uint8_t _pad_0x2b[0x1];
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x2c;
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x2e;
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x30;
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x32;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t _pad_0x40[0x210];
  uint32_t field_0x250;
  uint8_t _pad_0x254[0x210];
  uint32_t field_0x464;
  uint8_t _tail[0x295];
} cls_105584bc;
_Static_assert(offsetof(cls_105584bc, base_10557c88) == 0, "cls_105584bc.base_10557c88 offset");

typedef struct cls_10558568 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x8];
  uint32_t field_0x30;
  uint8_t field_0x34;
  uint8_t _pad_0x35[0x3];
  uint8_t _pad_0x38[0x10];
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint8_t field_0x6c;
  uint8_t _pad_6c_field_0x6c[3];
} cls_10558568;

typedef struct cls_105586cc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x8];
  uint32_t field_0x30;
  uint8_t field_0x34;
  uint8_t _pad_0x35[0x3];
  uint8_t _pad_0x38[0x4];
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint8_t field_0x60;
  uint8_t _pad_0x61[0x3];
  uint8_t _tail[0x9];
} cls_105586cc;

typedef struct cls_10558830 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x8];
  uint32_t field_0x30;
  uint8_t field_0x34;
  uint8_t _pad_0x35[0x3];
  uint8_t _pad_0x38[0xc];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint8_t field_0x68;
  uint8_t _pad_0x69[0x3];
  uint8_t _tail[0x1];
} cls_10558830;

typedef struct cls_10558990 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x45];
} cls_10558990;

typedef struct cls_10558a60 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x45];
} cls_10558a60;

typedef struct cls_10558b34 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x45];
} cls_10558b34;

typedef struct cls_10558c04 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x45];
} cls_10558c04;

typedef struct cls_10558da4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x45];
} cls_10558da4;

typedef struct cls_10558e74 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x8];
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t _pad_0x40[0x8];
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint8_t _pad_0x50[0x8];
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x58;
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x5a;
  uint32_t field_0x5c;
  uint8_t _pad_0x60[0xc];
  uint8_t field_0x6c;
  uint8_t _pad_0x6d[0x3];
} cls_10558e74;

typedef struct cls_10558fd4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x45];
} cls_10558fd4;

typedef struct cls_105590b8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x8];
  uint32_t field_0x30;
  uint16_t field_0x34;
  uint8_t _pad_0x36[0x2];
  uint8_t _pad_0x38[0x1c];
  uint16_t field_0x54;
  uint8_t _pad_0x56[0x2];
  uint8_t _pad_0x58[0x1c];
  uint8_t field_0x74;
  uint8_t _pad_0x75[0x3];
  uint8_t _pad_0x78[0x10];
  uint32_t field_0x88;
  uint32_t field_0x8c;
  uint32_t field_0x90;
  uint32_t field_0x94;
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint32_t field_0xa0;
  uint32_t field_0xa4;
  uint32_t field_0xa8;
} cls_105590b8;

typedef struct cls_10559218 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x84];
} cls_10559218;

typedef struct cls_105592e8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x8];
  uint32_t field_0x30;
  uint16_t field_0x34;
  uint8_t _pad_0x36[0x2];
  uint8_t _pad_0x38[0x4];
  uint16_t field_0x3c;
  uint8_t _pad_0x3e[0x2];
  uint8_t _pad_0x40[0x4];
  uint8_t field_0x44;
  uint8_t _pad_0x45[0x3];
  uint8_t _pad_0x48[0x4];
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint8_t _tail[0x3c];
} cls_105592e8;

typedef struct cls_10559448 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x8];
  uint32_t field_0x30;
  uint16_t field_0x34;
  uint8_t _pad_0x36[0x2];
  uint8_t _pad_0x38[0xe];
  uint8_t field_0x46;
  uint8_t _pad_0x47[0x11];
  uint8_t field_0x58;
  uint8_t _pad_0x59[0x3];
  uint8_t _pad_0x5c[0xc];
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint8_t _tail[0x20];
} cls_10559448;

typedef struct cls_105595a8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x84];
} cls_105595a8;

typedef struct cls_10559678 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x84];
} cls_10559678;

typedef struct cls_10559760 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x84];
} cls_10559760;

typedef struct cls_10559b1c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x84];
} cls_10559b1c;

typedef struct cls_10559c4c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x24];
  uint32_t field_0x30;
  uint8_t field_0x34;
  uint8_t field_0x35;
  uint8_t field_0x36;
  uint8_t field_0x37;
  uint8_t field_0x38;
  uint8_t _pad_0x39[0x1];
  uint8_t field_0x3a;
  uint8_t _pad_0x3b[0x1];
  uint8_t field_0x3c;
  uint8_t _pad_0x3d[0x1];
  uint8_t field_0x3e;
  uint8_t _pad_0x3f[0x1];
  uint8_t field_0x40;
  uint8_t _pad_0x41[0x1];
  uint8_t field_0x42;
  uint8_t _pad_0x43[0x1];
  uint8_t field_0x44;
  uint8_t field_0x45;
  uint8_t field_0x46;
  uint8_t field_0x47;
  uint8_t field_0x48;
  uint8_t _pad_0x49[0x1];
  uint8_t field_0x4a;
  uint8_t _pad_0x4b[0x1];
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint8_t field_0x58;
  uint8_t field_0x59;
  uint8_t field_0x5a;
  uint8_t _pad_0x5b[0x1];
  uint32_t field_0x5c;
  uint8_t field_0x60;
  uint8_t _pad_0x61[0x1];
  uint8_t field_0x62;
  uint8_t _pad_0x63[0x1];
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint8_t field_0x84;
  uint8_t _pad_0x85[0x1];
  uint8_t field_0x86;
  uint8_t _pad_0x87[0x1];
  uint32_t field_0x88;
  uint32_t field_0x8c;
  uint32_t field_0x90;
  uint32_t field_0x94;
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint32_t field_0xa0;
  uint32_t field_0xa4;
  uint32_t field_0xa8;
} cls_10559c4c;

typedef struct cls_10559dac {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x84];
} cls_10559dac;

typedef struct cls_10559e7c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x84];
} cls_10559e7c;

typedef struct cls_10559fc0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x14];
  uint8_t field_0x20;
  uint8_t _pad_0x21[0x3];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _tail[0x7c];
} cls_10559fc0;

typedef struct cls_1055a090 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x84];
} cls_1055a090;

typedef struct cls_1055a164 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x84];
} cls_1055a164;

typedef struct cls_1055a234 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0x84];
} cls_1055a234;

typedef struct cls_1055a304 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0xc];
  uint32_t field_0x18;
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x1c;
      uint8_t _pad_0x20[0xc];
      uint32_t field_0x2c;
    };
  };
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x8];
  union { cls_1059e478 base_1059e478; uint32_t field_0x40; };
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint8_t _pad_0x50[0xd];
  uint8_t field_0x5d;
  uint8_t field_0x5e;
  uint8_t field_0x5f;
  uint32_t field_0x60;
  uint8_t _pad_0x64[0x4];
  uint32_t field_0x68;
  uint8_t _pad_0x6c[0x14];
  uint8_t field_0x80;
  uint8_t _pad_80_field_0x80[3];
} cls_1055a304;
_Static_assert(offsetof(cls_1055a304, base_105a2c1c) == 0x1c, "cls_1055a304.base_105a2c1c offset");
_Static_assert(offsetof(cls_1055a304, base_1059e478) == 0x40, "cls_1055a304.base_1059e478 offset");
_Static_assert(sizeof(cls_1055a304) == 0x84, "cls_1055a304 size");

typedef struct cls_1055a4c4 {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x4];
  uint32_t field_0x14;
} cls_1055a4c4;

typedef struct cls_1055a4d4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_1055a4d4;

typedef struct cls_10562400 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0xc];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x10];
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x8];
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x18];
  union { cls_1059e478 base_1059e478; struct { uint8_t field_0x5c; uint8_t field_0x5d; uint8_t field_0x5e; uint8_t field_0x5f; }; };
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint8_t _pad_0x70[0x4];
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint8_t _pad_0x7c[0x8];
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint32_t field_0x8c;
  uint32_t field_0x90;
  uint8_t _pad_0x94[0x4];
  uint32_t field_0x98;
  uint8_t _tail[0x4];
} cls_10562400;
_Static_assert(offsetof(cls_10562400, base_1059e478) == 0x5c, "cls_10562400.base_1059e478 offset");
_Static_assert(sizeof(cls_10562400) == 0xa0, "cls_10562400 size");

typedef struct cls_105626c8 {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x4];
  uint32_t field_0x14;
} cls_105626c8;

typedef struct cls_105626dc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x20];
  uint32_t field_0x2c;
} cls_105626dc;

typedef struct cls_10562758 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x68];
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint8_t _pad_0x80[0x4];
  uint32_t field_0x84;
  uint8_t _pad_0x88[0x1];
  uint8_t field_0x89;
} cls_10562758;

typedef struct cls_105627d4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x28];
  uint32_t field_0x34;
  uint8_t _tail[0x52];
} cls_105627d4;

typedef struct cls_10562850 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x60];
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint8_t _pad_0x78[0x4];
  uint32_t field_0x7c;
  uint8_t field_0x80;
  uint8_t _pad_0x81[0x3];
  uint8_t _tail[0x6];
} cls_10562850;

typedef struct cls_105628cc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0xe4];
  uint32_t field_0xf0;
  uint32_t field_0xf4;
} cls_105628cc;

typedef struct cls_105629a8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x28];
  uint32_t field_0x34;
  uint8_t _tail[0xc0];
} cls_105629a8;

typedef struct cls_10562a24 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x60];
  uint32_t field_0x6c;
  uint8_t field_0x70;
  uint8_t field_0x71;
  uint8_t field_0x72;
  uint8_t _pad_0x73[0x1];
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint8_t field_0x7c;
  uint8_t _pad_7c_field_0x7c[3];
  uint32_t field_0x80;
  uint8_t _tail[0x74];
} cls_10562a24;

typedef struct cls_10562aa0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x20];
  uint32_t field_0x2c;
  uint8_t _tail[0xc8];
} cls_10562aa0;

typedef struct cls_10562b1c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x3c];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint8_t _pad_0x4c[0x1];
  uint8_t field_0x4d;
  uint8_t _tail[0xaa];
} cls_10562b1c;

typedef struct cls_10562b98 {
  union { cls_1059e478 base_1059e478; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x1c];
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x4];
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint8_t field39_0x3c;
  uint8_t field40_0x3d;
  uint8_t field41_0x3e;
  uint8_t _pad_0x3f[0x5];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint8_t field_0x4c;
  uint8_t field_0x4d;
  uint8_t _pad_0x4e[0x1e];
  uint32_t field_0x6c;
  uint8_t field_0x70;
  uint8_t field_0x71;
  uint8_t field_0x72;
  uint8_t _pad_0x73[0x1];
  uint32_t field_0x74;
  uint32_t field90_0x78;
  uint32_t field_0x7c;
  uint8_t field_0x80;
  uint8_t field93_0x81;
  uint8_t field_0x82;
  uint8_t _pad_0x83[0x1];
  uint32_t field_0x84;
  uint8_t field_0x88;
  uint8_t field_0x89;
  uint8_t _pad_0x8a[0x2a];
  uint32_t field141_0xb4;
  uint32_t field142_0xb8;
  uint32_t field143_0xbc;
  uint8_t _pad_0xc0[0x4];
  uint32_t field151_0xc4;
  uint8_t _pad_0xc8[0x28];
  uint32_t field_0xf0;
  uint32_t field_0xf4;
} cls_10562b98;
_Static_assert(offsetof(cls_10562b98, base_1059e478) == 0x0, "cls_10562b98.base_1059e478 offset");
_Static_assert(sizeof(cls_10562b98) == 0xf8, "cls_10562b98 size");

typedef struct cls_10562cbc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x68];
  uint32_t field_0x74;
  uint8_t _tail[0x80];
} cls_10562cbc;

typedef struct cls_10562d94 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x2c];
  uint32_t field_0x38;
  uint8_t field_0x3c;
  uint8_t field_0x3d;
  uint8_t field_0x3e;
  uint8_t _tail[0xb9];
} cls_10562d94;

typedef struct cls_10562e10 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0xa8];
  uint32_t field_0xb4;
  uint8_t _pad_0xb8[0x4];
  uint32_t field_0xbc;
  uint8_t _pad_0xc0[0x4];
  uint8_t field_0xc4;
  uint8_t _pad_0xc5[0x3];
  uint8_t _tail[0x30];
} cls_10562e10;

typedef struct cls_10562eec {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x60];
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint8_t _pad_0x78[0x4];
  uint32_t field_0x7c;
  uint8_t _pad_0x80[0x1];
  uint8_t field_0x81;
  uint8_t _tail[0x76];
} cls_10562eec;

typedef struct cls_10562f68 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x20];
  uint32_t field_0x2c;
  uint8_t _tail[0xc8];
} cls_10562f68;

typedef struct cls_10562fec {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x20];
  uint32_t field_0x2c;
  uint8_t _tail[0xc8];
} cls_10562fec;

typedef struct cls_10563098 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x38];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint8_t _tail[0xac];
} cls_10563098;

typedef struct cls_10563114 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0xa0];
} cls_10563114;

typedef struct cls_105631d0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x10];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint8_t _tail[0x48];
} cls_105631d0;

typedef struct cls_1056328c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint8_t _tail[0x80];
} cls_1056328c;

typedef struct cls_10563348 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x10];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint8_t _tail[0x50];
} cls_10563348;

typedef struct cls_10563404 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint32_t field_0x8c;
  uint32_t field_0x90;
  uint32_t field_0x94;
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint32_t field_0xa0;
  uint32_t field_0xa4;
  uint32_t field_0xa8;
  uint32_t field_0xac;
  uint32_t field_0xb0;
  uint32_t field_0xb4;
  uint32_t field_0xb8;
  uint32_t field_0xbc;
  uint32_t field_0xc0;
  uint32_t field_0xc4;
  uint32_t field_0xc8;
  uint32_t field_0xcc;
  uint32_t field_0xd0;
  uint32_t field_0xd4;
  uint32_t field_0xd8;
  uint32_t field_0xdc;
  uint32_t field_0xe0;
  uint32_t field_0xe4;
} cls_10563404;

typedef struct cls_105634f0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint8_t _tail[0xbc];
} cls_105634f0;

typedef struct cls_105635ac {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint8_t _tail[0x84];
} cls_105635ac;

typedef struct cls_10563694 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0xdc];
} cls_10563694;

typedef struct cls_10563750 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t _tail[0xa8];
} cls_10563750;

typedef struct cls_10563824 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x28];
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint8_t _tail[0x7c];
} cls_10563824;

typedef struct cls_10563940 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint8_t _tail[0xbc];
} cls_10563940;

typedef struct cls_105639fc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x20];
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint32_t field_0x8c;
  uint32_t field_0x90;
  uint32_t field_0x94;
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint32_t field_0xa0;
  uint32_t field_0xa4;
  uint32_t field_0xa8;
  uint8_t _tail[0x3c];
} cls_105639fc;

typedef struct cls_10563ae8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x10];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint8_t _tail[0x88];
} cls_10563ae8;

typedef struct cls_10563ba4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0xdc];
} cls_10563ba4;

typedef struct cls_10563c60 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0xdc];
} cls_10563c60;

typedef struct cls_10563d1c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint8_t _tail[0xac];
} cls_10563d1c;

typedef struct cls_10563dd8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x14];
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint8_t field_0x2c;
  uint8_t _pad_0x2d[0x1];
  uint8_t field_0x2e;
  uint8_t _pad_0x2f[0x1];
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint8_t field_0x5c;
  uint8_t _pad_0x5d[0x1];
  uint8_t field_0x5e;
  uint8_t _pad_0x5f[0x1];
  uint8_t field_0x60;
  uint8_t _pad_0x61[0x1];
  uint8_t field_0x62;
  uint8_t _pad_0x63[0x1];
  uint8_t field_0x64;
  uint8_t _pad_0x65[0x1];
  uint8_t field_0x66;
  uint8_t _pad_0x67[0x1];
  uint8_t field_0x68;
  uint8_t _pad_0x69[0x1];
  uint8_t field_0x6a;
  uint8_t _pad_0x6b[0x1];
  uint8_t field_0x6c;
  uint8_t _pad_0x6d[0x1];
  uint8_t field_0x6e;
  uint8_t _pad_0x6f[0x1];
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint32_t field_0x8c;
  uint32_t field_0x90;
  uint32_t field_0x94;
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint32_t field_0xa0;
  uint32_t field_0xa4;
  uint32_t field_0xa8;
  uint8_t _tail[0x3c];
} cls_10563dd8;

typedef struct cls_10563ff4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_10563ff4;

typedef struct cls_10564150 {
  union { cls_1059e100 base_1059e100; uint32_t field_0x0; };
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x4;
      uint8_t _pad_0x8[0xc];
      uint32_t field_0x14;
    };
  };
  union { cls_1059e490 base_1059e490; uint32_t field_0x18; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x1c; };
  uint32_t field_0x20;
  uint32_t field_0x24;
  union { cls_1059e458 base_1059e458; uint32_t field_0x28; };
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t field_0x34;
  uint8_t field_0x35;
  uint8_t field_0x36;
  uint8_t _pad_0x37[0x1];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t field_0x40;
  uint8_t _pad_0x41[0x3];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint8_t _pad_0x4c[0x10];
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint32_t field_0x8c;
  uint32_t field_0x90;
  uint32_t field_0x94;
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint32_t field_0xa0;
  uint32_t field_0xa4;
  uint32_t field_0xa8;
  uint32_t field_0xac;
  uint16_t field_0xb0;
  uint16_t field_0xb2;
  uint16_t field_0xb4;
  uint16_t field_0xb6;
  uint16_t field_0xb8;
  uint8_t _pad_0xba[0x2];
  uint32_t field_0xbc;
  uint8_t field_0xc0;
  uint8_t field_0xc1;
  uint8_t field_0xc2;
  uint8_t field_0xc3;
  uint8_t field_0xc4;
  uint8_t field_0xc5;
  uint8_t _pad_0xc6[0x2];
  uint32_t field_0xc8;
  uint32_t field_0xcc;
  uint8_t _pad_0xd0[0x5];
  uint8_t field_0xd5;
  uint8_t field_0xd6;
  uint8_t field_0xd7;
  uint8_t field_0xd8;
  uint8_t field_0xd9;
  uint8_t field_0xda;
} cls_10564150;
_Static_assert(offsetof(cls_10564150, base_105a2c1c) == 0x4, "cls_10564150.base_105a2c1c offset");
_Static_assert(offsetof(cls_10564150, base_1059e100) == 0x0, "cls_10564150.base_1059e100 offset");
_Static_assert(offsetof(cls_10564150, base_1059e490) == 0x18, "cls_10564150.base_1059e490 offset");
_Static_assert(offsetof(cls_10564150, base_1059e478) == 0x1c, "cls_10564150.base_1059e478 offset");
_Static_assert(offsetof(cls_10564150, base_1059e458) == 0x28, "cls_10564150.base_1059e458 offset");
_Static_assert(sizeof(cls_10564150) == 0xdc, "cls_10564150 size");

typedef struct cls_105642d8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_105642d8;

typedef struct cls_105643d0 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_0x5[0x3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x1b];
  uint8_t field_0x27;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t field40_0x40;
  uint8_t field41_0x41;
  uint8_t field42_0x42;
  uint8_t field43_0x43;
  uint32_t field44_0x44;
  uint8_t field48_0x48;
  uint8_t field49_0x49;
  uint8_t field50_0x4a;
  uint8_t field51_0x4b;
  uint8_t field52_0x4c;
  uint8_t field53_0x4d;
  uint8_t field54_0x4e;
  uint8_t field55_0x4f;
  uint32_t field56_0x50;
  uint8_t field57_0x54;
  uint8_t _pad_0x55[0x1];
  uint16_t field58_0x56;
  uint16_t field_0x58;
  uint16_t field62_0x5a;
  uint16_t field64_0x5c;
  uint16_t field65_0x5e;
  uint16_t field66_0x60;
  uint16_t field67_0x62;
  uint8_t field68_0x64;
  uint8_t _pad_0x65[0x1];
  uint8_t field69_0x66;
  uint8_t _pad_0x67[0x1];
  uint8_t field70_0x68;
  uint8_t _pad_0x69[0x1];
  uint16_t field71_0x6a;
  uint8_t field72_0x6c;
  uint8_t _pad_0x6d[0x1];
  uint16_t field73_0x6e;
  uint8_t field74_0x70;
  uint8_t _pad_0x71[0x1];
  uint16_t field75_0x72;
  uint8_t field76_0x74;
  uint8_t field77_0x75;
  uint16_t field78_0x76;
  uint8_t field79_0x78;
  uint8_t _pad_0x79[0x1];
  uint16_t field80_0x7a;
  uint8_t field81_0x7c;
  uint8_t _pad_0x7d[0x1];
  uint16_t field82_0x7e;
  uint8_t field83_0x80;
  uint8_t _pad_0x81[0x1];
  uint16_t field84_0x82;
  uint8_t field85_0x84;
  uint8_t field86_0x85;
  uint16_t field87_0x86;
  uint8_t field89_0x88;
  uint8_t field90_0x89;
  uint16_t field91_0x8a;
  uint8_t field93_0x8c;
  uint8_t field94_0x8d;
  uint8_t field95_0x8e;
  uint8_t field96_0x8f;
  uint32_t field97_0x90;
  uint32_t field98_0x94;
  uint32_t field102_0x98;
  uint32_t field106_0x9c;
  uint32_t field110_0xa0;
  uint32_t field114_0xa4;
  uint32_t field115_0xa8;
  uint32_t field116_0xac;
  uint32_t field117_0xb0;
  uint32_t field118_0xb4;
  uint32_t field119_0xb8;
  uint32_t field120_0xbc;
  uint32_t field121_0xc0;
  uint32_t field122_0xc4;
  uint32_t field123_0xc8;
  uint8_t field124_0xcc;
  uint8_t field125_0xcd;
  uint8_t field126_0xce;
  uint8_t field127_0xcf;
  uint8_t field128_0xd0;
  uint8_t field129_0xd1;
  uint8_t field130_0xd2;
  uint8_t field131_0xd3;
  uint8_t field132_0xd4;
  uint8_t field133_0xd5;
  uint8_t field134_0xd6;
  uint8_t field135_0xd7;
  uint8_t field136_0xd8;
  uint8_t field137_0xd9;
  uint8_t field138_0xda;
  uint8_t field139_0xdb;
  uint8_t field140_0xdc;
  uint8_t field141_0xdd;
  uint8_t field142_0xde;
  uint8_t field143_0xdf;
  uint8_t field144_0xe0;
  uint8_t field145_0xe1;
  uint8_t field146_0xe2;
  uint8_t field147_0xe3;
  uint8_t field148_0xe4;
  uint8_t field149_0xe5;
  uint8_t field150_0xe6;
  uint8_t field151_0xe7;
  uint8_t field152_0xe8;
  uint8_t field153_0xe9;
  uint8_t field154_0xea;
  uint8_t field155_0xeb;
  uint8_t field156_0xec;
  uint8_t field157_0xed;
  uint8_t field158_0xee;
  uint8_t field159_0xef;
  uint8_t field160_0xf0;
  uint8_t _pad_0xf1[0xc];
  uint8_t field_0xfd;
  uint8_t _pad_0xfe[0x2];
  uint32_t field176_0x100;
  uint8_t _pad_0x104[0x3];
  uint8_t field_0x107;
  uint32_t field_0x108;
  uint32_t field_0x10c;
  uint16_t field192_0x110;
  uint16_t field193_0x112;
  uint16_t field194_0x114;
  uint16_t field195_0x116;
  uint8_t field196_0x118;
  uint8_t field197_0x119;
  uint16_t field198_0x11a;
  uint32_t field199_0x11c;
  uint32_t field200_0x120;
  uint32_t field201_0x124;
  uint32_t field202_0x128;
  uint32_t field203_0x12c;
  uint16_t field204_0x130;
  uint16_t field205_0x132;
  uint16_t field206_0x134;
  uint16_t field207_0x136;
  uint16_t field208_0x138;
  uint8_t _pad_0x13a[0x2];
} cls_105643d0;
_Static_assert(offsetof(cls_105643d0, base_105b5224) == 0x0, "cls_105643d0.base_105b5224 offset");
_Static_assert(sizeof(cls_105643d0) == 0x13c, "cls_105643d0 size");

typedef struct cls_10564530 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_0x5[0x3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x2c];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t _pad_0x40[0xc];
  uint16_t field_0x4c;
  uint16_t field_0x4e;
  uint32_t field_0x50;
  uint16_t field_0x54;
  uint16_t field_0x56;
  uint16_t field_0x58;
  uint16_t field_0x5a;
  uint16_t field_0x5c;
  uint16_t field_0x5e;
  uint16_t field_0x60;
  uint16_t field_0x62;
  uint16_t field_0x64;
  uint16_t field_0x66;
  uint16_t field_0x68;
  uint16_t field_0x6a;
  uint16_t field_0x6c;
  uint16_t field_0x6e;
  uint16_t field_0x70;
  uint16_t field_0x72;
  uint16_t field_0x74;
  uint16_t field_0x76;
  uint16_t field_0x78;
  uint16_t field_0x7a;
  uint16_t field_0x7c;
  uint16_t field_0x7e;
  uint16_t field_0x80;
  uint16_t field_0x82;
  uint16_t field_0x84;
  uint8_t _pad_0x86[0x2];
  uint8_t _tail[0x68];
} cls_10564530;
_Static_assert(offsetof(cls_10564530, base_105b5224) == 0x0, "cls_10564530.base_105b5224 offset");
_Static_assert(sizeof(cls_10564530) == 0xf0, "cls_10564530 size");

typedef struct cls_1056482c {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_4_field_0x4[3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x4];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t field_0x40;
  uint8_t field_0x41;
  uint8_t field_0x42;
  uint8_t _pad_0x43[0x1];
  uint32_t field_0x44;
  uint8_t _tail[0xa8];
} cls_1056482c;
_Static_assert(offsetof(cls_1056482c, base_105b5224) == 0x0, "cls_1056482c.base_105b5224 offset");
_Static_assert(sizeof(cls_1056482c) == 0xf0, "cls_1056482c size");

typedef struct cls_105649cc {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_4_field_0x4[3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x8];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t field_0x40;
  uint8_t field_0x41;
  uint8_t field_0x42;
  uint8_t field_0x43;
  uint8_t field_0x44;
  uint8_t field_0x45;
  uint16_t field_0x46;
  uint16_t field_0x48;
  uint16_t field_0x4a;
  uint8_t field_0x4c;
  uint8_t field_0x4d;
  uint8_t field_0x4e;
  uint8_t _pad_0x4f[0xb];
  uint16_t field_0x5a;
  uint8_t _pad_0x5c[0x1e];
  uint16_t field_0x7a;
  uint8_t _pad_0x7c[0x6];
  uint16_t field_0x82;
  uint8_t _pad_0x84[0x94];
  uint8_t field_0x118;
  uint8_t field_0x119;
} cls_105649cc;
_Static_assert(offsetof(cls_105649cc, base_105b5224) == 0x0, "cls_105649cc.base_105b5224 offset");
_Static_assert(sizeof(cls_105649cc) == 0x11c, "cls_105649cc size");

typedef struct cls_10564c80 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_4_field_0x4[3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x4];
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint16_t field_0x4c;
  uint16_t field_0x4e;
  uint8_t field_0x50;
  uint8_t _pad_0x51[0xf];
  uint16_t field_0x60;
  uint16_t field_0x62;
  uint8_t field_0x64;
  uint8_t field_0x65;
  uint8_t field_0x66;
  uint8_t field_0x67;
  uint8_t _tail[0xb2];
} cls_10564c80;
_Static_assert(offsetof(cls_10564c80, base_105b5224) == 0x0, "cls_10564c80.base_105b5224 offset");
_Static_assert(sizeof(cls_10564c80) == 0x11c, "cls_10564c80 size");

typedef struct cls_10564e90 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_0x5[0x3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x20];
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x8];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint8_t _tail[0xd6];
} cls_10564e90;
_Static_assert(offsetof(cls_10564e90, base_105b5224) == 0x0, "cls_10564e90.base_105b5224 offset");
_Static_assert(sizeof(cls_10564e90) == 0x11c, "cls_10564e90 size");

typedef struct cls_10565040 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;               /* a flag byte: stock stb / ldub (init_struct_with_subobject_pool, init_timer_object_with_flags) */
  uint8_t _pad_0x5[3];
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x4];
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint8_t field_0x44;
  uint8_t field_0x45;
  uint8_t field_0x46;
  uint8_t _pad_0x47[0x1];
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint32_t field_0x8c;
  uint32_t field_0x90;
  uint32_t field_0x94;
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint32_t field_0xa0;
  uint32_t field_0xa4;
  uint32_t field_0xa8;
  uint32_t field_0xac;
  uint32_t field_0xb0;
  uint32_t field_0xb4;
  uint32_t field_0xb8;
  uint32_t field_0xbc;
  uint32_t field_0xc0;
  uint32_t field_0xc4;
  uint32_t field_0xc8;
  uint32_t field_0xcc;
  uint32_t field_0xd0;
  uint32_t field_0xd4;
  uint32_t field_0xd8;
  uint32_t field_0xdc;
  uint32_t field_0xe0;
  uint32_t field_0xe4;
  uint32_t field_0xe8;
  uint32_t field_0xec;
  uint32_t field_0xf0;
  uint32_t field_0xf4;
  uint32_t field_0xf8;
  uint16_t field_0xfc;              /* stock sth (init_struct_with_subobject_pool) */
  uint16_t field_0xfe;              /* stock sth (init_struct_with_subobject_pool) */
  uint32_t field_0x100;
  uint32_t field_0x104;
  uint32_t field_0x108;
  uint16_t field_0x10c;              /* stock sth (init_struct_with_subobject_pool) */
  uint16_t field_0x10e;              /* stock sth (init_struct_with_subobject_pool) */
  uint16_t field_0x110;
  uint16_t field_0x112;
  uint8_t _pad_0x114[0x2];
  uint16_t field_0x116;
  uint16_t field_0x118;
  uint16_t field_0x11a;
  uint32_t field_0x11c;
  uint32_t field_0x120;
  uint32_t field_0x124;
  uint32_t field_0x128;
  uint32_t field_0x12c;
  uint16_t field_0x130;
  uint16_t field_0x132;
  uint16_t field_0x134;
  uint16_t field_0x136;
  uint16_t field_0x138;
  uint8_t _pad_0x13a[0x2];
} cls_10565040;
_Static_assert(offsetof(cls_10565040, base_105b5224) == 0x0, "cls_10565040.base_105b5224 offset");
_Static_assert(sizeof(cls_10565040) == 0x13c, "cls_10565040 size");

typedef struct cls_10565468 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_0x5[0x3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x8];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t field_0x40;
  uint8_t _pad_0x41[0x3];
  uint8_t _tail[0xf6];
} cls_10565468;
_Static_assert(offsetof(cls_10565468, base_105b5224) == 0x0, "cls_10565468.base_105b5224 offset");
_Static_assert(sizeof(cls_10565468) == 0x13c, "cls_10565468 size");

typedef struct cls_10565770 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_0x5[0x3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x4];
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint8_t field_0x48;
  uint8_t field_0x49;
  uint8_t _pad_0x4a[0x1];
  uint8_t field_0x4b;
  uint8_t field_0x4c;
  uint8_t field_0x4d;
  uint8_t field_0x4e;
  uint8_t _tail[0xeb];
} cls_10565770;
_Static_assert(offsetof(cls_10565770, base_105b5224) == 0x0, "cls_10565770.base_105b5224 offset");
_Static_assert(sizeof(cls_10565770) == 0x13c, "cls_10565770 size");

typedef struct cls_10565d08 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_4_field_0x4[3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x4];
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint8_t field_0x48;
  uint8_t field_0x49;
  uint16_t field_0x4a;
  uint16_t field_0x4c;
  uint8_t field_0x4e;
  uint8_t field_0x4f;
  uint8_t field_0x50;
  uint8_t _pad_0x51[0x3];
  uint8_t _tail[0xe6];
} cls_10565d08;
_Static_assert(offsetof(cls_10565d08, base_105b5224) == 0x0, "cls_10565d08.base_105b5224 offset");
_Static_assert(sizeof(cls_10565d08) == 0x13c, "cls_10565d08 size");

typedef struct cls_10566478 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_4_field_0x4[3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x4];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t _pad_0x40[0x4];
  uint8_t field_0x44;
  uint8_t field_0x45;
  uint16_t field_0x46;
  uint16_t field_0x48;
  uint16_t field_0x4a;
  uint16_t field_0x4c;
  uint8_t _pad_0x4e[0x16];
  uint16_t field_0x64;
  uint8_t field_0x66;
  uint8_t field_0x67;
  uint32_t field_0x68;
  uint8_t _tail[0xce];
} cls_10566478;
_Static_assert(offsetof(cls_10566478, base_105b5224) == 0x0, "cls_10566478.base_105b5224 offset");
_Static_assert(sizeof(cls_10566478) == 0x13c, "cls_10566478 size");

typedef struct cls_10566724 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_4_field_0x4[3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x4];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  union { cls_1059e478 base_1059e478; uint32_t field_0x40; };
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint16_t field_0x50;
  uint16_t field_0x52;
  uint8_t field_0x54;
  uint8_t field_0x55;
  uint8_t field_0x56;
  uint8_t field_0x57;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint8_t _tail[0xda];
} cls_10566724;
_Static_assert(offsetof(cls_10566724, base_105b5224) == 0x0, "cls_10566724.base_105b5224 offset");
_Static_assert(offsetof(cls_10566724, base_1059e478) == 0x40, "cls_10566724.base_1059e478 offset");
_Static_assert(sizeof(cls_10566724) == 0x13c, "cls_10566724 size");

typedef struct cls_1056ac8c {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_0x5[0x3];
  uint32_t field5_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x4];
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint8_t _tail[0xf6];
} cls_1056ac8c;
_Static_assert(offsetof(cls_1056ac8c, base_105b5224) == 0x0, "cls_1056ac8c.base_105b5224 offset");
_Static_assert(sizeof(cls_1056ac8c) == 0x13c, "cls_1056ac8c size");

typedef struct cls_1056b154 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint8_t _tail[0xc0];
} cls_1056b154;

typedef struct cls_10594c54 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0xc];
  uint32_t field_0x18;
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x1c;
      uint8_t _pad_0x20[0xc];
      uint32_t field_0x2c;
    };
  };
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x8];
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint8_t _pad_0x4c[0x4];
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint16_t field_0x5c;
  uint8_t _pad_0x5e[0x2];
  uint32_t field_0x60;
  uint8_t field_0x64;
  uint8_t field_0x65;
  uint8_t _pad_0x66[0x2];
  uint32_t field_0x68;
  uint8_t _tail[0x34];
} cls_10594c54;
_Static_assert(offsetof(cls_10594c54, base_105a2c1c) == 0x1c, "cls_10594c54.base_105a2c1c offset");

typedef struct cls_10594e04 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_10594e04;

typedef struct cls_10594e70 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  union { cls_1059e478 base_1059e478; uint32_t field_0x14; };
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint8_t field_0x28;
  uint8_t field_0x29;
  uint8_t _pad_0x2a[0x6];
  uint32_t field_0x30;
  uint8_t field_0x34;
  uint8_t field_0x35;
  uint8_t field_0x36;
  uint8_t field_0x37;
  uint8_t field_0x38;
  uint8_t field_0x39;
  uint8_t field_0x3a;
} cls_10594e70;
_Static_assert(offsetof(cls_10594e70, base_1059e478) == 0x14, "cls_10594e70.base_1059e478 offset");
_Static_assert(sizeof(cls_10594e70) == 0x3c, "cls_10594e70 size");

typedef struct cls_10594f8c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  union { cls_1059e478 base_1059e478; uint32_t field_0x14; };
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t field_0x24;
  uint8_t field_0x25;
  uint8_t _pad_0x26[0x6];
  uint32_t field_0x2c;
  uint8_t field_0x30;
  uint8_t field_0x31;
  uint8_t field_0x32;
  uint8_t field_0x33;
  uint8_t _pad_0x34[0x1];
  uint8_t field_0x35;
  uint8_t field_0x36;
  uint8_t field_0x37;
  uint8_t _tail[0x3];
} cls_10594f8c;
_Static_assert(offsetof(cls_10594f8c, base_1059e478) == 0x14, "cls_10594f8c.base_1059e478 offset");
_Static_assert(sizeof(cls_10594f8c) == 0x3c, "cls_10594f8c size");

typedef struct cls_105950ac {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x5];
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_105950ac;

typedef struct cls_1059514c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_1059514c;

typedef struct cls_105951ec {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_105951ec;

typedef struct cls_10595294 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595294;

typedef struct cls_10595334 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595334;

typedef struct cls_105953cc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_105953cc;

typedef struct cls_105956e0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_0xe[0x2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_105956e0;

typedef struct cls_10595788 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595788;

typedef struct cls_10595818 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  union { cls_1059e478 base_1059e478; uint32_t field_0x14; };
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x5];
  uint8_t field_0x25;
  uint8_t field_0x26;
  uint8_t field_0x27;
  uint8_t _tail[0x13];
} cls_10595818;
_Static_assert(offsetof(cls_10595818, base_1059e478) == 0x14, "cls_10595818.base_1059e478 offset");
_Static_assert(sizeof(cls_10595818) == 0x3c, "cls_10595818 size");

typedef struct cls_105958e8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t field_0x23;
  uint8_t _tail[0x17];
} cls_105958e8;

typedef struct cls_105959b0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_0xe[0x2];
  uint32_t field_0x10;
  union { cls_1059e478 base_1059e478; uint32_t field_0x14; };
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x6];
  uint8_t field_0x26;
  uint8_t field_0x27;
  uint8_t _tail[0x13];
} cls_105959b0;
_Static_assert(offsetof(cls_105959b0, base_1059e478) == 0x14, "cls_105959b0.base_1059e478 offset");
_Static_assert(sizeof(cls_105959b0) == 0x3c, "cls_105959b0 size");

typedef struct cls_10595a64 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595a64;

typedef struct cls_10595af8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595af8;

typedef struct cls_10595b8c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595b8c;

typedef struct cls_10595c20 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595c20;

typedef struct cls_10595cb4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595cb4;

typedef struct cls_10595d4c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595d4c;

typedef struct cls_10595de0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595de0;

typedef struct cls_10595e74 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595e74;

typedef struct cls_10595f08 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595f08;

typedef struct cls_10595f9c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10595f9c;

typedef struct cls_10596030 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596030;

typedef struct cls_105960c0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_105960c0;

typedef struct cls_10596154 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596154;

typedef struct cls_105961e8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_105961e8;

typedef struct cls_10596278 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596278;

typedef struct cls_1059630c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_1059630c;

typedef struct cls_1059639c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_0xe[0x2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t field_0x23;
  uint16_t field_0x24;
  uint16_t field_0x26;
  uint16_t field_0x28;
  uint16_t field_0x2a;
  uint16_t field_0x2c;
  uint8_t field_0x2e;
  uint8_t _pad_0x2f[0x7];
  uint8_t field_0x36;
  uint8_t _tail[0x4];
} cls_1059639c;

typedef struct cls_10596430 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596430;

typedef struct cls_105964c4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_105964c4;

typedef struct cls_1059656c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t field_0x23;
  uint8_t field_0x24;
  uint8_t _pad_0x25[0x3];
  uint8_t _tail[0x13];
} cls_1059656c;

typedef struct cls_105965fc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_105965fc;

typedef struct cls_10596690 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596690;

typedef struct cls_10596724 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596724;

typedef struct cls_10596808 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_0xe[0x2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t field_0x23;
  uint8_t field_0x24;
  uint8_t field_0x25;
  uint8_t _tail[0x15];
} cls_10596808;

typedef struct cls_105968d4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_105968d4;

typedef struct cls_10596968 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596968;

typedef struct cls_105969f8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_0xe[0x2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_105969f8;

typedef struct cls_10596ac4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596ac4;

typedef struct cls_10596b58 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596b58;

typedef struct cls_10596bf0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596bf0;

typedef struct cls_10596c84 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596c84;

typedef struct cls_10596d20 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596d20;

typedef struct cls_10596dc4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t field_0x24;
  uint8_t field_0x25;
  uint8_t field_0x26;
  uint8_t field_0x27;
  uint8_t _tail[0x13];
} cls_10596dc4;

typedef struct cls_10596e58 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596e58;

typedef struct cls_10596eec {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x18];
} cls_10596eec;

typedef struct cls_10596f7c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint32_t field_0x10;
  union { cls_1059e478 base_1059e478; uint32_t field_0x14; };
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x4];
  uint32_t field_0x28;
  uint8_t _pad_0x2c[0xa];
  uint8_t field_0x36;
  uint8_t field_0x37;
  uint8_t field_0x38;
  uint8_t _pad_0x39[0x2];
  uint8_t field_0x3b;
  uint8_t _pad_0x3c[0x4];
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint8_t field_0x48;
  uint8_t _pad_0x49[0x3];
  uint32_t field_0x4c;
} cls_10596f7c;
_Static_assert(offsetof(cls_10596f7c, base_1059e478) == 0x14, "cls_10596f7c.base_1059e478 offset");
_Static_assert(sizeof(cls_10596f7c) == 0x50, "cls_10596f7c size");

typedef struct cls_10597054 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_10597054;

typedef struct cls_105970e8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_105970e8;

typedef struct cls_1059717c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_1059717c;

typedef struct cls_10597214 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_10597214;

typedef struct cls_105972a8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_105972a8;

typedef struct cls_1059733c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_1059733c;

typedef struct cls_105973d0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_105973d0;

typedef struct cls_10597680 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _pad_0x23[0x1];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _tail[0x20];
} cls_10597680;

typedef struct cls_10597714 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_10597714;

typedef struct cls_105977ac {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_105977ac;

typedef struct cls_10597840 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_10597840;

typedef struct cls_105978d4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_105978d4;

typedef struct cls_1059796c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_1059796c;

typedef struct cls_10597b5c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_10597b5c;

typedef struct cls_10597bf0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_10597bf0;

typedef struct cls_10597c80 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t field_0x23;
  uint8_t field_0x24;
  uint8_t field_0x25;
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x26;
  uint16_t field_0x28;
  uint8_t field_0x2a;
  uint8_t _pad_0x2b[0x7];
  uint8_t field_0x32;
  uint8_t _tail[0x1d];
} cls_10597c80;

typedef struct cls_10597d1c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t field_0x23;
  uint8_t field_0x24;
  uint8_t field_0x25;
  uint16_t field_0x26;
  uint16_t field_0x28;
  uint16_t field_0x2a;
  uint16_t field_0x2c;
  uint8_t field_0x2e;
  uint8_t _pad_0x2f[0x7];
  uint8_t field_0x36;
  uint8_t _tail[0x19];
} cls_10597d1c;

typedef struct cls_10597dcc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t field_0x23;
  uint8_t field_0x24;
  uint8_t field_0x25;
  uint16_t field_0x26;
  uint16_t field_0x28;
  uint8_t field_0x2a;
  uint8_t _pad_0x2b[0x7];
  uint8_t field_0x32;
  uint8_t _tail[0x1d];
} cls_10597dcc;

typedef struct cls_10597e5c {
  union { cls_1059e458 base_1059e458; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint16_t field_0x2c;
  uint8_t _pad_0x2e[0x2];
  uint8_t field_0x30;
  uint8_t _pad_0x31[0x3];
} cls_10597e5c;
_Static_assert(offsetof(cls_10597e5c, base_1059e458) == 0x0, "cls_10597e5c.base_1059e458 offset");
_Static_assert(sizeof(cls_10597e5c) == 0x34, "cls_10597e5c size");

typedef struct cls_105983cc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_0xe[0x2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t field_0x23;
  uint8_t _tail[0x2c];
} cls_105983cc;

typedef struct cls_10598538 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x18];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint8_t _tail[0xbc];
} cls_10598538;

typedef struct cls_105992d4 {
  union { cls_105b5224 base_105b5224; uint32_t field_0x0; };
  uint8_t field_0x4;
  uint8_t _pad_4_field_0x4[3];
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x8];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  union { cls_1059e478 base_1059e478; uint32_t field_0x40; };
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint16_t field_0x50;
  uint16_t field_0x52;
  uint8_t field_0x54;
  uint8_t field_0x55;
  uint8_t field_0x56;
  uint8_t field_0x57;
  union { uint32_t w; struct { uint8_t field_0x58, field_0x59, field_0x5a, field_0x5b; } b; } field_0x58;
  uint32_t field_0x5c;
  uint8_t _pad_0x60[0x59];
  uint8_t field_0xb9;
  uint8_t field_0xba;
  uint8_t field_0xbb;
  union { uint32_t w; struct { uint8_t field_0xbc, field_0xbd, field_0xbe, _pad_be[1]; } b; } field_0xbc;
  uint8_t _tail[0x7a];
} cls_105992d4;
_Static_assert(offsetof(cls_105992d4, base_105b5224) == 0x0, "cls_105992d4.base_105b5224 offset");
_Static_assert(offsetof(cls_105992d4, base_1059e478) == 0x40, "cls_105992d4.base_1059e478 offset");
_Static_assert(sizeof(cls_105992d4) == 0x13c, "cls_105992d4 size");

typedef struct cls_10599780 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x14];
  uint8_t field_0x20;
  uint8_t _pad_20_field_0x20[3];
  uint32_t field_0x24;
  uint8_t _tail[0xc0];
} cls_10599780;

typedef struct cls_105999ec {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_105999ec;

typedef struct cls_10599a88 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_10599a88;

typedef struct cls_10599b14 {
  union { cls_1059e478 base_1059e478; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x24];
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint8_t _pad_0x4c[0x14];
  uint32_t field_0x60;
  uint8_t _tail[0xa];
} cls_10599b14;
_Static_assert(offsetof(cls_10599b14, base_1059e478) == 0x0, "cls_10599b14.base_1059e478 offset");
_Static_assert(sizeof(cls_10599b14) == 0x70, "cls_10599b14 size");

typedef struct cls_10599b9c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_10599b9c;

typedef struct cls_10599c24 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x8];
  uint8_t field_0x14;
  uint8_t _pad_14_field_0x14[3];
  uint8_t _tail[0x6e5];
} cls_10599c24;

typedef struct cls_1059a294 {
  union { cls_1059e478 base_1059e478; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x8];
  uint32_t field_0x14;
} cls_1059a294;
_Static_assert(offsetof(cls_1059a294, base_1059e478) == 0x0, "cls_1059a294.base_1059e478 offset");
_Static_assert(sizeof(cls_1059a294) == 0x18, "cls_1059a294 size");

typedef struct cls_1059be70 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x4];
  uint32_t field_0x10;
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint8_t field_0x16;
  uint8_t field_0x17;
  uint8_t field_0x18;
  uint8_t field_0x19;
  uint8_t field_0x1a;
  uint8_t field_0x1b;
  uint8_t field_0x1c;
  uint8_t field_0x1d;
  uint8_t field_0x1e;
  uint8_t field_0x1f;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _pad_0x23[0x1];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x8];
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint8_t _pad_0x78[0x4];
  uint8_t field_0x7c;
  uint8_t field_0x7d;
  uint16_t field_0x7e;
  uint16_t field_0x80;
  uint16_t field_0x82;
  uint16_t field_0x84;
  uint16_t field_0x86;
  uint16_t field_0x88;
  uint16_t field_0x8a;
  uint16_t field_0x8c;
  uint16_t field_0x8e;
  uint16_t field_0x90;
  uint16_t field_0x92;
  uint16_t field_0x94;
  uint16_t field_0x96;
  uint16_t field_0x98;
  uint16_t field_0x9a;
  uint16_t field_0x9c;
  uint8_t field_0x9e;
  uint8_t field_0x9f;
  uint32_t field_0xa0;
  uint32_t field_0xa4;
  uint16_t field_0xa8;
  uint16_t field_0xaa;
  uint32_t field_0xac;
  uint32_t field_0xb0;
  uint32_t field_0xb4;
  uint32_t field_0xb8;
  uint8_t field_0xbc;
  uint8_t field_0xbd;
  uint8_t field_0xbe;
  uint8_t field_0xbf;
  uint8_t field_0xc0;
  uint8_t field_0xc1;
  uint8_t field_0xc2;
  uint8_t field_0xc3;
  uint8_t field_0xc4;
  uint8_t field_0xc5;
  uint8_t field_0xc6;
  uint8_t field_0xc7;
  uint16_t field_0xc8;
  uint16_t field_0xca;
  uint16_t field_0xcc;
  uint8_t field_0xce;
  uint8_t _pad_0xcf[0x1];
  uint32_t field_0xd0;
  uint32_t field_0xd4;
  uint32_t field_0xd8;
  uint32_t field_0xdc;
} cls_1059be70;
_Static_assert(offsetof(cls_1059be70, base_1059e2b8) == 0, "cls_1059be70.base_1059e2b8 offset");

typedef struct cls_1059c10c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x10];
  uint32_t field_0x18;
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x1c;
      uint8_t _pad_0x20[0xc];
      uint32_t field_0x2c;
    };
  };
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x8];
  union { cls_1059e478 base_1059e478; uint32_t field_0x40; };
  uint32_t field_0x44;
  uint8_t _pad_0x48[0x4];
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint8_t _pad_0x58[0x4];
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint8_t _pad_0x64[0x8];
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint8_t _pad_0x74[0x4];
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint8_t _pad_0x80[0x4];
  uint32_t field_0x84;
  uint8_t _pad_0x88[0x8];
  uint8_t field_0x90;
  uint8_t field_0x91;
  uint8_t field_0x92;
  uint8_t field_0x93;
  uint8_t field_0x94;
  uint8_t _pad_0x95[0x7];
  uint32_t field_0x9c;
  uint8_t _pad_0xa0[0x9e];
  uint8_t field_0x13e;
  uint8_t _pad_0x13f[0x9f];
  uint8_t field_0x1de;
  uint8_t _pad_0x1df[0xa1];
  uint32_t field_0x280;
  uint8_t _pad_0x284[0x9c];
  uint32_t field_0x320;
  uint8_t _pad_0x324[0x9e];
  uint8_t field_0x3c2;
  uint8_t _pad_0x3c3[0x9f];
  uint8_t field_0x462;
  uint8_t _pad_0x463[0xa1];
  uint32_t field_0x504;
  uint8_t _pad_0x508[0x34];
  uint8_t field_0x53c;
  uint8_t _pad_0x53d[0x3];
  uint8_t _pad_0x540[0x4];
  uint8_t field_0x544;
  uint8_t _pad_0x545[0x7];
  uint32_t field_0x54c;
  uint32_t field_0x550;
  uint8_t field_0x554;
  uint8_t field_0x555;
  uint8_t field_0x556;
  uint8_t field_0x557;
  uint32_t field_0x558;
  uint32_t field_0x55c;
  uint32_t field_0x560;
  uint8_t field_0x564;
  uint8_t field_0x565;
  uint8_t field_0x566;
  uint8_t _pad_0x567[0x1];
  uint8_t field_0x568;
  uint8_t field_0x569;
  uint8_t field_0x56a;
  uint8_t _pad_0x56b[0x5];
  uint32_t field_0x570;
  uint32_t field_0x574;
  uint32_t field_0x578;
  uint8_t field_0x57c;
  uint8_t field_0x57d;
  uint8_t _pad_0x57e[0x2];
  uint32_t field_0x580;
  uint8_t _pad_0x584[0x4];
  uint32_t field_0x588;
  uint8_t _pad_0x58c[0x4];
  uint32_t field_0x590;
  uint8_t _pad_0x594[0x4];
  uint32_t field_0x598;
  uint8_t _pad_0x59c[0x4];
  uint32_t field_0x5a0;
  uint32_t field_0x5a4;
  uint32_t field_0x5a8;
  uint32_t field_0x5ac;
  uint8_t _pad_0x5b0[0x1c];
  uint32_t field_0x5cc;
  uint8_t _pad_0x5d0[0x116];
  uint8_t field_0x6e6;
  uint8_t _pad_0x6e7[0x141];
  uint32_t field_0x828;
  uint8_t _pad_0x82c[0x13e];
  uint8_t field_0x96a;
  uint8_t _pad_0x96b[0x141];
  uint32_t field_0xaac;
  uint8_t _pad_0xab0[0x13e];
  uint8_t field_0xbee;
  uint8_t _pad_0xbef[0x141];
  uint32_t field_0xd30;
  uint8_t _pad_0xd34[0x13e];
  uint8_t field_0xe72;
  uint8_t _pad_0xe73[0x141];
  uint32_t field_0xfb4;
} cls_1059c10c;
_Static_assert(offsetof(cls_1059c10c, base_105a2c1c) == 0x1c, "cls_1059c10c.base_105a2c1c offset");
_Static_assert(offsetof(cls_1059c10c, base_1059e478) == 0x40, "cls_1059c10c.base_1059e478 offset");
_Static_assert(sizeof(cls_1059c10c) == 0xfb8, "cls_1059c10c size");

typedef struct cls_1059cbf0 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x4; };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x4];
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x10;
      uint8_t _pad_0x14[0xc];
      uint32_t field_0x20;
    };
  };
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x4];
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x8];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t _pad_0x40[0x4];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint8_t _pad_0x58[0x24];
  uint32_t field_0x7c;
  uint8_t _pad_0x80[0x4];
  uint32_t field_0x84;
  uint8_t _pad_0x88[0x8];
  uint32_t field72_0x90;
  uint32_t field76_0x94;
  uint8_t field77_0x98;
  uint8_t _pad_0x99[0x3];
  uint32_t field81_0x9c;
  uint8_t field82_0xa0;
  uint8_t field83_0xa1;
  uint8_t field84_0xa2;
  uint8_t field85_0xa3;
  uint8_t field86_0xa4;
  uint8_t field87_0xa5;
  uint8_t field88_0xa6;
  uint8_t field89_0xa7;
  uint8_t field90_0xa8;
  uint8_t field91_0xa9;
  uint8_t field92_0xaa;
  uint8_t field93_0xab;
  uint16_t field94_0xac;
  uint16_t field95_0xae;
  uint16_t field96_0xb0;
  uint16_t field97_0xb2;
  uint16_t field98_0xb4;
  uint8_t _pad_0xb6[0x2];
  uint32_t field101_0xb8;
  uint8_t _pad_0xbc[0x4];
  uint8_t field106_0xc0;
  uint8_t _pad_0xc1[0x3];
  uint32_t field110_0xc4;
  uint8_t _pad_0xc8[0x4];
  uint32_t field115_0xcc;
  uint8_t _pad_0xd0[0x4];
  uint32_t field120_0xd4;
  uint32_t field121_0xd8;
  uint32_t field122_0xdc;
  uint32_t field123_0xe0;
  uint32_t field124_0xe4;
  uint32_t field125_0xe8;
  uint32_t field126_0xec;
  uint32_t field130_0xf0;
  uint32_t field131_0xf4;
} cls_1059cbf0;
_Static_assert(offsetof(cls_1059cbf0, base_105a2c1c) == 0x10, "cls_1059cbf0.base_105a2c1c offset");
_Static_assert(offsetof(cls_1059cbf0, base_1059e4e0) == 0x0, "cls_1059cbf0.base_1059e4e0 offset");
_Static_assert(offsetof(cls_1059cbf0, base_1059e458) == 0x4, "cls_1059cbf0.base_1059e458 offset");
_Static_assert(sizeof(cls_1059cbf0) == 0xf8, "cls_1059cbf0 size");

typedef struct cls_1059d1d8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x14];
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x4];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t _pad_0x40[0x4];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint8_t _pad_0x60[0x8];
  uint32_t field_0x68;
  uint8_t _pad_0x6c[0x8];
  uint32_t field_0x74;
  uint8_t field_0x78;
  uint8_t _pad_0x79[0x3];
  uint32_t field_0x7c;
  uint8_t _pad_0x80[0xc];
  uint8_t field_0x8c;
  uint8_t field_0x8d;
  uint8_t field_0x8e;
  uint8_t _pad_0x8f[0x1];
  uint32_t field_0x90;
  uint32_t field_0x94;
  uint8_t field_0x98;
  uint8_t _pad_0x99[0x3];
  uint32_t field_0x9c;
  uint8_t field_0xa0;
  uint8_t field_0xa1;
  uint8_t field_0xa2;
  uint8_t field_0xa3;
  uint8_t field_0xa4;
  uint8_t field_0xa5;
  uint8_t field_0xa6;
  uint8_t field_0xa7;
  uint8_t field_0xa8;
  uint8_t field_0xa9;
  uint8_t field_0xaa;
  uint8_t field_0xab;
  uint16_t field_0xac;
  uint16_t field_0xae;
  uint16_t field_0xb0;
  uint16_t field_0xb2;
  uint8_t _pad_0xb4[0x4];
  uint32_t field_0xb8;
  uint32_t field_0xbc;
  uint8_t field_0xc0;
  uint8_t _pad_0xc1[0x3];
  uint32_t field_0xc4;
  uint8_t _pad_0xc8[0x4];
  uint32_t field_0xcc;
  uint8_t _pad_0xd0[0x4];
  uint32_t field_0xd4;
  uint32_t field_0xd8;
  uint32_t field_0xdc;
  uint32_t field_0xe0;
  uint32_t field_0xe4;
  uint32_t field_0xe8;
  uint32_t field_0xec;
  uint32_t field_0xf0;
  uint32_t field_0xf4;
} cls_1059d1d8;

typedef struct cls_1059d568 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
} cls_1059d568;

typedef struct cls_1059d9d0 {
  uint32_t field_0x0;
  uint16_t field_0x4;
  uint16_t field_0x6;
  uint16_t field_0x8;
  uint16_t field_0xa;
  uint32_t field_0xc;
  uint8_t field_0x10;
  uint8_t field_0x11;
  uint8_t field_0x12;
  uint8_t field_0x13;
  uint32_t field_0x14;
  uint16_t field_0x18;
  uint16_t field_0x1a;
  uint16_t field_0x1c;
  uint16_t field_0x1e;
  uint16_t field_0x20;
  uint16_t field_0x22;
  uint16_t field_0x24;
  uint16_t field_0x26;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t field_0x30;
  uint8_t _pad_0x31[0x1];
  uint16_t field_0x32;
  uint16_t field_0x34;
  uint16_t field_0x36;
  uint16_t field_0x38;
  uint16_t field_0x3a;
  uint16_t field_0x3c;
  uint8_t _pad_0x3e[0x2];
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint8_t field_0x70;
  uint8_t field_0x71;
  uint16_t field_0x72;
  uint16_t field_0x74;
  uint8_t field_0x76;
  uint8_t _pad_0x77[0x1];
  uint16_t field_0x78;
  uint16_t field_0x7a;
  uint16_t field_0x7c;
  uint16_t field_0x7e;
  uint16_t field_0x80;
  uint16_t field_0x82;
  uint16_t field_0x84;
  uint16_t field_0x86;
  uint16_t field_0x88;
  uint16_t field_0x8a;
  uint16_t field_0x8c;
  uint16_t field_0x8e;
  uint16_t field_0x90;
  uint16_t field_0x92;
  uint16_t field_0x94;
  uint16_t field_0x96;
  uint16_t field_0x98;
  uint16_t field_0x9a;
  uint16_t field_0x9c;
  uint16_t field_0x9e;
  uint16_t field_0xa0;
  uint16_t field_0xa2;
  uint16_t field_0xa4;
  uint16_t field_0xa6;
  uint16_t field_0xa8;
  uint16_t field_0xaa;
  uint8_t field_0xac;
  uint8_t _pad_0xad[0x1];
  uint16_t field_0xae;
  uint16_t field_0xb0;
  uint16_t field_0xb2;
  uint16_t field_0xb4;
  uint16_t field_0xb6;
  uint16_t field_0xb8;
  uint8_t field_0xba;
  uint8_t _pad_0xbb[0x1];
  uint16_t field_0xbc;
  uint16_t field_0xbe;
} cls_1059d9d0;

typedef struct cls_1059dc64 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint8_t field_0x16;
  uint8_t _tail[0x39];
} cls_1059dc64;

typedef struct cls_1059dd24 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t _pad_0x21[0x3];
  uint32_t field_0x24;
  uint8_t field_0x28;
  uint8_t field_0x29;
  uint8_t field_0x2a;
  uint8_t _tail[0x25];
} cls_1059dd24;

typedef struct cls_1059ddb0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t field_0x34;
  uint8_t field_0x35;
  uint8_t _tail[0x1a];
} cls_1059ddb0;

typedef struct cls_1059de3c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_1059de3c;

typedef struct cls_1059dec8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_1059dec8;

typedef struct cls_1059df50 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0xc];
      uint32_t field_0x18;
    };
  };
  uint8_t _pad_0x1c[0x8];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
} cls_1059df50;
_Static_assert(offsetof(cls_1059df50, base_105a2c1c) == 0x8, "cls_1059df50.base_105a2c1c offset");
_Static_assert(offsetof(cls_1059df50, base_1059e4e0) == 0x0, "cls_1059df50.base_1059e4e0 offset");
_Static_assert(offsetof(cls_1059df50, base_1059e478) == 0x4, "cls_1059df50.base_1059e478 offset");
_Static_assert(sizeof(cls_1059df50) == 0x30, "cls_1059df50 size");

typedef struct cls_1059e05c {
  uint32_t field_0x0;
} cls_1059e05c;

typedef struct cls_1059e078 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_c_field_0xc[2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t field_0x22;
  uint8_t _tail[0x2d];
} cls_1059e078;


typedef struct cls_1059e128 {
  union { cls_1059e100 base_1059e100; uint32_t field_0x0; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x4; };
  uint8_t _pad_0x8[0x10];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0xc];
  uint32_t field_0x2c;
  union { cls_1059e490 base_1059e490; uint32_t field_0x30; };
  union { cls_105b5224 base_105b5224; uint32_t field_0x34; };
  uint8_t _pad_0x38[0x8];
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint8_t _pad_0x4c[0x4];
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint16_t field_0x5c;
  uint8_t _pad_0x5e[0x2];
  uint32_t field_0x60;
  uint8_t field46_0x64;
  uint8_t field_0x65;
  uint8_t _pad_0x66[0x2];
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint8_t _pad_0x78[0x24];
  uint8_t field_0x9c;
  uint8_t _pad_0x9d[0x3];
  uint32_t field72_0xa0;
  uint32_t field73_0xa4;
  uint32_t field74_0xa8;
  uint8_t _tail[0xf0c];
} cls_1059e128;
_Static_assert(offsetof(cls_1059e128, base_1059e100) == 0x0, "cls_1059e128.base_1059e100 offset");
_Static_assert(offsetof(cls_1059e128, base_1059e458) == 0x4, "cls_1059e128.base_1059e458 offset");
_Static_assert(offsetof(cls_1059e128, base_1059e490) == 0x30, "cls_1059e128.base_1059e490 offset");
_Static_assert(offsetof(cls_1059e128, base_105b5224) == 0x34, "cls_1059e128.base_105b5224 offset");
_Static_assert(sizeof(cls_1059e128) == 0xfb8, "cls_1059e128 size");


typedef struct cls_1059e298 {
  uint8_t _pad_0x0[0x8];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint8_t field_0x18;
  uint8_t _pad_0x19[0x3];
  uint32_t field_0x1c;
} cls_1059e298;

typedef struct cls_1059e2a8 {
  uint8_t _pad_0x0[0x8];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t field_0x10;
  uint8_t _pad_0x11[0x3];
  uint32_t field_0x14;
} cls_1059e2a8;


typedef struct cls_1059e2e0 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x4];
  uint32_t field3_0x10;
  uint32_t field4_0x14;
  uint8_t field5_0x18;
  uint8_t _pad_0x19[0x1];
  uint8_t field6_0x1a;
  uint8_t _pad_0x1b[0x1];
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t field_0x24;
  uint8_t field_0x25;
  uint8_t field_0x26;
  uint8_t field_0x27;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field27_0x30;
  uint8_t field_0x34;
  uint8_t field_0x35;
  uint8_t _pad_0x36[0x2];
  uint32_t field_0x38;
  uint8_t field_0x3c;
  uint8_t _pad_0x3d[0x1];
  uint8_t field_0x3e;
  uint8_t _pad_0x3f[0x1];
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field52_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint8_t _pad_0x60[0x8];
  uint32_t field77_0x68;
  uint32_t field78_0x6c;
  uint32_t field_0x70;
  uint32_t field85_0x74;
  uint32_t field86_0x78;
  uint8_t _pad_0x7c[0x4];
  uint32_t field87_0x80;
} cls_1059e2e0;

typedef struct cls_1059e330 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x100];
  uint32_t field255_0x10c;
} cls_1059e330;

typedef struct cls_1059e380 {
  uint32_t field_0x0;
  uint32_t field1_0x4;
  uint32_t field2_0x8;
  uint32_t field3_0xc;
  uint32_t field4_0x10;
  uint32_t field5_0x14;
  uint32_t field6_0x18;
  uint32_t field7_0x1c;
  uint32_t field8_0x20;
  uint32_t field9_0x24;
  uint32_t field10_0x28;
  uint32_t field11_0x2c;
  uint32_t field12_0x30;
  uint32_t field13_0x34;
  uint32_t field14_0x38;
  uint32_t field15_0x3c;
  uint32_t field16_0x40;
  uint32_t field20_0x44;
  uint32_t field21_0x48;
  uint32_t field22_0x4c;
  uint32_t field23_0x50;
  uint32_t field24_0x54;
  uint32_t field25_0x58;
  uint32_t field26_0x5c;
  uint32_t field27_0x60;
  uint32_t field28_0x64;
  uint32_t field29_0x68;
  uint32_t field30_0x6c;
  uint32_t field31_0x70;
  uint32_t field32_0x74;
  uint32_t field33_0x78;
  uint32_t field34_0x7c;
  uint32_t field35_0x80;
  uint32_t field36_0x84;
  uint32_t field37_0x88;
  uint32_t field38_0x8c;
  uint32_t field39_0x90;
  uint32_t field40_0x94;
  uint32_t field41_0x98;
  uint8_t _pad_0x9c[0x144];
  uint32_t field366_0x1e0;
  uint8_t _pad_0x1e4[0x4];
  uint32_t field371_0x1e8;
  uint8_t _pad_0x1ec[0x4];
  uint32_t field376_0x1f0;
  uint8_t _pad_0x1f4[0x4];
  uint32_t field381_0x1f8;
  uint8_t _pad_0x1fc[0x4];
  uint32_t field_0x200;
  uint8_t _pad_0x204[0x4];
  uint32_t field394_0x208;
  uint8_t _pad_0x20c[0x4];
  uint32_t field399_0x210;
  uint8_t _pad_0x214[0x4];
  uint32_t field404_0x218;
  uint8_t _pad_0x21c[0x4];
  uint32_t field409_0x220;
  uint8_t _pad_0x224[0x4];
  uint8_t field414_0x228;
  uint8_t field415_0x229;
  uint8_t field416_0x22a;
  uint8_t field417_0x22b;
  uint8_t field418_0x22c;
  uint8_t field419_0x22d;
  uint8_t field420_0x22e;
  uint8_t field421_0x22f;
  uint8_t field422_0x230;
  uint8_t field423_0x231;
  uint8_t field424_0x232;
  uint8_t field425_0x233;
  uint8_t field426_0x234;
  uint8_t field427_0x235;
  uint8_t field428_0x236;
  uint8_t field429_0x237;
  uint8_t field430_0x238;
  uint8_t field431_0x239;
  uint8_t field432_0x23a;
  uint8_t field433_0x23b;
  uint8_t field434_0x23c;
  uint8_t field435_0x23d;
  uint8_t field436_0x23e;
  uint8_t field437_0x23f;
  uint8_t field438_0x240;
  uint8_t field439_0x241;
  uint8_t field440_0x242;
  uint8_t field441_0x243;
  uint8_t field442_0x244;
  uint8_t field443_0x245;
  uint8_t field444_0x246;
  uint8_t field445_0x247;
} cls_1059e380;

typedef struct cls_1059e3b0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x4];
  uint32_t field_0x10;
} cls_1059e3b0;

typedef struct cls_1059e3e0 {
  uint32_t field_0x0;
  uint32_t field1_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x70];
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint32_t field_0x8c;
} cls_1059e3e0;


typedef struct cls_1059e430 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_1059e430;





typedef struct cls_1059e4d0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint8_t field_0x28;
  uint8_t field_0x29;
  uint8_t field_0x2a;
  uint8_t field_0x2b;
  uint8_t field_0x2c;
  uint8_t field_0x2d;
  uint8_t field_0x2e;
  uint8_t field_0x2f;
  uint8_t field_0x30;
  uint8_t _pad_0x31[0x3];
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint32_t field_0x8c;
  uint32_t field_0x90;
  uint32_t field_0x94;
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint32_t field_0xa0;
  uint32_t field_0xa4;
  uint32_t field_0xa8;
  uint32_t field_0xac;
  uint32_t field_0xb0;
  uint32_t field_0xb4;
  uint32_t field_0xb8;
  uint32_t field_0xbc;
  uint32_t field_0xc0;
  uint32_t field_0xc4;
  uint32_t field_0xc8;
  uint32_t field_0xcc;
  uint32_t field_0xd0;
  uint32_t field_0xd4;
  uint32_t field_0xd8;
  uint32_t field_0xdc;
  uint32_t field_0xe0;
  uint32_t field_0xe4;
  uint32_t field_0xe8;
  uint32_t field_0xec;
  uint32_t field_0xf0;
  uint32_t field_0xf4;
  uint32_t field_0xf8;
  uint16_t field_0xfc;
  uint16_t field_0xfe;
  uint16_t field_0x100;
  uint8_t _pad_0x102[0x2];
  uint32_t field_0x104;
  uint16_t field_0x108;
  uint16_t field_0x10a;
  uint16_t field_0x10c;
  uint16_t field_0x10e;
  uint32_t field_0x110;
  uint16_t field_0x114;
  uint16_t field_0x116;
  uint16_t field_0x118;
  uint16_t field_0x11a;
  uint16_t field_0x11c;
  uint16_t field_0x11e;
  uint16_t field_0x120;
  uint16_t field_0x122;
  uint16_t field_0x124;
  uint16_t field_0x126;
  uint16_t field_0x128;
  uint16_t field_0x12a;
  uint32_t field_0x12c;
  uint32_t field_0x130;
  uint32_t field_0x134;
  uint32_t field_0x138;
  uint32_t field_0x13c;
  uint32_t field_0x140;
  uint32_t field_0x144;
  uint32_t field_0x148;
  uint8_t _pad_0x14c[0x4c0];
  uint32_t field_0x60c;
  uint32_t field_0x610;
  uint32_t field_0x614;
  uint8_t _pad_0x618[0x60];
  uint16_t field_0x678;
  uint16_t field_0x67a;
  uint32_t field_0x67c;
  uint8_t _pad_0x680[0x6];
  uint8_t field_0x686;
  uint8_t _pad_0x687[0x9];
  uint16_t field_0x690;
  uint16_t field_0x692;
  uint8_t field_0x694;
  uint8_t field_0x695;
  uint8_t _pad_0x696[0x2];
  uint32_t field_0x698;
  uint32_t field_0x69c;
  uint32_t field_0x6a0;
  uint8_t field_0x6a4;
  uint8_t field_0x6a5;
  uint16_t field_0x6a6;
  uint16_t field_0x6a8;
  uint16_t field_0x6aa;
  uint16_t field_0x6ac;
  uint8_t _pad_0x6ae[0x2];
  uint32_t field_0x6b0;
  uint32_t field_0x6b4;
  uint8_t field_0x6b8;
  uint8_t field_0x6b9;
  uint8_t _pad_0x6ba[0x2];
  uint32_t field_0x6bc;
  uint32_t field_0x6c0;
  uint32_t field_0x6c4;
  uint32_t field_0x6c8;
  uint32_t field_0x6cc;
  uint32_t field_0x6d0;
  uint32_t field_0x6d4;
  uint32_t field_0x6d8;
  uint16_t field_0x6dc;
  uint16_t field_0x6de;
  uint16_t field_0x6e0;
  uint16_t field_0x6e2;
  uint16_t field_0x6e4;
  uint8_t _pad_0x6e6[0x2];
  uint32_t field_0x6e8;
  uint32_t field_0x6ec;
  uint32_t field_0x6f0;
  uint32_t field_0x6f4;
  uint16_t field_0x6f8;
  uint16_t field_0x6fa;
  uint16_t field_0x6fc;
  uint16_t field_0x6fe;
  uint16_t field_0x700;
  uint8_t _pad_0x702[0x2];
  uint32_t field_0x704;
  uint32_t field_0x708;
  uint32_t field_0x70c;
  uint32_t field_0x710;
  uint16_t field_0x714;
  uint16_t field_0x716;
  uint16_t field_0x718;
  uint16_t field_0x71a;
  uint16_t field_0x71c;
  uint8_t _pad_0x71e[0x2];
  uint32_t field_0x720;
  uint32_t field_0x724;
  uint32_t field_0x728;
  uint32_t field_0x72c;
  uint16_t field_0x730;
  uint16_t field_0x732;
  uint16_t field_0x734;
  uint16_t field_0x736;
  uint16_t field_0x738;
  uint8_t _pad_0x73a[0x2];
  uint32_t field_0x73c;
  uint32_t field_0x740;
  uint32_t field_0x744;
  uint32_t field_0x748;
  uint16_t field_0x74c;
  uint16_t field_0x74e;
  uint16_t field_0x750;
  uint16_t field_0x752;
  uint16_t field_0x754;
  uint8_t _pad_0x756[0x2];
  uint32_t field_0x758;
  uint32_t field_0x75c;
  uint32_t field_0x760;
  uint32_t field_0x764;
  uint16_t field_0x768;
  uint16_t field_0x76a;
  uint16_t field_0x76c;
  uint16_t field_0x76e;
  uint16_t field_0x770;
  uint8_t _pad_0x772[0x2];
  uint32_t field_0x774;
  uint32_t field_0x778;
  uint32_t field_0x77c;
  uint32_t field_0x780;
  uint32_t field_0x784;
  uint16_t field_0x788;
  uint8_t _pad_0x78a[0x2];
  uint32_t field_0x78c;
  uint32_t field_0x790;
  uint32_t field_0x794;
  uint32_t field_0x798;
  uint32_t field_0x79c;
  uint32_t field_0x7a0;
  uint16_t field_0x7a4;
  uint8_t _pad_0x7a6[0x2];
  uint32_t field_0x7a8;
  uint32_t field_0x7ac;
  uint32_t field_0x7b0;
  uint32_t field_0x7b4;
  uint32_t field_0x7b8;
  uint32_t field_0x7bc;
  uint16_t field_0x7c0;
  uint8_t _pad_0x7c2[0x2];
  uint32_t field_0x7c4;
  uint32_t field_0x7c8;
  uint32_t field_0x7cc;
  uint32_t field_0x7d0;
  uint32_t field_0x7d4;
  uint32_t field_0x7d8;
  uint16_t field_0x7dc;
  uint8_t _pad_0x7de[0x2];
  uint32_t field_0x7e0;
  uint32_t field_0x7e4;
  uint32_t field_0x7e8;
  uint32_t field_0x7ec;
  uint32_t field_0x7f0;
  uint32_t field_0x7f4;
  uint32_t field_0x7f8;
  uint32_t field_0x7fc;
  uint32_t field_0x800;
  uint32_t field_0x804;
  uint32_t field_0x808;
  uint32_t field_0x80c;
  uint32_t field_0x810;
  uint32_t field_0x814;
  uint32_t field_0x818;
  uint32_t field_0x81c;
  uint32_t field_0x820;
  uint32_t field_0x824;
  uint32_t field_0x828;
  uint32_t field_0x82c;
  uint32_t field_0x830;
  uint32_t field_0x834;
  uint32_t field_0x838;
  uint32_t field_0x83c;
  uint16_t field_0x840;
  uint16_t field_0x842;
  uint16_t field_0x844;
  uint16_t field_0x846;
  uint16_t field_0x848;
  uint16_t field_0x84a;
  uint16_t field_0x84c;
  uint16_t field_0x84e;
  uint16_t field_0x850;
  uint16_t field_0x852;
  uint32_t field_0x854;
  uint32_t field_0x858;
  uint32_t field_0x85c;
  uint32_t field_0x860;
  uint32_t field_0x864;
  uint32_t field_0x868;
  uint32_t field_0x86c;
  uint32_t field_0x870;
  uint32_t field_0x874;
  uint32_t field_0x878;
  uint32_t field_0x87c;
  uint32_t field_0x880;
  uint8_t _pad_0x884[0x40];
  uint8_t field_0x8c4;
  uint8_t field_0x8c5;
  uint8_t _pad_0x8c6[0x2];
  uint32_t field_0x8c8;
  uint16_t field_0x8cc;
  uint16_t field_0x8ce;
  uint16_t field_0x8d0;
  uint16_t field_0x8d2;
  uint32_t field_0x8d4;
} cls_1059e4d0;


typedef struct cls_1059e508 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059e508;
_Static_assert(offsetof(cls_1059e508, base_105ab830) == 0x0, "cls_1059e508.base_105ab830 offset");
_Static_assert(sizeof(cls_1059e508) == 0x4, "cls_1059e508 size");

typedef struct cls_1059e5b8 {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x8; };
  uint8_t _pad_0xc[0x10];
} cls_1059e5b8;
_Static_assert(offsetof(cls_1059e5b8, base_1059e87c) == 0x0, "cls_1059e5b8.base_1059e87c offset");
_Static_assert(offsetof(cls_1059e5b8, base_1059e478) == 0x8, "cls_1059e5b8.base_1059e478 offset");
_Static_assert(sizeof(cls_1059e5b8) == 0x1c, "cls_1059e5b8 size");

typedef struct cls_1059e680 {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x4];
  uint32_t field_0x14;
  uint8_t _tail[0x4];
} cls_1059e680;
_Static_assert(offsetof(cls_1059e680, base_1059e87c) == 0x0, "cls_1059e680.base_1059e87c offset");
_Static_assert(sizeof(cls_1059e680) == 0x1c, "cls_1059e680 size");

typedef struct cls_1059e728 {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _tail[0x8];
} cls_1059e728;
_Static_assert(offsetof(cls_1059e728, base_1059e87c) == 0x0, "cls_1059e728.base_1059e87c offset");
_Static_assert(sizeof(cls_1059e728) == 0x1c, "cls_1059e728 size");

typedef struct cls_1059e7c8 {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _tail[0x8];
} cls_1059e7c8;
_Static_assert(offsetof(cls_1059e7c8, base_1059e87c) == 0x0, "cls_1059e7c8.base_1059e87c offset");
_Static_assert(sizeof(cls_1059e7c8) == 0x1c, "cls_1059e7c8 size");


typedef struct cls_1059e9b4 {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x8; };
  uint8_t _pad_0xc[0x24];
} cls_1059e9b4;
_Static_assert(offsetof(cls_1059e9b4, base_1059e87c) == 0x0, "cls_1059e9b4.base_1059e87c offset");
_Static_assert(offsetof(cls_1059e9b4, base_1059e478) == 0x8, "cls_1059e9b4.base_1059e478 offset");
_Static_assert(sizeof(cls_1059e9b4) == 0x30, "cls_1059e9b4 size");

typedef struct cls_1059ebd0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _tail[0x8];
} cls_1059ebd0;

typedef struct cls_1059ec78 {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x8; };
  uint8_t _pad_0xc[0x2c];
} cls_1059ec78;
_Static_assert(offsetof(cls_1059ec78, base_1059e87c) == 0x0, "cls_1059ec78.base_1059e87c offset");
_Static_assert(offsetof(cls_1059ec78, base_1059e478) == 0x8, "cls_1059ec78.base_1059e478 offset");
_Static_assert(sizeof(cls_1059ec78) == 0x38, "cls_1059ec78 size");

typedef struct cls_1059ed0c {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  uint8_t _pad_0x8[0x30];
} cls_1059ed0c;
_Static_assert(offsetof(cls_1059ed0c, base_1059e87c) == 0x0, "cls_1059ed0c.base_1059e87c offset");
_Static_assert(sizeof(cls_1059ed0c) == 0x38, "cls_1059ed0c size");

typedef struct cls_1059ed94 {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  uint8_t _pad_0x8[0x30];
} cls_1059ed94;
_Static_assert(offsetof(cls_1059ed94, base_1059e87c) == 0x0, "cls_1059ed94.base_1059e87c offset");
_Static_assert(sizeof(cls_1059ed94) == 0x38, "cls_1059ed94 size");

typedef struct cls_1059eec4 {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  uint8_t _pad_0x8[0x70];
} cls_1059eec4;
_Static_assert(offsetof(cls_1059eec4, base_1059e87c) == 0x0, "cls_1059eec4.base_1059e87c offset");
_Static_assert(sizeof(cls_1059eec4) == 0x78, "cls_1059eec4 size");

typedef struct cls_1059ef7c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t field_0xc;
  uint8_t _pad_0xd[0x3];
  uint32_t field_0x10;
  uint32_t field_0x14;
} cls_1059ef7c;

typedef struct cls_1059ef8c {
  uint8_t _pad_0x0[0x10];
  uint32_t field_0x10;
  uint8_t _tail[0x4];
} cls_1059ef8c;

typedef struct cls_1059efac {
  union { cls_1059e100 base_1059e100; uint32_t field_0x0; };
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x4;
      uint8_t _pad_0x8[0xc];
      uint32_t field_0x14;
    };
  };
  uint8_t _pad_0x18[0x8];
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x4];
  uint32_t field_0x28;
  uint8_t _pad_0x2c[0x28];
  uint32_t field_0x54;
  uint8_t _pad_0x58[0x10];
  uint32_t field_0x68;
  uint8_t _pad_0x6c[0x10];
  uint32_t field_0x7c;
  uint8_t _pad_0x80[0x20];
  uint32_t field_0xa0;
  uint8_t _pad_0xa4[0x10];
  uint32_t field_0xb4;
  uint8_t _pad_0xb8[0x10];
  uint32_t field_0xc8;
  uint8_t _tail[0x4];
} cls_1059efac;
_Static_assert(offsetof(cls_1059efac, base_105a2c1c) == 0x4, "cls_1059efac.base_105a2c1c offset");
_Static_assert(offsetof(cls_1059efac, base_1059e100) == 0x0, "cls_1059efac.base_1059e100 offset");
_Static_assert(sizeof(cls_1059efac) == 0xd0, "cls_1059efac size");

typedef struct cls_1059f088 {
  union { cls_1059e100 base_1059e100; uint32_t field_0x0; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x4; };
  uint8_t _pad_0x8[0x10];
  uint32_t field_0x18;
  union { cls_1059e490 base_1059e490; uint32_t field_0x1c; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x20; };
  uint8_t _pad_0x24[0x4];
  uint32_t field_0x28;
  uint8_t _pad_0x2c[0x48];
  uint32_t field_0x74;
  uint8_t _pad_0x78[0x58];
} cls_1059f088;
_Static_assert(offsetof(cls_1059f088, base_1059e100) == 0x0, "cls_1059f088.base_1059e100 offset");
_Static_assert(offsetof(cls_1059f088, base_1059e458) == 0x4, "cls_1059f088.base_1059e458 offset");
_Static_assert(offsetof(cls_1059f088, base_1059e490) == 0x1c, "cls_1059f088.base_1059e490 offset");
_Static_assert(offsetof(cls_1059f088, base_1059e478) == 0x20, "cls_1059f088.base_1059e478 offset");
_Static_assert(offsetof(cls_1059f088, field_0x74) == 0x74, "cls_1059f088.field_0x74 offset");
_Static_assert(sizeof(cls_1059f088) == 0xd0, "cls_1059f088 size");

typedef struct cls_1059f170 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t field_0xc;
  uint8_t _pad_0xd[0x3];
  uint32_t field_0x10;
} cls_1059f170;

typedef struct cls_1059f284 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
} cls_1059f284;

typedef struct cls_1059f3b4 {
  union { cls_1059e100 base_1059e100; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x8; };
  uint8_t _pad_0xc[0xc4];
} cls_1059f3b4;
_Static_assert(offsetof(cls_1059f3b4, base_1059e100) == 0x0, "cls_1059f3b4.base_1059e100 offset");
_Static_assert(offsetof(cls_1059f3b4, base_1059e478) == 0x4, "cls_1059f3b4.base_1059e478 offset");
_Static_assert(offsetof(cls_1059f3b4, base_1059e458) == 0x8, "cls_1059f3b4.base_1059e458 offset");
_Static_assert(sizeof(cls_1059f3b4) == 0xd0, "cls_1059f3b4 size");

typedef struct cls_1059f5fc {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059f5fc;
_Static_assert(offsetof(cls_1059f5fc, base_105ab830) == 0x0, "cls_1059f5fc.base_105ab830 offset");
_Static_assert(sizeof(cls_1059f5fc) == 0x4, "cls_1059f5fc size");

typedef struct cls_1059f664 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059f664;
_Static_assert(offsetof(cls_1059f664, base_105ab830) == 0x0, "cls_1059f664.base_105ab830 offset");
_Static_assert(sizeof(cls_1059f664) == 0x4, "cls_1059f664 size");

typedef struct cls_1059f6cc {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059f6cc;
_Static_assert(offsetof(cls_1059f6cc, base_105ab830) == 0x0, "cls_1059f6cc.base_105ab830 offset");
_Static_assert(sizeof(cls_1059f6cc) == 0x4, "cls_1059f6cc size");

typedef struct cls_1059f734 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059f734;
_Static_assert(offsetof(cls_1059f734, base_105ab830) == 0x0, "cls_1059f734.base_105ab830 offset");
_Static_assert(sizeof(cls_1059f734) == 0x4, "cls_1059f734 size");

typedef struct cls_1059f79c {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059f79c;
_Static_assert(offsetof(cls_1059f79c, base_105ab830) == 0x0, "cls_1059f79c.base_105ab830 offset");
_Static_assert(sizeof(cls_1059f79c) == 0x4, "cls_1059f79c size");

typedef struct cls_1059f804 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059f804;
_Static_assert(offsetof(cls_1059f804, base_105ab830) == 0x0, "cls_1059f804.base_105ab830 offset");
_Static_assert(sizeof(cls_1059f804) == 0x4, "cls_1059f804 size");

typedef struct cls_1059f86c {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059f86c;
_Static_assert(offsetof(cls_1059f86c, base_105ab830) == 0x0, "cls_1059f86c.base_105ab830 offset");
_Static_assert(sizeof(cls_1059f86c) == 0x4, "cls_1059f86c size");

typedef struct cls_1059f8d4 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059f8d4;
_Static_assert(offsetof(cls_1059f8d4, base_105ab830) == 0x0, "cls_1059f8d4.base_105ab830 offset");
_Static_assert(sizeof(cls_1059f8d4) == 0x4, "cls_1059f8d4 size");

typedef struct cls_1059f93c {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059f93c;
_Static_assert(offsetof(cls_1059f93c, base_105ab830) == 0x0, "cls_1059f93c.base_105ab830 offset");
_Static_assert(sizeof(cls_1059f93c) == 0x4, "cls_1059f93c size");

typedef struct cls_1059f9a4 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059f9a4;
_Static_assert(offsetof(cls_1059f9a4, base_105ab830) == 0x0, "cls_1059f9a4.base_105ab830 offset");
_Static_assert(sizeof(cls_1059f9a4) == 0x4, "cls_1059f9a4 size");

typedef struct cls_1059fa0c {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fa0c;
_Static_assert(offsetof(cls_1059fa0c, base_105ab830) == 0x0, "cls_1059fa0c.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fa0c) == 0x4, "cls_1059fa0c size");

typedef struct cls_1059fa74 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fa74;
_Static_assert(offsetof(cls_1059fa74, base_105ab830) == 0x0, "cls_1059fa74.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fa74) == 0x4, "cls_1059fa74 size");

typedef struct cls_1059fadc {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fadc;
_Static_assert(offsetof(cls_1059fadc, base_105ab830) == 0x0, "cls_1059fadc.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fadc) == 0x4, "cls_1059fadc size");

typedef struct cls_1059fb44 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fb44;
_Static_assert(offsetof(cls_1059fb44, base_105ab830) == 0x0, "cls_1059fb44.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fb44) == 0x4, "cls_1059fb44 size");

typedef struct cls_1059fbac {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fbac;
_Static_assert(offsetof(cls_1059fbac, base_105ab830) == 0x0, "cls_1059fbac.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fbac) == 0x4, "cls_1059fbac size");

typedef struct cls_1059fc14 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fc14;
_Static_assert(offsetof(cls_1059fc14, base_105ab830) == 0x0, "cls_1059fc14.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fc14) == 0x4, "cls_1059fc14 size");

typedef struct cls_1059fc7c {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fc7c;
_Static_assert(offsetof(cls_1059fc7c, base_105ab830) == 0x0, "cls_1059fc7c.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fc7c) == 0x4, "cls_1059fc7c size");

typedef struct cls_1059fce4 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fce4;
_Static_assert(offsetof(cls_1059fce4, base_105ab830) == 0x0, "cls_1059fce4.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fce4) == 0x4, "cls_1059fce4 size");

typedef struct cls_1059fd4c {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fd4c;
_Static_assert(offsetof(cls_1059fd4c, base_105ab830) == 0x0, "cls_1059fd4c.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fd4c) == 0x4, "cls_1059fd4c size");

typedef struct cls_1059fdb4 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fdb4;
_Static_assert(offsetof(cls_1059fdb4, base_105ab830) == 0x0, "cls_1059fdb4.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fdb4) == 0x4, "cls_1059fdb4 size");

typedef struct cls_1059fe1c {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fe1c;
_Static_assert(offsetof(cls_1059fe1c, base_105ab830) == 0x0, "cls_1059fe1c.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fe1c) == 0x4, "cls_1059fe1c size");

typedef struct cls_1059fe84 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059fe84;
_Static_assert(offsetof(cls_1059fe84, base_105ab830) == 0x0, "cls_1059fe84.base_105ab830 offset");
_Static_assert(sizeof(cls_1059fe84) == 0x4, "cls_1059fe84 size");

typedef struct cls_1059feec {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059feec;
_Static_assert(offsetof(cls_1059feec, base_105ab830) == 0x0, "cls_1059feec.base_105ab830 offset");
_Static_assert(sizeof(cls_1059feec) == 0x4, "cls_1059feec size");

typedef struct cls_1059ff54 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059ff54;
_Static_assert(offsetof(cls_1059ff54, base_105ab830) == 0x0, "cls_1059ff54.base_105ab830 offset");
_Static_assert(sizeof(cls_1059ff54) == 0x4, "cls_1059ff54 size");

typedef struct cls_1059ffbc {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_1059ffbc;
_Static_assert(offsetof(cls_1059ffbc, base_105ab830) == 0x0, "cls_1059ffbc.base_105ab830 offset");
_Static_assert(sizeof(cls_1059ffbc) == 0x4, "cls_1059ffbc size");

typedef struct cls_105a0024 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_105a0024;
_Static_assert(offsetof(cls_105a0024, base_105ab830) == 0x0, "cls_105a0024.base_105ab830 offset");
_Static_assert(sizeof(cls_105a0024) == 0x4, "cls_105a0024 size");

typedef struct cls_105a008c {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_105a008c;
_Static_assert(offsetof(cls_105a008c, base_105ab830) == 0x0, "cls_105a008c.base_105ab830 offset");
_Static_assert(sizeof(cls_105a008c) == 0x4, "cls_105a008c size");

typedef struct cls_105a00f4 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_105a00f4;
_Static_assert(offsetof(cls_105a00f4, base_105ab830) == 0x0, "cls_105a00f4.base_105ab830 offset");
_Static_assert(sizeof(cls_105a00f4) == 0x4, "cls_105a00f4 size");

typedef struct cls_105a015c {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_105a015c;
_Static_assert(offsetof(cls_105a015c, base_105ab830) == 0x0, "cls_105a015c.base_105ab830 offset");
_Static_assert(sizeof(cls_105a015c) == 0x4, "cls_105a015c size");

typedef struct cls_105a020c {
  uint32_t field_0x0;
  uint8_t _tail[0x3c];
} cls_105a020c;

typedef struct cls_105a023c {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x10];
  uint8_t field_0x1c;
  uint8_t _pad_0x1d[0x3];
  uint8_t _tail[0xd];
} cls_105a023c;
_Static_assert(offsetof(cls_105a023c, base_1059e2b8) == 0, "cls_105a023c.base_1059e2b8 offset");

typedef struct cls_105a0468 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x1d0];
  uint32_t field_0x1e0;
  uint8_t _pad_0x1e4[0x4];
  uint32_t field_0x1e8;
  uint8_t _pad_0x1ec[0x4];
  uint32_t field_0x1f0;
  uint8_t _pad_0x1f4[0x4];
  uint32_t field_0x1f8;
  uint8_t _pad_0x1fc[0x4];
  uint32_t field_0x200;
  uint8_t _pad_0x204[0x4];
  uint32_t field_0x208;
  uint8_t _pad_0x20c[0x4];
  uint32_t field_0x210;
  uint8_t _pad_0x214[0x4];
  uint32_t field_0x218;
  uint8_t _pad_0x21c[0x4];
  uint32_t field_0x220;
  uint8_t _pad_0x224[0x4];
  uint8_t field_0x228;
  uint8_t field_0x229;
  uint8_t field_0x22a;
  uint8_t field_0x22b;
  uint8_t field_0x22c;
  uint8_t field_0x22d;
  uint8_t field_0x22e;
  uint8_t field_0x22f;
  uint8_t field_0x230;
  uint8_t field_0x231;
  uint8_t field_0x232;
  uint8_t field_0x233;
  uint8_t field_0x234;
  uint8_t field_0x235;
  uint8_t field_0x236;
  uint8_t field_0x237;
  uint8_t field_0x238;
  uint8_t field_0x239;
  uint8_t field_0x23a;
  uint8_t field_0x23b;
  uint8_t field_0x23c;
  uint8_t field_0x23d;
  uint8_t field_0x23e;
  uint8_t field_0x23f;
  uint8_t field_0x240;
  uint8_t field_0x241;
  uint8_t field_0x242;
  uint8_t field_0x243;
  uint8_t field_0x244;
  uint8_t field_0x245;
  uint8_t field_0x246;
  uint8_t field_0x247;
} cls_105a0468;

typedef struct cls_105a04cc {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    };
  };
  union {
    cls_1059e408 sub_1059e408;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x4];
    };
  };
  uint8_t _pad_0x10[0x8];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
} cls_105a04cc;
_Static_assert(offsetof(cls_105a04cc, sub_1059e408) == 0x8, "cls_105a04cc.sub_1059e408 offset");
_Static_assert(offsetof(cls_105a04cc, base_1059e2b8) == 0, "cls_105a04cc.base_1059e2b8 offset");

typedef struct cls_105a05a0 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0xc];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
} cls_105a05a0;
_Static_assert(offsetof(cls_105a05a0, base_1059e2b8) == 0, "cls_105a05a0.base_1059e2b8 offset");

typedef struct cls_105a0648 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x4];
} cls_105a0648;

typedef struct cls_105a06e8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _tail[0x22c];
} cls_105a06e8;

typedef struct cls_105a071c {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x4];
} cls_105a071c;

typedef struct cls_105a0774 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x4];
} cls_105a0774;

typedef struct cls_105a07cc {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x4];
} cls_105a07cc;

typedef struct cls_105a0828 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x100];
  uint32_t field_0x10c;
  uint32_t field_0x110;
  uint32_t field_0x114;
  uint32_t field_0x118;
  uint32_t field_0x11c;
  uint32_t field_0x120;
  uint16_t field_0x124;
  uint8_t field_0x126;
  uint8_t field_0x127;
  uint32_t field_0x128;
} cls_105a0828;

typedef struct cls_105a08e0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x4];
  uint32_t field_0x3c;
  uint8_t _pad_0x40[0x4];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint8_t _tail[0x1f0];
} cls_105a08e0;

typedef struct cls_105a0920 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x100];
  uint32_t field_0x10c;
} cls_105a0920;

typedef struct cls_105a0978 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x104];
} cls_105a0978;

typedef struct cls_105a09fc {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x48];
  uint32_t field_0x54;
  uint8_t _pad_0x58[0x4];
  uint32_t field_0x5c;
} cls_105a09fc;
_Static_assert(offsetof(cls_105a09fc, base_1059e2b8) == 0, "cls_105a09fc.base_1059e2b8 offset");

typedef struct cls_105a0a54 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x4];
  uint32_t field_0x38;
  uint8_t _pad_0x3c[0x4];
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x4];
  uint32_t field_0x48;
  uint8_t _tail[0x1fc];
} cls_105a0a54;

typedef struct cls_105a0a84 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x35];
} cls_105a0a84;
_Static_assert(offsetof(cls_105a0a84, base_1059e2b8) == 0, "cls_105a0a84.base_1059e2b8 offset");

typedef struct cls_105a0adc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a0adc;

typedef struct cls_105a0b0c {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x26];
} cls_105a0b0c;
_Static_assert(offsetof(cls_105a0b0c, base_1059e2b8) == 0, "cls_105a0b0c.base_1059e2b8 offset");

typedef struct cls_105a0b64 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _tail[0x238];
} cls_105a0b64;

typedef struct cls_105a0b94 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  union {
    cls_1059e408 sub_1059e408;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x4];
    };
  };
  uint8_t _pad_0x10[0x1c];
  uint32_t field_0x2c;
  uint8_t _tail[0xf];
} cls_105a0b94;
_Static_assert(offsetof(cls_105a0b94, sub_1059e408) == 0x8, "cls_105a0b94.sub_1059e408 offset");
_Static_assert(offsetof(cls_105a0b94, base_1059e2b8) == 0, "cls_105a0b94.base_1059e2b8 offset");

typedef struct cls_105a0bec {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a0bec;

typedef struct cls_105a0c1c {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x10];
} cls_105a0c1c;
_Static_assert(offsetof(cls_105a0c1c, base_1059e2b8) == 0, "cls_105a0c1c.base_1059e2b8 offset");

typedef struct cls_105a0c74 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a0c74;

typedef struct cls_105a0cd0 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  union {
    cls_1059e408 sub_1059e408;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x4];
    };
  };
  uint8_t _tail[0x24];
} cls_105a0cd0;
_Static_assert(offsetof(cls_105a0cd0, sub_1059e408) == 0x8, "cls_105a0cd0.sub_1059e408 offset");
_Static_assert(offsetof(cls_105a0cd0, base_1059e2b8) == 0, "cls_105a0cd0.base_1059e2b8 offset");

typedef struct cls_105a0d28 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _tail[0x234];
} cls_105a0d28;

typedef struct cls_105a0d5c {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x8];
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _tail[0xc];
} cls_105a0d5c;
_Static_assert(offsetof(cls_105a0d5c, base_1059e2b8) == 0, "cls_105a0d5c.base_1059e2b8 offset");

typedef struct cls_105a0db4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a0db4;

typedef struct cls_105a0df8 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0xc];
} cls_105a0df8;
_Static_assert(offsetof(cls_105a0df8, base_1059e2b8) == 0, "cls_105a0df8.base_1059e2b8 offset");

typedef struct cls_105a0e48 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a0e48;

typedef struct cls_105a0e78 {
  uint32_t field_0x0;
  uint8_t _tail[0x244];
} cls_105a0e78;

typedef struct cls_105a0f08 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0xc];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t field_0x24;
  uint8_t field_0x25;
  uint8_t field_0x26;
  uint8_t _pad_0x27[0x5a];
  uint8_t field_0x81;
  uint8_t field_0x82;
  uint8_t field_0x83;
  uint8_t field_0x84;
  uint8_t _pad_0x85[0x3];
} cls_105a0f08;
_Static_assert(offsetof(cls_105a0f08, base_1059e2b8) == 0, "cls_105a0f08.base_1059e2b8 offset");

typedef struct cls_105a0f58 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a0f58;

typedef struct cls_105a13c8 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x4];
} cls_105a13c8;
_Static_assert(offsetof(cls_105a13c8, base_1059e2b8) == 0, "cls_105a13c8.base_1059e2b8 offset");

typedef struct cls_105a1418 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a1418;

typedef struct cls_105a1648 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x2a];
} cls_105a1648;
_Static_assert(offsetof(cls_105a1648, base_1059e2b8) == 0, "cls_105a1648.base_1059e2b8 offset");

typedef struct cls_105a1698 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a1698;

typedef struct cls_105a16c8 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x4];
} cls_105a16c8;

typedef struct cls_105a1718 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x23c];
} cls_105a1718;

typedef struct cls_105a1748 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x4];
} cls_105a1748;

typedef struct cls_105a1798 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x4];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint16_t field_0x18;
  uint16_t field_0x1a;
  uint8_t _tail[0x19c];
} cls_105a1798;

typedef struct cls_105a1838 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field2_0x8;
  uint32_t field3_0xc;
  uint32_t field4_0x10;
  uint32_t field5_0x14;
  uint32_t field6_0x18;
  uint32_t field7_0x1c;
  uint32_t field8_0x20;
  uint32_t field9_0x24;
  uint32_t field10_0x28;
} cls_105a1838;

typedef struct cls_105a18b4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t _tail[0x224];
} cls_105a18b4;

typedef struct cls_105a1a84 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x8];
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x4];
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x4];
  uint32_t field_0x28;
  uint8_t _pad_0x2c[0x4];
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x4];
  uint32_t field_0x38;
  uint8_t _pad_0x3c[0x4];
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x4];
  uint32_t field_0x48;
  uint8_t _pad_0x4c[0x4];
  uint32_t field_0x50;
  uint8_t _pad_0x54[0x4];
  uint32_t field_0x58;
  uint8_t _pad_0x5c[0x4];
  uint32_t field_0x60;
  uint8_t _pad_0x64[0x4];
  uint32_t field_0x68;
  uint8_t _pad_0x6c[0x4];
  uint32_t field_0x70;
  uint8_t _pad_0x74[0x4];
  uint32_t field_0x78;
  uint8_t _pad_0x7c[0x4];
  uint32_t field_0x80;
  uint8_t _pad_0x84[0x4];
  uint32_t field_0x88;
  uint8_t _pad_0x8c[0x4];
  uint32_t field_0x90;
  uint8_t _pad_0x94[0x4];
  uint32_t field_0x98;
  uint8_t _pad_0x9c[0x4];
  uint32_t field_0xa0;
  uint8_t _pad_0xa4[0x4];
  uint32_t field_0xa8;
  uint8_t _pad_0xac[0x4];
  uint32_t field_0xb0;
  uint8_t _pad_0xb4[0x4];
  uint32_t field_0xb8;
  uint8_t _pad_0xbc[0x4];
  uint32_t field_0xc0;
  uint8_t _pad_0xc4[0x4];
  uint32_t field_0xc8;
  uint8_t _pad_0xcc[0x4];
  uint32_t field_0xd0;
  uint8_t _pad_0xd4[0x8];
  uint8_t field_0xdc;
  uint8_t field_0xdd;
  uint8_t field_0xde;
  uint8_t _pad_0xdf[0x1];
  uint16_t field_0xe0;
  uint8_t _pad_0xe2[0x2];
  uint32_t field_0xe4;
  uint32_t field_0xe8;
  uint32_t field_0xec;
  uint8_t field_0xf0;
  uint8_t _pad_0xf1[0x1];
  uint16_t field_0xf2;
  uint16_t field_0xf4;
  uint8_t field_0xf6;
  uint8_t field_0xf7;
  uint8_t field_0xf8;
  uint8_t _pad_0xf9[0x3];
  uint32_t field_0xfc;
  uint16_t field_0x100;
  uint8_t _pad_0x102[0x2];
  uint32_t field_0x104;
  uint32_t field_0x108;
  uint32_t field_0x10c;
  uint32_t field_0x110;
  uint32_t field_0x114;
  uint32_t field_0x118;
  uint32_t field_0x11c;
  uint32_t field_0x120;
  uint32_t field_0x124;
  uint8_t _pad_0x128[0x10];
  uint8_t field_0x138;
  uint8_t field_0x139;
  uint8_t _pad_0x13a[0x20];
  uint8_t field_0x15a;
  uint8_t _pad_0x15b[0x1];
  uint32_t field_0x15c;
  uint8_t field_0x160;
  uint8_t field_0x161;
  uint8_t _pad_0x162[0x3];
  uint8_t field_0x165;
  uint8_t _pad_0x166[0xf];
  uint8_t field_0x175;
  uint8_t _pad_0x176[0x7];
  uint8_t field_0x17d;
  uint8_t _pad_0x17e[0x12];
  uint32_t field_0x190;
  uint32_t field_0x194;
  uint8_t _pad_0x198[0xc];
  uint32_t field_0x1a4;
  uint8_t _pad_0x1a8[0xc];
  uint32_t field_0x1b4;
  uint8_t _pad_0x1b8[0x1fc];
  uint32_t field_0x3b4;
  uint32_t field_0x3b8;
  uint32_t field_0x3bc;
  uint32_t field_0x3c0;
  uint32_t field_0x3c4;
  uint32_t field_0x3c8;
} cls_105a1a84;

typedef struct cls_105a1bec {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x10];
} cls_105a1bec;
_Static_assert(offsetof(cls_105a1bec, base_1059e2b8) == 0, "cls_105a1bec.base_1059e2b8 offset");

typedef struct cls_105a1c3c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a1c3c;

typedef struct cls_105a1e3c {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x10];
} cls_105a1e3c;
_Static_assert(offsetof(cls_105a1e3c, base_1059e2b8) == 0, "cls_105a1e3c.base_1059e2b8 offset");

typedef struct cls_105a1f0c {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x10];
} cls_105a1f0c;
_Static_assert(offsetof(cls_105a1f0c, base_1059e2b8) == 0, "cls_105a1f0c.base_1059e2b8 offset");

typedef struct cls_105a2010 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x10];
} cls_105a2010;
_Static_assert(offsetof(cls_105a2010, base_1059e2b8) == 0, "cls_105a2010.base_1059e2b8 offset");

typedef struct cls_105a20cc {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x10];
} cls_105a20cc;
_Static_assert(offsetof(cls_105a20cc, base_1059e2b8) == 0, "cls_105a20cc.base_1059e2b8 offset");

typedef struct cls_105a2260 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x10];
} cls_105a2260;
_Static_assert(offsetof(cls_105a2260, base_1059e2b8) == 0, "cls_105a2260.base_1059e2b8 offset");

typedef struct cls_105a22e4 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x10];
} cls_105a22e4;
_Static_assert(offsetof(cls_105a22e4, base_1059e2b8) == 0, "cls_105a22e4.base_1059e2b8 offset");

typedef struct cls_105a2388 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x10];
} cls_105a2388;
_Static_assert(offsetof(cls_105a2388, base_1059e2b8) == 0, "cls_105a2388.base_1059e2b8 offset");

typedef struct cls_105a2450 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x10];
} cls_105a2450;
_Static_assert(offsetof(cls_105a2450, base_1059e2b8) == 0, "cls_105a2450.base_1059e2b8 offset");

typedef struct cls_105a2524 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x10];
} cls_105a2524;
_Static_assert(offsetof(cls_105a2524, base_1059e2b8) == 0, "cls_105a2524.base_1059e2b8 offset");

typedef struct cls_105a2728 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x8];
  uint32_t field_0x14;
  uint8_t _pad_0x18[0x18];
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x18];
  uint32_t field_0x4c;
  uint8_t _tail[0x34];
} cls_105a2728;
_Static_assert(offsetof(cls_105a2728, base_1059e2b8) == 0, "cls_105a2728.base_1059e2b8 offset");

typedef struct cls_105a27a8 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x78];
} cls_105a27a8;
_Static_assert(offsetof(cls_105a27a8, base_1059e2b8) == 0, "cls_105a27a8.base_1059e2b8 offset");

typedef struct cls_105a2820 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x4];
  uint32_t field_0x10;
  uint8_t _tail[0x70];
} cls_105a2820;

typedef struct cls_105a28b4 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x4];
  uint32_t field_0x10;
  uint8_t _tail[0x70];
} cls_105a28b4;

typedef struct cls_105a2928 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x78];
} cls_105a2928;
_Static_assert(offsetof(cls_105a2928, base_1059e2b8) == 0, "cls_105a2928.base_1059e2b8 offset");

typedef struct cls_105a29b4 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x78];
} cls_105a29b4;
_Static_assert(offsetof(cls_105a29b4, base_1059e2b8) == 0, "cls_105a29b4.base_1059e2b8 offset");

typedef struct cls_105a2a34 {
  union {
    cls_1059e2b8 base_1059e2b8;
    struct {
    uint8_t _pad_0x0[0x4];
    uint32_t field_0x4;
    };
  };
  uint32_t field_0x8;
  uint8_t _tail[0x78];
} cls_105a2a34;
_Static_assert(offsetof(cls_105a2a34, base_1059e2b8) == 0, "cls_105a2a34.base_1059e2b8 offset");


typedef struct cls_105a2ab0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
} cls_105a2ab0;







typedef struct cls_105a5be8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t field_0xc;
  uint8_t _pad_0xd[0x3];
  uint32_t field_0x10;
} cls_105a5be8;

typedef struct cls_105a5bf8 {
  uint32_t field_0x0;
} cls_105a5bf8;

typedef struct cls_105a5c2c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t field_0x10;
  uint8_t _pad_0x11[0x3];
  uint32_t field_0x14;
} cls_105a5c2c;

typedef struct cls_105a5c3c {
  uint32_t field_0x0;
} cls_105a5c3c;

typedef struct cls_105a5cb4 {
  union { cls_105a7bf0 base_105a7bf0; struct { uint32_t field_0x0; uint32_t field_0x4; uint8_t _pad_0x8[0x40]; }; };
  uint8_t _pad_0x48[0x24];
} cls_105a5cb4;
_Static_assert(offsetof(cls_105a5cb4, base_105a7bf0) == 0x0, "cls_105a5cb4.base_105a7bf0 offset");
_Static_assert(sizeof(cls_105a5cb4) == 0x6c, "cls_105a5cb4 size");

typedef struct cls_105a5d5c {
  uint32_t field_0x0;
} cls_105a5d5c;

typedef struct cls_105a5da4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint8_t _tail[0x21c];
} cls_105a5da4;

typedef struct cls_105a6a14 {
  union { cls_105a7bf0 base_105a7bf0; struct { uint32_t field_0x0; uint32_t field_0x4; uint8_t _pad_0x8[0x40]; }; };
  uint8_t _pad_0x48[0x64];
} cls_105a6a14;
_Static_assert(offsetof(cls_105a6a14, base_105a7bf0) == 0x0, "cls_105a6a14.base_105a7bf0 offset");
_Static_assert(sizeof(cls_105a6a14) == 0xac, "cls_105a6a14 size");

typedef struct cls_105a6abc {
  uint32_t field_0x0;
} cls_105a6abc;

typedef struct cls_105a6b04 {
  uint32_t field_0x0;
} cls_105a6b04;

typedef struct cls_105a6b4c {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t field_0x5;
} cls_105a6b4c;

typedef struct cls_105a6b94 {
  uint32_t field_0x0;
} cls_105a6b94;

typedef struct cls_105a6bdc {
  uint32_t field_0x0;
} cls_105a6bdc;

typedef struct cls_105a6c24 {
  uint32_t field_0x0;
} cls_105a6c24;

typedef struct cls_105a6c6c {
  uint32_t field_0x0;
} cls_105a6c6c;

typedef struct cls_105a6cb4 {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t field_0x5;
  uint8_t field_0x6;
  uint8_t field_0x7;
} cls_105a6cb4;

typedef struct cls_105a6cfc {
  uint32_t field_0x0;
} cls_105a6cfc;

typedef struct cls_105a6d44 {
  uint32_t field_0x0;
} cls_105a6d44;

typedef struct cls_105a6d8c {
  uint32_t field_0x0;
} cls_105a6d8c;

typedef struct cls_105a6dd4 {
  uint32_t field_0x0;
} cls_105a6dd4;

typedef struct cls_105a6e1c {
  uint32_t field_0x0;
} cls_105a6e1c;

typedef struct cls_105a6e64 {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t field_0x5;
  uint8_t field_0x6;
  uint8_t field_0x7;
} cls_105a6e64;

typedef struct cls_105a6eac {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t field_0x5;
  uint8_t field_0x6;
  uint8_t field_0x7;
} cls_105a6eac;

typedef struct cls_105a6ef4 {
  uint32_t field_0x0;
} cls_105a6ef4;

typedef struct cls_105a6f3c {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t _pad_0x5[0x3];
} cls_105a6f3c;

typedef struct cls_105a6f84 {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t field_0x5;
  uint8_t field_0x6;
  uint8_t field_0x7;
  uint8_t field_0x8;
  uint8_t field_0x9;
  uint8_t field_0xa;
  uint8_t field_0xb;
} cls_105a6f84;

typedef struct cls_105a6fcc {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t _pad_0x5[0x3];
} cls_105a6fcc;

typedef struct cls_105a7014 {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t field_0x5;
  uint8_t field_0x6;
  uint8_t field_0x7;
  uint8_t field_0x8;
  uint8_t _pad_0x9[0x3];
} cls_105a7014;

typedef struct cls_105a705c {
  uint32_t field_0x0;
} cls_105a705c;

typedef struct cls_105a70a4 {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t field_0x5;
  uint8_t field_0x6;
  uint8_t field_0x7;
} cls_105a70a4;

typedef struct cls_105a70ec {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t field_0x5;
  uint8_t field_0x6;
  uint8_t field_0x7;
  uint8_t field_0x8;
  uint8_t field_0x9;
} cls_105a70ec;

typedef struct cls_105a7230 {
  union { cls_105a7bf0 base_105a7bf0; struct { uint32_t field_0x0; uint32_t field_0x4; uint8_t _pad_0x8[0x40]; }; };
  uint8_t _pad_0x48[0x64];
} cls_105a7230;
_Static_assert(offsetof(cls_105a7230, base_105a7bf0) == 0x0, "cls_105a7230.base_105a7bf0 offset");
_Static_assert(sizeof(cls_105a7230) == 0xac, "cls_105a7230 size");

typedef struct cls_105a7320 {
  union { cls_105a7bf0 base_105a7bf0; struct { uint32_t field_0x0; uint32_t field_0x4; uint8_t _pad_0x8[0x40]; }; };
  uint8_t _pad_0x48[0x64];
} cls_105a7320;
_Static_assert(offsetof(cls_105a7320, base_105a7bf0) == 0x0, "cls_105a7320.base_105a7bf0 offset");
_Static_assert(sizeof(cls_105a7320) == 0xac, "cls_105a7320 size");

typedef struct cls_105a7640 {
  union { cls_105a7bf0 base_105a7bf0; struct { uint32_t field_0x0; uint32_t field_0x4; uint8_t _pad_0x8[0x40]; }; };
  uint8_t _pad_0x48[0x64];
} cls_105a7640;
_Static_assert(offsetof(cls_105a7640, base_105a7bf0) == 0x0, "cls_105a7640.base_105a7bf0 offset");
_Static_assert(sizeof(cls_105a7640) == 0xac, "cls_105a7640 size");

typedef struct cls_105a776c {
  union { cls_105a7bf0 base_105a7bf0; struct { uint32_t field_0x0; uint32_t field_0x4; uint8_t _pad_0x8[0x40]; }; };
  uint8_t _pad_0x48[0x64];
} cls_105a776c;
_Static_assert(offsetof(cls_105a776c, base_105a7bf0) == 0x0, "cls_105a776c.base_105a7bf0 offset");
_Static_assert(sizeof(cls_105a776c) == 0xac, "cls_105a776c size");

typedef struct cls_105a7818 {
  union { cls_105a7bf0 base_105a7bf0; struct { uint32_t field_0x0; uint32_t field_0x4; uint8_t _pad_0x8[0x40]; }; };
  uint8_t _pad_0x48[0x64];
} cls_105a7818;
_Static_assert(offsetof(cls_105a7818, base_105a7bf0) == 0x0, "cls_105a7818.base_105a7bf0 offset");
_Static_assert(sizeof(cls_105a7818) == 0xac, "cls_105a7818 size");

typedef struct cls_105a7994 {
  union { cls_105a7bf0 base_105a7bf0; struct { uint32_t field_0x0; uint32_t field_0x4; uint8_t _pad_0x8[0x40]; }; };
  uint8_t _pad_0x48[0x64];
} cls_105a7994;
_Static_assert(offsetof(cls_105a7994, base_105a7bf0) == 0x0, "cls_105a7994.base_105a7bf0 offset");
_Static_assert(sizeof(cls_105a7994) == 0xac, "cls_105a7994 size");

typedef struct cls_105a7a9c {
  union { cls_105a7bf0 base_105a7bf0; struct { uint32_t field_0x0; uint32_t field_0x4; uint8_t _pad_0x8[0x40]; }; };
  uint8_t _pad_0x48[0x64];
} cls_105a7a9c;
_Static_assert(offsetof(cls_105a7a9c, base_105a7bf0) == 0x0, "cls_105a7a9c.base_105a7bf0 offset");
_Static_assert(sizeof(cls_105a7a9c) == 0xac, "cls_105a7a9c size");

typedef struct cls_105a7b48 {
  union { cls_105a7bf0 base_105a7bf0; struct { uint32_t field_0x0; uint32_t field_0x4; uint8_t _pad_0x8[0x40]; }; };
  uint8_t _pad_0x48[0x64];
} cls_105a7b48;
_Static_assert(offsetof(cls_105a7b48, base_105a7bf0) == 0x0, "cls_105a7b48.base_105a7bf0 offset");
_Static_assert(sizeof(cls_105a7b48) == 0xac, "cls_105a7b48 size");


typedef struct cls_105a7d14 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t _tail[0x24];
} cls_105a7d14;
_Static_assert(offsetof(cls_105a7d14, base_1059e4e0) == 0x0, "cls_105a7d14.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105a7d14) == 0x48, "cls_105a7d14 size");

typedef struct cls_105a7d6c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x10];
  uint32_t field_0x14;
  uint8_t _pad_0x18[0x128];
} cls_105a7d6c;
_Static_assert(offsetof(cls_105a7d6c, base_1059e4e0) == 0x0, "cls_105a7d6c.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105a7d6c) == 0x140, "cls_105a7d6c size");

typedef struct cls_105a7db4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint8_t _tail[0x230];
} cls_105a7db4;

typedef struct cls_105a7df8 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint32_t field_0x10;
  union { cls_1059e458 base_1059e458; uint32_t field_0x14; };
  uint8_t _pad_0x18[0x8];
  uint32_t field_0x20;
  uint8_t _tail[0x11c];
} cls_105a7df8;
_Static_assert(offsetof(cls_105a7df8, base_1059e4e0) == 0x0, "cls_105a7df8.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105a7df8, base_1059e458) == 0x14, "cls_105a7df8.base_1059e458 offset");
_Static_assert(sizeof(cls_105a7df8) == 0x140, "cls_105a7df8 size");

typedef struct cls_105a7ea0 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x8; };
  uint8_t _pad_0xc[0x10];
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x11c];
} cls_105a7ea0;
_Static_assert(offsetof(cls_105a7ea0, base_1059e4e0) == 0x0, "cls_105a7ea0.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105a7ea0, base_1059e478) == 0x4, "cls_105a7ea0.base_1059e478 offset");
_Static_assert(offsetof(cls_105a7ea0, base_1059e458) == 0x8, "cls_105a7ea0.base_1059e458 offset");
_Static_assert(sizeof(cls_105a7ea0) == 0x140, "cls_105a7ea0 size");

typedef struct cls_105a8040 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105a8040;
_Static_assert(offsetof(cls_105a8040, base_1059e4e0) == 0x0, "cls_105a8040.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105a8040) == 0x264, "cls_105a8040 size");

typedef struct cls_105a8994 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a8994;

typedef struct cls_105a8a1c {
  union { cls_105b40c4 base_105b40c4; uint32_t field_0x0; };
} cls_105a8a1c;
_Static_assert(offsetof(cls_105a8a1c, base_105b40c4) == 0x0, "cls_105a8a1c.base_105b40c4 offset");
_Static_assert(sizeof(cls_105a8a1c) == 0x4, "cls_105a8a1c size");

typedef struct cls_105a8b34 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x4; };
  uint8_t _pad_0x8[0x10];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x248];
} cls_105a8b34;
_Static_assert(offsetof(cls_105a8b34, base_1059e4e0) == 0x0, "cls_105a8b34.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105a8b34, base_1059e458) == 0x4, "cls_105a8b34.base_1059e458 offset");
_Static_assert(sizeof(cls_105a8b34) == 0x264, "cls_105a8b34 size");

typedef struct cls_105a8c94 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a8c94;

typedef struct cls_105a8d00 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x10];
  uint32_t field_0x14;
  uint8_t _pad_0x18[0x8];
  union { cls_1059e478 base_1059e478; uint32_t field_0x20; };
  union { cls_1059e4b0 base_1059e4b0; uint32_t field_0x24; };
  uint8_t _pad_0x28[0x23c];
} cls_105a8d00;
_Static_assert(offsetof(cls_105a8d00, base_1059e4e0) == 0x0, "cls_105a8d00.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105a8d00, base_1059e478) == 0x20, "cls_105a8d00.base_1059e478 offset");
_Static_assert(offsetof(cls_105a8d00, base_1059e4b0) == 0x24, "cls_105a8d00.base_1059e4b0 offset");
_Static_assert(sizeof(cls_105a8d00) == 0x264, "cls_105a8d00 size");

typedef struct cls_105a8e3c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a8e3c;

typedef struct cls_105a8fd0 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105a8fd0;
_Static_assert(offsetof(cls_105a8fd0, base_1059e4e0) == 0x0, "cls_105a8fd0.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105a8fd0) == 0x264, "cls_105a8fd0 size");

typedef struct cls_105a9000 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a9000;

typedef struct cls_105a9068 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x258];
} cls_105a9068;
_Static_assert(offsetof(cls_105a9068, base_1059e4e0) == 0x0, "cls_105a9068.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105a9068, base_1059e478) == 0x4, "cls_105a9068.base_1059e478 offset");
_Static_assert(sizeof(cls_105a9068) == 0x264, "cls_105a9068 size");

typedef struct cls_105a97bc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105a97bc;

typedef struct cls_105a9ac8 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint8_t _pad_0x8[0x10];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x248];
} cls_105a9ac8;
_Static_assert(offsetof(cls_105a9ac8, base_1059e4e0) == 0x0, "cls_105a9ac8.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105a9ac8, base_1059e478) == 0x4, "cls_105a9ac8.base_1059e478 offset");
_Static_assert(sizeof(cls_105a9ac8) == 0x264, "cls_105a9ac8 size");

typedef struct cls_105aa2f4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105aa2f4;

typedef struct cls_105aa324 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa324;
_Static_assert(offsetof(cls_105aa324, base_1059e4e0) == 0x0, "cls_105aa324.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa324) == 0x264, "cls_105aa324 size");

typedef struct cls_105aa34c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa34c;
_Static_assert(offsetof(cls_105aa34c, base_1059e4e0) == 0x0, "cls_105aa34c.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa34c) == 0x264, "cls_105aa34c size");

typedef struct cls_105aa374 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa374;
_Static_assert(offsetof(cls_105aa374, base_1059e4e0) == 0x0, "cls_105aa374.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa374) == 0x264, "cls_105aa374 size");

typedef struct cls_105aa39c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa39c;
_Static_assert(offsetof(cls_105aa39c, base_1059e4e0) == 0x0, "cls_105aa39c.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa39c) == 0x264, "cls_105aa39c size");

typedef struct cls_105aa3c4 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa3c4;
_Static_assert(offsetof(cls_105aa3c4, base_1059e4e0) == 0x0, "cls_105aa3c4.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa3c4) == 0x264, "cls_105aa3c4 size");

typedef struct cls_105aa40c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa40c;
_Static_assert(offsetof(cls_105aa40c, base_1059e4e0) == 0x0, "cls_105aa40c.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa40c) == 0x264, "cls_105aa40c size");

typedef struct cls_105aa448 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa448;
_Static_assert(offsetof(cls_105aa448, base_1059e4e0) == 0x0, "cls_105aa448.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa448) == 0x264, "cls_105aa448 size");

typedef struct cls_105aa470 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa470;
_Static_assert(offsetof(cls_105aa470, base_1059e4e0) == 0x0, "cls_105aa470.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa470) == 0x264, "cls_105aa470 size");

typedef struct cls_105aa498 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa498;
_Static_assert(offsetof(cls_105aa498, base_1059e4e0) == 0x0, "cls_105aa498.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa498) == 0x264, "cls_105aa498 size");

typedef struct cls_105aa4f0 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa4f0;
_Static_assert(offsetof(cls_105aa4f0, base_1059e4e0) == 0x0, "cls_105aa4f0.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa4f0) == 0x264, "cls_105aa4f0 size");

typedef struct cls_105aa568 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint8_t _pad_0x8[0x25c];
} cls_105aa568;
_Static_assert(offsetof(cls_105aa568, base_1059e4e0) == 0x0, "cls_105aa568.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105aa568, base_1059e478) == 0x4, "cls_105aa568.base_1059e478 offset");
_Static_assert(sizeof(cls_105aa568) == 0x264, "cls_105aa568 size");

typedef struct cls_105aa5b4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint8_t _tail[0x220];
} cls_105aa5b4;

typedef struct cls_105aa5ec {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa5ec;
_Static_assert(offsetof(cls_105aa5ec, base_1059e4e0) == 0x0, "cls_105aa5ec.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa5ec) == 0x264, "cls_105aa5ec size");

typedef struct cls_105aa6e8 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aa6e8;
_Static_assert(offsetof(cls_105aa6e8, base_1059e4e0) == 0x0, "cls_105aa6e8.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aa6e8) == 0x264, "cls_105aa6e8 size");

typedef struct cls_105aa710 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x23c];
} cls_105aa710;

typedef struct cls_105aa8bc {
  union { cls_105aacd8 base_105aacd8; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x10];
  uint32_t field_0x14;
  uint8_t _pad_0x18[0x8];
  union { cls_1059e478 base_1059e478; uint32_t field_0x20; };
  uint8_t _pad_0x24[0x68];
} cls_105aa8bc;
_Static_assert(offsetof(cls_105aa8bc, base_105aacd8) == 0x0, "cls_105aa8bc.base_105aacd8 offset");
_Static_assert(offsetof(cls_105aa8bc, base_1059e478) == 0x20, "cls_105aa8bc.base_1059e478 offset");
_Static_assert(sizeof(cls_105aa8bc) == 0x8c, "cls_105aa8bc size");

typedef struct cls_105aa9dc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105aa9dc;

typedef struct cls_105aaa50 {
  union { cls_1059e4b0 base_1059e4b0; uint32_t field_0x0; };
  union { cls_105aacd8 base_105aacd8; uint32_t field_0x4; };
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0xc];
      uint32_t field_0x18;
    };
  };
  uint8_t _pad_0x1c[0xc];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x10];
  uint32_t field_0x40;
  uint8_t field_0x44;
  uint8_t field_0x45;
  uint8_t field_0x46;
  uint8_t field_0x47;
  uint8_t field_0x48;
  uint8_t field_0x49;
  uint8_t _pad_0x4a[0x2];
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint8_t field_0x58;
  uint8_t _pad_0x59[0x3];
  uint8_t _tail[0x8];
} cls_105aaa50;
_Static_assert(offsetof(cls_105aaa50, base_105a2c1c) == 0x8, "cls_105aaa50.base_105a2c1c offset");
_Static_assert(offsetof(cls_105aaa50, base_1059e4b0) == 0x0, "cls_105aaa50.base_1059e4b0 offset");
_Static_assert(offsetof(cls_105aaa50, base_105aacd8) == 0x4, "cls_105aaa50.base_105aacd8 offset");
_Static_assert(sizeof(cls_105aaa50) == 0x64, "cls_105aaa50 size");

typedef struct cls_105aabd0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105aabd0;

typedef struct cls_105aac00 {
  union { cls_105aacd8 member_105aacd8_0x0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0xc];
  cls_105aacd8 base_105aacd8;
  uint32_t field_0x14;
} cls_105aac00;
_Static_assert(offsetof(cls_105aac00, member_105aacd8_0x0) == 0x0, "cls_105aac00.member_105aacd8_0x0 offset");
_Static_assert(offsetof(cls_105aac00, base_105aacd8) == 0x10, "cls_105aac00.base_105aacd8 offset");
_Static_assert(sizeof(cls_105aac00) == 0x18, "cls_105aac00 size");


typedef struct cls_105aadb0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x23c];
} cls_105aadb0;

typedef struct cls_105aadf4 {
  uint8_t _pad_0x0[0x11c];
  uint32_t field_0x11c;
  uint32_t field_0x120;
  uint32_t field_0x124;
  uint8_t _pad_0x128[0x4];
  uint16_t field_0x12c;
  uint16_t field_0x12e;
} cls_105aadf4;

typedef struct cls_105aae0c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aae0c;
_Static_assert(offsetof(cls_105aae0c, base_1059e4e0) == 0x0, "cls_105aae0c.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aae0c) == 0x264, "cls_105aae0c size");

typedef struct cls_105aae34 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint16_t field_0x8;
  uint16_t field_0xa;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint8_t field_0x18;
  uint8_t field_0x19;
  uint8_t _pad_0x1a[0x102];
  uint32_t field_0x11c;
} cls_105aae34;

typedef struct cls_105aae4c {
  uint32_t field_0x0;
} cls_105aae4c;

typedef struct cls_105aae7c {
  uint8_t _pad_0x0[0x11c];
  uint32_t field_0x11c;
} cls_105aae7c;

typedef struct cls_105aae94 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
} cls_105aae94;

typedef struct cls_105aaebc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x10;
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x12;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t field_0x1c;
  uint8_t field_0x1d;
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x1e;
  uint8_t field_0x20;
  uint8_t _pad_20_field_0x20[3];
  uint32_t field_0x24;
  uint16_t field_0x28;
  uint8_t _pad_28_field_0x28[2];
  uint8_t _pad_0x2c[0x4];
  uint32_t field_0x30;
} cls_105aaebc;

typedef struct cls_105aaf18 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint16_t field_0x10;
  uint16_t field_0x12;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t field_0x1c;
  uint8_t field_0x1d;
  uint16_t field_0x1e;
  uint8_t field_0x20;
  uint8_t _pad_0x21[0x1];
  uint16_t field_0x22;
  uint32_t field_0x24;
  uint16_t field_0x28;
  uint8_t _pad_0x2a[0x2];
  uint32_t field_0x2c;
  uint32_t field_0x30;
} cls_105aaf18;

typedef struct cls_105aaf60 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_105aaf60;

typedef struct cls_105aaf78 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
} cls_105aaf78;

typedef struct cls_105aaf90 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_105aaf90;

typedef struct cls_105aafd8 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105aafd8;
_Static_assert(offsetof(cls_105aafd8, base_1059e4e0) == 0x0, "cls_105aafd8.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105aafd8) == 0x264, "cls_105aafd8 size");

typedef struct cls_105ab430 {
  uint32_t field_0x0;
} cls_105ab430;

typedef struct cls_105ab468 {
  uint8_t field_0x0;
  uint8_t _pad_0x1[0xc];
  uint8_t field_0xd;
  uint8_t _pad_0xe[0x2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint8_t _pad_0x18[0x4];
  uint32_t field_0x1c;
} cls_105ab468;

typedef struct cls_105ab47c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x25c];
} cls_105ab47c;
_Static_assert(offsetof(cls_105ab47c, base_1059e4e0) == 0x0, "cls_105ab47c.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105ab47c) == 0x264, "cls_105ab47c size");

typedef struct cls_105ab50c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint8_t _tail[0x230];
} cls_105ab50c;

typedef struct cls_105ab540 {
  uint8_t _pad_0x0[0x30];
  uint32_t field_0x30;
} cls_105ab540;

typedef struct cls_105ab560 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint8_t _pad_0x8[0x25c];
} cls_105ab560;
_Static_assert(offsetof(cls_105ab560, base_1059e4e0) == 0x0, "cls_105ab560.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105ab560, base_1059e478) == 0x4, "cls_105ab560.base_1059e478 offset");
_Static_assert(sizeof(cls_105ab560) == 0x264, "cls_105ab560 size");

typedef struct cls_105ab5a8 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x25c];
} cls_105ab5a8;
_Static_assert(offsetof(cls_105ab5a8, base_1059e4e0) == 0x0, "cls_105ab5a8.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105ab5a8) == 0x264, "cls_105ab5a8 size");

typedef struct cls_105ab600 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x1ac];
} cls_105ab600;

typedef struct cls_105ab6a0 {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint16_t field_0x10;
  uint16_t field_0x12;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t field_0x1c;
  uint8_t field_0x1d;
  uint16_t field_0x1e;
  uint8_t field_0x20;
  uint8_t _pad_0x21[0x1];
  uint16_t field_0x22;
  uint8_t _pad_0x24[0x4];
  uint16_t field_0x28;
  uint8_t _pad_0x2a[0x6];
  uint32_t field_0x30;
} cls_105ab6a0;

typedef struct cls_105ab6c0 {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint16_t field_0x10;
  uint16_t field_0x12;
  uint8_t _pad_0x14[0x8];
  uint8_t field_0x1c;
  uint8_t _pad_0x1d[0x1];
  uint16_t field_0x1e;
  uint8_t field_0x20;
  uint8_t _pad_0x21[0x1];
  uint16_t field_0x22;
  uint8_t _pad_0x24[0xc];
  uint32_t field_0x30;
} cls_105ab6c0;

typedef struct cls_105ab720 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  union { cls_1059e4b0 base_1059e4b0; uint32_t field_0x8; };
  uint8_t _pad_0xc[0x258];
} cls_105ab720;
_Static_assert(offsetof(cls_105ab720, base_1059e4e0) == 0x0, "cls_105ab720.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105ab720, base_1059e4b0) == 0x8, "cls_105ab720.base_1059e4b0 offset");
_Static_assert(sizeof(cls_105ab720) == 0x264, "cls_105ab720 size");

typedef struct cls_105ab7d8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _tail[0x234];
} cls_105ab7d8;

typedef struct cls_105ab808 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105ab808;
_Static_assert(offsetof(cls_105ab808, base_1059e4e0) == 0x0, "cls_105ab808.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105ab808) == 0x264, "cls_105ab808 size");


typedef struct cls_105ab8ac {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105ab8ac;
_Static_assert(offsetof(cls_105ab8ac, base_1059e4e0) == 0x0, "cls_105ab8ac.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105ab8ac) == 0x264, "cls_105ab8ac size");

typedef struct cls_105ab8d4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105ab8d4;

typedef struct cls_105ab904 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x260];
} cls_105ab904;
_Static_assert(offsetof(cls_105ab904, base_1059e4e0) == 0x0, "cls_105ab904.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105ab904) == 0x264, "cls_105ab904 size");

typedef struct cls_105ab92c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x10];
  uint32_t field_0x24;
  uint8_t _tail[0x220];
} cls_105ab92c;

typedef struct cls_105b2b70 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x10];
  uint32_t field_0x18;
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x1c;
      uint8_t _pad_0x20[0xc];
      uint32_t field_0x2c;
    };
  };
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x8];
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint8_t _pad_0x4c[0x8];
  uint32_t field_0x54;
  uint8_t _pad_0x58[0x4];
  uint8_t field_0x5c;
  uint8_t _pad_0x5d[0x2];
  uint8_t field_0x5f;
  uint8_t _pad_0x60[0xc];
  uint32_t field_0x6c;
  uint8_t _pad_0x70[0xc];
  uint32_t field_0x7c;
  uint8_t _pad_0x80[0xc];
  uint32_t field_0x8c;
  uint8_t _pad_0x90[0xc];
  uint8_t field_0x9c;
  uint8_t _pad_0x9d[0x3];
  uint32_t field_0xa0;
  uint8_t _tail[0xf14];
} cls_105b2b70;
_Static_assert(offsetof(cls_105b2b70, base_105a2c1c) == 0x1c, "cls_105b2b70.base_105a2c1c offset");

typedef struct cls_105b2d48 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105b2d48;

typedef struct cls_105b2e98 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x14];
  uint8_t field_0x30;
  uint8_t field_0x31;
  uint8_t _pad_0x32[0x2];
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
} cls_105b2e98;

typedef struct cls_105b2ed8 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x2d];
  uint8_t field_0x31;
  uint8_t _pad_0x32[0x16];
  uint32_t field_0x48;
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x4c;
      uint8_t _pad_0x50[0xc];
      uint32_t field_0x5c;
    };
  };
  uint32_t field_0x60;
  uint8_t _pad_0x64[0x4];
  uint8_t field_0x68;
  uint8_t _pad_0x69[0x3];
  uint32_t field_0x6c;
  uint32_t field_0x70;
} cls_105b2ed8;
_Static_assert(offsetof(cls_105b2ed8, base_105a2c1c) == 0x4c, "cls_105b2ed8.base_105a2c1c offset");

typedef struct cls_105b2f20 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x40];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint8_t field_0x58;
  uint8_t _pad_0x59[0x3];
  uint8_t _tail[0x3c];
} cls_105b2f20;

typedef struct cls_105b2f68 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x2d];
  uint8_t field_0x31;
  uint8_t _pad_0x32[0x16];
  uint32_t field_0x48;
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x4c;
      uint8_t _pad_0x50[0xc];
      uint32_t field_0x5c;
    };
  };
  uint32_t field_0x60;
  uint8_t _pad_0x64[0x4];
  uint8_t field_0x68;
  uint8_t _pad_0x69[0x3];
} cls_105b2f68;
_Static_assert(offsetof(cls_105b2f68, base_105a2c1c) == 0x4c, "cls_105b2f68.base_105a2c1c offset");

typedef struct cls_105b2fd8 {
  uint8_t _pad_0x0[0x48];
  uint32_t field_0x48;
  uint8_t _pad_0x4c[0x10];
  uint32_t field_0x5c;
  union { cls_1059e478 base_1059e478; uint32_t field_0x60; };
  uint8_t _pad_0x64[0x24];
} cls_105b2fd8;
_Static_assert(offsetof(cls_105b2fd8, base_1059e478) == 0x60, "cls_105b2fd8.base_1059e478 offset");
_Static_assert(sizeof(cls_105b2fd8) == 0x88, "cls_105b2fd8 size");

typedef struct cls_105b3370 {
  uint8_t _pad_0x0[0x44];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint8_t field_0x4c;
  uint8_t field_0x4d;
  uint8_t field_0x4e;
  uint8_t field_0x4f;
  uint8_t field_0x50;
  uint8_t field_0x51;
  uint8_t field_0x52;
  uint8_t field_0x53;
} cls_105b3370;

typedef struct cls_105b34ec {
  uint8_t _pad_0x0[0x44];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint8_t field_0x4c;
  uint8_t field_0x4d;
  uint8_t field_0x4e;
  uint8_t field_0x4f;
} cls_105b34ec;

typedef struct cls_105b3658 {
  uint8_t _pad_0x0[0x44];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint8_t field_0x50;
  uint8_t _pad_0x51[0x3];
} cls_105b3658;


typedef struct cls_105b3850 {
  union { cls_105b3830 base_105b3830; uint32_t field_0x0; };
} cls_105b3850;
_Static_assert(offsetof(cls_105b3850, base_105b3830) == 0x0, "cls_105b3850.base_105b3830 offset");
_Static_assert(sizeof(cls_105b3850) == 0x4, "cls_105b3850 size");

typedef struct cls_105b3870 {
  union { cls_105b3830 base_105b3830; uint32_t field_0x0; };
} cls_105b3870;
_Static_assert(offsetof(cls_105b3870, base_105b3830) == 0x0, "cls_105b3870.base_105b3830 offset");
_Static_assert(sizeof(cls_105b3870) == 0x4, "cls_105b3870 size");

typedef struct cls_105b3890 {
  union { cls_105b3830 base_105b3830; uint32_t field_0x0; };
} cls_105b3890;
_Static_assert(offsetof(cls_105b3890, base_105b3830) == 0x0, "cls_105b3890.base_105b3830 offset");
_Static_assert(sizeof(cls_105b3890) == 0x4, "cls_105b3890 size");

typedef struct cls_105b38b0 {
  union { cls_105b3830 base_105b3830; uint32_t field_0x0; };
} cls_105b38b0;
_Static_assert(offsetof(cls_105b38b0, base_105b3830) == 0x0, "cls_105b38b0.base_105b3830 offset");
_Static_assert(sizeof(cls_105b38b0) == 0x4, "cls_105b38b0 size");

typedef struct cls_105b38d0 {
  union { cls_105b3830 base_105b3830; uint32_t field_0x0; };
} cls_105b38d0;
_Static_assert(offsetof(cls_105b38d0, base_105b3830) == 0x0, "cls_105b38d0.base_105b3830 offset");
_Static_assert(sizeof(cls_105b38d0) == 0x4, "cls_105b38d0 size");

typedef struct cls_105b38f0 {
  union { cls_105b3830 base_105b3830; uint32_t field_0x0; };
} cls_105b38f0;
_Static_assert(offsetof(cls_105b38f0, base_105b3830) == 0x0, "cls_105b38f0.base_105b3830 offset");
_Static_assert(sizeof(cls_105b38f0) == 0x4, "cls_105b38f0 size");

typedef struct cls_105b3928 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x2d];
  uint8_t field_0x31;
  uint8_t _pad_0x32[0x16];
  uint32_t field_0x48;
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x4c;
      uint8_t _pad_0x50[0xc];
      uint32_t field_0x5c;
    };
  };
  uint32_t field_0x60;
  uint8_t _pad_0x64[0x4];
  uint8_t field_0x68;
  uint8_t _pad_0x69[0x3];
  uint32_t field_0x6c;
} cls_105b3928;
_Static_assert(offsetof(cls_105b3928, base_105a2c1c) == 0x4c, "cls_105b3928.base_105a2c1c offset");

typedef struct cls_105b3998 {
  uint8_t _pad_0x0[0x44];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint16_t field_0x50;
  uint8_t _pad_0x52[0x2];
  uint32_t field_0x54;
  uint8_t field_0x58;
  uint8_t _pad_0x59[0x3];
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint8_t field_0x84;
  uint8_t field_0x85;
} cls_105b3998;

typedef struct cls_105b3a84 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x2d];
  uint8_t field_0x31;
  uint8_t _pad_0x32[0x16];
  uint32_t field_0x48;
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x4c;
      uint8_t _pad_0x50[0xc];
      uint32_t field_0x5c;
    };
  };
  uint32_t field_0x60;
  uint8_t _pad_0x64[0x4];
  uint8_t field_0x68;
  uint8_t _pad_0x69[0x3];
} cls_105b3a84;
_Static_assert(offsetof(cls_105b3a84, base_105a2c1c) == 0x4c, "cls_105b3a84.base_105a2c1c offset");

typedef struct cls_105b3ae4 {
  uint8_t _pad_0x0[0x48];
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint8_t _pad_0x5c[0xc0];
  uint8_t field_0x11c;
  uint8_t field_0x11d;
  uint8_t field_0x11e;
  uint8_t field_0x11f;
  uint8_t field_0x120;
  uint8_t field_0x121;
  uint8_t field_0x122;
  uint8_t field_0x123;
} cls_105b3ae4;

typedef struct cls_105b3cdc {
  uint16_t field_0x0;
  uint16_t field_0x2;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint16_t field_0x14;
  uint16_t field_0x16;
  uint8_t field_0x18;
  uint8_t field_0x19;
  uint8_t _pad_0x1a[0x2];
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint16_t field14_0x24;
  uint8_t field15_0x26;
  uint8_t _pad_0x27[0x1];
  uint16_t field16_0x28;
  uint8_t _pad_0x2a[0x2];
  uint16_t field17_0x2c;
  uint8_t _pad_0x2e[0x2];
} cls_105b3cdc;

typedef struct cls_105b3cfc {
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x0;
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x2;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x18];
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x2];
  union { uint16_t w; struct { uint8_t hi, lo; } b; } field_0x26;
  uint16_t field_0x28;
  uint8_t _pad_0x2a[0x2];
  uint16_t field_0x2c;
  uint8_t _pad_2c_field_0x2c[2];
} cls_105b3cfc;

typedef struct cls_105b3d34 {
  uint8_t _pad_0x0[0x20];
  uint32_t field_0x20;
  uint16_t field_0x24;
  uint16_t field_0x26;
  uint16_t field_0x28;
  uint16_t field_0x2a;
  uint16_t field_0x2c;
  uint8_t _pad_0x2e[0x2];
  uint32_t field_0x30;
} cls_105b3d34;

typedef struct cls_105b3d9c {
  uint16_t field_0x0;

  uint8_t _pad_0_field_0x0[2];
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x18];
  uint32_t field_0x20;
  uint16_t field_0x24;
  uint16_t field_0x26;
  uint16_t field_0x28;
  uint8_t _pad_0x2a[0x2];
  uint32_t field_0x2c;
} cls_105b3d9c;

typedef struct cls_105b3e0c {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x18];
  uint32_t field_0x20;
  uint32_t field_0x24;
} cls_105b3e0c;

typedef struct cls_105b3e68 {
  uint16_t field_0x0;
  uint16_t field_0x2;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint16_t field_0x14;
  uint16_t field_0x16;
  uint8_t field_0x18;
  uint8_t _pad_0x19[0x7];
  uint32_t field_0x20;
  uint16_t field_0x24;
  uint16_t field_0x26;
  uint16_t field_0x28;
  uint8_t _pad_0x2a[0x2];
  uint8_t _tail[0x2];
} cls_105b3e68;

typedef struct cls_105b3ea0 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x10];
  uint8_t field_0x18;
  uint8_t _pad_0x19[0x7];
  uint32_t field_0x20;
  uint8_t _tail[0x2];
} cls_105b3ea0;

typedef struct cls_105b3ec0 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x18];
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x4];
  uint32_t field_0x28;
  uint32_t field_0x2c;
} cls_105b3ec0;

typedef struct cls_105b3ee0 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x18];
  uint32_t field_0x20;
  uint16_t field_0x24;
  uint16_t field_0x26;
  uint16_t field_0x28;
  uint16_t field_0x2a;
  uint16_t field_0x2c;
  uint8_t _pad_0x2e[0x2];
  uint32_t field_0x30;
} cls_105b3ee0;

typedef struct cls_105b3f00 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x18];
  uint32_t field_0x20;
  uint8_t _tail[0xa];
} cls_105b3f00;

typedef struct cls_105b3fbc {
  union { cls_1059e478 base_1059e478; uint32_t field_0x0; };
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x4; };
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x4];
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t field_0x34;
  uint8_t field_0x35;
} cls_105b3fbc;
_Static_assert(offsetof(cls_105b3fbc, base_1059e478) == 0x0, "cls_105b3fbc.base_1059e478 offset");
_Static_assert(offsetof(cls_105b3fbc, base_1059e4e0) == 0x4, "cls_105b3fbc.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105b3fbc) == 0x38, "cls_105b3fbc size");

typedef struct cls_105b4094 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105b4094;


typedef struct cls_105b4104 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x4];
  uint32_t field_0x18;
} cls_105b4104;

typedef struct cls_105b4130 {
  uint8_t _pad_0x0[0x18];
  uint32_t field_0x18;
} cls_105b4130;

typedef struct cls_105b4160 {
  uint8_t _pad_0x0[0x18];
  uint32_t field_0x18;
} cls_105b4160;

typedef struct cls_105b41d0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
} cls_105b41d0;

typedef struct cls_105b4254 {
  uint32_t field_0x0;
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x4; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x8; };
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x1];
  uint8_t field_0x1d;
  uint8_t _tail[0xca];
} cls_105b4254;
_Static_assert(offsetof(cls_105b4254, base_1059e4e0) == 0x4, "cls_105b4254.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105b4254, base_1059e458) == 0x8, "cls_105b4254.base_1059e458 offset");
_Static_assert(sizeof(cls_105b4254) == 0xe8, "cls_105b4254 size");

typedef struct cls_105b42fc {
  uint32_t field_0x0;
  uint8_t _tail[0x244];
} cls_105b42fc;

typedef struct cls_105b432c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x4;
      uint8_t _pad_0x8[0x18];
    };
  };
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t _pad_0x22[0x2];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x4];
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x4];
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x4];
  uint32_t field_0x3c;
} cls_105b432c;
_Static_assert(offsetof(cls_105b432c, base_105a2b50) == 0x4, "cls_105b432c.base_105a2b50 offset");
_Static_assert(offsetof(cls_105b432c, base_1059e4e0) == 0x0, "cls_105b432c.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105b432c) == 0x40, "cls_105b432c size");

typedef struct cls_105b43cc {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x5];
  uint8_t field_0x9;
  uint8_t _pad_0xa[0x2];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x4];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x10];
  uint32_t field_0x30;
  uint16_t field_0x34;
  uint8_t _pad_0x36[0x2];
  uint32_t field_0x38;
  uint32_t field_0x3c;
} cls_105b43cc;

typedef struct cls_105b44b4 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x38];
  uint32_t field47_0x48;
  uint32_t field_0x4c;
  uint8_t _pad_0x50[0x10];
  uint32_t field_0x60;
  uint8_t _tail[0x1];
} cls_105b44b4;

typedef struct cls_105b45e4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t field_0x8;
  uint8_t field_0x9;
  uint8_t _pad_0xa[0x2];
  uint32_t field_0xc;
  uint8_t _tail[0x55];
} cls_105b45e4;

typedef struct cls_105b46cc {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _tail[0x51];
} cls_105b46cc;

typedef struct cls_105b47b4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x38];
  uint32_t field43_0x48;
  uint32_t field_0x4c;
  uint8_t _pad_0x50[0x10];
  uint32_t field_0x60;
  uint8_t _tail[0x49];
} cls_105b47b4;

typedef struct cls_105b48dc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x1];
  uint8_t field_0x9;
  uint8_t _pad_0xa[0x2];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint8_t _pad_0x16[0x2];
  uint32_t field11_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x10];
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x10];
  uint32_t field46_0x48;
  uint8_t _pad_0x4c[0x14];
  uint32_t field_0x60;
  uint8_t field_0x64;
  uint8_t _pad_0x65[0x3];
  uint8_t _tail[0x4c];
} cls_105b48dc;

typedef struct cls_105b49ec {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint8_t field_0x16;
  uint8_t _pad_0x17[0x1];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x8];
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint16_t field_0x34;
  uint8_t _pad_0x36[0x2];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint8_t _tail[0x80];
} cls_105b49ec;

typedef struct cls_105b4ad4 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x5];
  uint8_t field_0x9;
  uint8_t _pad_0xa[0x2];
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x8];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x28];
  uint32_t field_0x48;
  uint8_t _tail[0x61];
} cls_105b4ad4;

typedef struct cls_105b4bbc {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint8_t _tail[0x55];
} cls_105b4bbc;

typedef struct cls_105b4cbc {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint8_t _tail[0x55];
} cls_105b4cbc;

typedef struct cls_105b4dac {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x1];
  uint8_t field_0x9;
  uint8_t _pad_0xa[0x2];
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x8];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x28];
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint8_t _pad_0x50[0x10];
  uint32_t field_0x60;
  uint8_t field_0x64;
  uint8_t _pad_0x65[0x3];
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint32_t field_0x84;
  uint8_t _pad_0x88[0x8];
  uint32_t field_0x90;
  uint8_t _pad_0x94[0xc];
  uint8_t field_0xa0;
  uint8_t _pad_0xa1[0x3];
  uint32_t field_0xa4;
  uint32_t field_0xa8;
  uint8_t field_0xac;
  uint8_t _pad_ac_field_0xac[3];
  uint32_t field_0xb0;
} cls_105b4dac;

typedef struct cls_105b4ef0 {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint8_t _tail[0xa4];
} cls_105b4ef0;

typedef struct cls_105b4ff0 {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint8_t _tail[0xa4];
} cls_105b4ff0;

typedef struct cls_105b51ec {
  union { cls_1059e490 base_1059e490; uint32_t field_0x0; };
} cls_105b51ec;
_Static_assert(offsetof(cls_105b51ec, base_1059e490) == 0x0, "cls_105b51ec.base_1059e490 offset");
_Static_assert(sizeof(cls_105b51ec) == 0x4, "cls_105b51ec size");


typedef struct cls_105b5264 {
  uint32_t field_0x0;
} cls_105b5264;

typedef struct cls_105b5410 {
  uint32_t field_0x0;
  union { cls_105a8a1c sub_105a8a1c; uint32_t field_0x4; };
} cls_105b5410;
_Static_assert(offsetof(cls_105b5410, sub_105a8a1c) == 0x4, "cls_105b5410.sub_105a8a1c offset");
_Static_assert(sizeof(cls_105b5410) == 0x8, "cls_105b5410 size");

typedef struct cls_105b5524 {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105b5524;
_Static_assert(offsetof(cls_105b5524, base_1059e87c) == 0x0, "cls_105b5524.base_1059e87c offset");
_Static_assert(sizeof(cls_105b5524) == 0x10, "cls_105b5524 size");

typedef struct cls_105b55bc {
  union { cls_1059e478 base_1059e478; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x4];
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x4];
  uint32_t field_0x18;
  uint8_t _tail[0x4];
} cls_105b55bc;
_Static_assert(offsetof(cls_105b55bc, base_1059e478) == 0x0, "cls_105b55bc.base_1059e478 offset");
_Static_assert(sizeof(cls_105b55bc) == 0x20, "cls_105b55bc size");

typedef struct cls_105b55d4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
} cls_105b55d4;

typedef struct cls_105b55fc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
} cls_105b55fc;

typedef struct cls_105b5628 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x8];
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x10];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x24];
  uint32_t field_0x4c;
  uint32_t field_0x50;
} cls_105b5628;

typedef struct cls_105b5668 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
} cls_105b5668;

typedef struct cls_105b5694 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x8];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint8_t _pad_0x18[0x24];
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
} cls_105b5694;

typedef struct cls_105b56ec {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x14];
  uint32_t field_0x3c;
  uint32_t field49_0x40;
  uint32_t field50_0x44;
  uint32_t field51_0x48;
  uint32_t field52_0x4c;
  uint32_t field53_0x50;
  uint32_t field54_0x54;
} cls_105b56ec;

typedef struct cls_105b572c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _pad_0x14[0xe0];
  uint32_t field_0xf4;
  uint8_t _pad_0xf8[0xb0];
  uint32_t field_0x1a8;
  uint8_t _pad_0x1ac[0x4];
  uint32_t field_0x1b0;
  uint32_t field_0x1b4;
} cls_105b572c;

typedef struct cls_105b573c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x18];
    };
  };
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0xc];
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x10];
  uint32_t field_0x54;
} cls_105b573c;
_Static_assert(offsetof(cls_105b573c, base_105a2b50) == 0x8, "cls_105b573c.base_105a2b50 offset");
_Static_assert(offsetof(cls_105b573c, base_1059e4e0) == 0x0, "cls_105b573c.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105b573c, base_1059e478) == 0x4, "cls_105b573c.base_1059e478 offset");
_Static_assert(sizeof(cls_105b573c) == 0x58, "cls_105b573c size");

typedef struct cls_105b57ac {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _tail[0x218];
} cls_105b57ac;

typedef struct cls_105b57dc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field5_0x8;
  uint32_t field6_0xc;
  uint32_t field7_0x10;
  uint32_t field8_0x14;
  uint8_t _tail[0xc];
} cls_105b57dc;

typedef struct cls_105b57f4 {
  uint32_t field_0x0;
  uint8_t _tail[0x9];
} cls_105b57f4;

typedef struct cls_105b5814 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t field_0xc;
  uint8_t _pad_0xd[0x3];
} cls_105b5814;

typedef struct cls_105b5834 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
} cls_105b5834;

typedef struct cls_105b5b0c {
  uint8_t _pad_0x0[0x8];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x34];
  uint32_t field_0x44;
  uint8_t _pad_0x48[0x34];
  uint32_t field_0x7c;
  uint8_t _pad_0x80[0x34];
  uint32_t field_0xb4;
  uint8_t _pad_0xb8[0x34];
  uint32_t field_0xec;
  uint32_t field_0xf0;
  uint8_t _pad_0xf4[0x8];
  uint32_t field_0xfc;
  uint8_t _pad_0x100[0x34];
  uint32_t field_0x134;
  uint32_t field_0x138;
  uint32_t field_0x13c;
  uint32_t field_0x140;
  uint32_t field_0x144;
  uint32_t field_0x148;
  uint8_t _pad_0x14c[0x5c];
  uint32_t field_0x1a8;
  uint32_t field_0x1ac;
  uint8_t _pad_0x1b0[0x2c];
  uint32_t field_0x1dc;
  uint8_t _pad_0x1e0[0x6c];
  uint32_t field_0x24c;
} cls_105b5b0c;

typedef struct cls_105b5b6c {
  uint8_t _pad_0x0[0x8];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x34];
  uint32_t field_0x44;
  uint8_t _pad_0x48[0x34];
  uint32_t field_0x7c;
  uint8_t _pad_0x80[0x34];
  uint32_t field_0xb4;
  uint8_t _pad_0xb8[0x34];
  uint32_t field_0xec;
  uint32_t field_0xf0;
  uint8_t _pad_0xf4[0x8];
  uint32_t field_0xfc;
  uint8_t _pad_0x100[0x34];
  uint32_t field_0x134;
  uint32_t field_0x138;
  uint32_t field_0x13c;
  uint32_t field_0x140;
  uint32_t field_0x144;
  uint32_t field_0x148;
  uint8_t _pad_0x14c[0x5c];
  uint32_t field_0x1a8;
  uint32_t field_0x1ac;
  uint8_t _pad_0x1b0[0x2c];
  uint32_t field_0x1dc;
  uint8_t _pad_0x1e0[0x6c];
  uint32_t field_0x24c;
} cls_105b5b6c;

typedef struct cls_105b5bd0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x8];
  uint16_t field_0x3c;
  uint8_t _pad_0x3e[0x1a];
  uint32_t field_0x58;
} cls_105b5bd0;

typedef struct cls_105b5c34 {
  uint8_t _pad_0x0[0x8];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x34];
  uint32_t field_0x44;
  uint8_t _pad_0x48[0x34];
  uint32_t field_0x7c;
  uint8_t _pad_0x80[0x34];
  uint32_t field_0xb4;
  uint8_t _pad_0xb8[0x34];
  uint32_t field_0xec;
  uint32_t field_0xf0;
  uint8_t _pad_0xf4[0x8];
  uint32_t field_0xfc;
  uint8_t _pad_0x100[0x34];
  uint32_t field_0x134;
  uint32_t field_0x138;
  uint32_t field_0x13c;
  uint32_t field_0x140;
  uint8_t _pad_0x144[0x5c];
  uint32_t field_0x1a0;
  uint32_t field_0x1a4;
  uint8_t _pad_0x1a8[0x28];
  uint32_t field_0x1d0;
} cls_105b5c34;

typedef struct cls_105b5c6c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x50];
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
} cls_105b5c6c;

typedef struct cls_105b5cbc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x28];
} cls_105b5cbc;

typedef struct cls_105b5d3c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x4];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _tail[0x2c];
} cls_105b5d3c;

typedef struct cls_105b5d94 {
  uint32_t field_0x0;
} cls_105b5d94;

typedef struct cls_105b5f18 {
  uint32_t field_0x0;
} cls_105b5f18;

typedef struct cls_105b609c {
  uint32_t field_0x0;
} cls_105b609c;

typedef struct cls_105b6174 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field12_0x30;
} cls_105b6174;

typedef struct cls_105b6320 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_105b6320;

typedef struct cls_105b6358 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint8_t _tail[0x34];
} cls_105b6358;

typedef struct cls_105b63b0 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x18];
    };
  };
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0xc];
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x10];
  uint32_t field_0x54;
} cls_105b63b0;
_Static_assert(offsetof(cls_105b63b0, base_105a2b50) == 0x8, "cls_105b63b0.base_105a2b50 offset");
_Static_assert(offsetof(cls_105b63b0, base_1059e4e0) == 0x0, "cls_105b63b0.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105b63b0, base_1059e478) == 0x4, "cls_105b63b0.base_1059e478 offset");
_Static_assert(sizeof(cls_105b63b0) == 0x58, "cls_105b63b0 size");

typedef struct cls_105b6424 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint8_t _tail[0x20c];
} cls_105b6424;

typedef struct cls_105b6554 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
} cls_105b6554;

typedef struct cls_105b6858 {
  uint8_t _pad_0x0[0x1c];
  uint32_t field_0x1c;
  uint8_t _tail[0x3c];
} cls_105b6858;

typedef struct cls_105b68b0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
} cls_105b68b0;

typedef struct cls_105b68e8 {
  uint32_t field_0x0;
  uint8_t _tail[0x10];
} cls_105b68e8;

typedef struct cls_105b6938 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105b6938;
_Static_assert(offsetof(cls_105b6938, base_1059e4e0) == 0x0, "cls_105b6938.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105b6938) == 0x10, "cls_105b6938 size");

typedef struct cls_105b6980 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105b6980;

typedef struct cls_105b69b0 {
  union { cls_105b6a50 base_105b6a50; uint32_t field_0x0; };
  uint32_t field_0x4;
} cls_105b69b0;
_Static_assert(offsetof(cls_105b69b0, base_105b6a50) == 0x0, "cls_105b69b0.base_105b6a50 offset");
_Static_assert(sizeof(cls_105b69b0) == 0x8, "cls_105b69b0 size");

typedef struct cls_105b6a10 {
  uint32_t field_0x0;
} cls_105b6a10;


typedef struct cls_105b6aa0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t field_0xc;
  uint8_t _pad_0xd[0x3];
} cls_105b6aa0;

typedef struct cls_105b6ac8 {
  union { cls_105b6a50 base_105b6a50; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
} cls_105b6ac8;
_Static_assert(offsetof(cls_105b6ac8, base_105b6a50) == 0x0, "cls_105b6ac8.base_105b6a50 offset");
_Static_assert(sizeof(cls_105b6ac8) == 0xc, "cls_105b6ac8 size");

typedef struct cls_105b6d94 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x4; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x8; };
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x4];
  uint8_t field_0x18;
  uint8_t _pad_18_field_0x18[3];
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x8];
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
} cls_105b6d94;
_Static_assert(offsetof(cls_105b6d94, base_1059e4e0) == 0x0, "cls_105b6d94.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105b6d94, base_1059e458) == 0x4, "cls_105b6d94.base_1059e458 offset");
_Static_assert(offsetof(cls_105b6d94, base_1059e478) == 0x8, "cls_105b6d94.base_1059e478 offset");
_Static_assert(sizeof(cls_105b6d94) == 0x4c, "cls_105b6d94 size");

typedef struct cls_105b6e2c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x23c];
} cls_105b6e2c;

typedef struct cls_105b6e5c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x4; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x8; };
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint8_t field_0x18;
  uint8_t _pad_0x19[0x3];
  uint32_t field_0x1c;
} cls_105b6e5c;
_Static_assert(offsetof(cls_105b6e5c, base_1059e4e0) == 0x0, "cls_105b6e5c.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105b6e5c, base_1059e458) == 0x4, "cls_105b6e5c.base_1059e458 offset");
_Static_assert(offsetof(cls_105b6e5c, base_1059e478) == 0x8, "cls_105b6e5c.base_1059e478 offset");
_Static_assert(sizeof(cls_105b6e5c) == 0x20, "cls_105b6e5c size");

typedef struct cls_105b703c {
  uint8_t _pad_0x0[0x10];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
} cls_105b703c;

typedef struct cls_105b709c {
  uint8_t _pad_0x0[0x10];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
} cls_105b709c;

typedef struct cls_105b719c {
  uint8_t _pad_0x0[0x10];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
} cls_105b719c;

typedef struct cls_105b71d4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x8];
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint8_t field_0x16;
  uint8_t field_0x17;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x8];
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
} cls_105b71d4;

typedef struct cls_105b7288 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0xc];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
} cls_105b7288;

typedef struct cls_105b72e0 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0xc];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
} cls_105b72e0;

typedef struct cls_105b73a8 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x8];
  uint8_t field_0x14;
  uint8_t _pad_0x15[0x3];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint8_t _tail[0x30];
} cls_105b73a8;

typedef struct cls_105b7418 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105b7418;

typedef struct cls_105b7448 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
} cls_105b7448;

typedef struct cls_105b7458 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105b7458;

typedef struct cls_105b7498 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105b7498;

typedef struct cls_105b74d8 {
  uint32_t field_0x0;
} cls_105b74d8;

typedef struct cls_105b7500 {
  uint32_t field_0x0;
} cls_105b7500;

typedef struct cls_105b7588 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x14];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x4];
  uint32_t field_0x20;
} cls_105b7588;

typedef struct cls_105b75f8 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x14];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x4];
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t _pad_0x22[0x2];
  uint32_t field_0x24;
} cls_105b75f8;

typedef struct cls_105b7620 {
  uint8_t _pad_0x0[0x18];
  uint32_t field_0x18;
  uint8_t _tail[0xc];
} cls_105b7620;

typedef struct cls_105b7648 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x14];
  uint32_t field_0x18;
  uint8_t _tail[0x4];
} cls_105b7648;

typedef struct cls_105b7670 {
  uint8_t _pad_0x0[0x18];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x4];
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
} cls_105b7670;

typedef struct cls_105b7698 {
  uint8_t _pad_0x0[0x18];
  uint32_t field_0x18;
  uint8_t _tail[0xc];
} cls_105b7698;

typedef struct cls_105b76c0 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x14];
  uint32_t field_0x18;
  uint8_t _tail[0xc];
} cls_105b76c0;

typedef struct cls_105b76e8 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x14];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x4];
  uint32_t field_0x20;
  uint32_t field_0x24;
} cls_105b76e8;

typedef struct cls_105b7730 {
  uint32_t field_0x0;
} cls_105b7730;

typedef struct cls_105b7748 {
  uint8_t _pad_0x0[0x18];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t field_0x21;
  uint8_t _pad_0x22[0x2];
  uint32_t field_0x24;
  uint32_t field16_0x28;
  uint32_t field17_0x2c;
  uint32_t field18_0x30;
  uint32_t field22_0x34;
} cls_105b7748;

typedef struct cls_105b7770 {
  uint8_t _pad_0x0[0x18];
  uint32_t field_0x18;
  uint8_t _tail[0xc];
} cls_105b7770;

typedef struct cls_105b7798 {
  uint8_t _pad_0x0[0x18];
  uint32_t field_0x18;
  uint8_t _tail[0xc];
} cls_105b7798;

typedef struct cls_105b77c0 {
  uint8_t _pad_0x0[0x18];
  uint32_t field_0x18;
  uint8_t _tail[0xc];
} cls_105b77c0;

typedef struct cls_105b77e8 {
  uint8_t _pad_0x0[0x18];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x4];
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
} cls_105b77e8;

typedef struct cls_105b7810 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t field_0x14;
  uint8_t _pad_0x15[0x3];
  uint32_t field_0x18;
} cls_105b7810;

typedef struct cls_105b7838 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105b7838;

typedef struct cls_105b7994 {
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x0;
      uint8_t _pad_0x4[0xc];
      uint32_t field_0x10;
    };
  };
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x14; };
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x4];
  uint32_t field_0x24;
  uint8_t field_0x28;
  uint8_t _pad_0x29[0x3];
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x4];
  uint32_t field_0x34;
  uint8_t field_0x38;
  uint8_t _pad_0x39[0x3];
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint8_t field_0x54;
  uint8_t _pad_54_field_0x54[3];
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
} cls_105b7994;
_Static_assert(offsetof(cls_105b7994, base_105a2c1c) == 0x0, "cls_105b7994.base_105a2c1c offset");
_Static_assert(offsetof(cls_105b7994, base_1059e4e0) == 0x14, "cls_105b7994.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105b7994) == 0x6c, "cls_105b7994 size");

typedef struct cls_105b7d6c {
  uint32_t field_0x0;
  uint32_t field1_0x4;
  uint32_t field2_0x8;
  uint32_t field3_0xc;
} cls_105b7d6c;

typedef struct cls_105b7da4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
} cls_105b7da4;

typedef struct cls_105b7dfc {
  union {
    cls_105b7e2c base_105b7e2c;
    struct {
    uint8_t _pad_0x0[0x4];
    uint8_t field_0x4;
    uint8_t _pad_0x5[0x3];
    uint32_t field_0x8;
    };
  };
} cls_105b7dfc;
_Static_assert(offsetof(cls_105b7dfc, base_105b7e2c) == 0, "cls_105b7dfc.base_105b7e2c offset");

typedef struct cls_105b7e14 {
  union {
    cls_105b7e2c base_105b7e2c;
    struct {
    uint8_t _pad_0x0[0x8];
    uint32_t field_0x8;
    };
  };
} cls_105b7e14;
_Static_assert(offsetof(cls_105b7e14, base_105b7e2c) == 0, "cls_105b7e14.base_105b7e2c offset");


typedef struct cls_105b7e7c {
  union {
    cls_105b7e2c base_105b7e2c;
    struct {
    uint8_t _pad_0x0[0x8];
    uint32_t field_0x8;
    };
  };
} cls_105b7e7c;
_Static_assert(offsetof(cls_105b7e7c, base_105b7e2c) == 0, "cls_105b7e7c.base_105b7e2c offset");

typedef struct cls_105b7e94 {
  union {
    cls_105b7e2c base_105b7e2c;
    struct {
    uint8_t _pad_0x0[0x8];
    uint32_t field_0x8;
    };
  };
} cls_105b7e94;
_Static_assert(offsetof(cls_105b7e94, base_105b7e2c) == 0, "cls_105b7e94.base_105b7e2c offset");

typedef struct cls_105b7eac {
  union {
    cls_105b7e2c base_105b7e2c;
    struct {
    uint8_t _pad_0x0[0x8];
    uint32_t field_0x8;
    };
  };
} cls_105b7eac;
_Static_assert(offsetof(cls_105b7eac, base_105b7e2c) == 0, "cls_105b7eac.base_105b7e2c offset");


typedef struct cls_105b7f08 {
  uint32_t field_0x0;
  uint32_t field1_0x4;
  uint32_t field2_0x8;
  uint32_t field3_0xc;
  uint32_t field4_0x10;
  uint32_t field5_0x14;
  uint32_t field6_0x18;
} cls_105b7f08;

typedef struct cls_105b7f20 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
} cls_105b7f20;

typedef struct cls_105b7f38 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x4];
  uint32_t field_0x18;
} cls_105b7f38;

typedef struct cls_105b7f50 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x8];
  uint32_t field_0x18;
} cls_105b7f50;

typedef struct cls_105b7f68 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x4;
      uint8_t _pad_0x8[0xc];
      uint32_t field_0x14;
    };
  };
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x4];
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x4];
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x4];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
} cls_105b7f68;
_Static_assert(offsetof(cls_105b7f68, base_105a2c1c) == 0x4, "cls_105b7f68.base_105a2c1c offset");
_Static_assert(offsetof(cls_105b7f68, base_1059e4e0) == 0x0, "cls_105b7f68.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105b7f68) == 0x48, "cls_105b7f68 size");

typedef struct cls_105b8160 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
} cls_105b8160;

typedef struct cls_105b81b0 {
  uint32_t field_0x0;
  uint32_t field1_0x4;
  uint32_t field2_0x8;
  uint32_t field3_0xc;
  uint32_t field4_0x10;
  uint32_t field5_0x14;
  uint32_t field6_0x18;
  uint32_t field7_0x1c;
} cls_105b81b0;

typedef struct cls_105b8204 {
  uint32_t field_0x0;
  uint8_t _tail[0x244];
} cls_105b8204;

typedef struct cls_105b8234 {
  uint32_t field_0x0;
} cls_105b8234;

typedef struct cls_105b827c {
  uint32_t field_0x0;
} cls_105b827c;

typedef struct cls_105b82fc {
  uint32_t field_0x0;
} cls_105b82fc;

typedef struct cls_105b8354 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x10];
  uint32_t field_0x18;
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x1c;
      uint8_t _pad_0x20[0xc];
      uint32_t field_0x2c;
    };
  };
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x8];
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint8_t _pad_0x4c[0x4];
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint8_t _tail[0xf50];
} cls_105b8354;
_Static_assert(offsetof(cls_105b8354, base_105a2c1c) == 0x1c, "cls_105b8354.base_105a2c1c offset");

typedef struct cls_105b857c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105b857c;

typedef struct cls_105b8a04 {
  union { cls_1059e478 base_1059e478; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x8];
  uint32_t field_0x10;
  uint8_t _tail[0x860];
} cls_105b8a04;
_Static_assert(offsetof(cls_105b8a04, base_1059e478) == 0x0, "cls_105b8a04.base_1059e478 offset");
_Static_assert(sizeof(cls_105b8a04) == 0x874, "cls_105b8a04 size");

typedef struct cls_105b8a9c {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint8_t _tail[0xa4];
} cls_105b8a9c;

typedef struct cls_105b8bc4 {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint8_t _tail[0xa4];
} cls_105b8bc4;

typedef struct cls_105b9274 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x8; };
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x4];
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x14];
  uint32_t field_0x44;
  uint32_t field_0x48;
} cls_105b9274;
_Static_assert(offsetof(cls_105b9274, base_1059e4e0) == 0x0, "cls_105b9274.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105b9274, base_1059e478) == 0x4, "cls_105b9274.base_1059e478 offset");
_Static_assert(offsetof(cls_105b9274, base_1059e458) == 0x8, "cls_105b9274.base_1059e458 offset");
_Static_assert(sizeof(cls_105b9274) == 0x4c, "cls_105b9274 size");

typedef struct cls_105b931c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x23c];
} cls_105b931c;

typedef struct cls_105b934c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint8_t _tail[0x1f9];
} cls_105b934c;

typedef struct cls_105b93b8 {
  union { cls_1059e478 base_1059e478; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x8d4];
} cls_105b93b8;
_Static_assert(offsetof(cls_105b93b8, base_1059e478) == 0x0, "cls_105b93b8.base_1059e478 offset");
_Static_assert(sizeof(cls_105b93b8) == 0x8d8, "cls_105b93b8 size");

typedef struct cls_105b9400 {
  uint32_t field_0x0;
  uint16_t field_0x4;
  uint16_t field_0x6;
  uint32_t field_0x8;
  uint8_t field_0xc;
  uint8_t field_0xd;
  uint8_t field_0xe;
  uint8_t field_0xf;
  uint8_t _pad_0x10[0x9];
  uint8_t field_0x19;
  uint8_t _pad_0x1a[0x2];
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x4];
  uint8_t field_0x28;
  uint8_t _pad_0x29[0x3];
  uint32_t field_0x2c;
  uint8_t field_0x30;
  uint8_t field_0x31;
  uint8_t field_0x32;
  uint8_t field_0x33;
  uint8_t field_0x34;
  uint8_t _pad_0x35[0xe3];
  uint32_t field_0x118;
  uint32_t field_0x11c;
  uint32_t field_0x120;
  uint32_t field_0x124;
  uint32_t field_0x128;
  uint8_t _pad_0x12c[0xa0];
  uint32_t field_0x1cc;
  uint8_t _pad_0x1d0[0x4];
  uint16_t field_0x1d4;
  uint8_t field_0x1d6;
  uint8_t field_0x1d7;
  uint32_t field_0x1d8;
} cls_105b9400;

typedef struct cls_105b9410 {
  union { cls_1059e478 base_1059e478; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x9c];
} cls_105b9410;
_Static_assert(offsetof(cls_105b9410, base_1059e478) == 0x0, "cls_105b9410.base_1059e478 offset");
_Static_assert(sizeof(cls_105b9410) == 0xa0, "cls_105b9410 size");

typedef struct cls_105b9458 {
  union {
    cls_10557c88_hdr base_10557c88;
    struct {
    uint8_t _pad_0x0[0x10];
    uint32_t field_0x10;
    };
  };
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x4];
  uint32_t field_0x34;
  uint8_t field_0x38;
  uint8_t _pad_0x39[0x1];
  uint8_t field_0x3a;
  uint8_t _pad_0x3b[0x1d5];
  uint8_t field_0x210;
  uint8_t _pad_0x211[0x3];
} cls_105b9458;
_Static_assert(offsetof(cls_105b9458, base_10557c88) == 0, "cls_105b9458.base_10557c88 offset");

typedef struct cls_105b9574 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x4;
      uint8_t _pad_0x8[0xc];
      uint32_t field_0x14;
    };
  };
  union { cls_1059e478 base_1059e478; uint32_t field_0x18; };
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x14];
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x4];
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint8_t _pad_0x48[0xc];
  uint32_t field_0x54;
  uint8_t _pad_0x58[0x6c];
  uint32_t field_0xc4;
  uint8_t _pad_0xc8[0x120];
  uint32_t field_0x1e8;
  uint8_t _tail[0x2e];
} cls_105b9574;
_Static_assert(offsetof(cls_105b9574, base_105a2c1c) == 0x4, "cls_105b9574.base_105a2c1c offset");
_Static_assert(offsetof(cls_105b9574, base_1059e4e0) == 0x0, "cls_105b9574.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105b9574, base_1059e478) == 0x18, "cls_105b9574.base_1059e478 offset");
_Static_assert(sizeof(cls_105b9574) == 0x21c, "cls_105b9574 size");

typedef struct cls_105b9634 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105b9634;

typedef struct cls_105b9664 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t field_0x24;
  uint8_t _pad_0x25[0x3];
  uint32_t field_0x28;
} cls_105b9664;

typedef struct cls_105b9674 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x18];
    };
  };
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x10];
  uint32_t field_0x38;
  uint8_t _pad_0x3c[0x28];
  uint32_t field_0x64;
} cls_105b9674;
_Static_assert(offsetof(cls_105b9674, base_105a2b50) == 0x8, "cls_105b9674.base_105a2b50 offset");
_Static_assert(offsetof(cls_105b9674, base_1059e4e0) == 0x0, "cls_105b9674.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105b9674, base_1059e478) == 0x4, "cls_105b9674.base_1059e478 offset");
_Static_assert(sizeof(cls_105b9674) == 0x68, "cls_105b9674 size");

typedef struct cls_105b96e4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105b96e4;

typedef struct cls_105b9714 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_105b9714;

typedef struct cls_105b9724 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t field_0x10;
  uint8_t _pad_0x11[0x3];
  uint32_t field_0x14;
} cls_105b9724;

typedef struct cls_105b9734 {
  uint32_t field_0x0;
  uint32_t field_0x4;
} cls_105b9734;

typedef struct cls_105b979c {
  union { cls_1059e100 base_1059e100; uint32_t field_0x0; };
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x4;
      uint8_t _pad_0x8[0xc];
      uint32_t field_0x14;
    };
  };
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x4];
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x14];
  uint32_t field_0x38;
  uint32_t field_0x3c;
} cls_105b979c;
_Static_assert(offsetof(cls_105b979c, base_105a2c1c) == 0x4, "cls_105b979c.base_105a2c1c offset");
_Static_assert(offsetof(cls_105b979c, base_1059e100) == 0x0, "cls_105b979c.base_1059e100 offset");
_Static_assert(sizeof(cls_105b979c) == 0x40, "cls_105b979c size");

typedef struct cls_105b989c {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x5];
  uint8_t field_0x9;
  uint8_t _pad_0xa[0x2];
  uint32_t field_0xc;
  uint8_t _tail[0xa4];
} cls_105b989c;

typedef struct cls_105b999c {
  uint32_t field_0x0;
  uint32_t field1_0x4;
  uint32_t field2_0x8;
  uint32_t field3_0xc;
  uint32_t field4_0x10;
  uint32_t field5_0x14;
  uint32_t field6_0x18;
  uint32_t field7_0x1c;
  uint8_t field8_0x20;
  uint8_t field9_0x21;
  uint8_t _pad_0x22[0x2];
  uint32_t field12_0x24;
} cls_105b999c;

typedef struct cls_105b99ec {
  uint32_t field_0x0;
  uint8_t field1_0x4;
  uint8_t field2_0x5;
  uint8_t field_0x6;
  uint8_t _pad_0x7[0x1];
  uint32_t field5_0x8;
  uint8_t field6_0xc;
  uint8_t _pad_0xd[0x3];
  uint32_t field7_0x10;
} cls_105b99ec;

typedef struct cls_105b9a3c {
  uint32_t field_0x0;
  uint32_t field1_0x4;
  uint32_t field2_0x8;
  uint32_t field3_0xc;
} cls_105b9a3c;

typedef struct cls_105b9a6c {
  uint8_t _pad_0x0[0x28];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
} cls_105b9a6c;

typedef struct cls_105b9a7c {
  uint32_t field_0x0;
} cls_105b9a7c;

typedef struct cls_105b9aac {
  uint32_t field_0x0;
  uint8_t field_0x4;
  uint8_t _pad_0x5[0x3];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
} cls_105b9aac;

typedef struct cls_105b9afc {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint8_t _tail[0x230];
} cls_105b9afc;

typedef struct cls_105b9b2c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105b9b2c;

typedef struct cls_105b9bd0 {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x4];
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x4];
  uint32_t field_0x18;
  uint32_t field_0x1c;
} cls_105b9bd0;
_Static_assert(offsetof(cls_105b9bd0, base_1059e87c) == 0x0, "cls_105b9bd0.base_1059e87c offset");
_Static_assert(sizeof(cls_105b9bd0) == 0x20, "cls_105b9bd0 size");

typedef struct cls_105b9e6c {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
} cls_105b9e6c;
_Static_assert(offsetof(cls_105b9e6c, base_1059e87c) == 0x0, "cls_105b9e6c.base_1059e87c offset");
_Static_assert(sizeof(cls_105b9e6c) == 0x18, "cls_105b9e6c size");

typedef struct cls_105ba0ac {
  uint8_t _pad_0x0[0x1c];
  uint32_t field_0x1c;
} cls_105ba0ac;

typedef struct cls_105ba0cc {
  uint8_t _pad_0x0[0x2f8];
  uint32_t field_0x2f8;
  uint8_t _pad_0x2fc[0x220];
  uint32_t field_0x51c;
  uint8_t _pad_0x520[0xc];
  uint32_t field_0x52c;
  uint8_t _pad_0x530[0xc0];
  uint32_t field_0x5f0;
  uint8_t _pad_0x5f4[0x44];
  uint32_t field_0x638;
  uint32_t field_0x63c;
  uint8_t _pad_0x640[0x264];
  uint32_t field_0x8a4;
  uint8_t _pad_0x8a8[0xe0];
  uint32_t field_0x988;
  uint8_t _pad_0x98c[0x118];
  uint32_t field_0xaa4;
  uint8_t _pad_0xaa8[0x24];
  uint32_t field_0xacc;
  uint8_t _pad_0xad0[0x24];
  uint32_t field_0xaf4;
  uint8_t _pad_0xaf8[0x2e0];
  uint32_t field_0xdd8;
  uint32_t field_0xddc;
  uint32_t field_0xde0;
  uint8_t _pad_0xde4[0xb4];
  uint32_t field_0xe98;
} cls_105ba0cc;

typedef struct cls_105ba124 {
  uint8_t _pad_0x0[0xde0];
  uint32_t field_0xde0;
  uint32_t field_0xde4;
  uint8_t _pad_0xde8[0x1c];
  uint32_t field_0xe04;
  uint8_t _pad_0xe08[0x20];
  uint32_t field_0xe28;
  uint8_t _tail[0x70];
} cls_105ba124;

typedef struct cls_105bb0b8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t field_0x10;
  uint8_t _pad_0x11[0x3];
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
} cls_105bb0b8;

typedef struct cls_105bb0ec {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x10];
  uint32_t field_0x18;
  union {
    cls_105a2c1c base_105a2c1c;
    struct {
      uint32_t field_0x1c;
      uint8_t _pad_0x20[0xc];
      uint32_t field_0x2c;
    };
  };
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x8];
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint8_t field_0x5c;
  uint8_t field_0x5d;
  uint8_t field_0x5e;
  uint8_t field_0x5f;
  uint32_t field_0x60;
  uint8_t field46_0x64;
  uint8_t field_0x65;
  uint16_t field_0x66;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint32_t field_0x8c;
  union { uint32_t w; struct { uint8_t field59_0x90, field_0x91, field_0x92, field_0x93; } b; } field_0x90;
  uint8_t field_0x94;
  uint8_t _pad_94_field_0x94[3];
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint8_t _tail[0xf18];
} cls_105bb0ec;
_Static_assert(offsetof(cls_105bb0ec, base_105a2c1c) == 0x1c, "cls_105bb0ec.base_105a2c1c offset");

typedef struct cls_105bb2e4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _tail[0x240];
} cls_105bb2e4;

typedef struct cls_105bb314 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x10];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x10];
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x4];
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x2c];
  uint32_t field_0x70;
  uint8_t _pad_0x74[0xc];
  uint32_t field_0x80;
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint8_t _pad_0x8c[0xc];
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint8_t _tail[0xf18];
} cls_105bb314;

typedef struct cls_105bb69c {
  union { cls_1059e87c base_1059e87c; struct { uint32_t field_0x0; uint8_t _pad_0x4[0x4]; }; };
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
} cls_105bb69c;
_Static_assert(offsetof(cls_105bb69c, base_1059e87c) == 0x0, "cls_105bb69c.base_1059e87c offset");
_Static_assert(sizeof(cls_105bb69c) == 0x10, "cls_105bb69c size");

typedef struct cls_105bb920 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    uint8_t _pad_0x8[0xc];
    uint32_t field_0x14;
    };
  };
  uint32_t field_0x18;
} cls_105bb920;
_Static_assert(offsetof(cls_105bb920, base_105bbbb4) == 0, "cls_105bb920.base_105bbbb4 offset");


typedef struct cls_105bbeb0 {
  uint32_t field_0x0;
  uint16_t field_0x4;
  uint8_t _pad_0x6[0x2];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
} cls_105bbeb0;

typedef struct cls_105bc1c4 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x34];
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
} cls_105bc1c4;

typedef struct cls_105bc4d8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x10];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint8_t _pad_0x2c[0x8];
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint8_t _pad_0x3c[0x4];
  uint32_t field_0x40;
  uint8_t field_0x44;
  uint8_t _pad_0x45[0x3];
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint8_t field_0x5c;
  uint8_t _pad_0x5d[0x3];
  uint32_t field_0x60;
  uint16_t field_0x64;
  uint16_t field_0x66;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
} cls_105bc4d8;

typedef struct cls_105bca40 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint8_t _tail[0x8];
} cls_105bca40;

typedef struct cls_105bce58 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
} cls_105bce58;

typedef struct cls_105bd140 {
  uint8_t _pad_0x0[0x8];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint16_t field_0x10;
  uint8_t _pad_0x12[0x2];
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
} cls_105bd140;

typedef struct cls_105bd454 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    uint8_t _pad_0x8[0x8];
    uint32_t field_0x10;
    uint32_t field_0x14;
    };
  };
} cls_105bd454;
_Static_assert(offsetof(cls_105bd454, base_105bbbb4) == 0, "cls_105bd454.base_105bbbb4 offset");

typedef struct cls_105bd6c8 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    uint8_t _pad_0x8[0x8];
    uint32_t field_0x10;
    uint32_t field_0x14;
    };
  };
} cls_105bd6c8;
_Static_assert(offsetof(cls_105bd6c8, base_105bbbb4) == 0, "cls_105bd6c8.base_105bbbb4 offset");

typedef struct cls_105bd93c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
} cls_105bd93c;

typedef struct cls_105bdba0 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    uint8_t _pad_0x8[0xc];
    uint32_t field_0x14;
    };
  };
} cls_105bdba0;
_Static_assert(offsetof(cls_105bdba0, base_105bbbb4) == 0, "cls_105bdba0.base_105bbbb4 offset");

typedef struct cls_105bde1c {
  uint8_t _pad_0x0[0x8];
  uint32_t field_0x8;
  uint16_t field_0xc;
  uint8_t _pad_0xe[0x2];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
} cls_105bde1c;

typedef struct cls_105be0a0 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0xc];
    uint32_t field_0x10;
    uint32_t field_0x14;
    };
  };
} cls_105be0a0;
_Static_assert(offsetof(cls_105be0a0, base_105bbbb4) == 0, "cls_105be0a0.base_105bbbb4 offset");

typedef struct cls_105be3a8 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    uint32_t field_0x8;
    uint8_t _pad_0xc[0x8];
    uint32_t field_0x14;
    };
  };
} cls_105be3a8;
_Static_assert(offsetof(cls_105be3a8, base_105bbbb4) == 0, "cls_105be3a8.base_105bbbb4 offset");

typedef struct cls_105be63c {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    uint32_t field_0x8;
    uint8_t _pad_0xc[0x4];
    uint32_t field_0x10;
    uint32_t field_0x14;
    };
  };
  uint32_t field_0x18;
  uint32_t field_0x1c;
} cls_105be63c;
_Static_assert(offsetof(cls_105be63c, base_105bbbb4) == 0, "cls_105be63c.base_105bbbb4 offset");

typedef struct cls_105be9a0 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x4];
    uint32_t field_0x8;
    uint32_t field_0xc;
    uint32_t field_0x10;
    uint32_t field_0x14;
    };
  };
} cls_105be9a0;
_Static_assert(offsetof(cls_105be9a0, base_105bbbb4) == 0, "cls_105be9a0.base_105bbbb4 offset");

typedef struct cls_105bec34 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    uint8_t _pad_0x8[0xc];
    uint32_t field_0x14;
    };
  };
  uint32_t field_0x18;
  uint32_t field_0x1c;
} cls_105bec34;
_Static_assert(offsetof(cls_105bec34, base_105bbbb4) == 0, "cls_105bec34.base_105bbbb4 offset");

typedef struct cls_105befcc {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    uint32_t field_0x8;
    uint8_t _pad_0xc[0x4];
    uint32_t field_0x10;
    uint32_t field_0x14;
    };
  };
  uint32_t field_0x18;
} cls_105befcc;
_Static_assert(offsetof(cls_105befcc, base_105bbbb4) == 0, "cls_105befcc.base_105bbbb4 offset");

typedef struct cls_105bf240 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    uint32_t field_0x14;
    };
  };
} cls_105bf240;
_Static_assert(offsetof(cls_105bf240, base_105bbbb4) == 0, "cls_105bf240.base_105bbbb4 offset");

typedef struct cls_105bf53c {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x4];
    uint32_t field_0x8;
    uint8_t _pad_0xc[0x8];
    uint32_t field_0x14;
    };
  };
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
} cls_105bf53c;
_Static_assert(offsetof(cls_105bf53c, base_105bbbb4) == 0, "cls_105bf53c.base_105bbbb4 offset");

typedef struct cls_105bf838 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x4];
    uint32_t field_0x8;
    uint8_t _pad_0xc[0x4];
    uint32_t field_0x10;
    uint32_t field_0x14;
    };
  };
  uint32_t field_0x18;
} cls_105bf838;
_Static_assert(offsetof(cls_105bf838, base_105bbbb4) == 0, "cls_105bf838.base_105bbbb4 offset");

typedef struct cls_105bfd6c {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint8_t _tail[0x18];
} cls_105bfd6c;

typedef struct cls_105c0074 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint16_t field_0x14;
  uint8_t field_0x16;
  uint8_t field_0x17;
  uint32_t field_0x18;
} cls_105c0074;

typedef struct cls_105c1150 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x4];
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x4];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
} cls_105c1150;

typedef struct cls_105c11c8 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
} cls_105c11c8;

typedef struct cls_105c1218 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
} cls_105c1218;

typedef struct cls_105c1268 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105c1268;

typedef struct cls_105c12a0 {
  uint32_t field_0x0;
} cls_105c12a0;

typedef struct cls_105c1344 {
  union { cls_1059e100 base_1059e100; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x28];
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x4];
  uint32_t field_0x34;
} cls_105c1344;
_Static_assert(offsetof(cls_105c1344, base_1059e100) == 0x0, "cls_105c1344.base_1059e100 offset");
_Static_assert(sizeof(cls_105c1344) == 0x38, "cls_105c1344 size");

typedef struct cls_105c136c {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x5];
  uint8_t field_0x9;
  uint8_t _pad_0xa[0x2];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x8];
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x8];
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x8];
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint8_t _tail[0x70];
} cls_105c136c;

typedef struct cls_105c14c8 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x23c];
} cls_105c14c8;

typedef struct cls_105c1610 {
  union { cls_1059e100 base_1059e100; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x8; };
  union { cls_1059e4b0 base_1059e4b0; uint32_t field_0xc; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x10;
      uint8_t _pad_0x14[0x18];
    };
  };
  uint32_t field_0x2c;
  uint8_t _pad_0x30[0x8];
  uint32_t field_0x38;
  union {
    uint16_t field_0x3c_u16[8];
    struct {
      uint32_t field_0x3c;
      uint8_t _pad_0x40[0xc];
    };
  };
  uint8_t _pad_0x4c[0x130];
  uint16_t field_0x17c;
  uint8_t _pad_0x17e[0x2];
  uint32_t field_0x180;
  uint32_t field_0x184;
  uint32_t field_0x188;
} cls_105c1610;
_Static_assert(offsetof(cls_105c1610, base_105a2b50) == 0x10, "cls_105c1610.base_105a2b50 offset");
_Static_assert(offsetof(cls_105c1610, base_1059e100) == 0x0, "cls_105c1610.base_1059e100 offset");
_Static_assert(offsetof(cls_105c1610, base_1059e478) == 0x4, "cls_105c1610.base_1059e478 offset");
_Static_assert(offsetof(cls_105c1610, base_1059e458) == 0x8, "cls_105c1610.base_1059e458 offset");
_Static_assert(offsetof(cls_105c1610, base_1059e4b0) == 0xc, "cls_105c1610.base_1059e4b0 offset");
_Static_assert(sizeof(cls_105c1610) == 0x18c, "cls_105c1610 size");

typedef struct cls_105c2050 {
  union { cls_1059e490 base_1059e490; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x8; };
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
} cls_105c2050;
_Static_assert(offsetof(cls_105c2050, base_1059e490) == 0x0, "cls_105c2050.base_1059e490 offset");
_Static_assert(offsetof(cls_105c2050, base_1059e478) == 0x4, "cls_105c2050.base_1059e478 offset");
_Static_assert(offsetof(cls_105c2050, base_1059e458) == 0x8, "cls_105c2050.base_1059e458 offset");
_Static_assert(sizeof(cls_105c2050) == 0x1c, "cls_105c2050 size");

typedef struct cls_105c20d0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105c20d0;

typedef struct cls_105c2120 {
  uint8_t _pad_0x0[0x4];
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x4];
  uint32_t field_0x10;
  uint8_t _tail[0x70];
} cls_105c2120;

typedef struct cls_105c23c4 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    uint32_t field_0x14;
    };
  };
  uint32_t field_0x18;
} cls_105c23c4;
_Static_assert(offsetof(cls_105c23c4, base_105bbbb4) == 0, "cls_105c23c4.base_105bbbb4 offset");

typedef struct cls_105c26f0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x14];
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t _pad_0x40[0x50];
  uint32_t field_0x90;
  uint8_t _tail[0x1b4];
} cls_105c26f0;

typedef struct cls_105c2720 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_105c2a40 base_105c2a40; uint32_t field_0x4; };
  uint32_t field_0x8;
} cls_105c2720;
_Static_assert(offsetof(cls_105c2720, base_1059e4e0) == 0x0, "cls_105c2720.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105c2720, base_105c2a40) == 0x4, "cls_105c2720.base_105c2a40 offset");
_Static_assert(sizeof(cls_105c2720) == 0xc, "cls_105c2720 size");

typedef struct cls_105c2968 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_105c2a40 base_105c2a40; uint32_t field_0x4; };
  uint32_t field_0x8;
} cls_105c2968;
_Static_assert(offsetof(cls_105c2968, base_1059e4e0) == 0x0, "cls_105c2968.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105c2968, base_105c2a40) == 0x4, "cls_105c2968.base_105c2a40 offset");
_Static_assert(sizeof(cls_105c2968) == 0xc, "cls_105c2968 size");

typedef struct cls_105c29b0 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_105c2a40 base_105c2a40; uint32_t field_0x4; };
  uint32_t field_0x8;
} cls_105c29b0;
_Static_assert(offsetof(cls_105c29b0, base_1059e4e0) == 0x0, "cls_105c29b0.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105c29b0, base_105c2a40) == 0x4, "cls_105c29b0.base_105c2a40 offset");
_Static_assert(sizeof(cls_105c29b0) == 0xc, "cls_105c29b0 size");

typedef struct cls_105c29f8 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_105c2a40 base_105c2a40; uint32_t field_0x4; };
  uint32_t field_0x8;
} cls_105c29f8;
_Static_assert(offsetof(cls_105c29f8, base_1059e4e0) == 0x0, "cls_105c29f8.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105c29f8, base_105c2a40) == 0x4, "cls_105c29f8.base_105c2a40 offset");
_Static_assert(sizeof(cls_105c29f8) == 0xc, "cls_105c29f8 size");


typedef struct cls_105c2a58 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_105c2a40 base_105c2a40; uint32_t field_0x4; };
  uint32_t field_0x8;
} cls_105c2a58;
_Static_assert(offsetof(cls_105c2a58, base_1059e4e0) == 0x0, "cls_105c2a58.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105c2a58, base_105c2a40) == 0x4, "cls_105c2a58.base_105c2a40 offset");
_Static_assert(sizeof(cls_105c2a58) == 0xc, "cls_105c2a58 size");

typedef struct cls_105c2b6c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x8];
  uint32_t field_0x10;
  uint8_t _pad_0x14[0x8];
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x8];
  uint32_t field_0x28;
  uint8_t _pad_0x2c[0x8];
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x8];
  uint32_t field_0x40;
  uint8_t _pad_0x44[0x8];
  uint32_t field_0x4c;
  uint8_t _pad_0x50[0x8];
  uint32_t field_0x58;
  uint8_t _pad_0x5c[0x8];
  uint32_t field_0x64;
  uint8_t _pad_0x68[0x8];
  uint32_t field_0x70;
  uint8_t _pad_0x74[0x8];
  uint32_t field_0x7c;
  uint32_t field_0x80;
  uint32_t field_0x84;
  uint32_t field_0x88;
  uint32_t field_0x8c;
  uint32_t field_0x90;
  uint32_t field_0x94;
  uint32_t field_0x98;
  uint32_t field_0x9c;
  uint32_t field_0xa0;
  uint32_t field_0xa4;
  uint32_t field_0xa8;
  uint32_t field_0xac;
  uint32_t field_0xb0;
  uint32_t field_0xb4;
  uint32_t field_0xb8;
  uint32_t field_0xbc;
  uint32_t field_0xc0;
  uint32_t field_0xc4;
  uint32_t field_0xc8;
  uint32_t field_0xcc;
  uint32_t field_0xd0;
  uint32_t field_0xd4;
  uint32_t field_0xd8;
  uint32_t field_0xdc;
  uint32_t field_0xe0;
  uint32_t field_0xe4;
  uint32_t field_0xe8;
  uint32_t field_0xec;
  uint32_t field_0xf0;
} cls_105c2b6c;
_Static_assert(offsetof(cls_105c2b6c, base_1059e4e0) == 0x0, "cls_105c2b6c.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105c2b6c) == 0xf4, "cls_105c2b6c size");

typedef struct cls_105c2b94 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _tail[0x23c];
} cls_105c2b94;

typedef struct cls_105c2be4 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_105c2a40 base_105c2a40; uint32_t field_0x4; };
  uint32_t field_0x8;
} cls_105c2be4;
_Static_assert(offsetof(cls_105c2be4, base_1059e4e0) == 0x0, "cls_105c2be4.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105c2be4, base_105c2a40) == 0x4, "cls_105c2be4.base_105c2a40 offset");
_Static_assert(sizeof(cls_105c2be4) == 0xc, "cls_105c2be4 size");

typedef struct cls_105c2c2c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_105c2a40 base_105c2a40; uint32_t field_0x4; };
  uint32_t field_0x8;
} cls_105c2c2c;
_Static_assert(offsetof(cls_105c2c2c, base_1059e4e0) == 0x0, "cls_105c2c2c.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105c2c2c, base_105c2a40) == 0x4, "cls_105c2c2c.base_105c2a40 offset");
_Static_assert(sizeof(cls_105c2c2c) == 0xc, "cls_105c2c2c size");

typedef struct cls_105c2c74 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_105c2a40 base_105c2a40; uint32_t field_0x4; };
  uint32_t field_0x8;
} cls_105c2c74;
_Static_assert(offsetof(cls_105c2c74, base_1059e4e0) == 0x0, "cls_105c2c74.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105c2c74, base_105c2a40) == 0x4, "cls_105c2c74.base_105c2a40 offset");
_Static_assert(sizeof(cls_105c2c74) == 0xc, "cls_105c2c74 size");

typedef struct cls_105c2cdc {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_105c2a40 base_105c2a40; uint32_t field_0x4; };
  uint32_t field_0x8;
} cls_105c2cdc;
_Static_assert(offsetof(cls_105c2cdc, base_1059e4e0) == 0x0, "cls_105c2cdc.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105c2cdc, base_105c2a40) == 0x4, "cls_105c2cdc.base_105c2a40 offset");
_Static_assert(sizeof(cls_105c2cdc) == 0xc, "cls_105c2cdc size");

typedef struct cls_105c2d24 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x20c];
  uint32_t field_0x214;
  uint8_t _pad_0x218[0x38];
  uint32_t field_0x250;
  uint8_t _pad_0x254[0x214];
  uint32_t field_0x468;
  uint8_t _pad_0x46c[0x250];
  uint32_t field_0x6bc;
  uint8_t _pad_0x6c0[0x12c];
  uint32_t field_0x7ec;
  uint8_t _pad_0x7f0[0x4];
  uint32_t field_0x7f4;
  uint32_t field_0x7f8;
  uint8_t _pad_0x7fc[0x114];
  uint32_t field_0x910;
  uint8_t _pad_0x914[0x250];
  uint32_t field_0xb64;
  uint8_t _pad_0xb68[0x250];
  uint32_t field_0xdb8;
} cls_105c2d24;
_Static_assert(offsetof(cls_105c2d24, base_1059e4e0) == 0x0, "cls_105c2d24.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105c2d24) == 0xdbc, "cls_105c2d24 size");

typedef struct cls_105c2de4 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _tail[0xdb8];
} cls_105c2de4;
_Static_assert(offsetof(cls_105c2de4, base_1059e4e0) == 0x0, "cls_105c2de4.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105c2de4) == 0xdcc, "cls_105c2de4 size");

typedef struct cls_105c2e20 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint32_t field_0x14;
  uint8_t _tail[0x14];
} cls_105c2e20;
_Static_assert(offsetof(cls_105c2e20, base_1059e4e0) == 0x0, "cls_105c2e20.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105c2e20) == 0x2c, "cls_105c2e20 size");

typedef struct cls_105c2e90 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint8_t _pad_0x2c[0x4];
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint8_t _pad_0x38[0xc];
  uint32_t field_0x44;
} cls_105c2e90;
_Static_assert(offsetof(cls_105c2e90, base_1059e4e0) == 0x0, "cls_105c2e90.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105c2e90, base_1059e478) == 0x4, "cls_105c2e90.base_1059e478 offset");
_Static_assert(sizeof(cls_105c2e90) == 0x48, "cls_105c2e90 size");

typedef struct cls_105c39a4 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint8_t field_0x34;
  uint8_t _pad_34_field_0x34[3];
  uint32_t field_0x38;
} cls_105c39a4;
_Static_assert(offsetof(cls_105c39a4, base_1059e4e0) == 0x0, "cls_105c39a4.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105c39a4, base_1059e478) == 0x4, "cls_105c39a4.base_1059e478 offset");
_Static_assert(sizeof(cls_105c39a4) == 0x3c, "cls_105c39a4 size");

typedef struct cls_105c3a34 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _tail[0x14];
} cls_105c3a34;
_Static_assert(offsetof(cls_105c3a34, base_1059e4e0) == 0x0, "cls_105c3a34.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105c3a34) == 0x30, "cls_105c3a34 size");

typedef struct cls_105d3f20 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x2c];
  uint32_t field_0x38;
} cls_105d3f20;
_Static_assert(offsetof(cls_105d3f20, base_1059e4e0) == 0x0, "cls_105d3f20.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d3f20, base_1059e478) == 0x4, "cls_105d3f20.base_1059e478 offset");
_Static_assert(sizeof(cls_105d3f20) == 0x3c, "cls_105d3f20 size");

typedef struct cls_105d40b0 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint32_t field_0x14;
  uint8_t _tail[0x14];
} cls_105d40b0;
_Static_assert(offsetof(cls_105d40b0, base_1059e4e0) == 0x0, "cls_105d40b0.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d40b0) == 0x2c, "cls_105d40b0 size");

typedef struct cls_105d4108 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x20];
  uint32_t field_0x2c;
} cls_105d4108;
_Static_assert(offsetof(cls_105d4108, base_1059e4e0) == 0x0, "cls_105d4108.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d4108, base_1059e478) == 0x4, "cls_105d4108.base_1059e478 offset");
_Static_assert(sizeof(cls_105d4108) == 0x30, "cls_105d4108 size");

typedef struct cls_105d4190 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x100];
  uint32_t field_0x108;
  uint32_t field_0x10c;
  uint32_t field_0x110;
  uint32_t field_0x114;
  uint32_t field_0x118;
} cls_105d4190;
_Static_assert(offsetof(cls_105d4190, base_1059e4e0) == 0x0, "cls_105d4190.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d4190) == 0x11c, "cls_105d4190 size");

typedef struct cls_105d436c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint8_t _tail[0x1c8];
} cls_105d436c;

typedef struct cls_105d47d4 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x20];
  uint32_t field_0x2c;
} cls_105d47d4;
_Static_assert(offsetof(cls_105d47d4, base_1059e4e0) == 0x0, "cls_105d47d4.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d47d4, base_1059e478) == 0x4, "cls_105d47d4.base_1059e478 offset");
_Static_assert(sizeof(cls_105d47d4) == 0x30, "cls_105d47d4 size");

typedef struct cls_105d48e4 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x14];
  uint32_t field_0x34;
  uint8_t _pad_0x38[0x14];
  uint32_t field_0x4c;
  uint8_t _tail[0x14];
} cls_105d48e4;
_Static_assert(offsetof(cls_105d48e4, base_1059e4e0) == 0x0, "cls_105d48e4.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d48e4) == 0x64, "cls_105d48e4 size");

typedef struct cls_105d49dc {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x18];
    };
  };
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint8_t _pad_0x2c[0x4];
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x8];
  uint32_t field_0x3c;
} cls_105d49dc;
_Static_assert(offsetof(cls_105d49dc, base_105a2b50) == 0x8, "cls_105d49dc.base_105a2b50 offset");
_Static_assert(offsetof(cls_105d49dc, base_1059e4e0) == 0x0, "cls_105d49dc.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d49dc, base_1059e478) == 0x4, "cls_105d49dc.base_1059e478 offset");
_Static_assert(sizeof(cls_105d49dc) == 0x40, "cls_105d49dc size");

typedef struct cls_105d4c70 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x14];
  uint16_t field_0x34;   /* stock sth/lduh: decoded image width */
  uint16_t field_0x36;   /* stock sth/lduh: decoded image height */
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t field_0x40;
  uint8_t field_0x41;
  uint8_t field_0x42;
} cls_105d4c70;
_Static_assert(offsetof(cls_105d4c70, base_1059e4e0) == 0x0, "cls_105d4c70.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d4c70) == 0x44, "cls_105d4c70 size");

typedef struct cls_105d4ce8 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
} cls_105d4ce8;
_Static_assert(offsetof(cls_105d4ce8, base_1059e4e0) == 0x0, "cls_105d4ce8.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d4ce8) == 0x4, "cls_105d4ce8 size");

typedef struct cls_105d4d10 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint32_t field_0x14;
  uint8_t _tail[0x14];
} cls_105d4d10;
_Static_assert(offsetof(cls_105d4d10, base_1059e4e0) == 0x0, "cls_105d4d10.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d4d10) == 0x2c, "cls_105d4d10 size");

typedef struct cls_105d4d68 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
} cls_105d4d68;
_Static_assert(offsetof(cls_105d4d68, base_1059e4e0) == 0x0, "cls_105d4d68.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d4d68) == 0x44, "cls_105d4d68 size");

typedef struct cls_105d4e10 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x18];
    };
  };
  uint32_t field_0x24;
  uint32_t field_0x28;
} cls_105d4e10;
_Static_assert(offsetof(cls_105d4e10, base_105a2b50) == 0x8, "cls_105d4e10.base_105a2b50 offset");
_Static_assert(offsetof(cls_105d4e10, base_1059e4e0) == 0x0, "cls_105d4e10.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d4e10, base_1059e478) == 0x4, "cls_105d4e10.base_1059e478 offset");
_Static_assert(sizeof(cls_105d4e10) == 0x2c, "cls_105d4e10 size");

typedef struct cls_105d4e80 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint32_t field_0x14;
  uint8_t _tail[0x14];
} cls_105d4e80;
_Static_assert(offsetof(cls_105d4e80, base_1059e4e0) == 0x0, "cls_105d4e80.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d4e80) == 0x2c, "cls_105d4e80 size");

typedef struct cls_105d4ed8 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x18];
    };
  };
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x4];
  uint32_t field_0x2c;
} cls_105d4ed8;
_Static_assert(offsetof(cls_105d4ed8, base_105a2b50) == 0x8, "cls_105d4ed8.base_105a2b50 offset");
_Static_assert(offsetof(cls_105d4ed8, base_1059e4e0) == 0x0, "cls_105d4ed8.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d4ed8, base_1059e478) == 0x4, "cls_105d4ed8.base_1059e478 offset");
_Static_assert(sizeof(cls_105d4ed8) == 0x30, "cls_105d4ed8 size");

typedef struct cls_105d4f74 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x14];
  uint32_t field_0x38;
  uint8_t _tail[0x14];
} cls_105d4f74;
_Static_assert(offsetof(cls_105d4f74, base_1059e4e0) == 0x0, "cls_105d4f74.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d4f74) == 0x50, "cls_105d4f74 size");

typedef struct cls_105d5094 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x18];
    };
  };
  uint32_t field_0x24;
  uint32_t field_0x28;
} cls_105d5094;
_Static_assert(offsetof(cls_105d5094, base_105a2b50) == 0x8, "cls_105d5094.base_105a2b50 offset");
_Static_assert(offsetof(cls_105d5094, base_1059e4e0) == 0x0, "cls_105d5094.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d5094, base_1059e478) == 0x4, "cls_105d5094.base_1059e478 offset");
_Static_assert(sizeof(cls_105d5094) == 0x2c, "cls_105d5094 size");

typedef struct cls_105d5104 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x4; };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0xc];
  uint32_t field_0x18;
  uint32_t field_0x1c;
} cls_105d5104;
_Static_assert(offsetof(cls_105d5104, base_1059e4e0) == 0x0, "cls_105d5104.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d5104, base_1059e458) == 0x4, "cls_105d5104.base_1059e458 offset");
_Static_assert(sizeof(cls_105d5104) == 0x20, "cls_105d5104 size");

typedef struct cls_105d518c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint32_t field_0x14;
  uint8_t _tail[0x14];
} cls_105d518c;
_Static_assert(offsetof(cls_105d518c, base_1059e4e0) == 0x0, "cls_105d518c.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d518c) == 0x2c, "cls_105d518c size");

typedef struct cls_105d51fc {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x18];
    };
  };
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x30];
  uint32_t field_0x58;
  uint8_t _pad_0x5c[0x30];
  uint32_t field_0x8c;
  uint8_t _pad_0x90[0x4];
  uint32_t field_0x94;
  uint8_t _pad_0x98[0x12c];
  uint32_t field_0x1c4;
  uint8_t _pad_0x1c8[0x11c];
  uint32_t field_0x2e4;
  uint8_t _pad_0x2e8[0x20];
  uint32_t field_0x308;
  uint8_t _pad_0x30c[0x4];
  uint32_t field_0x310;
  uint32_t field_0x314;
  uint32_t field_0x318;
  uint8_t field_0x31c;
  uint8_t field_0x31d;
  uint8_t _pad_0x31e[0xa];
  uint32_t field_0x328;
} cls_105d51fc;
_Static_assert(offsetof(cls_105d51fc, base_105a2b50) == 0x8, "cls_105d51fc.base_105a2b50 offset");
_Static_assert(offsetof(cls_105d51fc, base_1059e4e0) == 0x0, "cls_105d51fc.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d51fc, base_1059e478) == 0x4, "cls_105d51fc.base_1059e478 offset");
_Static_assert(sizeof(cls_105d51fc) == 0x32c, "cls_105d51fc size");

typedef struct cls_105d5300 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x8;
      uint8_t _pad_0xc[0x18];
    };
  };
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
} cls_105d5300;
_Static_assert(offsetof(cls_105d5300, base_105a2b50) == 0x8, "cls_105d5300.base_105a2b50 offset");
_Static_assert(offsetof(cls_105d5300, base_1059e4e0) == 0x0, "cls_105d5300.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d5300, base_1059e478) == 0x4, "cls_105d5300.base_1059e478 offset");
_Static_assert(sizeof(cls_105d5300) == 0x30, "cls_105d5300 size");

typedef struct cls_105d5370 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x14];
  uint32_t field_0x18;
} cls_105d5370;
_Static_assert(offsetof(cls_105d5370, base_1059e4e0) == 0x0, "cls_105d5370.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d5370) == 0x1c, "cls_105d5370 size");

typedef struct cls_105d5398 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
} cls_105d5398;
_Static_assert(offsetof(cls_105d5398, base_1059e4e0) == 0x0, "cls_105d5398.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d5398) == 0x4, "cls_105d5398 size");

typedef struct cls_105d5428 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_105c2a40 base_105c2a40; uint32_t field_0x4; };
  uint32_t field_0x8;
} cls_105d5428;
_Static_assert(offsetof(cls_105d5428, base_1059e4e0) == 0x0, "cls_105d5428.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d5428, base_105c2a40) == 0x4, "cls_105d5428.base_105c2a40 offset");
_Static_assert(sizeof(cls_105d5428) == 0xc, "cls_105d5428 size");

typedef struct cls_105d5470 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint32_t field_0x8;
  uint8_t _pad_0xc[0x1c];
  uint32_t field_0x28;
} cls_105d5470;
_Static_assert(offsetof(cls_105d5470, base_1059e4e0) == 0x0, "cls_105d5470.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d5470, base_1059e478) == 0x4, "cls_105d5470.base_1059e478 offset");
_Static_assert(sizeof(cls_105d5470) == 0x2c, "cls_105d5470 size");

typedef struct cls_105d54e0 {
  uint8_t _pad_0x0[0x8];
  uint32_t field_0x8;
  uint8_t field_0xc;
  uint8_t _pad_0xd[0x3];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
} cls_105d54e0;

typedef struct cls_105d5584 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x8; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0xc;
      uint8_t _pad_0x10[0x18];
    };
  };
  uint32_t field_0x28;
  uint8_t _pad_0x2c[0x2c];
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint8_t _pad_0x64[0x4];
  uint32_t field_0x68;
  uint8_t _pad_0x6c[0x4];
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint32_t field_0x7c;
  uint32_t field_0x80;
} cls_105d5584;
_Static_assert(offsetof(cls_105d5584, base_105a2b50) == 0xc, "cls_105d5584.base_105a2b50 offset");
_Static_assert(offsetof(cls_105d5584, base_1059e4e0) == 0x0, "cls_105d5584.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d5584, base_1059e478) == 0x4, "cls_105d5584.base_1059e478 offset");
_Static_assert(offsetof(cls_105d5584, base_1059e458) == 0x8, "cls_105d5584.base_1059e458 offset");
_Static_assert(sizeof(cls_105d5584) == 0x84, "cls_105d5584 size");

typedef struct cls_105d624c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  union { cls_1059e458 base_1059e458; uint32_t field_0x8; };
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x14];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint8_t _pad_0x2c[0x4];
  uint32_t field_0x30;
  uint8_t _pad_0x34[0x4];
  uint32_t field_0x38;
  uint8_t _pad_0x3c[0x1c];
  uint32_t field_0x58;
  uint8_t _pad_0x5c[0x14];
  uint8_t field_0x70;
  uint8_t _pad_0x71[0x3];
  uint32_t field_0x74;
  uint8_t _pad_0x78[0x180];
  uint32_t field_0x1f8;
  uint32_t field_0x1fc;
  uint32_t field_0x200;
  uint32_t field_0x204;
  uint32_t field_0x208;
  uint8_t _pad_0x20c[0x8c];
  uint32_t field_0x298;
  uint8_t _pad_0x29c[0x3];
  uint8_t field_0x29f;
  uint8_t _pad_0x2a0[0x18];
  uint32_t field_0x2b8;
  uint8_t _pad_0x2bc[0x5];
  uint8_t field_0x2c1;
  uint8_t _pad_0x2c2[0x26];
  uint32_t field_0x2e8;
  uint8_t _pad_0x2ec[0x18];
  uint32_t field_0x304;
  uint8_t _pad_0x308[0x18];
  uint32_t field_0x320;
  uint8_t _pad_0x324[0x4];
  uint32_t field_0x328;
  uint8_t _pad_0x32c[0x18];
  uint32_t field_0x344;
  uint8_t _pad_0x348[0x4];
  uint32_t field_0x34c;
  uint8_t _pad_0x350[0x4];
  uint8_t field_0x354;
  uint8_t field_0x355;
} cls_105d624c;
_Static_assert(offsetof(cls_105d624c, base_1059e4e0) == 0x0, "cls_105d624c.base_1059e4e0 offset");
_Static_assert(offsetof(cls_105d624c, base_1059e478) == 0x4, "cls_105d624c.base_1059e478 offset");
_Static_assert(offsetof(cls_105d624c, base_1059e458) == 0x8, "cls_105d624c.base_1059e458 offset");
_Static_assert(sizeof(cls_105d624c) == 0x358, "cls_105d624c size");

typedef struct cls_105d6450 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _tail[0x238];
} cls_105d6450;

typedef struct cls_105d6484 {
  union { cls_105b6a50 base_105b6a50; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105d6484;
_Static_assert(offsetof(cls_105d6484, base_105b6a50) == 0x0, "cls_105d6484.base_105b6a50 offset");
_Static_assert(sizeof(cls_105d6484) == 0x10, "cls_105d6484 size");

typedef struct cls_105d6524 {
  union { cls_105b6a50 base_105b6a50; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _tail[0x8];
} cls_105d6524;
_Static_assert(offsetof(cls_105d6524, base_105b6a50) == 0x0, "cls_105d6524.base_105b6a50 offset");
_Static_assert(sizeof(cls_105d6524) == 0x10, "cls_105d6524 size");

typedef struct cls_105d6574 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _pad_0x20[0x4];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint8_t _tail[0x2c];
} cls_105d6574;

typedef struct cls_105d65d0 {
  uint8_t _pad_0x0[0x8];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _pad_0x10[0x34];
  uint32_t field_0x44;
  uint8_t _pad_0x48[0x34];
  uint32_t field_0x7c;
  uint8_t _pad_0x80[0x34];
  uint32_t field_0xb4;
  uint8_t _pad_0xb8[0x34];
  uint32_t field_0xec;
  uint32_t field_0xf0;
  uint8_t _pad_0xf4[0x8];
  uint32_t field_0xfc;
  uint8_t _pad_0x100[0x34];
  uint32_t field_0x134;
  uint32_t field_0x138;
  uint32_t field_0x13c;
  uint32_t field_0x140;
  uint8_t _pad_0x144[0x70];
  uint32_t field_0x1b4;
  uint8_t _tail[0x9c];
} cls_105d65d0;

typedef struct cls_105d6608 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x24];
  uint8_t field_0x2c;
  uint8_t _pad_0x2d[0x2b];
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
} cls_105d6608;

typedef struct cls_105d6684 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x8];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint8_t _pad_0x18[0x24];
  uint32_t field_0x3c;
  uint8_t _pad_0x40[0x14];
  uint32_t field_0x54;
} cls_105d6684;

typedef struct cls_105d66dc {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _tail[0x4];
} cls_105d66dc;

typedef struct cls_105d677c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint8_t _pad_0x10[0xc];
  uint32_t field_0x1c;
  uint8_t field_0x20;
  uint8_t _pad_20_field_0x20[3];
  uint32_t field_0x24;
} cls_105d677c;

typedef struct cls_105d67cc {
  uint8_t _pad_0x0[0x28];
  uint32_t field_0x28;
  uint32_t field_0x2c;
} cls_105d67cc;

typedef struct cls_105d67dc {
  uint32_t field_0x0;
} cls_105d67dc;

typedef struct cls_105d67fc {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x5];
  uint8_t field_0x9;
  uint8_t _pad_0xa[0x2];
  uint32_t field_0xc;
  uint8_t _tail[0xa4];
} cls_105d67fc;

typedef struct cls_105d6afc {
  uint16_t field_0x0;
  uint16_t field_0x2;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint16_t field_0x14;
  uint16_t field_0x16;
  uint8_t _pad_0x18[0x8];
  uint32_t field_0x20;
  uint8_t _pad_0x24[0x2];
  uint16_t field_0x26;
  uint8_t _pad_0x28[0x4];
  union { cls_1059e478 base_1059e478; uint32_t field_0x2c; };
} cls_105d6afc;
_Static_assert(offsetof(cls_105d6afc, base_1059e478) == 0x2c, "cls_105d6afc.base_1059e478 offset");
_Static_assert(sizeof(cls_105d6afc) == 0x30, "cls_105d6afc size");

typedef struct cls_105d6c2c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint8_t field_0x18;
  uint8_t _pad_0x19[0x13];
  uint8_t field_0x2c;
  uint8_t _pad_0x2d[0x13];
  uint8_t field_0x40;
  uint8_t _pad_0x41[0x17];
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint32_t field_0x60;
} cls_105d6c2c;

typedef struct cls_105d6c88 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x28];
  uint32_t field_0x30;
} cls_105d6c88;

typedef struct cls_105d6ce0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x10];
  uint8_t field_0x18;
  uint8_t _pad_0x19[0x12];
  uint8_t field_0x2b;
  uint8_t field_0x2c;
  uint8_t _pad_0x2d[0x12];
  uint8_t field_0x3f;
  uint8_t field_0x40;
  uint8_t _pad_0x41[0x16];
  uint8_t field_0x57;
  uint32_t field_0x58;
  uint32_t field_0x5c;
  uint8_t _tail[0x4];
} cls_105d6ce0;

typedef struct cls_105d6d30 {
  union {
    cls_105b7e2c base_105b7e2c;
    struct {
    uint32_t field_0x0;
    uint8_t field_0x4;
    uint8_t _pad_4_field_0x4[3];
    uint32_t field_0x8;
    };
  };
} cls_105d6d30;
_Static_assert(offsetof(cls_105d6d30, base_105b7e2c) == 0, "cls_105d6d30.base_105b7e2c offset");

typedef struct cls_105d6d48 {
  union { cls_1059e458 base_1059e458; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
} cls_105d6d48;
_Static_assert(offsetof(cls_105d6d48, base_1059e458) == 0x0, "cls_105d6d48.base_1059e458 offset");
_Static_assert(sizeof(cls_105d6d48) == 0xc, "cls_105d6d48 size");

typedef struct cls_105d6d68 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105d6d68;

typedef struct cls_105d6d90 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x5c];
  uint32_t field_0x64;
  uint16_t field_0x68;
  uint8_t field_0x6a;
  uint8_t _pad_0x6b[0x1];
  uint32_t field_0x6c;
} cls_105d6d90;

typedef struct cls_105d6da0 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
} cls_105d6da0;
_Static_assert(offsetof(cls_105d6da0, base_1059e4e0) == 0x0, "cls_105d6da0.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d6da0) == 0xc, "cls_105d6da0 size");

typedef struct cls_105d6dc8 {
  uint32_t field_0x0;
} cls_105d6dc8;

typedef struct cls_105d6e14 {
  uint8_t _pad_0x0[0x44];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint8_t field_0x50;
  uint8_t _pad_0x51[0x3];
} cls_105d6e14;

typedef struct cls_105d6fa0 {
  uint8_t _pad_0x0[0x44];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint16_t field_0x50;
  uint8_t _pad_0x52[0x2];
  uint32_t field_0x54;
  uint8_t field_0x58;
  uint8_t _pad_0x59[0x3];
  uint32_t field_0x5c;
  uint32_t field_0x60;
  uint32_t field_0x64;
  uint32_t field_0x68;
  uint32_t field_0x6c;
  uint32_t field_0x70;
  uint32_t field_0x74;
  uint32_t field_0x78;
  uint8_t field_0x7c;
  uint8_t field_0x7d;
  uint8_t field_0x7e;
  uint8_t _pad_0x7f[0x1];
  uint32_t field_0x80;
  uint8_t field_0x84;
  uint8_t _pad_0x85[0x3];
} cls_105d6fa0;

typedef struct cls_105d7078 {
  union { cls_105b7ee0 base_105b7ee0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105d7078;
_Static_assert(offsetof(cls_105d7078, base_105b7ee0) == 0x0, "cls_105d7078.base_105b7ee0 offset");
_Static_assert(sizeof(cls_105d7078) == 0x10, "cls_105d7078 size");

typedef struct cls_105d70a0 {
  union { cls_105b7ee0 base_105b7ee0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
} cls_105d70a0;
_Static_assert(offsetof(cls_105d70a0, base_105b7ee0) == 0x0, "cls_105d70a0.base_105b7ee0 offset");
_Static_assert(sizeof(cls_105d70a0) == 0x14, "cls_105d70a0 size");

typedef struct cls_105d70c8 {
  union { cls_105b7ee0 base_105b7ee0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _tail[0xc];
} cls_105d70c8;
_Static_assert(offsetof(cls_105d70c8, base_105b7ee0) == 0x0, "cls_105d70c8.base_105b7ee0 offset");
_Static_assert(sizeof(cls_105d70c8) == 0x14, "cls_105d70c8 size");

typedef struct cls_105d70f0 {
  union { cls_105b7ee0 base_105b7ee0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _tail[0xc];
} cls_105d70f0;
_Static_assert(offsetof(cls_105d70f0, base_105b7ee0) == 0x0, "cls_105d70f0.base_105b7ee0 offset");
_Static_assert(sizeof(cls_105d70f0) == 0x14, "cls_105d70f0 size");

typedef struct cls_105d7118 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_105d7118;

typedef struct cls_105d7168 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_105d7168;
_Static_assert(offsetof(cls_105d7168, base_105ab830) == 0x0, "cls_105d7168.base_105ab830 offset");
_Static_assert(sizeof(cls_105d7168) == 0x4, "cls_105d7168 size");

typedef struct cls_105d71e4 {
  uint16_t field_0x0;
  uint16_t field_0x2;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x18];
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x4];
  uint16_t field_0x2c;
  uint8_t _pad_0x2e[0x2];
  uint8_t _tail[0x4];
} cls_105d71e4;

typedef struct cls_105d722c {
  uint16_t field_0x0;
  uint16_t field_0x2;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0xc];
  uint16_t field_0x14;
  uint16_t field_0x16;
  uint8_t field_0x18;
  uint8_t _pad_0x19[0x7];
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint8_t _pad_0x28[0x4];
  uint16_t field_0x2c;
  uint8_t _pad_0x2e[0x2];
  uint8_t _tail[0x4];
} cls_105d722c;

typedef struct cls_105d74ac {
  uint32_t field_0x0;
} cls_105d74ac;

typedef struct cls_105d77cc {
  uint8_t _pad_0x0[0xc];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
} cls_105d77cc;

typedef struct cls_105d786c {
  uint32_t field_0x0;
} cls_105d786c;

typedef struct cls_105d7b7c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t field_0x14;
  uint8_t _pad_14_field_0x14[3];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x4];
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
} cls_105d7b7c;

typedef struct cls_105d7f58 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x8];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint8_t _tail[0x14];
} cls_105d7f58;

typedef struct cls_105d8304 {
  uint8_t _tail[0x20];
} cls_105d8304;

typedef struct cls_105d86e0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t field_0x14;
  uint8_t _pad_0x15[0x3];
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint8_t _tail[0x10];
} cls_105d86e0;

typedef struct cls_105d8830 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x8];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _tail[0x234];
} cls_105d8830;

typedef struct cls_105d8ab4 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint8_t _tail[0x18];
} cls_105d8ab4;

typedef struct cls_105d8ae4 {
  uint32_t field_0x0;
} cls_105d8ae4;

typedef struct cls_105d8b38 {
  union { cls_1059e478 base_1059e478; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint8_t _pad_0xc[0xc];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x4];
  uint8_t field_0x20;
  uint8_t _pad_0x21[0x3];
} cls_105d8b38;
_Static_assert(offsetof(cls_105d8b38, base_1059e478) == 0x0, "cls_105d8b38.base_1059e478 offset");
_Static_assert(sizeof(cls_105d8b38) == 0x24, "cls_105d8b38 size");

typedef struct cls_105d8bc8 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x14];
  uint32_t field_0x18;
  uint8_t _pad_0x1c[0x4];
  uint32_t field_0x20;
  uint16_t field_0x24;
  uint8_t _pad_0x26[0x2];
  uint32_t field_0x28;
  uint8_t _pad_0x2c[0x4];
  uint8_t field_0x30;
  uint8_t _pad_0x31[0x3];
  uint8_t _tail[0x4];
} cls_105d8bc8;

typedef struct cls_105d8c08 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
} cls_105d8c08;
_Static_assert(offsetof(cls_105d8c08, base_1059e4e0) == 0x0, "cls_105d8c08.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105d8c08) == 0x4, "cls_105d8c08 size");

typedef struct cls_105f91c0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x200];
  uint32_t field_0x208;
} cls_105f91c0;

typedef struct cls_105f9250 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint8_t _pad_0x10[0xf8];
  uint32_t field_0x108;
  uint8_t _pad_0x10c[0xc];
  uint32_t field_0x118;
  uint8_t _pad_0x11c[0xc];
  uint32_t field_0x128;
  uint8_t _pad_0x12c[0xc];
  uint32_t field_0x138;
  uint8_t _pad_0x13c[0xcc];
  uint32_t field_0x208;
  uint32_t field_0x20c;
  uint32_t field_0x210;
} cls_105f9250;

typedef struct cls_105f9a64 {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  uint8_t _pad_0x4[0x20];
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint8_t _tail[0x20];
} cls_105f9a64;
_Static_assert(offsetof(cls_105f9a64, base_1059e4e0) == 0x0, "cls_105f9a64.base_1059e4e0 offset");
_Static_assert(sizeof(cls_105f9a64) == 0x60, "cls_105f9a64 size");

typedef struct cls_105f9ab0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x164];
  uint32_t field_0x16c;
  uint32_t field_0x170;
  uint8_t _pad_0x174[0x8];
  uint32_t field_0x17c;
  uint8_t _pad_0x180[0x8];
  uint32_t field_0x188;
  uint8_t _pad_0x18c[0x8];
  uint32_t field_0x194;
  uint8_t _pad_0x198[0x8];
  uint32_t field_0x1a0;
  uint8_t _pad_0x1a4[0x80];
  uint32_t field_0x224;
  uint32_t field_0x228;
  uint8_t _pad_0x22c[0x4];
  uint32_t field_0x230;
  uint8_t _pad_0x234[0x4];
  uint32_t field_0x238;
  uint8_t _pad_0x23c[0x4];
  uint32_t field_0x240;
  uint8_t _pad_0x244[0x4];
  uint32_t field_0x248;
  uint8_t _pad_0x24c[0x54];
  uint32_t field_0x2a0;
  uint8_t _pad_0x2a4[0x4];
  uint32_t field_0x2a8;
  uint8_t _pad_0x2ac[0x164];
  uint32_t field_0x410;
  uint32_t field_0x414;
} cls_105f9ab0;

typedef struct cls_105f9ac8 {
  union { cls_105b40c4 base_105b40c4; uint32_t field_0x0; };
} cls_105f9ac8;
_Static_assert(offsetof(cls_105f9ac8, base_105b40c4) == 0x0, "cls_105f9ac8.base_105b40c4 offset");
_Static_assert(sizeof(cls_105f9ac8) == 0x4, "cls_105f9ac8 size");

typedef struct cls_105f9bb0 {
  union { cls_1059e478 base_1059e478; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x4];
  uint32_t field_0xc;
} cls_105f9bb0;
_Static_assert(offsetof(cls_105f9bb0, base_1059e478) == 0x0, "cls_105f9bb0.base_1059e478 offset");
_Static_assert(sizeof(cls_105f9bb0) == 0x10, "cls_105f9bb0 size");

typedef struct cls_105f9e98 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0xc];
    uint32_t field_0x10;
    uint32_t field_0x14;
    };
  };
} cls_105f9e98;
_Static_assert(offsetof(cls_105f9e98, base_105bbbb4) == 0, "cls_105f9e98.base_105bbbb4 offset");

typedef struct cls_105fa6ac {
  union { cls_105b7ee0 base_105b7ee0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
} cls_105fa6ac;
_Static_assert(offsetof(cls_105fa6ac, base_105b7ee0) == 0x0, "cls_105fa6ac.base_105b7ee0 offset");
_Static_assert(sizeof(cls_105fa6ac) == 0x14, "cls_105fa6ac size");

typedef struct cls_105fa6d4 {
  union { cls_105b7ee0 base_105b7ee0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _tail[0xc];
} cls_105fa6d4;
_Static_assert(offsetof(cls_105fa6d4, base_105b7ee0) == 0x0, "cls_105fa6d4.base_105b7ee0 offset");
_Static_assert(sizeof(cls_105fa6d4) == 0x14, "cls_105fa6d4 size");

typedef struct cls_105fa6fc {
  union { cls_105b7ee0 base_105b7ee0; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
} cls_105fa6fc;
_Static_assert(offsetof(cls_105fa6fc, base_105b7ee0) == 0x0, "cls_105fa6fc.base_105b7ee0 offset");
_Static_assert(sizeof(cls_105fa6fc) == 0x18, "cls_105fa6fc size");

typedef struct cls_105fa760 {
  uint32_t field_0x0;
} cls_105fa760;

typedef struct cls_105fa798 {
  uint32_t field_0x0;
} cls_105fa798;

typedef struct cls_105fa7c0 {
  union { cls_105ab830 base_105ab830; uint32_t field_0x0; };
} cls_105fa7c0;
_Static_assert(offsetof(cls_105fa7c0, base_105ab830) == 0x0, "cls_105fa7c0.base_105ab830 offset");
_Static_assert(sizeof(cls_105fa7c0) == 0x4, "cls_105fa7c0 size");

typedef struct cls_105fa8e4 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint16_t field_0x10;
  uint16_t field_0x12;
  uint16_t field_0x14;
  uint16_t field_0x16;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint16_t field_0x28;
  uint16_t field_0x2a;
  uint16_t field_0x2c;
  uint16_t field_0x2e;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
  uint32_t field_0x40;
  uint16_t field_0x44;
  uint16_t field_0x46;
  uint16_t field_0x48;
  uint16_t field_0x4a;
  uint16_t field_0x4c;
  uint16_t field_0x4e;
  uint16_t field_0x50;
  uint16_t field_0x52;
  uint16_t field_0x54;
  uint8_t _pad_0x56[0x2];
  uint32_t field_0x58;
} cls_105fa8e4;

typedef struct cls_1061e0fc {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union {
    cls_105a2b50 base_105a2b50;
    struct {
      uint32_t field_0x4;
      uint8_t _pad_0x8[0x18];
    };
  };
  uint32_t field_0x20;
} cls_1061e0fc;
_Static_assert(offsetof(cls_1061e0fc, base_105a2b50) == 0x4, "cls_1061e0fc.base_105a2b50 offset");
_Static_assert(offsetof(cls_1061e0fc, base_1059e4e0) == 0x0, "cls_1061e0fc.base_1059e4e0 offset");
_Static_assert(sizeof(cls_1061e0fc) == 0x24, "cls_1061e0fc size");

typedef struct cls_1061e14c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
} cls_1061e14c;

typedef struct cls_1061e19c {
  union { cls_1059e4e0 base_1059e4e0; uint32_t field_0x0; };
  union { cls_1059e478 base_1059e478; uint32_t field_0x4; };
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_1061e19c;
_Static_assert(offsetof(cls_1061e19c, base_1059e4e0) == 0x0, "cls_1061e19c.base_1059e4e0 offset");
_Static_assert(offsetof(cls_1061e19c, base_1059e478) == 0x4, "cls_1061e19c.base_1059e478 offset");
_Static_assert(sizeof(cls_1061e19c) == 0x10, "cls_1061e19c size");

typedef struct cls_1061e22c {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
} cls_1061e22c;

typedef struct cls_1061e380 {
  union { cls_105b6a50 base_105b6a50; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint8_t _tail[0x8];
} cls_1061e380;
_Static_assert(offsetof(cls_1061e380, base_105b6a50) == 0x0, "cls_1061e380.base_105b6a50 offset");
_Static_assert(sizeof(cls_1061e380) == 0x10, "cls_1061e380 size");

typedef struct cls_1061e3d0 {
  union { cls_105b6a50 base_105b6a50; uint32_t field_0x0; };
  union { uint32_t field_0x4; uint32_t _tail; };
  uint8_t _pad_4__tail[8];
} cls_1061e3d0;
_Static_assert(offsetof(cls_1061e3d0, base_105b6a50) == 0x0, "cls_1061e3d0.base_105b6a50 offset");
_Static_assert(sizeof(cls_1061e3d0) == 0x10, "cls_1061e3d0 size");

typedef struct cls_1061e420 {
  union { cls_105b6a50 base_105b6a50; uint32_t field_0x0; };
  uint8_t _tail[0xc];
} cls_1061e420;
_Static_assert(offsetof(cls_1061e420, base_105b6a50) == 0x0, "cls_1061e420.base_105b6a50 offset");
_Static_assert(sizeof(cls_1061e420) == 0x10, "cls_1061e420 size");

typedef struct cls_1061e470 {
  union { cls_105b6a50 base_105b6a50; uint32_t field_0x0; };
  uint32_t field_0x4;
  uint32_t field_0x8;
  uint32_t field_0xc;
} cls_1061e470;
_Static_assert(offsetof(cls_1061e470, base_105b6a50) == 0x0, "cls_1061e470.base_105b6a50 offset");
_Static_assert(sizeof(cls_1061e470) == 0x10, "cls_1061e470 size");

typedef struct cls_1061e4c0 {
  uint32_t field_0x0;
  uint32_t field_0x4;
  uint8_t _pad_0x8[0x1];
  uint8_t field_0x9;
  uint8_t _pad_0xa[0x2];
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint8_t _tail[0xa0];
} cls_1061e4c0;

typedef struct cls_106210ec {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0xc];
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint32_t field_0x2c;
  uint32_t field_0x30;
  uint32_t field_0x34;
  uint32_t field_0x38;
  uint32_t field_0x3c;
} cls_106210ec;

typedef struct cls_1062112c {
  uint8_t field_0x0;
  uint8_t field_0x1;
  uint8_t field_0x2;
  uint8_t field_0x3;
  uint8_t field_0x4;
  uint8_t field_0x5;
  uint8_t field_0x6;
  uint8_t field_0x7;
  uint8_t field_0x8;
  uint8_t field_0x9;
  uint8_t field_0xa;
  uint8_t _pad_0xb[0x1];
  uint8_t field_0xc;
  uint8_t field_0xd;
  uint8_t field_0xe;
  uint8_t field_0xf;
  uint8_t field_0x10;
  uint8_t field_0x11;
  uint8_t field_0x12;
  uint8_t field_0x13;
  uint8_t field_0x14;
  uint8_t field_0x15;
  uint8_t field_0x16;
  uint8_t field_0x17;
  uint8_t field_0x18;
  uint8_t field_0x19;
  uint8_t field_0x1a;
  uint8_t field_0x1b;
  uint8_t field_0x1c;
  uint8_t field_0x1d;
  uint8_t field_0x1e;
  uint8_t field_0x1f;
  uint16_t field_0x20;
  uint16_t field_0x22;
  uint32_t field_0x24;
  uint32_t field_0x28;
  uint16_t field_0x2c;
  uint16_t field_0x2e;
  uint16_t field_0x30;
  uint16_t field_0x32;
  uint16_t field_0x34;
  uint16_t field_0x36;
  uint16_t field_0x38;
  uint16_t field_0x3a;
  uint16_t field_0x3c;
  uint16_t field_0x3e;
  uint16_t field_0x40;
  uint8_t _pad_0x42[0x2];
  uint32_t field_0x44;
  uint32_t field_0x48;
  uint32_t field_0x4c;
  uint32_t field_0x50;
  uint32_t field_0x54;
  uint8_t _pad_0x58[0x14];
  uint32_t field_0x6c;
} cls_1062112c;

typedef struct cls_10621600 {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x4];
  uint32_t field_0x8;
  uint32_t field_0xc;
  uint32_t field_0x10;
  uint32_t field_0x14;
  uint32_t field_0x18;
  uint32_t field_0x1c;
  uint32_t field_0x20;
} cls_10621600;

typedef struct cls_1062190c {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x10];
    uint32_t field_0x14;
    };
  };
} cls_1062190c;
_Static_assert(offsetof(cls_1062190c, base_105bbbb4) == 0, "cls_1062190c.base_105bbbb4 offset");

typedef struct cls_10621c08 {
  union {
    cls_105bbbb4 base_105bbbb4;
    struct {
    uint32_t field_0x0;
    uint8_t _pad_0x4[0x4];
    uint32_t field_0x8;
    uint8_t _pad_0xc[0x8];
    uint32_t field_0x14;
    };
  };
} cls_10621c08;
_Static_assert(offsetof(cls_10621c08, base_105bbbb4) == 0, "cls_10621c08.base_105bbbb4 offset");

typedef struct cls_10621c28 {
  uint32_t field_0x0;
} cls_10621c28;

typedef struct cls_10621c8c {
  uint32_t field_0x0;
  uint8_t _pad_0x4[0x44];
  uint32_t field_0x48;
  uint8_t field_0x4c;
  uint8_t field_0x4d;
} cls_10621c8c;

typedef struct cls_10621d20 {
  uint8_t _pad_0x0[0x48];
  uint32_t field_0x48;
  union { cls_1059e478 base_1059e478; uint32_t field_0x4c; };
  uint8_t _pad_0x50[0x4];
  uint32_t field_0x54;
  uint8_t _pad_0x58[0x14];
  uint8_t field_0x6c;
  uint8_t _pad_6c_field_0x6c[3];
  uint32_t field_0x70;
} cls_10621d20;
_Static_assert(offsetof(cls_10621d20, base_1059e478) == 0x4c, "cls_10621d20.base_1059e478 offset");
_Static_assert(sizeof(cls_10621d20) == 0x74, "cls_10621d20 size");

#endif
