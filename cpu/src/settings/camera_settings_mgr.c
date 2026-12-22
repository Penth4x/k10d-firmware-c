/* ---------------------------------------------------------------------------
 * camera_settings_mgr.c — CameraSettingsMgr (vtable 0x105ab92c, 0x28 bytes, singleton 0x80048908: owns 8 CameraSettingsStore instances + brand check), 6 functions (Unit 177)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"
#include "img_color_lut_loader.h"
#include "object_base.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"

/* @k10d camera_settings_mgr_get_instance @ 0x10485138
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t camera_settings_mgr_get_instance(void)

{
  /* Lazy-init singleton: if the flag word at 0x80048930 is still zero,
   * set it, construct the object at 0x80048908, and link the node at
   * 0x80010290 onto the global list.  Always returns the object address. */
  if (_DAT_80048930/*SDRAM*/ == 0) {
    _DAT_80048930/*SDRAM*/ = 1;
    camera_settings_mgr_new((CameraSettingsMgr *)0x80048908/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010290/*SDRAM*/);
  }
  return 0x80048908/*SDRAM*/;
}

/* @k10d camera_settings_mgr_init @ 0x1048516a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
/* WARNING: Instruction at (ram,0x1048528c) overlaps instruction at (ram,0x1048528a)
    */

void camera_settings_mgr_init(CameraSettingsMgr *self)

{
  void *pv_alloc_;
  int iVar1;
  int *piVar2;
  int iVar3;
  int iStack_10;
  
  iStack_10 = 1;
  iVar3 = 0;
  while( true ) {
    pv_alloc_ = heap_alloc((void *)0x358);
    iVar1 = (uintptr_t)pv_alloc_;
    if (iVar1 == 0) {
      iVar1 = 0;
    }
    else {
      camera_settings_store_new((CameraSettingsStore *)(uintptr_t)iVar1);
    }
    *(int *)((int)self + iVar3 + 4) = iVar1;
    piVar2 = *(int **)((int)self + iVar3 + 4);
    iVar1 = *piVar2;
    (((vtbl_entry*)(iVar1))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(iVar1))[2].adj, 0);
    pv_alloc_ = heap_alloc((void *)0x358);
    iVar1 = (uintptr_t)pv_alloc_;
    if (iVar1 == 0) {
      iVar1 = 0;
    }
    else {
      camera_settings_store_new((CameraSettingsStore *)(uintptr_t)iVar1);
    }
    *(int *)((int)self + iVar3 + 8) = iVar1;
    piVar2 = *(int **)((int)self + iVar3 + 8);
    iVar1 = *piVar2;
    (((vtbl_entry*)(iVar1))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(iVar1))[2].adj, 0);
    pv_alloc_ = heap_alloc((void *)0x358);
    iVar1 = (uintptr_t)pv_alloc_;
    if (iVar1 == 0) {
      iVar1 = 0;
    }
    else {
      camera_settings_store_new((CameraSettingsStore *)(uintptr_t)iVar1);
    }
    *(int *)((int)self + iVar3 + 0xc) = iVar1;
    piVar2 = *(int **)((int)self + iVar3 + 0xc);
    iVar1 = *piVar2;
    (((vtbl_entry*)(iVar1))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(iVar1))[2].adj, 0);
    pv_alloc_ = heap_alloc((void *)0x358);
    iVar1 = (uintptr_t)pv_alloc_;
    if (iVar1 == 0) {
      iVar1 = 0;
    }
    else {
      camera_settings_store_new((CameraSettingsStore *)(uintptr_t)iVar1);
    }
    *(int *)((int)self + iVar3 + 0x10) = iVar1;
    piVar2 = *(int **)((int)self + iVar3 + 0x10);
    iVar1 = *piVar2;
    (((vtbl_entry*)(iVar1))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(iVar1))[2].adj, 0);
    iStack_10 = iStack_10 + -1;
    if (iStack_10 < 0) break;
    iVar3 = iVar3 + 0x10;
  }
  piVar2 = (int *)heap_alloc((void *)0x1d4);
  self->extra_store = piVar2;
  if (piVar2 != (int *)0x0) {
    img_color_lut_loader_new((ImgColorLutLoader *)(void *)piVar2);
    (((vtbl_entry*)(*piVar2))[2].fn)((int)((vtbl_entry*)(*piVar2))[2].adj + (int)piVar2, 0);
  }
  return;
}

/* @k10d camera_settings_mgr_start @ 0x104852d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over four child object pointers in the struct and calls their virtual slot 3
 *   with a boolean flag derived from a callee.
 * summary:
 *   The function calls heap_alloc_one_byte_1045926e and return_pentax_corp_string_ptr to
 *   obtain a pointer, then passes it to compare_buffer_bytes with a constant address and
 *   size 6 to generate a boolean flag. It loops through four pointers at offsets 0x04,
 *   0x08, 0x0c, and 0x10 in param_1, calling virtual slot 3 (offset 0x1c) on each non-null
 *   object with the flag. Finally, it calls virtual slot 3 on the object at offset 0x24
 *   with 0 and returns the result.
 * @end */
uint32_t camera_settings_mgr_start(CameraSettingsMgr *self)

{
  int *piVar1;
  void *pvVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  bool bVar6;
  uint8_t uStack_9;
  
  camera_model_info_new((int)&uStack_9);
  pvVar2 = (void *)camera_model_info_get_maker_corp((uint32_t)(&uStack_9));
  iVar3 = compare_buffer_bytes(pvVar2, (void *)0x105ab95c/*ROM*/, 6);
  bVar6 = iVar3 != 0;
  iVar5 = 1;
  iVar3 = 0;
  do {
    piVar1 = *(int **)((int)&self->stores[0] + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1, bVar6);
    }
    piVar1 = *(int **)((int)&self->stores[1] + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1, bVar6);
    }
    piVar1 = *(int **)((int)&self->stores[2] + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1, bVar6);
    }
    piVar1 = *(int **)((int)&self->stores[3] + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1, bVar6);
    }
    iVar5 = iVar5 + -1;
    iVar3 = iVar3 + 0x10;
  } while (-1 < iVar5);
  iVar3 = *self->extra_store;
  uVar4 = (((vtbl_entry*)(iVar3))[3].fn)
                    ((void *)((int)self->extra_store + (int)((vtbl_entry*)(iVar3))[3].adj), 0);
  camera_model_info_delete(&uStack_9, 2);
  return uVar4;
}

/* @k10d camera_settings_mgr_stop @ 0x104853c2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over three pairs of object pointers in the struct, calls virtual slots 4 and 1
 *   on each non-null object, then nulls the pointers.
 * summary:
 *   This function is virtual slot 4 of class cls_105ab92c. It loops three times over 8-byte
 *   strides in the object, treating each pair of pointers as C++ objects. For each non-null
 *   pointer, it invokes virtual slot 4 (offset 0x24) and then virtual slot 1 (offset 0xc)
 *   with argument 3, before setting the pointer to null. It finally clears the field at
 *   offset 0x24. The behavior is consistent with a cleanup or destructor-like routine for
 *   member objects, but the specific camera subsystem role is not determinable from the
 *   pseudocode alone.
 * @end */
void camera_settings_mgr_stop(CameraSettingsMgr *self)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 3;
  iVar2 = 0;
  do {
    piVar1 = *(int **)((int)&self->stores[0] + iVar2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1);
      piVar1 = *(int **)((int)&self->stores[0] + iVar2);
      if (piVar1 != (int *)0x0) {
        (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1, 3);
      }
    }
    *(uint32_t *)((int)&self->stores[0] + iVar2) = 0;
    piVar1 = *(int **)((int)&self->stores[1] + iVar2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1);
      piVar1 = *(int **)((int)&self->stores[1] + iVar2);
      if (piVar1 != (int *)0x0) {
        (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1, 3);
      }
    }
    *(uint32_t *)((int)&self->stores[1] + iVar2) = 0;
    iVar3 = iVar3 + -1;
    iVar2 = iVar2 + 8;
  } while (-1 < iVar3);
  self->extra_store = (int *)0x0;
  return;
}

/* @k10d camera_settings_mgr_new @ 0x10485460
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105ab92c; returns param_1)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab92c (vtable 0x105ab92c, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105ab92c; returns param_1
 * @end */
CameraSettingsMgr *camera_settings_mgr_new(CameraSettingsMgr *self)

{
  int byte_offset;
  int iter_count;

  if ((self != (CameraSettingsMgr *)0x0) ||
     (self = (CameraSettingsMgr *)heap_alloc((void *)sizeof(CameraSettingsMgr)), self != (CameraSettingsMgr *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uintptr_t)(&DAT_105ab92c/*ROM*/);
    iter_count = 1;
    byte_offset = 0;
    do {
      *(uint32_t *)((uint8_t *)&self->stores[0] + byte_offset) = 0;
      *(uint32_t *)((uint8_t *)&self->stores[1] + byte_offset) = 0;
      *(uint32_t *)((uint8_t *)&self->stores[2] + byte_offset) = 0;
      *(uint32_t *)((uint8_t *)&self->stores[3] + byte_offset) = 0;
      iter_count = iter_count + -1;
      byte_offset = byte_offset + 0x10;
    } while (-1 < iter_count);
    self->extra_store = (int *)0x0;
  }
  return self;
}

/* @k10d camera_settings_mgr_delete @ 0x104854c2
 * name: verified (structural evidence: stores vtable 0x105ab92c to *this; heap_free(this) under (param_2 & 1))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab92c (vtable 0x105ab92c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab92c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void camera_settings_mgr_delete(CameraSettingsMgr *self, uint flags)

{
  if (self != (CameraSettingsMgr *)0x0) {
    self->vtable = (uint32_t)&DAT_105ab92c/*ROM*/;
    camera_settings_mgr_stop(self);
    object_base_delete((ObjectBase *)(void *)((void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
