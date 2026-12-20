/* ---------------------------------------------------------------------------
 * drive_mount_table.c — DriveMountTable (vtable 0x105ab5a8, 0x18 bytes: drive-letter 'A'..'Z' block device mount registry), 14 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "block_dev_base.h"
#include "drive_mount_table.h"

/* @k10d drive_letter_toupper @ 0x10481e0a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Converts an ASCII character to lowercase if it is a letter, otherwise returns 0.
 * summary:
 *   The function checks if the input is an uppercase ASCII letter (0x41-0x5a) or a
 *   lowercase ASCII letter (0x61-0x7a). If it is an uppercase letter, it converts it to
 *   lowercase by subtracting 0x20. If it is a lowercase letter, it returns the value
 *   unchanged. Any other input value results in a return value of 0. There are no callees.
 * @end */
uint drive_letter_toupper(uint ch)

{
  if ((int)ch >= 0x41 && (int)ch <= 0x5a) {
    return ch;
  }
  if ((int)ch >= 0x61 && (int)ch <= 0x7a) {
    return (ch - 0x20) & 0xff;
  }
  return 0;
}

/* @k10d drive_mount_table_new @ 0x10481e2e
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105ab5a8; returns param_1)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab5a8 (vtable 0x105ab5a8, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105ab5a8; returns param_1
 * @end */
uint32_t * drive_mount_table_new(uint32_t *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x18), param_1 != (uint32_t *)0x0)) {
    cls_1059e4e0_new(param_1);
    cls_1059e408_new((cls_1059e408 *)(param_1 + 1));
    *param_1 = 0x105ab5a8/*ROM*/;
    param_1[1] = 0x105ab5d8/*ROM*/;
    param_1[4] = 0;
    param_1[5] = param_2;
    uVar3 = heap_alloc_2(param_2 << 3);
    param_1[3] = uVar3;
    iVar2 = 0;
    if (0 < (int)param_1[5]) {
      iVar1 = 0;
      do {
        *(uint32_t *)(param_1[3] + iVar1) = 0;
        *(uint8_t *)(param_1[3] + iVar1 + 4) = 0;
        *(uint8_t *)(param_1[3] + iVar1 + 6) = 1;
        *(uint8_t *)(param_1[3] + iVar1 + 7) = 0;
        iVar2 = iVar2 + 1;
        iVar1 = iVar1 + 8;
      } while (iVar2 < (int)param_1[5]);
    }
  }
  return param_1;
}

/* @k10d drive_mount_table_delete @ 0x10481ed6
 * name: verified (structural evidence: stores vtable 0x105ab5a8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab5a8 (vtable 0x105ab5a8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab5a8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void drive_mount_table_delete(cls_105ab5a8 *param_1, uint param_2)

{
  if (param_1 != (cls_105ab5a8 *)0x0) {
    param_1->field_0x0 = 0x105ab5a8/*ROM*/;
    param_1->field_0x4 = 0x105ab5d8/*ROM*/;
    cls_1059e408_delete((cls_1059e408 *)(void *)((char *)param_1 + 0x4),0);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d drive_mount_table_init @ 0x10481f24
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Allocates a new cls_105ab600 object and stores its pointer at offset 0x10 of the given
 *   object.
 * summary:
 *   Calls block_dev_base_new with arguments 0 and 0xffffffff. Stores the returned pointer
 *   into the memory location at param_1 + 0x10. Returns 1. The specific role of the
 *   cls_105ab600 object is not determinable from the provided information.
 * @end */
uint32_t drive_mount_table_init(void *param_1)

{
  int iVar1;
  
  iVar1 = block_dev_base_new((cls_105ab600 *)0x0, 0xffffffff);
  *(int *)((int)param_1 + 0x10) = iVar1;
  return 1;
}

/* @k10d drive_mount_table_start @ 0x10481f3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t drive_mount_table_start(void)

{
  return 1;
}

/* @k10d drive_mount_table_stop @ 0x10481f42
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Releases a reference held at offset 0xc and conditionally invokes a virtual method on
 *   the object at offset 0x10.
 * summary:
 *   The function calls heap_free_2 with the pointer stored at param_1 + 0xc. It then checks
 *   if the pointer at param_1 + 0x10 is non-null. If non-null, it performs a virtual call
 *   on the object located at *(param_1 + 0x10) + 4, specifically invoking virtual slot 1
 *   (offset 0xc in the vtable) with an argument of 3. This pattern is consistent with
 *   releasing resources or notifying a dependent object during a cleanup or state
 *   transition phase of a class instance.
 * @end */
void drive_mount_table_stop(int param_1)

{
  int iVar1;
  
  heap_free_2(*(void **)(param_1 + 0xc));
  iVar1 = *(int *)(param_1 + 0x10);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 4)))[1].fn)(*(short *)(*(int *)(iVar1 + 4) + 8) + iVar1,3);
  }
  return;
}

/* @k10d drive_mount_table_notify @ 0x10481f74
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 of the object at param_1+4.
 * summary:
 *   Single-instruction wrapper that forwards param_1+4 to dispatch_single_subobj, which is
 *   virtual slot 2 of class cls_1059e408. This function is virtual slot 5 of cls_105ab5a8,
 *   so it likely delegates a higher-level operation to a sub-object stored at offset 4. No
 *   other side effects or globals are touched.
 * @end */
void drive_mount_table_notify(int param_1,uint32_t param_2)

{
  dispatch_single_subobj((cls_1059e408 *)(param_1 + 4), param_2);
  return;
}

/* @k10d drive_mount_table_register @ 0x10481f84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t drive_mount_table_register(void *param_1,uint32_t param_2,uint8_t *param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  if (0 < *(int *)((int)param_1 + 0x14)) {
    iVar2 = 0;
    do {
      if (*(int *)(*(int *)((int)param_1 + 0xc) + iVar2) == 0) {
        iVar1 = iVar1 * 8;
        *(uint32_t *)(*(int *)((int)param_1 + 0xc) + iVar1) = param_2;
        *(uint8_t *)(*(int *)((int)param_1 + 0xc) + iVar1 + 4) = *param_3;
        *(uint8_t *)(*(int *)((int)param_1 + 0xc) + iVar1 + 5) = 0;
        *(uint8_t *)(*(int *)((int)param_1 + 0xc) + iVar1 + 6) = 0;
        return 1;
      }
      iVar1 = iVar1 + 1;
      iVar2 = iVar2 + 8;
    } while (iVar1 < *(int *)((int)param_1 + 0x14));
  }
  return 0;
}

/* @k10d drive_mount_table_get_dev @ 0x10482026
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
/* key_out is the caller's r5, forwarded to drive_mount_table_find_slot (qemu FRN_ARITY: arity 2). */
uint32_t drive_mount_table_get_dev(void *reg, uint8_t *key_out)
{
  int idx;
  uint32_t result;

  idx = drive_mount_table_find_slot(reg, key_out);
  if (idx < 0) {
    /* fallback: read the default entry stored at registry+0x10 */
    result = *(uint32_t *)((int)reg + 0x10);
  }
  else {
    /* table_base at registry+0xc; each entry is 8 bytes wide */
    uint32_t table_base = *(uint32_t *)((int)reg + 0xc);
    result = *(uint32_t *)(table_base + idx * 8);
  }
  return result;
}

/* @k10d drive_mount_table_find_slot @ 0x1048204a
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed find_entry_by_hash)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Linearly searches an array of 8-byte entries for one whose 5th byte matches a hash of
 *   param_2.
 * summary:
 *   Calls drive_letter_toupper on *param_2 to obtain a byte value. Iterates over the
 *   count stored at param_1+0x14, comparing each entry's byte at offset 4 (base
 *   param_1+0xc) against that value. Returns the zero-based index on match, or -1 if not
 *   found. The specific meaning of the hash and the entries is not determinable from this
 *   code alone.
 * @end */
int drive_mount_table_find_slot(void *table, uint8_t *key_ptr)

{
  int index;
  int byte_offset;
  uint key_byte;

  key_byte = drive_letter_toupper(*key_ptr);
  index = 0;
  if (0 < *(int *)((int)table + 0x14)) {
    byte_offset = 0;
    do {
      if (key_byte == *(byte *)(*(int *)((int)table + 0xc) + byte_offset + 4)) {
        return index;
      }
      index = index + 1;
      byte_offset = byte_offset + 8;
    } while (index < *(int *)((int)table + 0x14));
  }
  return -1;
}

/* @k10d drive_mount_table_mount @ 0x1048208c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed enable_screen_entry_if_ready)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Checks if a screen object at a given index is ready via a virtual call and sets its
 *   enabled flags if so.
 * summary:
 *   Calls drive_mount_table_find_slot to resolve an index from param_1 and param_2. If the index is
 *   valid, it retrieves the object pointer from an array at param_1+0xc. It performs a
 *   virtual call (slot 0x4c/8) on the object to check readiness. If the call returns non-
 *   zero, it sets bytes 6 and 7 of the entry to 1 and returns 1, otherwise returns 0.
 * @end */
uint32_t drive_mount_table_mount(void *param_1,uint8_t *param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  
  uVar3 = 0;
  iVar1 = drive_mount_table_find_slot(param_1,param_2);
  if ((-1 < iVar1) && (iVar1 < *(int *)((int)param_1 + 0x14))) {
    iVar1 = iVar1 * 8;
    iVar2 = *(int *)(*(int *)((int)param_1 + 0xc) + iVar1);
    iVar4 = *(int *)(iVar2 + 4);
    iVar2 = (((vtbl_entry*)(iVar4))[9].fn)(iVar2 + ((vtbl_entry*)(iVar4))[9].adj);
    if (iVar2 != 0) {
      *(uint8_t *)(*(int *)((int)param_1 + 0xc) + iVar1 + 7) = 1;
      *(uint8_t *)(*(int *)((int)param_1 + 0xc) + iVar1 + 6) = 1;
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d drive_mount_table_unmount @ 0x104820e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t drive_mount_table_unmount(void *registry, uint8_t *entry_key)

{
  int entry_index;
  uint32_t found;

  entry_index = drive_mount_table_find_slot(registry, entry_key);
  if ((entry_index < 0) || (*(int *)((int)registry + 0x14) <= entry_index)) {
    found = 0;
  }
  else {
    /* two separate word-loads of the entry-array base, matching the original */
    *(uint8_t *)(*(int *)((int)registry + 0xc) + entry_index * 8 + 7) = 0;
    *(uint8_t *)(*(int *)((int)registry + 0xc) + entry_index * 8 + 6) = 0;
    found = 1;
  }
  return found;
}

/* @k10d drive_mount_table_is_mounted @ 0x10482120
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_entry_enable_byte)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Returns the 8th byte of a table entry identified by an index from a helper function.
 * summary:
 *   Calls drive_mount_table_find_slot to obtain an index. If the index is negative or exceeds the count
 *   stored at offset 0x14 of the object, returns 0. Otherwise, dereferences the base
 *   pointer at offset 0xc, adds the index multiplied by 8 plus 7, and returns the byte at
 *   that location. The structure appears to be an array of 8-byte entries.
 * @end */
uint8_t drive_mount_table_is_mounted(void *registry, uint8_t *key)

{
  int index;
  uint8_t *entry_base;
  uint8_t result;

  index = drive_mount_table_find_slot(registry, key);
  if ((index < 0) || (*(int *)((int)registry + 0x14) <= index)) {
    result = 0;
  }
  else {
    entry_base = (uint8_t *)*(int *)((int)registry + 0xc);
    result = entry_base[index * 8 + 7];
  }
  return result;
}

/* @k10d drive_mount_table_has_drive @ 0x1048214e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Checks if a byte value exists in an array of 8-byte entries within a struct.
 * summary:
 *   The function calls drive_letter_toupper with the first byte of param_2 to obtain a
 *   target value. It then iterates through an array of 8-byte entries located at offset 0xc
 *   of param_1, up to the count specified at offset 0x14. For each entry, it compares the
 *   target value against the byte at offset 4 of the entry. It returns 1 if a match is
 *   found, otherwise 0.
 * @end */
uint32_t drive_mount_table_has_drive(int param_1,uint8_t *param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = drive_letter_toupper(*param_2);
  iVar2 = 0;
  if (0 < *(int *)(param_1 + 0x14)) {
    iVar1 = 0;
    do {
      if (uVar3 == *(byte *)(*(int *)(param_1 + 0xc) + iVar1 + 4)) {
        return 1;
      }
      iVar2 = iVar2 + 1;
      iVar1 = iVar1 + 8;
    } while (iVar2 < *(int *)(param_1 + 0x14));
  }
  return 0;
}
