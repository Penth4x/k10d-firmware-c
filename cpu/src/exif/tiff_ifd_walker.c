/* ---------------------------------------------------------------------------
 * tiff_ifd_walker.c — TiffIfdWalker (0x01 bytes: recursive TIFF IFD tree walker & cleanup + min helper), 8 functions (Unit 203)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_subifd_tag_entry.h"
#include "exif_tag_entry.h"
#include "exif_ifd_table.h"
#include "tiff_ifd_walker.h"

/* @k10d tiff_ifd_walker_new @ 0x10499ffa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
void tiff_ifd_walker_new(TiffIfdWalker *self)

{
  if ((self != (TiffIfdWalker *)0x0) ||
     (self = (TiffIfdWalker *)heap_alloc((void *)sizeof(TiffIfdWalker)), self != (TiffIfdWalker *)0x0)) {
    self->stop_next_ifd = 0;
  }
  return;
}

/* @k10d tiff_ifd_walker_delete @ 0x1049a016
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Frees a heap block via heap_free when the pointer is non-NULL and the low bit of the
 *   flag parameter is set.
 * summary:
 *   Checks that param_1 is non-NULL and that bit 0 of param_2 is set; if both hold, calls
 *   heap_free on param_1. This matches the C++ operator delete idiom where the low flag bit
 *   indicates the object was heap-allocated. No other side effects.
 * @end */
void tiff_ifd_walker_delete(TiffIfdWalker *self, uint flags)

{
  if ((self != (TiffIfdWalker *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d tiff_ifd_walker_walk_ifd @ 0x1049a02e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Iterates through a count of items, calling virtual methods on param_4 and param_5 to
 *   process each, with recursive handling for nested structures.
 * summary:
 *   The function first calls a virtual method on param_4 (slot at offset 0x1c) to retrieve
 *   a count into auStack_c[0]. It then allocates a structure via cls_105b6a00_new (constructor
 *   for cls_105b6a00) and initializes its fields with param_2, param_3, and param_5. It
 *   loops auStack_c[0] times, calling virtual methods on param_4 and param_5 to process each
 *   item. If a specific condition is met (iVar8 != 0 and subsequent checks), it may
 *   recursively call itself with a new count derived from param_4. Finally, it calls
 *   tiff_ifd_walker_destroy_node to finalize or commit the state.
 * @end */
/* WARNING: Instruction at (ram,0x1049a076) overlaps instruction at (ram,0x1049a074)
    */

int tiff_ifd_walker_walk_ifd(TiffIfdWalker *self, int *param_2, int param_3, int *param_4, int *param_5)

{
  short sVar1;
  bool bVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  code *pcVar7;
  int iVar8;
  uint32_t *puVar9;
  uint32_t auStack_4c[1];
  struct {   /* stock frame layout: SP-0x20 .. SP-0x8 (0x18 bytes) */
    int iStack_20;  /* +0x00 */
    int *piStack_1c;  /* +0x04 */
    uint8_t _pad_08[4];  /* +0x08 */
    int auStack_14[2];  /* +0x0c */
    uint16_t auStack_c[2];  /* +0x14 */
  } _cfg_20;
  
  puVar9 = (uint32_t *)auStack_4c;
  _cfg_20.iStack_20 = 0;
  _cfg_20.auStack_14[0] = 0;
  bVar2 = false;
  _cfg_20.auStack_c[0] = 0;
  (((vtbl_entry*)(*param_4))[3].fn)((int)((vtbl_entry*)(*param_4))[3].adj + (int)param_4,&_cfg_20.auStack_c[0],1,param_3)
  ;
  iVar4 = tiff_ifd_walker_is_valid_count(self,(uint)_cfg_20.auStack_c[0]);
  if (iVar4 == 0) {
    return _cfg_20.auStack_14[0];
  }
  iVar6 = param_3 + 2;
  _cfg_20.auStack_14[0] = (int)(uintptr_t)exif_ifd_table_new((ExifIfdTable *)(uintptr_t)((uint32_t *)0x0),(uint)_cfg_20.auStack_c[0]);
  _cfg_20.piStack_1c = param_2;
  iVar4 = 8;
  do {
    iVar8 = iVar4 + -4;
    *(uint32_t *)(iVar8 + _cfg_20.auStack_14[0] + 0x20) = *(uint32_t *)((int)&_cfg_20.iStack_20 + iVar4);
    iVar4 = iVar8;
  } while (iVar8 != 0);
  *(int *)(_cfg_20.auStack_14[0] + 0x28) = param_3;
  *(int **)(_cfg_20.auStack_14[0] + 0x30) = param_5;
  uVar3 = 0;
  if (_cfg_20.auStack_c[0] != 0) {
    iVar4 = iVar6;
    do {
      _cfg_20.auStack_c[1] = 0;
      (((vtbl_entry*)(*param_4))[3].fn)
                ((int)((vtbl_entry*)(*param_4))[3].adj + (int)param_4,&_cfg_20.auStack_c[1],1,iVar4);
      sVar1 = *(short *)(*param_5 + 0x18);
      pcVar7 = *(code **)(*param_5 + 0x1c);
      *puVar9 = 0;
      iVar8 = (*pcVar7)((int)sVar1 + (int)param_5,_cfg_20.auStack_c[1],0,0,*puVar9);
      if (iVar8 != 0) {
        (((vtbl_entry*)(*(int *)(iVar8 + 0x10)))[2].fn)
                  (((vtbl_entry*)(*(int *)(iVar8 + 0x10)))[2].adj + iVar8,param_4,iVar4);
        exif_ifd_table_add_entry((ExifIfdTable *)(uintptr_t)(_cfg_20.auStack_14[0]),iVar8);
        iVar6 = iVar4 + 0xc;
        iVar5 = (((vtbl_entry*)(*param_5))[5].fn)
                          ((int)((vtbl_entry*)(*param_5))[5].adj + (int)param_5,_cfg_20.auStack_c[1]);
        if ((iVar5 != 0) && (iVar8 = tiff_ifd_walker_walk_sub_ifds(self,(void*)(iVar8),param_4,param_5), iVar8 == 0)) {
          bVar2 = true;
          break;
        }
      }
      iVar6 = iVar4 + 0xc;
      uVar3 = uVar3 + 1;
      iVar4 = iVar6;
    } while (uVar3 < _cfg_20.auStack_c[0]);
  }
  if (!bVar2) {
    _cfg_20.auStack_14[1] = _cfg_20.iStack_20;
    (((vtbl_entry*)(*param_4))[4].fn)
              ((int)((vtbl_entry*)(*param_4))[4].adj + (int)param_4,&_cfg_20.auStack_14[1],1,iVar6);
    if ((_cfg_20.auStack_14[1] != 0) && (self->stop_next_ifd == 0)) {
      *puVar9 = (uint32_t)(param_5);
      iVar4 = tiff_ifd_walker_walk_ifd(self, (int *)0x0,_cfg_20.auStack_14[1],param_4,(int *)*puVar9);
      if (iVar4 == 0) goto code_r0x1049a1b0;
      *(int *)(_cfg_20.auStack_14[0] + 0x2c) = iVar4;
    }
  }
  if (!bVar2) {
    return _cfg_20.auStack_14[0];
  }
code_r0x1049a1b0:
  tiff_ifd_walker_destroy_node(self, &_cfg_20.auStack_14[0]);
  return _cfg_20.auStack_14[0];
}

/* @k10d tiff_ifd_walker_free_tree @ 0x1049a1c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Stores param_2 on the stack and forwards both arguments to tiff_ifd_walker_destroy_node.
 * summary:
 *   The function takes a pointer and an integer, places the integer in a local stack
 *   variable, and calls tiff_ifd_walker_destroy_node with the pointer and the address of that local.
 *   It acts as a thin wrapper or thunk around tiff_ifd_walker_destroy_node. No other side effects or
 *   globals are touched.
 * @end */
void tiff_ifd_walker_free_tree(TiffIfdWalker *self, int root_node)

{
  int iStack_4;
  
  iStack_4 = root_node;
  tiff_ifd_walker_destroy_node(self, &iStack_4);
  return;
}

/* @k10d tiff_ifd_walker_walk_sub_ifds @ 0x1049a1d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Loops over entries in a list, calling virtual methods and helpers to process each one
 *   until failure or completion.
 * summary:
 *   The function iterates through a count stored at param_2+2. For each index, it invokes
 *   two virtual methods on the object in param_4 (slots at offsets 0x4c and 0x3c) and calls
 *   read_table_entry_by_index. If all three return valid non-zero results, it calls
 *   tiff_ifd_walker_walk_ifd with the results; if that returns NULL, it stops the
 *   loop. Otherwise, it calls store_pointer_in_array_and_notify with the result. Returns 1
 *   on success/completion, 0 on failure.
 * @end */
int tiff_ifd_walker_walk_sub_ifds(TiffIfdWalker *self, uint16_t *param_2, int *param_3, int *param_4)

{
  int iVar1;
  int *piVar2;
  int iVar3;
  void *pvVar4;
  uint uVar5;
  int *piVar6;
  /* stock frame offsets 0x30..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_30[1];
    uint8_t pad_0_[24];
    int iStack_14;
    uint8_t tail_[8];
  } frame_;
  piVar6 = (int *)frame_.auStack_30;
  frame_.iStack_14 = 1;
  uVar5 = 0;
  if (*(int *)(param_2 + 2) != 0) {
    do {
      iVar1 = (((vtbl_entry*)(*param_4))[9].fn)
                        ((int)((vtbl_entry*)(*param_4))[9].adj + (int)param_4,*param_2,param_3,param_4);
      piVar2 = (int *)(((vtbl_entry*)(*param_4))[7].fn)
                                ((int)((vtbl_entry*)(*param_4))[7].adj + (int)param_4,*param_2);
      iVar3 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),uVar5);
      if (((iVar1 != 0) && (piVar2 != (int *)0xffffffff)) && (iVar3 != 0)) {
        *piVar6 = iVar1;
        pvVar4 = (void *)tiff_ifd_walker_walk_ifd(self, piVar2,iVar3,param_3,(int *)*piVar6);
        if (pvVar4 == 0) {
          frame_.iStack_14 = 0;
        }
        else {
          exif_subifd_tag_entry_set_subifd((ExifSubIfdTagEntry *)(uintptr_t)(param_2),pvVar4,iVar3,uVar5);
        }
      }
      uVar5 = uVar5 + 1;
    } while ((uVar5 < *(uint *)(param_2 + 2)) && (frame_.iStack_14 == 1));
  }
  return frame_.iStack_14;
}

/* @k10d tiff_ifd_walker_is_valid_count @ 0x1049a286
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Returns 1 if param_2 is between 1 and 100 inclusive, otherwise 0.
 * summary:
 *   The function performs a simple bounds check on the integer parameter param_2. It
 *   returns 1 (true) if the value is >= 1 and <= 100, and 0 (false) otherwise. The first
 *   parameter param_1 is unused in the logic. No callees are invoked.
 * @end */
uint32_t tiff_ifd_walker_is_valid_count(TiffIfdWalker *self, int count)

{
  uint32_t uVar1;
  
  (void)self;
  if ((count < 1) || (uVar1 = 1, 100 < count)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d tiff_ifd_walker_destroy_node @ 0x1049a296
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Recursively destroys an object and its child objects, then invokes a final cleanup
 *   virtual method.
 * summary:
 *   The function takes a pointer to an object pointer (param_2). It iterates through a
 *   linked list of child objects (accessed via offset 0x30), calling a virtual method at
 *   vtable offset 0x2c on each child. For each child, it recursively destroys any sub-
 *   children (offset 2) and then advances to the next sibling. After processing all
 *   children, it recursively destroys the object at offset 0x2c, calls a cleanup function
 *   (iterate_and_invoke_virtual_method), invokes a virtual method at vtable offset 0xc with
 *   argument 3, and finally nulls out the pointer in param_2. The pattern is consistent
 *   with a recursive destructor or cleanup routine for a tree-like data structure.
 * @end */
void tiff_ifd_walker_destroy_node(TiffIfdWalker *self, int *param_2)

{
  int iVar1;
  uint16_t *puVar2;
  uint uVar3;
  int *piVar4;
  int auStack_10[2];
  
  iVar1 = *param_2;
  if ((iVar1 != 0) && (piVar4 = *(int **)(iVar1 + 0x30), piVar4 != (int *)0x0)) {
    puVar2 = (uint16_t *)exif_ifd_table_first((ExifIfdTable *)(uintptr_t)(iVar1));
    if (puVar2 != (uint16_t *)0x0) {
      do {
        iVar1 = (((vtbl_entry*)(*piVar4))[5].fn)((int)((vtbl_entry*)(*piVar4))[5].adj + (int)piVar4,*puVar2)
        ;
        if ((iVar1 != 0) && (uVar3 = 0, *(int *)(puVar2 + 2) != 0)) {
          do {
            auStack_10[0] = exif_subifd_tag_entry_get_subifd((ExifSubIfdTagEntry *)(uintptr_t)((int)puVar2),uVar3);
            tiff_ifd_walker_destroy_node(self, &auStack_10[0]);
            uVar3 = uVar3 + 1;
          } while (uVar3 < *(uint *)(puVar2 + 2));
        }
        puVar2 = (uint16_t *)exif_ifd_table_next((ExifIfdTable *)(uintptr_t)(*param_2));
      } while (puVar2 != (uint16_t *)0x0);
    }
    auStack_10[1] = *(int *)(*param_2 + 0x2c);
    tiff_ifd_walker_destroy_node(self, &auStack_10[1]);
    exif_ifd_table_destroy_entries((ExifIfdTable *)(uintptr_t)(*param_2));
    iVar1 = *param_2;
    if (iVar1 != 0) {
      (((vtbl_entry*)(*(int *)(iVar1 + 0x34)))[1].fn)(*(short *)(*(int *)(iVar1 + 0x34) + 8) + iVar1,3);
    }
    *param_2 = 0;
  }
  return;
}

/* @k10d exif_reader_min_u32 @ 0x1049a362
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Returns the smaller of two unsigned integers.
 * summary:
 *   Compares param_1 and param_2, swapping param_1 to param_2 if param_2 is less than or
 *   equal to param_1. Returns the resulting minimum value. No side effects or memory
 *   accesses.
 * @end */
uint exif_reader_min_u32(uint param_1,uint param_2)

{
  if (param_2 <= param_1) {
    param_1 = param_2;
  }
  return param_1;
}
