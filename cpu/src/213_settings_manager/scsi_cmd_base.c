#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_cdb_base.h"
#include "scsi_cmd_base.h"

/* @k10d cls_105b7748_new @ 0x104ae214
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b7748; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7748 (vtable 0x105b7748, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b7748; returns param_1
 * @end */
int scsi_cmd_base_new(cls_105b7748 *param_1)

{
  if ((param_1 != (cls_105b7748 *)0x0) ||
     (param_1 = (cls_105b7748 *)heap_alloc((void *)0x20), param_1 != (cls_105b7748 *)0x0)) {
    scsi_cdb_base_new((cls_105b7810 *)param_1);
    param_1->field_0x18 = 0x105b7748/*ROM*/;
    param_1->field_0x1c = (uintptr_t)((int *)0x0);
  }
  return (int)param_1;
}

/* @k10d cls_105b7748_delete @ 0x104ae250
 * name: verified (structural evidence: stores vtable 0x105b7748 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7748 (vtable 0x105b7748): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7748 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_cmd_base_delete(cls_105b7748 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7748 *)0x0) {
    param_1->field_0x18 = 0x105b7748/*ROM*/;
    scsi_cdb_base_delete((cls_105b7810 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_single_helper_and_return_zero_104ae288 @ 0x104ae288
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper with the given pointer argument and returns zero.
 * summary:
 *   The function takes one pointer parameter, passes it to
 *   invoke_virtual_slot_two_104ae294, and unconditionally returns 0. It is a virtual method
 *   shared by 10 vtable slots, suggesting a default or inherited implementation. No other
 *   side effects or state modifications are visible in the pseudocode.
 * @end */
uint32_t scsi_cmd_base_continue_ok(cls_105b77c0 *param_1)

{
  scsi_cmd_base_set_sense_ok(param_1);
  return 0;
}

/* @k10d empty_stub_104ae292 @ 0x104ae292
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 213_settings_manager (address-natural: after call_single_helper_and_return_zero_104ae288 0x104ae288)
 * purpose:
 *   Reached from the candidate only through 13 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t scsi_cmd_base_abort_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d invoke_virtual_slot_two_104ae294 @ 0x104ae294
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_base_set_sense_ok(void *param_1)

{
  int iVar1;
  
  *(uint8_t *)((int)param_1 + 0x14) = 1;
  iVar1 = **(int **)((int)param_1 + 0x1c);
  (((vtbl_entry*)(iVar1))[2].fn)
            ((int)*(int **)((int)param_1 + 0x1c) + (int)((vtbl_entry*)(iVar1))[2].adj,0,0,0);
  return;
}

/* @k10d invoke_virtual_slot_two_104ae2bc @ 0x104ae2bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_base_set_sense_invalid_op(int param_1)

{
  int iVar1;
  
  *(uint8_t *)(param_1 + 0x14) = 0;
  iVar1 = **(int **)(param_1 + 0x1c);
  (((vtbl_entry*)(iVar1))[2].fn)
            ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar1))[2].adj,5,0x20,0);
  return;
}

/* @k10d invoke_virtual_slot_two_104ae2e4 @ 0x104ae2e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_base_set_sense_invalid_cdb(void *param_1)

{
  int iVar1;
  
  *(uint8_t *)((int)param_1 + 0x14) = 0;
  iVar1 = **(int **)((int)param_1 + 0x1c);
  (((vtbl_entry*)(iVar1))[2].fn)
            ((int)*(int **)((int)param_1 + 0x1c) + (int)((vtbl_entry*)(iVar1))[2].adj,5,0x24,0);
  return;
}

/* @k10d invoke_virtual_slot_two_104ae30c @ 0x104ae30c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_base_set_sense_medium_err(void *param_1)

{
  int iVar1;
  
  *(uint8_t *)((int)param_1 + 0x14) = 0;
  iVar1 = **(int **)((int)param_1 + 0x1c);
  (((vtbl_entry*)(iVar1))[2].fn)
            ((int)*(int **)((int)param_1 + 0x1c) + (int)((vtbl_entry*)(iVar1))[2].adj,3,0x25,0);
  return;
}

/* @k10d invoke_virtual_slot_two_104ae334 @ 0x104ae334
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_base_set_sense_no_medium(void *param_1)

{
  int iVar1;
  
  *(uint8_t *)((int)param_1 + 0x14) = 0;
  iVar1 = **(int **)((int)param_1 + 0x1c);
  (((vtbl_entry*)(iVar1))[2].fn)
            ((int)*(int **)((int)param_1 + 0x1c) + (int)((vtbl_entry*)(iVar1))[2].adj,2,0x3a,0);
  return;
}

/* @k10d invoke_virtual_slot_two_104ae35c @ 0x104ae35c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_base_set_sense_medium_changed(void *param_1)

{
  int iVar1;
  
  *(uint8_t *)((int)param_1 + 0x14) = 0;
  iVar1 = **(int **)((int)param_1 + 0x1c);
  (((vtbl_entry*)(iVar1))[2].fn)
            ((int)*(int **)((int)param_1 + 0x1c) + (int)((vtbl_entry*)(iVar1))[2].adj,2,0x28,0);
  return;
}

/* @k10d invoke_virtual_slot_two_104ae384 @ 0x104ae384
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_base_set_sense_unit_attn(int param_1)

{
  int iVar1;
  
  *(uint8_t *)(param_1 + 0x14) = 0;
  iVar1 = **(int **)(param_1 + 0x1c);
  (((vtbl_entry*)(iVar1))[2].fn)
            ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar1))[2].adj,6,0x29,0);
  return;
}

/* @k10d invoke_virtual_slot_two_104ae3ac @ 0x104ae3ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_base_set_sense_read_err(int param_1)

{
  int iVar1;
  
  *(uint8_t *)(param_1 + 0x14) = 0;
  iVar1 = **(int **)(param_1 + 0x1c);
  (((vtbl_entry*)(iVar1))[2].fn)
            ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar1))[2].adj,1,0x11,0);
  return;
}

/* @k10d invoke_virtual_slot_two_104ae3d4 @ 0x104ae3d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_cmd_base_set_sense_write_prot(int param_1)

{
  int iVar1;
  
  *(uint8_t *)(param_1 + 0x14) = 0;
  iVar1 = **(int **)(param_1 + 0x1c);
  (((vtbl_entry*)(iVar1))[2].fn)
            ((int)*(int **)(param_1 + 0x1c) + (int)((vtbl_entry*)(iVar1))[2].adj,7,0x27,0);
  return;
}
