#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_read10_cmd.h"

/* @k10d cls_105b7670_new @ 0x104add90
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x105b7670; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7670 (vtable 0x105b7670, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x105b7670; returns param_1
 * @end */
cls_105b7748 * scsi_read10_cmd_new(cls_105b7670 *param_1)

{
  if ((param_1 != (cls_105b7670 *)0x0) ||
     (param_1 = (cls_105b7670 *)heap_alloc((void *)0x38), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    cls_105b7748_new((cls_105b7748 *)param_1);
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b7670/*ROM*/;
    *(uint32_t *)&((cls_105b7748 *)param_1)->field_0x20 = 0;
    ((cls_105b7748 *)param_1)->field_0x24 = (uintptr_t)((uint32_t *)0x0);
    ((cls_105b7748 *)param_1)->field16_0x28 = 0;
    ((cls_105b7748 *)param_1)->field17_0x2c = (uintptr_t)((uint32_t *)0x0);
    *(uint32_t *)&((cls_105b7748 *)param_1)->field18_0x30 = 0;
    ((cls_105b7748 *)param_1)->field22_0x34 = 0;
  }
  return (cls_105b7748 *)param_1;
}

/* @k10d cls_105b7670_delete @ 0x104adde0
 * name: verified (structural evidence: stores vtable 0x105b7670 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7670 (vtable 0x105b7670): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7670 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_read10_cmd_delete(cls_105b7670 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7670 *)0x0) {
    param_1->field_0x18 = 0x105b7670/*ROM*/;
    cls_105b7748_delete((cls_105b7748 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_with_two_ids_104ade18 @ 0x104ade18
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by copying four fields from parameters and calling a helper with
 *   two computed values.
 * summary:
 *   The function takes an object pointer (param_1) and three other parameters. It calls
 *   dispatch_virtual_slot_two_104af096 twice with different arguments to compute two
 *   values, then writes param_2, param_3, and param_4 into the object at offsets 0x20,
 *   0x24, and 0x28 respectively. It also copies a value from param_4+8 into the object at
 *   offset 0x34. Finally, it calls dispatch_buffer_write_request with the object pointer
 *   and the two computed values. The specific roles of the parameters and the helper
 *   functions are not determinable from the pseudocode alone.
 * @end */
void scsi_read10_cmd_exec(cls_105b7670 *param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = dispatch_virtual_slot_two_104af096((int)param_1,2,4);
  uVar2 = dispatch_virtual_slot_two_104af096((int)param_1,7,2);
  param_1->field_0x34 = *(uint32_t *)(param_4 + 8);
  param_1->field_0x20 = param_2;
  param_1->field_0x24 = param_3;
  param_1->field_0x28 = param_4;
  scsi_read10_cmd_transfer_chunk((int)param_1,iVar1,uVar2);
  return;
}

/* @k10d dispatch_on_offset_0x30 @ 0x104ade68
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a flag at offset 0x30 and either calls two initializers or a helper with fields
 *   at 0x2c and 0x30.
 * summary:
 *   The function reads a uint at offset 0x30 of the object. If zero, it calls
 *   zero_struct_fields_20_to_30_104adfa2 and invoke_virtual_slot_two_104ae294, returning 0.
 *   Otherwise, it calls dispatch_buffer_write_request with the object pointer, the int at
 *   offset 0x2c, and the uint at offset 0x30, returning the result. The specific subsystem
 *   is not identifiable from the provided callees.
 * @end */
uint32_t scsi_read10_cmd_continue(cls_105b7670 *param_1)

{
  uint32_t uVar1;
  
  if (param_1->field_0x30 == 0) {
    uVar1 = 0;
    scsi_read10_cmd_reset((uint32_t)param_1);
    invoke_virtual_slot_two_104ae294(param_1);
  }
  else {
    uVar1 = scsi_read10_cmd_transfer_chunk((int)param_1,param_1->field_0x2c,param_1->field_0x30);
  }
  return uVar1;
}

/* @k10d dispatch_buffer_write_request @ 0x104ade98
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates and routes a write request to a buffer object, handling offset clamping and
 *   error states.
 * summary:
 *   The function checks if the requested write range (param_2 + param_3 * element_size)
 *   exceeds the current buffer size (param_1+0x24). If it does, it clamps the offset and
 *   length to fit within the buffer. It then calls dispatch_virtual_method_with_lock to
 *   perform the operation, likely a write or copy, using the buffer pointers stored at
 *   param_1+0x20 and param_1+0x28. Based on the return code from
 *   dispatch_virtual_method_with_lock, it invokes different error handlers
 *   (invoke_virtual_slot_two_104ae334, invoke_virtual_slot_two_104ae30c,
 *   invoke_virtual_slot_two_104ae3ac) or a success handler
 *   (invoke_virtual_slot_two_104af0c8). Finally, it calls invoke_virtual_slot_4_104af106 to
 *   finalize the state.
 * @end */
uint32_t scsi_read10_cmd_transfer_chunk(int param_1,int param_2,uint param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  void *pvVar4;
  int *piVar5;
  uint uVar6;
  
  pvVar4 = *(void **)(param_1 + 0x20);
  piVar5 = *(int **)(param_1 + 0x28);
  uVar3 = *(uint *)(param_1 + 0x34);
  if (*(uint *)(param_1 + 0x24) < uVar3 * param_3) {
    uVar6 = *(uint *)(param_1 + 0x24) / uVar3;
    *(uint *)(param_1 + 0x2c) = param_2 + uVar6;
    *(uint *)(param_1 + 0x30) = param_3 - uVar6;
    param_3 = uVar6;
  }
  else {
    scsi_read10_cmd_reset(param_1);
  }
  if (((pvVar4 != 0) && (piVar5 != (int *)0x0)) && (uVar3 != 0)) {
    iVar1 = dispatch_virtual_method_with_lock(piVar5,pvVar4,param_2,param_3);
    if (iVar1 == 0) {
      uVar2 = invoke_virtual_slot_two_104af0c8((int *)param_1,pvVar4,param_3 * uVar3);
      return uVar2;
    }
    if (iVar1 == 3) {
      scsi_read10_cmd_reset(param_1);
      invoke_virtual_slot_two_104ae334((void *)param_1);
      goto LAB_104adf90;
    }
    if (((iVar1 == 6) || (iVar1 == 8)) || (iVar1 == 9)) {
      scsi_read10_cmd_reset(param_1);
      invoke_virtual_slot_two_104ae30c((void *)param_1);
      goto LAB_104adf90;
    }
  }
  scsi_read10_cmd_reset(param_1);
  invoke_virtual_slot_two_104ae3ac(param_1);
LAB_104adf90:
  uVar2 = invoke_virtual_slot_4_104af106((int *)param_1);
  return uVar2;
}

/* @k10d zero_struct_fields_20_to_30_104adfa2 @ 0x104adfa2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets five consecutive 32-bit fields at offsets 0x20-0x30 of the object pointed to by
 *   param_1 to zero.
 * summary:
 *   The function writes the value 0 to five consecutive 4-byte locations within the memory
 *   block starting at param_1. It has no callees and performs no other operations. The
 *   specific role of the object or the meaning of these fields cannot be determined from
 *   the provided pseudocode.
 * @end */
void scsi_read10_cmd_reset(int param_1)

{
  *(uint32_t *)(param_1 + 0x20) = 0;
  *(uint32_t *)(param_1 + 0x24) = 0;
  *(uint32_t *)(param_1 + 0x28) = 0;
  *(uint32_t *)(param_1 + 0x2c) = 0;
  *(uint32_t *)(param_1 + 0x30) = 0;
  return;
}
