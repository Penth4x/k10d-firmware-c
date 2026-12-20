/* ---------------------------------------------------------------------------
 * pef_tiff_packer.c — PefTiffPacker (cls_105b5d3c, 0x5c bytes: Pentax PEF 3-segment TIFF+preview+RAW output packer), 14 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "pef_tiff_packer.h"

/* @k10d pef_tiff_segment_new @ 0x104a1464
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates 12 bytes from the heap if needed and zeroes the three resulting words.
 * summary:
 *   Takes a pointer in r4; if it is NULL, calls heap_alloc(0xc) to obtain 12 bytes. On
 *   success (or if the input was non-NULL), writes 0 to the first three 32-bit words of the
 *   buffer. The allocated pointer is not returned to the caller, so the result is only
 *   usable if the caller already held the pointer.
 * @end */
void pef_tiff_segment_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* @k10d pef_tiff_segment_delete @ 0x104a1488
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void pef_tiff_segment_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d pef_tiff_packer_new @ 0x104a14a0
 * name: verified (structural evidence: heap_alloc(0x5c) when NULL; stores vtable 0x105b5d3c; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5d3c (vtable 0x105b5d3c, 0x5c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x5c) when NULL; stores vtable 0x105b5d3c; returns param_1
 * @end */
cls_105b6358 * pef_tiff_packer_new(cls_105b5d3c *param_1)

{
  if ((param_1 != (cls_105b5d3c *)0x0) ||
     (param_1 = (cls_105b5d3c *)heap_alloc((void *)0x5c), param_1 != (cls_105b5d3c *)0x0)) {
    cls_105b6358_new((cls_105b6358 *)param_1);
    ((cls_105b6358 *)param_1)->field_0x1c = 0x105b5d3c/*ROM*/;
    ((cls_105b6358 *)param_1)->field_0x20 = 0;
    cls_105b68e8_new((cls_105b68e8 *)&((cls_105b6358 *)param_1)->field_0x24);
    get_lens_fw_update_status((char *)param_1 + 0x38, 3, 0xc, (vec_ctor_fn)pef_tiff_segment_new);
  }
  return (cls_105b6358 *)param_1;
}

/* @k10d pef_tiff_packer_delete @ 0x104a14fe
 * name: verified (structural evidence: stores vtable 0x105b5d3c to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5d3c (vtable 0x105b5d3c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5d3c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void pef_tiff_packer_delete(cls_105b5d3c *param_1,uint param_2)

{
  if (param_1 != (cls_105b5d3c *)0x0) {
    param_1->field_0x1c = 0x105b5d3c/*ROM*/;
    lens_fw_update_teardown(0x38 + (uint32_t)param_1,0x3,0xc,(void *)pef_tiff_segment_delete,0);
    cls_105b68e8_delete((cls_105b68e8 *)&param_1->field_0x24,2);
    cls_105b6358_delete((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d pef_tiff_packer_set_buffer @ 0x104a1564
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t pef_tiff_packer_set_buffer(cls_105b5d3c *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  param_1->field_0x14 = *param_2;
  uVar1 = param_2[1];
  param_1->field_0x18 = uVar1;
  param_1->field_0x28 = param_1->field_0x14;
  param_1->field_0x2c = uVar1;
  FUN_104a77a0((int)(&param_1->field_0x24), (uint8_t)(1));
  return 1;
}

/* @k10d pef_tiff_packer_init_header @ 0x104a1596
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_set_buffer 0x104a1564)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_tiff_packer_init_header(void)

{
  return 1;
}

/* @k10d pef_tiff_packer_noop @ 0x104a159a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_init_header 0x104a1596)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_tiff_packer_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d pef_tiff_packer_pack_capture @ 0x104a159c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t pef_tiff_packer_pack_capture(cls_105b5d3c *param_1,int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  
  param_1->field_0x4 = (uint32_t)(param_2);
  puVar3 = (uint32_t *)*param_2;
  param_1->field_0xc = (uint32_t)(puVar3);
  param_1->field_0x10 = puVar3[4];
  iVar1 = pef_tiff_packer_build_capture((uint32_t)param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(param_1->field_0x1c))[8].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x1c))[8].adj);
  }
  return uVar2;
}

/* @k10d pef_tiff_packer_pack_reencode_noop @ 0x104a15d8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_pack_capture 0x104a159c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_tiff_packer_pack_reencode_noop(void)

{
  return 0;
}

/* @k10d pef_tiff_packer_get_hdr_size @ 0x104a15dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_pack_capture 0x104a159c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_tiff_packer_get_hdr_size(int param_1)

{
  return **(uint32_t **)(param_1 + 0x20);
}

/* @k10d pef_tiff_packer_get_segment @ 0x104a15e4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_get_hdr_size 0x104a15dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int pef_tiff_packer_get_segment(int param_1,int param_2)

{
  return param_1 + 0x38 + param_2 * 0xc;
}

/* @k10d pef_tiff_packer_get_seg_count @ 0x104a15f4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after pef_tiff_packer_get_hdr_size 0x104a15dc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t pef_tiff_packer_get_seg_count(void)

{
  return 3;
}

/* @k10d pef_tiff_packer_build_capture @ 0x104a15f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
bool pef_tiff_packer_build_capture(int param_1)

{
  int iVar1;
  
  call_subroutine_with_object_fields((uint32_t)param_1);
  iVar1 = *(int *)(*(int *)(param_1 + 0x20) + 8);
  iVar1 = (((vtbl_entry*)(iVar1))[5].fn)
                    (*(int *)(param_1 + 0x20) + (int)((vtbl_entry*)(iVar1))[5].adj,param_1 + 0x24,
                     *(uint32_t *)(param_1 + 4));
  if (iVar1 != 0) {
    pef_tiff_packer_copy_segments(param_1);
  }
  return iVar1 != 0;
}

/* @k10d pef_tiff_packer_copy_segments @ 0x104a1638
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void pef_tiff_packer_copy_segments(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = read_struct_field_by_index_104a2a78(*(void **)(param_1 + 4),1);
  iVar1 = *(int *)(iVar4 + 0x30);
  iVar2 = *(int *)(param_1 + 0x14);
  iVar3 = *(int *)(iVar4 + 0x2c);
  iVar4 = *(int *)(iVar4 + 0x18);
  while (iVar4 != 0) {
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar4 + iVar2 + iVar1) = *(uint8_t *)(iVar4 + iVar3);
  }
  iVar5 = read_struct_field_by_index_104a2a78(*(void **)(param_1 + 4),0);
  iVar1 = *(int *)(iVar5 + 0x30);
  iVar2 = *(int *)(param_1 + 0x14);
  iVar3 = *(int *)(iVar5 + 0x2c);
  iVar4 = *(int *)(iVar5 + 0x18);
  while (iVar4 != 0) {
    iVar4 = iVar4 + -1;
    *(uint8_t *)(iVar4 + iVar2 + iVar1) = *(uint8_t *)(iVar4 + iVar3);
  }
  iVar4 = *(int *)(iVar5 + 0x30);
  iVar1 = *(int *)(iVar5 + 0x18);
  *(uint32_t *)(param_1 + 0x38) = 0;
  *(uint32_t *)(param_1 + 0x3c) = *(uint32_t *)(param_1 + 0x14);
  *(uint *)(param_1 + 0x40) = iVar4 + (iVar1 + 3U & 0xfffffffc);
  iVar4 = read_struct_field_by_index_104a2a78(*(void **)(param_1 + 4),3);
  *(uint32_t *)(param_1 + 0x44) = *(uint32_t *)(iVar4 + 0x30);
  *(uint32_t *)(param_1 + 0x48) = *(uint32_t *)(iVar4 + 0x2c);
  *(uint *)(param_1 + 0x4c) = *(int *)(iVar4 + 0x18) + 3U & 0xfffffffc;
  iVar4 = read_struct_field_by_index_104a2a78(*(void **)(param_1 + 4),2);
  *(uint32_t *)(param_1 + 0x50) = *(uint32_t *)(iVar4 + 0x30);
  *(uint32_t *)(param_1 + 0x54) = *(uint32_t *)(iVar4 + 0x2c);
  *(uint32_t *)(param_1 + 0x58) = *(uint32_t *)(iVar4 + 0x18);
  return;
}
