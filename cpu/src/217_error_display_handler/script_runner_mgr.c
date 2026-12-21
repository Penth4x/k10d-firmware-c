#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "script_runner_task.h"
#include "script_runner_mgr.h"

/* @k10d get_or_init_singleton_object_104b50ec @ 0x104b50ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t script_runner_mgr_get_instance(void)

{
  if (_DAT_8004929c/*SDRAM*/ == 0) {
    _DAT_8004929c/*SDRAM*/ = 1;
    script_runner_mgr_new((cls_105b857c *)0x80049294/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010714/*SDRAM*/);
  }
  return 0x80049294/*SDRAM*/;
}

/* @k10d init_object_with_heap_alloc_104b511e @ 0x104b511e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x78-byte object, initializes it, stores the pointer in param_1+4, and
 *   calls virtual slot 2 with argument 0.
 * summary:
 *   The function allocates 0x78 bytes from the heap. If successful, it calls
 *   cls_105b8354_new to initialize the object. It then stores the pointer at offset 4 of
 *   param_1 and invokes virtual method slot 2 of the new object with an argument of 0. This
 *   appears to be a constructor or initialization routine for a class member.
 * @end */
/* WARNING: Struct "cls_105b8354": ignoring overlapping field "field_0x8" */

void script_runner_mgr_start(cls_105b857c *param_1)

{
  cls_105b8354 *pcVar1;
  
  pcVar1 = (cls_105b8354 *)heap_alloc((void *)0x78);
  param_1->field_0x4 = (uintptr_t)((void *)pcVar1);
  if (pcVar1 != (cls_105b8354 *)0x0) {
    script_runner_task_new(pcVar1);
    (((vtbl_entry*)(pcVar1->field_0x0))[2].fn)
              ((void *)((int)&pcVar1->field_0x0 + (int)((vtbl_entry*)(pcVar1->field_0x0))[2].adj),0);
  }
  return;
}

/* @k10d invoke_virtual_slot_3_on_child_104b5160 @ 0x104b5160
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Dereferences a child object pointer at offset 4 and calls its virtual slot 3 with
 *   argument 0.
 * summary:
 *   The function reads a pointer from param_1 + 4. If the pointer is non-null, it performs
 *   a virtual call to slot 3 (offset 0x1c) of the pointed-to object, passing the this-
 *   adjusted object pointer and the integer 0. It always returns 1. No camera-specific
 *   subsystem is identifiable from the code alone.
 * @end */
uint32_t script_runner_mgr_step(cls_105b857c *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[3].fn)((void *)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1),0);
  }
  return 1;
}

/* @k10d release_owned_object_slot_104b5184 @ 0x104b5184
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Destroys the object stored in the member at offset 4 by calling its virtual slots, then
 *   nulls the pointer.
 * summary:
 *   Reads the pointer at offset 4 of param_1. If non-null, invokes virtual slot 3 (offset
 *   0x24) with a this-adjustment, then re-reads the pointer and, if still non-null, invokes
 *   virtual slot 1 (offset 0xc) with argument 3. Finally sets the member at offset 4 to 0.
 *   This is virtual slot 4 of cls_105b857c and is called by the class's deleting
 *   destructor, consistent with a cleanup/release of an owned sub-object.
 * @end */
void script_runner_mgr_stop(cls_105b857c *param_1)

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
  return;
}

/* @k10d call_helper_with_offset_value_104b51ca @ 0x104b51ca
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from offset 4 of the object and passes it plus 0x1c to a helper
 *   function.
 * summary:
 *   This is virtual slot 5 of cls_105b857c. It dereferences the pointer at param_1+4, adds
 *   0x1c to it, and passes the result as the sole argument to kernel_diag_taskstack. The
 *   specific role of kernel_diag_taskstack is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */
void script_runner_mgr_diag_stack(cls_105b857c *param_1)

{
  kernel_diag_taskstack((cls_105a2c1c *)((param_1->field_0x4 + 0x1c)));
  return;
}

/* @k10d cls_105b857c_new @ 0x104b51e0
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b857c; returns param_1)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b857c (vtable 0x105b857c, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b857c; returns param_1
 * @end */
cls_1059e380 * script_runner_mgr_new(cls_105b857c *param_1)

{
  if ((param_1 != (cls_105b857c *)0x0) ||
     (param_1 = (cls_105b857c *)heap_alloc((void *)8), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    cls_1059e380_new((cls_1059e380 *)param_1);
    ((cls_1059e380 *)param_1)->field_0x0 = (uint32_t)&DAT_105b857c/*ROM*/;
    ((cls_1059e380 *)param_1)->field1_0x4 = (uint32_t)(void *)0x0;
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d cls_105b857c_delete @ 0x104b521a
 * name: verified (structural evidence: stores vtable 0x105b857c to *this; heap_free(this) under (param_2 & 1))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b857c (vtable 0x105b857c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b857c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void script_runner_mgr_delete(cls_105b857c *param_1,uint param_2)

{
  if (param_1 != (cls_105b857c *)0x0) {
    param_1->field_0x0 = (uint)&DAT_105b857c/*ROM*/;
    script_runner_mgr_stop(param_1);
    reset_vtable_and_free_if_owned_1042792a(&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
