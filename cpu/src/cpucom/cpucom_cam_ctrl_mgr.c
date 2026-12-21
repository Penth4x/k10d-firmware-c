#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_cam_ctrl.h"
#include "cpucom_cam_ctrl_mgr.h"

/* @k10d cpucom_cam_ctrl_mgr_instance @ 0x104bb22a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

/* Singleton getter: if the created-flag at 0x80049e44 is clear,
   set it, construct the object at 0x80049e38, and link the node
   at 0x8001078c into the global list.  Always returns the object
   address 0x80049e38. */
uint32_t cpucom_cam_ctrl_mgr_instance(void)
{
  if (_DAT_80049e44/*SDRAM*/ == 0) {
    _DAT_80049e44/*SDRAM*/ = 1;
    cpucom_cam_ctrl_mgr_new((cls_105b931c *)0x80049e38/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8001078c/*SDRAM*/);
  }
  return 0x80049e38/*SDRAM*/;
}

/* @k10d cpucom_cam_ctrl_mgr_init_children @ 0x104bb25c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

void cpucom_cam_ctrl_mgr_init_children(cls_105b931c *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)heap_alloc((void *)0x50);
  param_1->field_0x4 = (uintptr_t)((void *)piVar1);
  if (piVar1 != (int *)0x0) {
    cpucom_cam_ctrl_new((CpucomCamCtrl *)(uintptr_t)(piVar1));
    (((vtbl_entry*)(*piVar1))[2].fn)((void *)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1),0);
  }
  piVar1 = (int *)heap_alloc((void *)0x14);
  param_1->field_0x8 = (uintptr_t)((void *)piVar1);
  if (piVar1 != (int *)0x0) {
    cls_1061e19c_new(piVar1);
    (((vtbl_entry*)(*piVar1))[2].fn)((void *)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1),0);
  }
  return;
}

/* @k10d cpucom_cam_ctrl_mgr_start_children @ 0x104bb2d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * @end */

uint32_t cpucom_cam_ctrl_mgr_start_children(cls_105b931c *param_1)

{
  int *piVar1;
  uint32_t uVar2;
  
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 == (int *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(*piVar1))[3].fn)
                      ((void *)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1),0);
  }
  piVar1 = (int *)param_1->field_0x8;
  if (piVar1 != (int *)0x0) {
    uVar2 = (((vtbl_entry*)(*piVar1))[3].fn)
                      ((void *)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1),0);
  }
  return uVar2;
}

/* @k10d cpucom_cam_ctrl_mgr_release_children @ 0x104bb31e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Destroys and nulls the two object pointers stored at offsets 4 and 8 of the class
 *   instance.
 * summary:
 *   This function acts as a virtual cleanup method (slot 4) for class cls_105b931c. It
 *   retrieves the pointers at offsets 4 and 8, calls their virtual destructors (slot 3) and
 *   a secondary virtual method (slot 1) with argument 3 if non-null, then sets both
 *   pointers to zero. It is called by the class's deleting destructor to clean up member
 *   objects before the object itself is freed.
 * @end */

void cpucom_cam_ctrl_mgr_release_children(cls_105b931c *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[4].fn)((void *)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1));
    piVar1 = (int *)param_1->field_0x4;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x4 = (uintptr_t)((void *)0x0);
  piVar1 = (int *)param_1->field_0x8;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[4].fn)((void *)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1));
    piVar1 = (int *)param_1->field_0x8;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x8 = (uintptr_t)((void *)0x0);
  return;
}

/* @k10d cpucom_cam_ctrl_mgr_noop_slot5 @ 0x104bb39c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   No-op virtual method that immediately returns.
 * summary:
 *   The function body contains only a return statement with no operations, memory accesses,
 *   or calls. It is virtual slot 5 of class cls_105b931c, which derives from cls_1059e380.
 *   As an empty implementation, it likely serves as a default or placeholder for an
 *   interface method that this specific class does not need to override.
 * @end */

uint32_t cpucom_cam_ctrl_mgr_noop_slot5(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cpucom_cam_ctrl_mgr_new @ 0x104bb39e
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b931c; returns param_1)
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b931c (vtable 0x105b931c, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b931c; returns param_1
 * @end */

cls_1059e380 * cpucom_cam_ctrl_mgr_new(cls_105b931c *obj)

{
  if ((obj != (cls_105b931c *)0x0) ||
     (obj = (cls_105b931c *)heap_alloc((void *)0xc), (cls_1059e380 *)obj != (cls_1059e380 *)0x0)) {
    cls_1059e380 *base = (cls_1059e380 *)obj;
    cls_1059e380_new(base);
    base->field_0x0   = (uint32_t)&DAT_105b931c/*ROM*/;
    base->field1_0x4  = (uint32_t)(void *)0x0;
    base->field2_0x8  = (uint32_t)(void *)0x0;
  }
  return (cls_1059e380 *)obj;
}

/* @k10d cpucom_cam_ctrl_mgr_delete @ 0x104bb3dc
 * name: verified (structural evidence: stores vtable 0x105b931c to *this; heap_free(this) under (param_2 & 1))
 * unit: 224_ae_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b931c (vtable 0x105b931c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b931c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cpucom_cam_ctrl_mgr_delete(cls_105b931c *param_1,uint param_2)

{
  if (param_1 != (cls_105b931c *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105b931c/*ROM*/;
    cpucom_cam_ctrl_mgr_release_children(param_1);
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
