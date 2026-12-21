/* ---------------------------------------------------------------------------
 * drive_mount_table.c — DriveMountTable (vtable 0x105ab5a8, 0x18 bytes: drive-letter 'A'..'Z' block device mount registry), 14 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "irq_dispatcher.h"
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
DriveMountTable *drive_mount_table_new(DriveMountTable *self, int capacity)

{
  int iVar2;
  
  if ((self != (DriveMountTable *)0x0) ||
     (self = (DriveMountTable *)heap_alloc((void *)sizeof(DriveMountTable)), self != (DriveMountTable *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    irq_source_slot_new((IrqSourceSlot *)&self->obs_vtable);
    self->vtable = 0x105ab5a8/*ROM*/;
    self->obs_vtable = 0x105ab5d8/*ROM*/;
    self->default_dev = (BlockDevBase *)0x0;
    self->capacity = capacity;
    self->entries = (DriveMountEntry *)(uintptr_t)heap_alloc_2(capacity << 3);
    iVar2 = 0;
    if (0 < self->capacity) {
      do {
        self->entries[iVar2].dev = 0;
        self->entries[iVar2].letter = 0;
        self->entries[iVar2].present = 1;
        self->entries[iVar2].mounted = 0;
        iVar2 = iVar2 + 1;
      } while (iVar2 < self->capacity);
    }
  }
  return self;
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
void drive_mount_table_delete(DriveMountTable *self, uint flags)

{
  if (self != (DriveMountTable *)0x0) {
    self->vtable = 0x105ab5a8/*ROM*/;
    self->obs_vtable = 0x105ab5d8/*ROM*/;
    irq_source_slot_delete((IrqSourceSlot *)&self->obs_vtable,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)&self->vtable),0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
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
uint32_t drive_mount_table_init(DriveMountTable *self)

{
  self->default_dev = block_dev_base_new((BlockDevBase *)0x0, 0xffffffff);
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
void drive_mount_table_stop(DriveMountTable *self)

{
  int iVar1;
  
  heap_free_2((void *)self->entries);
  iVar1 = (int)self->default_dev;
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
 *   Single-instruction wrapper that forwards param_1+4 to irq_source_slot_dispatch, which is
 *   virtual slot 2 of class cls_1059e408. This function is virtual slot 5 of cls_105ab5a8,
 *   so it likely delegates a higher-level operation to a sub-object stored at offset 4. No
 *   other side effects or globals are touched.
 * @end */
void drive_mount_table_notify(DriveMountTable *self, uint32_t event)

{
  irq_source_slot_dispatch((IrqSourceSlot *)&self->obs_vtable, event);
  return;
}

/* @k10d drive_mount_table_register @ 0x10481f84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t drive_mount_table_register(DriveMountTable *self, uint32_t dev, uint8_t *letter)

{
  int iVar1;
  
  iVar1 = 0;
  if (0 < self->capacity) {
    do {
      if (self->entries[iVar1].dev == 0) {
        self->entries[iVar1].dev = dev;
        self->entries[iVar1].letter = *letter;
        self->entries[iVar1].pad_05 = 0;
        self->entries[iVar1].present = 0;
        return 1;
      }
      iVar1 = iVar1 + 1;
    } while (iVar1 < self->capacity);
  }
  return 0;
}

/* @k10d drive_mount_table_get_dev @ 0x10482026
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
/* key_out is the caller's r5, forwarded to drive_mount_table_find_slot (qemu FRN_ARITY: arity 2). */
uint32_t drive_mount_table_get_dev(DriveMountTable *self, uint8_t *key_out)
{
  int idx;
  uint32_t result;

  idx = drive_mount_table_find_slot(self, key_out);
  if (idx < 0) {
    result = (uint32_t)(uintptr_t)self->default_dev;
  }
  else {
    result = self->entries[idx].dev;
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
int drive_mount_table_find_slot(DriveMountTable *self, uint8_t *key_ptr)

{
  int index;
  uint key_byte;

  key_byte = drive_letter_toupper(*key_ptr);
  index = 0;
  if (0 < self->capacity) {
    do {
      if (key_byte == self->entries[index].letter) {
        return index;
      }
      index = index + 1;
    } while (index < self->capacity);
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
uint32_t drive_mount_table_mount(DriveMountTable *self, uint8_t *key)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  
  uVar3 = 0;
  iVar1 = drive_mount_table_find_slot(self, key);
  if ((-1 < iVar1) && (iVar1 < self->capacity)) {
    iVar2 = (int)self->entries[iVar1].dev;
    iVar4 = *(int *)(iVar2 + 4);
    iVar2 = (((vtbl_entry*)(iVar4))[9].fn)(iVar2 + ((vtbl_entry*)(iVar4))[9].adj);
    if (iVar2 != 0) {
      self->entries[iVar1].mounted = 1;
      self->entries[iVar1].present = 1;
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d drive_mount_table_unmount @ 0x104820e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
uint32_t drive_mount_table_unmount(DriveMountTable *self, uint8_t *entry_key)

{
  int entry_index;
  uint32_t found;

  entry_index = drive_mount_table_find_slot(self, entry_key);
  if ((entry_index < 0) || (self->capacity <= entry_index)) {
    found = 0;
  }
  else {
    self->entries[entry_index].mounted = 0;
    self->entries[entry_index].present = 0;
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
uint8_t drive_mount_table_is_mounted(DriveMountTable *self, uint8_t *key)

{
  int index;
  uint8_t result;

  index = drive_mount_table_find_slot(self, key);
  if ((index < 0) || (self->capacity <= index)) {
    result = 0;
  }
  else {
    result = self->entries[index].mounted;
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
uint32_t drive_mount_table_has_drive(DriveMountTable *self, uint8_t *key)

{
  int iVar2;
  uint uVar3;
  
  uVar3 = drive_letter_toupper(*key);
  iVar2 = 0;
  if (0 < self->capacity) {
    do {
      if (uVar3 == self->entries[iVar2].letter) {
        return 1;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < self->capacity);
  }
  return 0;
}
