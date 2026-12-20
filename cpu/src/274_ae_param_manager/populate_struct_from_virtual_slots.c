/* @k10d populate_struct_from_virtual_slots @ 0x1051919e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Copies 8 stack values to param_1+0x11c and fills param_1+0xfc with results from ~80
 *   virtual calls.
 * summary:
 *   The function first copies 8 words from the stack to the memory region at param_1 +
 *   0x11c. It then retrieves an object pointer via get_or_create_singleton_object_104a93d0
 *   and performs a series of virtual calls (slot 4, offset 0x24) with various integer
 *   arguments. The return values of these calls are passed to
 *   forward_two_params_to_helper_104a874a along with the address param_1 + 0xfc. Finally,
 *   it stores the address param_1 + 0xfc into param_1 + 0xf0. The specific camera subsystem
 *   is not identifiable from the mechanical operations.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_mn_tag_factory.h"
#include "exif_ifd_table.h"

void populate_struct_from_virtual_slots(int param_1)

{
  /* stock stores this pair at fp-8, fp-4 and copies it to the field pair below */
  uint32_t pair_[2] = { 0x4, 0x0 };
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar1 = (int *)exif_mn_tag_factory_get_instance();
  iVar4 = param_1 + 0xfc;
  iVar3 = 8;
  do {
    iVar5 = iVar3 + -4;
    *(uint32_t *)(iVar5 + param_1 + 0x11c) = *(uint32_t *)((uint8_t *)pair_ + (iVar3 - 4));
    iVar3 = iVar5;
  } while (iVar5 != 0);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,1);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,2);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,3);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,4);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,5);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,6);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,7);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,8);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xc);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xd);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xe);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x12);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x13);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x14);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x16);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x17);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x18);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x19);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x1a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x1d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x1f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x22);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x23);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x24);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x25);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x26);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x27);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x28);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x2d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x33);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x34);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x35);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x37);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x38);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x39);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3e);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x47);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x48);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x49);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x4d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x4f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x50);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x53);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x54);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x55);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x56);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x57);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x58);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x59);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x5a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x5c);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x5d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar4),uVar2);
  iVar3 = param_1 + 0xfc;
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x62);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x200);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x201);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x205);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x206);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x207);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x208);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x209);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20b);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20e);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x20f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x210);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x211);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x212);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x213);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x214);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x215);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x216);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21b);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21c);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21e);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x21f);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x221);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x222);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x223);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x224);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x3ff);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x404);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x405);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  *(int *)(param_1 + 0xf0) = iVar3;
  return;
}
