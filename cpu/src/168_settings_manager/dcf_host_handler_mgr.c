/* ---------------------------------------------------------------------------
 * dcf_host_handler_mgr.c — DcfHostHandlerMgr (vtable 0x105aabd0, 0x08 bytes, singleton 0x800487f8: owns DcfHostHandler), 7 functions (Unit 168)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_host_handler.h"
#include "dcf_host_handler_mgr.h"

/* @k10d dcf_host_handler_mgr_get_instance @ 0x1047d00a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
uint32_t dcf_host_handler_mgr_get_instance(void)

{
  if (iRam80048800 == 0) {
    iRam80048800 = 1;
    dcf_host_handler_mgr_new((cls_105aabd0 *)0x800487f8/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000ffd8/*SDRAM*/);
  }
  return 0x800487f8/*SDRAM*/;
}

/* @k10d dcf_host_handler_mgr_init @ 0x1047d03c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_host_handler_mgr_init(cls_105aabd0 *param_1)

{
  void *puVar1;
  int iVar2;
  uint32_t uStack_c;
  
  puVar1 = (void *)dcf_host_handler_new((cls_105aaa50 *)0x0);
  param_1->field_0x4 = (uintptr_t)(puVar1);
  uStack_c = 0;
  iVar2 = get_or_create_sram_object_104816ee();
  uStack_c = *(uint32_t *)(iVar2 + 0x14);
  iVar2 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar2))[4].adj),&uStack_c);
  return;
}

/* @k10d dcf_host_handler_mgr_start @ 0x1047d084
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_host_handler_mgr_start(cls_105aabd0 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[5].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[5].adj),0);
  return;
}

/* @k10d dcf_host_handler_mgr_stop @ 0x1047d0a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 168_settings_manager (unit names are model-proposed)
 * @end */
void dcf_host_handler_mgr_stop(cls_105aabd0 *param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar2))[6].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar2))[6].adj));
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  return;
}

/* @k10d dcf_host_handler_mgr_diag_stack @ 0x1047d0da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads an integer at offset 4 of the object pointer and calls a helper with that value
 *   plus 8.
 * summary:
 *   The function takes an object pointer (param_1), dereferences the int at offset +4, adds
 *   8 to it, and passes the result as the sole argument to kernel_diag_taskstack. It is
 *   virtual slot 5 of cls_105aabd0. No other side effects or globals are touched.
 * @end */
void dcf_host_handler_mgr_diag_stack(cls_105aabd0 *param_1)

{
  kernel_diag_taskstack((cls_105a2c1c *)((param_1->field_0x4 + 8)));
  return;
}

/* @k10d dcf_host_handler_mgr_new @ 0x1047d0ee
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105aabd0; returns param_1)
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aabd0 (vtable 0x105aabd0, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105aabd0; returns param_1
 * @end */
cls_1059e380 * dcf_host_handler_mgr_new(cls_105aabd0 *param_1)

{
  if ((param_1 != (cls_105aabd0 *)0x0) ||
     (param_1 = (cls_105aabd0 *)heap_alloc((void *)8), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    cls_1059e380_new((cls_1059e380 *)param_1);
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105aabd0/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d dcf_host_handler_mgr_delete @ 0x1047d128
 * name: verified (structural evidence: stores vtable 0x105aabd0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aabd0 (vtable 0x105aabd0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aabd0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void dcf_host_handler_mgr_delete(cls_105aabd0 *param_1,uint param_2)

{
  if (param_1 != (cls_105aabd0 *)0x0) {
    *(void **)&param_1->field_0x0 = (void *)0x105aabd0/*ROM*/;
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
