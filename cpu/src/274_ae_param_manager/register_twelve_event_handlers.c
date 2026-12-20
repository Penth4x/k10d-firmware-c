/* @k10d register_twelve_event_handlers @ 0x10518ee4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Copies 8 stack values into a struct and registers 12 event handlers via virtual calls.
 * summary:
 *   The function first copies 8 words from the stack into the memory region starting at
 *   param_1 + 0xd4. It then retrieves a global object pointer via
 *   get_or_init_sram_object_104a7cf2 and performs 12 virtual calls (slot 3) on that object
 *   with specific hex identifiers (0x829a through 0xa40c). The return value of each virtual
 *   call is passed to forward_two_params_to_helper_104a874a along with the address param_1
 *   + 0xb4, suggesting a pattern of registering callbacks or handlers for specific event
 *   IDs.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_ifd_table.h"
#include "exif_ifd_tag_factory.h"

void register_twelve_event_handlers(int param_1)

{
  /* stock stores this pair at fp-8, fp-4 and copies it to the field pair below */
  uint32_t pair_[2] = { 0x1, 0x0 };
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  piVar1 = (int *)exif_ifd_tag_factory_get_instance();
  iVar3 = param_1 + 0xb4;
  iVar5 = 8;
  do {
    iVar4 = iVar5 + -4;
    *(uint32_t *)(iVar4 + param_1 + 0xd4) = *(uint32_t *)((uint8_t *)pair_ + (iVar5 - 4));
    iVar5 = iVar4;
  } while (iVar4 != 0);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x829a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x829d);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x8822);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x8827);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x9003);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x9004);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x9204);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x9207);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x9209);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0x920a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa217);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa401);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa402);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa403);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa405);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa406);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa408);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa409);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa40a);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  uVar2 = (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,0xa40c);
  exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(iVar3),uVar2);
  return;
}
