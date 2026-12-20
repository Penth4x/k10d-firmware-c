/* ---------------------------------------------------------------------------
 * dcf_media_mgr.c — DcfMediaMgr (vtable 0x105aa9dc, 0x08 bytes, singleton 0x800487ec: owns SD/DCF media handler cls_105aa8bc), 7 functions (Unit 168)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sdfs_locked.h"
#include "dcf_media_mgr.h"

/* @k10d dcf_media_mgr_get_instance @ 0x1047c910
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
uint32_t dcf_media_mgr_get_instance(void)

{
  if (iRam800487f4 == 0) {
    iRam800487f4 = 1;
    dcf_media_mgr_new((cls_105aa9dc *)0x800487ec/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000ffc4/*SDRAM*/);
  }
  return 0x800487ec/*SDRAM*/;
}

/* @k10d dcf_media_mgr_init @ 0x1047c942
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a sub-object, stores it at offset 4, and invokes virtual slot 2 of that sub-
 *   object with a prepared argument.
 * summary:
 *   The function calls cls_105aa8bc_new(0) and stores the result in param_1+4. It then
 *   calls init_pair_zero_minus_one, retrieves a pointer via
 *   get_or_create_sram_object_104816ee, and uses sdfs_locked_get_drive_offset to populate a
 *   local array. Finally, it performs a virtual call to slot 2 of the newly allocated sub-
 *   object (using the this-adjustment idiom) and calls free_if_flag_set_1047c8f8 before
 *   returning the virtual call's result. The specific camera subsystem role is not
 *   determinable from the provided callees.
 * @end */
uint32_t dcf_media_mgr_init(void *param_1)

{
  uint32_t uVar1;
  int iVar2;
  int aiStack_10 [2];
  
  uVar1 = (uint32_t)(cls_105aa8bc_new(0));
  *(uint32_t *)((int)param_1 + 4) = uVar1;
  init_pair_zero_minus_one(aiStack_10);
  iVar2 = get_or_create_sram_object_104816ee();
  aiStack_10[0] = sdfs_locked_get_drive_offset((SdFsLocked *)(uintptr_t)(*(void **)(iVar2 + 0xc)), 0);
  aiStack_10[1] = 0;
  iVar2 = **(int **)((int)param_1 + 4);
  uVar1 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)((int)param_1 + 4) + (int)((vtbl_entry*)(iVar2))[2].adj,aiStack_10);
  free_if_flag_set_1047c8f8(aiStack_10,2);
  return uVar1;
}

/* @k10d dcf_media_mgr_start @ 0x1047c9b4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dereferences a pointer at offset 4 of the input object and calls virtual slot 3 of that
 *   nested object with argument 0.
 * summary:
 *   The function reads an integer pointer from offset 4 of param_1. It then performs a
 *   virtual call on the object pointed to by that integer, specifically invoking slot 3
 *   (offset 0x1c in the vtable) with a this-adjustment from offset 0x18 and a single
 *   argument of 0. No other side effects or memory writes are visible in the pseudocode.
 * @end */
void dcf_media_mgr_start(cls_105aa9dc *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[3].adj),0);
  return;
}

/* @k10d dcf_media_mgr_stop @ 0x1047c9d2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 4 on a nested object, then virtual slot 1 with argument 3 on the
 *   same object if non-null.
 * summary:
 *   The function dereferences the pointer at offset 4 of param_1 to obtain a nested object
 *   pointer. It first invokes virtual slot 4 (vtable offset 0x24) on that nested object,
 *   passing the this-adjusted pointer. It then re-reads the pointer at offset 4 and, if
 *   non-null, invokes virtual slot 1 (vtable offset 0xc) with argument 3. No camera-
 *   specific subsystem is identifiable from the code or callees.
 * @end */
void dcf_media_mgr_stop(cls_105aa9dc *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)param_1->field_0x4;
  iVar2 = *piVar1;
  (((vtbl_entry*)(iVar2))[4].fn)((void *)((int)piVar1 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  return;
}

/* @k10d dcf_media_mgr_diag_stack @ 0x1047ca0c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 4 of the object and calls a helper with that pointer plus
 *   4.
 * summary:
 *   The function takes an object pointer (param_1), dereferences the int at offset +4, adds
 *   4 to it, and passes the result as the sole argument to kernel_diag_taskstack. It is
 *   virtual slot 5 of cls_105aa9dc. No other side effects are visible.
 * @end */
void dcf_media_mgr_diag_stack(cls_105aa9dc *param_1)

{
  kernel_diag_taskstack((cls_105a2c1c *)((param_1->field_0x4 + 4)));
  return;
}

/* @k10d dcf_media_mgr_new @ 0x1047ca20
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aa9dc; returns param_1)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aa9dc (vtable 0x105aa9dc, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aa9dc; returns param_1
 * @end */
cls_1059e380 * dcf_media_mgr_new(cls_105aa9dc *param_1)

{
  if ((param_1 != (cls_105aa9dc *)0x0) || (param_1 = (cls_105aa9dc *)heap_alloc((void *)8), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    cls_1059e380_new((cls_1059e380 *)param_1);
    ((cls_1059e380 *)param_1)->field_0x0 = (uint32_t)((void *)0x105aa9dc/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uint32_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d dcf_media_mgr_delete @ 0x1047ca5a
 * name: verified (structural evidence: stores vtable 0x105aa9dc to *this; heap_free(this) under (param_2 & 1))
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aa9dc (vtable 0x105aa9dc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aa9dc to *this; heap_free(this) under (param_2 & 1)
 * @end */
void dcf_media_mgr_delete(cls_105aa9dc *param_1,uint param_2)

{
  if (param_1 != (cls_105aa9dc *)0x0) {
    *(void **)(&param_1->field_0x0) = (void *)0x105aa9dc/*ROM*/;
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
