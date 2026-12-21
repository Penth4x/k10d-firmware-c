#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_request_sense_cmd.h"

/* @k10d cls_105b76e8_new @ 0x104ae0d2
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105b76e8; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b76e8 (vtable 0x105b76e8, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105b76e8; returns param_1
 * @end */
cls_105b7748 * scsi_request_sense_cmd_new(cls_105b76e8 *param_1)

{
  uint32_t *puVar1;
  
  if ((param_1 != (cls_105b76e8 *)0x0) ||
     (param_1 = (cls_105b76e8 *)heap_alloc((void *)0x28), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    cls_105b7748_new((cls_105b7748 *)param_1);
    cls_105b7730_new((cls_105b7730 *)&((cls_105b7748 *)param_1)->field_0x20);
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b76e8/*ROM*/;
    *(uint32_t *)&((cls_105b7748 *)param_1)->field_0x20 = 0x105b7718/*ROM*/;
    puVar1 = (uint32_t *)heap_alloc_2(0x14);
    ((cls_105b7748 *)param_1)->field_0x24 = (uintptr_t)(puVar1);
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
  }
  return (cls_105b7748 *)param_1;
}

/* @k10d cls_105b76e8_delete @ 0x104ae140
 * name: verified (structural evidence: stores vtable 0x105b76e8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b76e8 (vtable 0x105b76e8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b76e8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_request_sense_cmd_delete(cls_105b76e8 *param_1,uint param_2)

{
  if (param_1 != (cls_105b76e8 *)0x0) {
    param_1->field_0x18 = 0x105b76e8/*ROM*/;
    *(uint32_t *)&param_1->field_0x20 = 0x105b7718/*ROM*/;
    heap_free_2((void *)param_1->field_0x24);
    param_1->field_0x24 = (uintptr_t)((uint32_t *)0x0);
    cls_105b7730_delete(&param_1->field_0x20,0);
    cls_105b7748_delete((cls_105b7748 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_helper_with_offset_and_constant @ 0x104ae1a2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper passing the object pointer, a field at offset 0x24, and the constant
 *   0x12.
 * summary:
 *   This is virtual slot 2 of cls_105b76e8. It reads param_1[9] (offset 0x24 in the
 *   0x28-byte object) and passes it along with the object pointer and the immediate 0x12 to
 *   invoke_virtual_slot_two_104af0c8. No other side effects are visible.
 * @end */
void scsi_request_sense_cmd_exec(cls_105b76e8 *param_1)

{
  invoke_virtual_slot_two_104af0c8((void *)&param_1->field_0x0, (void *)param_1->field_0x24, 0x12);
  return;
}

/* @k10d FUN_104ae1b8 @ 0x104ae1b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 213_settings_manager (address-natural: after call_helper_with_offset_and_constant 0x104ae1a2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void scsi_request_sense_cmd_set_sense(int param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4)

{
  uint8_t *puVar1;
  
  puVar1 = *(uint8_t **)(param_1 + 0x24);
  *puVar1 = 0x70;
  puVar1[2] = param_2;
  puVar1[7] = 10;
  puVar1[0xc] = param_3;
  puVar1[0xd] = param_4;
  return;
}
