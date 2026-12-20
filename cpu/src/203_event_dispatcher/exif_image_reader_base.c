/* ---------------------------------------------------------------------------
 * exif_image_reader_base.c — ExifImageReaderBase (vtable 0x105b56ec @+0x10, 0x14 bytes: abstract base of JpegExifReader & RawTiffReader), 12 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "tiff_ifd_walker.h"
#include "exif_photo_info.h"
#include "exif_image_reader_base.h"

/* @k10d exif_image_reader_base_new @ 0x1049a36a
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105b56ec; returns param_1)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b56ec (vtable 0x105b56ec, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105b56ec; returns param_1
 * @end */
cls_105b56ec * exif_image_reader_base_new(cls_105b56ec *param_1)

{
  if ((param_1 != (cls_105b56ec *)0x0) ||
     (param_1 = (cls_105b56ec *)heap_alloc((void *)0x14), param_1 != (cls_105b56ec *)0x0)) {
    param_1->field_0x10 = 0x105b56ec/*ROM*/;
    param_1->field_0x0 = 0;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
  }
  return param_1;
}

/* @k10d exif_image_reader_base_delete @ 0x1049a39c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b56ec: resets the vtable pointer and frees the
 *   object when the heap flag is set.
 * summary:
 *   Takes an object pointer (param_1) and a flags word (param_2). If the pointer is non-
 *   NULL, it overwrites the vtable pointer at offset 0x10 with 0x105b56ec (the class's own
 *   vtable) to mark the object as destroyed. If bit 0 of param_2 is set, it calls heap_free
 *   to release the object. This is the standard Cfront deleting-destructor pattern: reset
 *   vtable, then free if heap-allocated. It is virtual slot 1 of cls_105b56ec and is called
 *   by the deleting destructors of cls_105b5628, cls_105b5694, and cls_105d6684, indicating
 *   cls_105b56ec is a base class of those types.
 * @end */
void exif_image_reader_base_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 0x10) = 0x105b56ec/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d exif_image_reader_base_stub_true_a @ 0x1049a3be
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 203_event_dispatcher (address-natural: after exif_image_reader_base_delete 0x1049a39c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_image_reader_base_stub_true_a(void)

{
  return 1;
}

/* @k10d exif_image_reader_base_stub_true_b @ 0x1049a3c2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 203_event_dispatcher (address-natural: after exif_image_reader_base_delete 0x1049a39c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_image_reader_base_stub_true_b(void)

{
  return 1;
}

/* @k10d exif_image_reader_base_stub_noop_a @ 0x1049a3c6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 203_event_dispatcher (address-natural: after exif_image_reader_base_delete 0x1049a39c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_image_reader_base_stub_noop_a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d exif_image_reader_base_stub_false_a @ 0x1049a3c8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 203_event_dispatcher (address-natural: after exif_image_reader_base_delete 0x1049a39c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_image_reader_base_stub_false_a(void)

{
  return 0;
}

/* @k10d exif_image_reader_base_stub_false_b @ 0x1049a3cc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 203_event_dispatcher (address-natural: after exif_image_reader_base_delete 0x1049a39c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_image_reader_base_stub_false_b(void)

{
  return 0;
}

/* @k10d exif_image_reader_base_stub_noop_b @ 0x1049a3d0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 203_event_dispatcher (address-natural: after exif_image_reader_base_delete 0x1049a39c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_image_reader_base_stub_noop_b(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d exif_image_reader_base_read_direct @ 0x1049a3d2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Invokes two virtual methods on an object referenced by param_1, passing results from
 *   helper functions as arguments.
 * summary:
 *   The function dereferences a pointer at param_1+4 and calls exif_image_rec_get_subimage
 *   and exif_image_rec_get_subimage_size with param_2. It then performs two virtual
 *   calls on the object at param_1+8: first via vtable slot 6 (offset 0x34), and if the
 *   result is non-zero, via vtable slot 4 (offset 0x24). The return value is the result of
 *   the second virtual call or zero if the first failed. The specific subsystem or role is
 *   not determinable from the pseudocode alone.
 * @end */
uint32_t exif_image_reader_base_read_direct(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t uVar5;
  
  uVar4 = *(uint32_t *)**(uint32_t **)(param_1 + 4);
  iVar1 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)*(uint32_t **)(param_1 + 4),param_2);
  uVar5 = *(uint32_t *)(iVar1 + 0x30);
  uVar3 = *(uint32_t *)((int)*(void **)(param_1 + 4) + 8);
  uVar2 = exif_image_rec_get_subimage_size((ExifImageRecord *)*(void **)(param_1 + 4),param_2);
  iVar1 = **(int **)(param_1 + 8);
  iVar1 = (((vtbl_entry*)(iVar1))[6].fn)
                    ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar1))[6].adj,uVar4,uVar5,0);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    iVar1 = **(int **)(param_1 + 8);
    uVar2 = (((vtbl_entry*)(iVar1))[4].fn)
                      ((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar1))[4].adj,uVar4,uVar3,uVar2
                      );
  }
  return uVar2;
}

/* @k10d exif_image_reader_base_read_chunked @ 0x1049a44e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Splits a data buffer into chunks and transfers them via a virtual interface, returning
 *   success if all chunks are sent.
 * summary:
 *   The function calculates chunk sizes using exif_image_rec_get_subimage and
 *   exif_image_rec_get_subimage_size. It iterates, calling exif_reader_min_u32 to
 *   determine the current chunk size and invoking a virtual method (slot 3) on an object in
 *   param_1[2] to perform the transfer. It updates offsets and continues until the total
 *   size is reached or an error occurs.
 * @end */
bool exif_image_reader_base_read_chunked(int *param_1,int param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  bool bVar7;
  
  bVar7 = false;
  uVar1 = **(uint32_t **)param_1[1];
  iVar3 = (int)(uintptr_t)exif_image_rec_get_subimage((ExifImageRecord *)param_1[1],param_2);
  uVar2 = *(uint32_t *)(iVar3 + 0x30);
  iVar4 = *(int *)(param_1[1] + 8);
  iVar3 = exif_image_rec_get_subimage_size((ExifImageRecord *)param_1[1],param_2);
  iVar5 = *(int *)param_1[2];
  iVar5 = (((vtbl_entry*)(iVar5))[6].fn)(param_1[2] + (int)((vtbl_entry*)(iVar5))[6].adj,uVar1,uVar2,0);
  if (iVar5 != 0) {
    while( true ) {
      iVar5 = exif_reader_min_u32(iVar3,param_1[3]);
      iVar6 = *(int *)param_1[2];
      iVar6 = (((vtbl_entry*)(iVar6))[4].fn)
                        (param_1[2] + (int)((vtbl_entry*)(iVar6))[4].adj,uVar1,iVar4,iVar5);
      if (iVar6 == 0) break;
      iVar6 = exif_image_reader_base_write_chunk(param_1,iVar5);
      iVar3 = iVar3 - iVar5;
      iVar4 = iVar5 + iVar4;
      if ((iVar3 == 0) || (iVar6 == 0)) break;
    }
    bVar7 = iVar3 == 0;
  }
  return bVar7;
}

/* @k10d exif_image_reader_base_write_chunk @ 0x1049a4f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
uint32_t exif_image_reader_base_write_chunk(int *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  param_1 = (int *)*param_1;
  uVar1 = 1;
  if (param_1 != (int *)0x0) {
    iVar2 = (((vtbl_entry*)(*param_1))[2].fn)
                      ((int)((vtbl_entry*)(*param_1))[2].adj + (int)param_1,0x41100,param_2);
    uVar1 = 1;
    if (iVar2 != 0) {
      uVar1 = 0;
    }
  }
  return uVar1;
}

/* @k10d exif_image_reader_base_is_ready @ 0x1049a528
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 203_event_dispatcher (address-natural: after exif_image_reader_base_write_chunk 0x1049a4f8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_image_reader_base_is_ready(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (*(int **)(param_1 + 4) != (int *)0x0) {
    iVar2 = *(int *)(**(int **)(param_1 + 4) + 0x10);
    *(int *)(param_1 + 8) = iVar2;
    uVar1 = 0;
    if (((iVar2 != 0) && (*(int *)(*(int *)(param_1 + 4) + 0xc) != 0)) &&
       (*(int *)(*(int *)(param_1 + 4) + 0x10) != 0)) {
      uVar1 = 1;
    }
  }
  return uVar1;
}
