/* ---------------------------------------------------------------------------
 * exif_jpeg_packer.c — ExifJpegPacker (cls_105b5bd0, 0x64 bytes: JPEG SOI+APP1 header & 2-segment output packer), 17 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_jpeg_packer.h"

/* @k10d exif_jpeg_segment_new @ 0x1049f548
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates 12 bytes from the heap if param_1 is NULL, then zeroes the first three words
 *   of the buffer.
 * summary:
 *   Takes a pointer in r4; if it is NULL, calls heap_alloc(0xc) to obtain a 12-byte block.
 *   Regardless of whether the pointer was provided or newly allocated, it writes 0 to the
 *   first three 32-bit words of the buffer. The allocated pointer is returned in r4 even
 *   though the function is typed void.
 * @end */
void exif_jpeg_segment_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}

/* @k10d exif_jpeg_segment_delete @ 0x1049f56c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
void exif_jpeg_segment_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d exif_jpeg_packer_new @ 0x1049f584
 * name: verified (structural evidence: heap_alloc(0x64) when NULL; stores vtable 0x105b5bd0; returns param_1)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b5bd0 (vtable 0x105b5bd0, 0x64 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x64) when NULL; stores vtable 0x105b5bd0; returns param_1
 * @end */
cls_105b5bd0 * exif_jpeg_packer_new(cls_105b5bd0 *param_1)

{
  if ((param_1 != (cls_105b5bd0 *)0x0) ||
     (param_1 = (cls_105b5bd0 *)heap_alloc((void *)100), param_1 != (cls_105b5bd0 *)0x0)) {
    cls_105b6358_new((cls_105b6358 *)param_1);
    param_1->field_0x1c = 0x105b5bd0/*ROM*/;
    param_1->field_0x20 = 0;
    param_1->field_0x24 = 0;
    cls_105b68e8_new((cls_105b68e8 *)&param_1->field_0x28);
    param_1->field_0x3c = 0;
    get_lens_fw_update_status((char *)param_1 + 0x40, 2, 0xc, (vec_ctor_fn)exif_jpeg_segment_new);
    initialize_lens_update_object(&param_1->field_0x58,0xc);
  }
  return param_1;
}

/* @k10d exif_jpeg_packer_delete @ 0x1049f5fa
 * name: verified (structural evidence: stores vtable 0x105b5bd0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b5bd0 (vtable 0x105b5bd0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b5bd0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_jpeg_packer_delete(cls_105b5bd0 *param_1,uint param_2)

{
  if (param_1 != (cls_105b5bd0 *)0x0) {
    param_1->field_0x1c = 0x105b5bd0/*ROM*/;
    lens_fw_update_teardown(0x40 + (uint32_t)param_1,0x2,0xc,(void *)exif_jpeg_segment_delete,0);
    cls_105b68e8_delete((cls_105b68e8 *)&param_1->field_0x28,2);
    cls_105b6358_delete((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d exif_jpeg_packer_set_buffer @ 0x1049f660
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t exif_jpeg_packer_set_buffer(cls_105b5bd0 *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *param_2;
  param_1->field_0x14 = iVar2;
  iVar1 = param_2[1];
  param_1->field_0x18 = iVar1;
  param_1->field_0x2c = iVar2 + 0xc;
  param_1->field_0x30 = iVar1 + -0xc;
  FUN_104a77a0((int)(&param_1->field_0x28), (uint8_t)(1));
  return 1;
}

/* @k10d exif_jpeg_packer_init_app1_hdr @ 0x1049f692
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 58 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_set_buffer 0x1049f660)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_jpeg_packer_init_app1_hdr(int param_1)

{
  int iVar1;
  int iVar2;
  
  *(uint8_t *)(param_1 + 0x58) = 0xff;
  *(uint8_t *)(param_1 + 0x59) = 0xd8;
  *(uint8_t *)(param_1 + 0x5a) = 0xff;
  *(uint8_t *)(param_1 + 0x5b) = 0xe1;
  *(uint8_t *)(param_1 + 0x5c) = 0;
  *(uint8_t *)(param_1 + 0x5d) = 0;
  iVar2 = 6;
  do {
    iVar1 = iVar2 + -1;
    *(uint8_t *)(iVar1 + param_1 + 0x5e) = *(uint8_t *)(iVar2 + 0x105b5abd/*ROM*/);
    iVar2 = iVar1;
  } while (iVar1 != 0);
  return 1;
}

/* @k10d exif_jpeg_packer_noop @ 0x1049f6cc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_init_app1_hdr 0x1049f692)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_jpeg_packer_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d exif_jpeg_packer_pack_capture @ 0x1049f6ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t exif_jpeg_packer_pack_capture(cls_105b5bd0 *param_1,int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  
  param_1->field_0x4 = (uint32_t)(param_2);
  puVar3 = (uint32_t *)*param_2;
  param_1->field_0xc = (uint32_t)(puVar3);
  param_1->field_0x10 = puVar3[4];
  iVar1 = exif_jpeg_packer_build_capture((uint32_t)param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(param_1->field_0x1c))[8].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x1c))[8].adj);
  }
  return uVar2;
}

/* @k10d exif_jpeg_packer_pack_reencode @ 0x1049f70a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores two pointers into an object, calls a helper, and conditionally invokes a virtual
 *   method.
 * summary:
 *   The function writes param_2 to offset 8 and a value from param_2+4 to offset 0xc of the
 *   object at param_1. It copies a pointer from the second object to offset 0x10. It calls
 *   exif_jpeg_packer_build_reencode; if the result is non-zero, it performs a virtual
 *   call on the object at offset 0x1c (slot 2, based on the +0x44 offset and +0x40 this-
 *   adjustment). The return value is 0 if the helper returned 0, otherwise the result of
 *   the virtual call.
 * @end */
uint32_t exif_jpeg_packer_pack_reencode(cls_105b5bd0 *param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  
  param_1->field_0x8 = param_2;
  puVar3 = *(uint32_t **)(param_2 + 4);
  param_1->field_0xc = (uint32_t)(puVar3);
  param_1->field_0x10 = puVar3[4];
  iVar1 = exif_jpeg_packer_build_reencode((uint32_t)param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(param_1->field_0x1c))[8].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x1c))[8].adj);
  }
  return uVar2;
}

/* @k10d exif_jpeg_packer_get_hdr_size @ 0x1049f748
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_pack_reencode 0x1049f70a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int exif_jpeg_packer_get_hdr_size(int param_1)

{
  return **(int **)(param_1 + 0x20) + 0xc;
}

/* @k10d exif_jpeg_packer_get_segment @ 0x1049f752
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_get_hdr_size 0x1049f748)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int exif_jpeg_packer_get_segment(int param_1,int param_2)

{
  return param_1 + 0x40 + param_2 * 0xc;
}

/* @k10d exif_jpeg_packer_get_seg_count @ 0x1049f762
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 205_settings_manager (address-natural: after exif_jpeg_packer_get_hdr_size 0x1049f748)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_jpeg_packer_get_seg_count(void)

{
  return 2;
}

/* @k10d exif_jpeg_packer_build_capture @ 0x1049f766
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on a sub-object at offset 0x20 and conditionally executes
 *   follow-up handlers.
 * summary:
 *   The function first calls call_subroutine_with_object_fields, then dereferences a
 *   pointer at param_1+0x20 to access a vtable-like structure. It invokes a virtual
 *   function (slot at offset 0x2c) with the sub-object, a pointer at param_1+0x28, and a
 *   value from param_1+4. If the virtual call returns non-zero, it calls
 *   exif_jpeg_packer_copy_capture_segs and then exif_jpeg_packer_write_app1_hdr with a 16-bit
 *   value from param_1+0x3c. The return value is 0 or the result of
 *   exif_jpeg_packer_write_app1_hdr.
 * @end */
uint32_t exif_jpeg_packer_build_capture(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  call_subroutine_with_object_fields((uint32_t)param_1);
  iVar2 = *(int *)(*(int *)(param_1 + 0x20) + 8);
  iVar2 = (((vtbl_entry*)(iVar2))[5].fn)
                    (*(int *)(param_1 + 0x20) + (int)((vtbl_entry*)(iVar2))[5].adj,param_1 + 0x28,
                     *(uint32_t *)(param_1 + 4));
  if (iVar2 != 0) {
    exif_jpeg_packer_copy_capture_segs(param_1);
    uVar1 = exif_jpeg_packer_write_app1_hdr(param_1,*(uint16_t *)(param_1 + 0x3c));
  }
  return uVar1;
}

/* @k10d exif_jpeg_packer_copy_capture_segs @ 0x1049f7ac
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies two variable-length byte blocks from objects retrieved via
 *   read_struct_field_by_index_104a2a78 into a destination buffer.
 * summary:
 *   The function calls read_struct_field_by_index_104a2a78 with indices 1 and 0 to retrieve
 *   source objects, then copies byte arrays defined by offsets 0x18 (length), 0x2c
 *   (source), and 0x30 (destination offset) into a buffer at param_1+0x14. It subsequently
 *   calls read_struct_field_by_index_104a2a78 with index 2 to retrieve a third object and
 *   stores its fields at offsets 0x2c and 0x18 into param_1+0x50 and 0x54, along with
 *   calculated length/offset values in other fields of param_1.
 * @end */
void exif_jpeg_packer_copy_capture_segs(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  
  iVar3 = read_struct_field_by_index_104a2a78(*(void **)(param_1 + 4),1);
  iVar1 = *(int *)(param_1 + 0x14);
  iVar6 = *(int *)(iVar3 + 0x30);
  iVar2 = *(int *)(iVar3 + 0x2c);
  iVar3 = *(int *)(iVar3 + 0x18);
  while (iVar3 != 0) {
    iVar3 = iVar3 + -1;
    *(uint8_t *)(iVar3 + iVar1 + 0xc + iVar6) = *(uint8_t *)(iVar3 + iVar2);
  }
  iVar6 = read_struct_field_by_index_104a2a78(*(void **)(param_1 + 4),0);
  iVar1 = *(int *)(param_1 + 0x14);
  iVar7 = *(int *)(iVar6 + 0x30);
  iVar2 = *(int *)(iVar6 + 0x2c);
  iVar3 = *(int *)(iVar6 + 0x18);
  while (iVar3 != 0) {
    iVar3 = iVar3 + -1;
    *(uint8_t *)(iVar3 + iVar1 + 0xc + iVar7) = *(uint8_t *)(iVar3 + iVar2);
  }
  uVar4 = *(int *)(iVar6 + 0x30) + 0xc + (*(int *)(iVar6 + 0x18) + 3U & 0xfffffffc);
  *(uint32_t *)(param_1 + 0x40) = 0;
  *(uint32_t *)(param_1 + 0x44) = *(uint32_t *)(param_1 + 0x14);
  uVar5 = uVar4 & 0xffff;
  *(uint *)(param_1 + 0x48) = uVar5;
  iVar3 = read_struct_field_by_index_104a2a78(*(void **)(param_1 + 4),2);
  *(uint *)(param_1 + 0x4c) = uVar5;
  *(uint32_t *)(param_1 + 0x50) = *(uint32_t *)(iVar3 + 0x2c);
  *(uint32_t *)(param_1 + 0x54) = *(uint32_t *)(iVar3 + 0x18);
  *(short *)(param_1 + 0x3c) = (short)uVar4 + -2;
  return;
}

/* @k10d exif_jpeg_packer_build_reencode @ 0x1049f86c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object stored at offset 0x24, then conditionally calls two
 *   helper functions if the result is non-zero.
 * summary:
 *   The function dereferences a pointer at param_1+0x24 to get an object, then calls
 *   virtual slot 6 (offset 0x34) with a this-adjusted pointer and two arguments from
 *   param_1. If the return value is non-zero, it calls exif_jpeg_packer_copy_reencode_segs and
 *   exif_jpeg_packer_write_app1_hdr, returning the latter's result; otherwise it returns 0. The
 *   specific subsystem is not identifiable from the pseudocode alone.
 * @end */
uint32_t exif_jpeg_packer_build_reencode(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(*(int *)(param_1 + 0x24) + 8);
  iVar2 = (((vtbl_entry*)(iVar2))[6].fn)
                    (*(int *)(param_1 + 0x24) + (int)((vtbl_entry*)(iVar2))[6].adj,param_1 + 0x28,
                     *(uint32_t *)(param_1 + 8));
  uVar1 = 0;
  if (iVar2 != 0) {
    exif_jpeg_packer_copy_reencode_segs(param_1);
    uVar1 = exif_jpeg_packer_write_app1_hdr(param_1,*(uint16_t *)(param_1 + 0x3c));
  }
  return uVar1;
}

/* @k10d exif_jpeg_packer_copy_reencode_segs @ 0x1049f8ac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 205_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies two byte blocks from source structures into a destination buffer and stores
 *   their sizes and pointers.
 * summary:
 *   The function reads two source pointers from param_1+0x8 (offsets 0x10 and 0x0c). For
 *   each, it reads a length (offset 0x18) and source pointer (offset 0x2c) from the source
 *   structure, then copies that many bytes to a destination calculated from param_1+0x14
 *   plus an offset (0x30). It then writes the length, source pointer, and a calculated size
 *   value into fields at param_1+0x40 through 0x54. No callees are invoked.
 * @end */
void exif_jpeg_packer_copy_reencode_segs(int param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = *(int *)(*(int *)(param_1 + 8) + 0x10);
  iVar4 = *(int *)(param_1 + 0x14);
  iVar1 = *(int *)(iVar6 + 0x30);
  iVar5 = *(int *)(iVar6 + 0x2c);
  iVar6 = *(int *)(iVar6 + 0x18);
  while (iVar6 != 0) {
    iVar6 = iVar6 + -1;
    *(uint8_t *)(iVar6 + iVar4 + 0xc + iVar1) = *(uint8_t *)(iVar6 + iVar5);
  }
  iVar1 = *(int *)(param_1 + 0x14);
  iVar5 = *(int *)(*(int *)(param_1 + 8) + 0xc);
  iVar7 = *(int *)(iVar5 + 0x30);
  iVar4 = *(int *)(iVar5 + 0x2c);
  iVar6 = *(int *)(iVar5 + 0x18);
  while (iVar6 != 0) {
    iVar6 = iVar6 + -1;
    *(uint8_t *)(iVar6 + iVar1 + 0xc + iVar7) = *(uint8_t *)(iVar6 + iVar4);
  }
  uVar2 = *(int *)(iVar5 + 0x30) + 0xc + (*(int *)(iVar5 + 0x18) + 3U & 0xfffffffc);
  *(uint32_t *)(param_1 + 0x40) = 0;
  *(uint32_t *)(param_1 + 0x44) = *(uint32_t *)(param_1 + 0x14);
  uVar3 = uVar2 & 0xffff;
  *(uint *)(param_1 + 0x48) = uVar3;
  iVar6 = *(int *)(*(int *)(param_1 + 8) + 0x14);
  *(uint *)(param_1 + 0x4c) = uVar3;
  *(uint32_t *)(param_1 + 0x50) = *(uint32_t *)(iVar6 + 0x2c);
  *(uint32_t *)(param_1 + 0x54) = *(uint32_t *)(iVar6 + 0x18);
  *(short *)(param_1 + 0x3c) = (short)uVar2 + -2;
  return;
}

/* @k10d exif_jpeg_packer_write_app1_hdr @ 0x1049f950
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
uint32_t exif_jpeg_packer_write_app1_hdr(int param_1,uint param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  
  if (param_2 < 0xf7ff) {
    *(char *)(param_1 + 0x5c) = (char)(param_2 >> 8);
    *(char *)(param_1 + 0x5d) = (char)param_2;
    iVar1 = *(int *)(param_1 + 0x14);
    iVar3 = 0xc;
    do {
      iVar3 = iVar3 + -1;
      *(uint8_t *)(iVar3 + iVar1) = *(uint8_t *)(iVar3 + param_1 + 0x58);
    } while (iVar3 != 0);
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
