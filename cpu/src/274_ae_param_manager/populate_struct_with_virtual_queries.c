/* @k10d populate_struct_with_virtual_queries @ 0x10518c3e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Copies 8 stack values into a struct and fills it with results from 19 virtual method
 *   calls.
 * summary:
 *   The function first copies 8 words from the stack into the memory region at
 *   param_1+0x9c. It then retrieves a pointer via get_or_init_singleton_object_10517512 and
 *   invokes virtual slot 3 (offset 0x24) of that object with a series of integer arguments
 *   (0xfe, 0x100-0x103, 0x106, 0x111, 0x115-0x117, 0x11a-0x11c, 0x128, 0x13e-0x13f,
 *   0x211-0x213). Each return value is passed to forward_two_params_to_helper_104a874a
 *   along with the address param_1+0x7c. One call uses a different virtual slot (offset
 *   0x1c) with arguments 0x102, 3, 3.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_ifd_table.h"

void populate_struct_with_virtual_queries(int param_1)

{
  struct {   /* the stock frame: SP-0x24 .. SP+0x0, every local at its stock offset */
    uint8_t auStack_24[4];
    uint8_t _pad_4[32];
  } _frm;
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  int iVar4;
  code *pcVar5;
  uint32_t *puVar8;
  
  puVar8 = (uint32_t *)_frm.auStack_24;
  piVar2 = (int *)get_or_init_singleton_object_10517512();
  iVar4 = param_1 + 0x7c;
  /* Stock 0x10518c52..0x10518c72: stores 0 and 2 into @(r14,-8) and @(r14,-4),
   * then copies those 8 bytes into param_1 + 0x9c..0xa0. Ghidra dropped the two
   * initial stores and copied uninitialized stack bytes. */
  *(uint32_t *)(param_1 + 0x9c) = 0;
  *(uint32_t *)(param_1 + 0xa0) = 2;
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0xfe);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x100);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x101);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  sVar1 = *(short *)(*piVar2 + 0x18);
  pcVar5 = *(code **)(*piVar2 + 0x1c);
  *puVar8 = 0;
  uVar3 = (*pcVar5)((int)sVar1 + (int)piVar2,0x102,3,3,*puVar8);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x103);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x106);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x111);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x115);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x116);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x117);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11b);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x11c);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x128);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x13e);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x13f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x211);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x212);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  uVar3 = (((vtbl_entry*)(*piVar2))[4].fn)((int)((vtbl_entry*)(*piVar2))[4].adj + (int)piVar2,0x213);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar3);
  return;
}
