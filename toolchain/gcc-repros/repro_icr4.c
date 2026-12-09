/* Complete reproducer for FRV GCC miscompile in cls_105b9400_new
 * Uses the EXACT struct layout from structs.h and the full function body.
 */
#include <stdint.h>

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
  uint8_t field_0x1d0;
  uint16_t field_0x1d4;
  uint8_t field_0x1d6;
  uint8_t field_0x1d7;
  uintptr_t field_0x1d8;
} cls_105b9400;

/* Stub functions */
void *heap_alloc(void *size) { return (void*)0x80015910; }
void alloc_and_init_small_struct_1045c524(void *p, uint32_t a, uint32_t b, uint32_t c, uint8_t d, uint8_t e, uint8_t f, uint8_t g) {}
void get_lens_fw_update_status(char *p, uint32_t a, uint32_t b, void *c) {}

cls_105b9400 * cls_105b9400_new(cls_105b9400 *param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  uint8_t *puVar4;
  uint8_t *puVar5;
  uint8_t auStack_24[16];
  
  puVar4 = auStack_24;
  puVar5 = auStack_24;
  if ((param_1 != (cls_105b9400 *)0x0) ||
     (param_1 = (cls_105b9400 *)heap_alloc((void *)0x1dc), puVar5 = puVar4, param_1 != (cls_105b9400 *)0x0))
  {
    param_1->field_0x1d8 = (uintptr_t)0x105b9400;
    param_1->field_0x0 = 0xffffffff;
    param_1->field_0x4 = 0;
    param_1->field_0x6 = 0;
    param_1->field_0x8 = 0xffffffff;
    param_1->field_0x19 = 0;
    param_1->field_0x1c = 0;
    puVar5[3] = 0;
    puVar5[7] = 0;
    puVar5[0xb] = 0;
    puVar5[0xf] = 0;
    alloc_and_init_small_struct_1045c524(&param_1->field_0x20, 0x105a5c18, 1, 1, puVar5[3], puVar5[7], puVar5[0xb], puVar5[0xf]);
    param_1->field_0x28 = 0;
    param_1->field_0x2c = 0;
    param_1->field_0x30 = 0;
    get_lens_fw_update_status((char *)param_1 + 0x38, 4, 0x38, 0);
    puVar5[3] = 0;
    puVar5[7] = 0;
    puVar5[0xb] = 0;
    puVar5[0xf] = 0;
    alloc_and_init_small_struct_1045c524(&param_1->field_0x1cc, 0x105a5c18, 1, 1, puVar5[3], puVar5[7], puVar5[0xb], puVar5[0xf]);
    param_1->field_0x1d4 = 0;
    param_1->field_0x1d6 = 0;
    param_1->field_0x1d7 = 0;
    iVar3 = 3;
    iVar1 = 0;
    do {
      iVar2 = iVar1;
      ((uint8_t *)((uint8_t *)param_1 + 0xc))[iVar2] = 0;
      ((uint8_t *)((uint8_t *)param_1 + 0xd))[iVar2] = 0;
      ((uint8_t *)((uint8_t *)param_1 + 0xe))[iVar2] = 0;
      iVar3 = iVar3 + -1;
      iVar1 = iVar2 + 3;
    } while (-1 < iVar3);
    ((uint8_t *)((uint8_t *)param_1 + 0xf))[iVar2] = 0;
    param_1->field_0x31 = 0;
    param_1->field_0x32 = 0;
    param_1->field_0x33 = 0;
    param_1->field_0x34 = 0;
    iVar3 = 8;
    iVar1 = 0;
    do {
      *(uint32_t *)((int)&param_1->field_0x118 + iVar1) = 0;
      *(uint32_t *)((int)&param_1->field_0x11c + iVar1) = 0;
      *(uint32_t *)((int)&param_1->field_0x120 + iVar1) = 0;
      *(uint32_t *)((int)&param_1->field_0x124 + iVar1) = 0;
      *(uint32_t *)((int)&param_1->field_0x128 + iVar1) = 0;
      iVar3 = iVar3 + -1;
      iVar1 = iVar1 + 0x14;
    } while (-1 < iVar3);
  }
  return param_1;
}
