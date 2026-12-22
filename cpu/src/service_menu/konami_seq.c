/* ---------------------------------------------------------------------------
 * konami_seq.c — KonamiState state machine (cls_105b3830 + 6 states, 28 methods, Unit 184)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "konami_seq.h"

/* @k10d konami_state_new @ 0x104894fe
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b3830; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3830 (vtable 0x105b3830, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b3830; returns param_1
 * @end */
KonamiState *konami_state_new(KonamiState *self)
{
  if ((self != (KonamiState *)0x0) ||
      (self = (KonamiState *)heap_alloc((void *)sizeof(KonamiState)),
       self != (KonamiState *)0x0)) {
    self->vtable = (uint32_t)(uintptr_t)&DAT_105b3830/*ROM*/;
  }
  return self;
}

/* @k10d konami_state_delete @ 0x1048951e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Nulls the object's vtable pointer and frees the heap block if the ownership flag is
 *   set.
 * summary:
 *   Takes an object pointer and a flags word. If the pointer is non-NULL, it overwrites the
 *   first word (the vtable pointer) with the address 0x105b3830. If bit 0 of the flags word
 *   is set, it calls heap_free on the object. This is the virtual method at slot 1 of class
 *   cls_105b3830 and is called by the deleting destructors of several derived classes to
 *   finalize the object before deallocation.
 * @end */
void konami_state_delete(KonamiState *self, uint flags)
{
  if ((self != (KonamiState *)0x0) &&
      (self->vtable = (uint32_t)(uintptr_t)&DAT_105b3830/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
}

/* @k10d konami_state_any_key_pressed @ 0x1048953e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object for each of 35 entries in a fixed memory array,
 *   returning early if any call is non-zero.
 * summary:
 *   The function loops 35 times (0x8c / 4), reading a 32-bit value from the global array at
 *   0x105b379c. For each entry, it invokes virtual slot 4 (offset 0x24) of the object
 *   pointed to by param_2, passing the array entry as the second argument. It returns 1
 *   immediately if the virtual call returns non-zero, otherwise it returns 0 after the loop
 *   completes.
 * @end */
uint32_t konami_state_any_key_pressed(KonamiState *self, int *key_rec)
{
  int pressed;
  int byte_off;

  (void)self;
  byte_off = 0;
  do {
    pressed = (((vtbl_entry *)(*key_rec))[4].fn)
                    ((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec,
                     *(uint32_t *)(byte_off + 0x105b379c/*ROM*/));
    if (pressed != 0) {
      return 1;
    }
    byte_off = byte_off + 4;
  } while (byte_off < 0x8c);
  return 0;
}

/* @k10d konami_s0_new @ 0x1048957c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b3850; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3850 (vtable 0x105b3850, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b3850; returns param_1
 * @end */
KonamiState *konami_s0_new(KonamiState *self)
{
  if ((self != (KonamiState *)0x0) ||
      (self = (KonamiState *)heap_alloc((void *)sizeof(KonamiState)),
       self != (KonamiState *)0x0)) {
    konami_state_new(self);
    self->vtable = (uint32_t)(uintptr_t)&DAT_105b3850/*ROM*/;
  }
  return self;
}

/* @k10d konami_s0_delete @ 0x104895aa
 * name: verified (structural evidence: stores vtable 0x105b3850 to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3850 (vtable 0x105b3850): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3850 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void konami_s0_delete(KonamiState *self, uint flags)
{
  if (self != (KonamiState *)0x0) {
    self->vtable = (uint32_t)(uintptr_t)&DAT_105b3850/*ROM*/;
    konami_state_delete(self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d konami_s0_get_instance @ 0x104895da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
KonamiState *konami_s0_get_instance(void)
{
  if (_DAT_80048c30 == 0) {
    _DAT_80048c30 = 1;
    konami_s0_new((KonamiState *)0x80048c18/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010388/*SDRAM*/);
  }
  return (KonamiState *)0x80048c18/*SDRAM*/;
}

/* @k10d konami_s0_on_key @ 0x1048960c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual check on param_1, then either loops through 8 virtual calls on
 *   param_2 or calls a fallback function based on the results.
 * summary:
 *   The function first calls virtual slot 3 (offset 0x1c) on param_1. If the result is non-
 *   zero, it calls virtual slot 4 (offset 0x24) on param_2 with argument 0x1f. If that
 *   returns 0, it iterates 8 times calling virtual slot 5 (offset 0x2c) on param_2 with
 *   values from memory at 0x105b3828, returning param_1 if any call fails. If the slot 4
 *   call fails, it calls konami_s1_get_instance. If the initial slot 3
 *   call fails, it calls konami_fail_get_instance. The specific camera subsystem
 *   is not identifiable from the pseudocode.
 * @end */
KonamiState *konami_s0_on_key(KonamiState *self, int *key_rec)
{
  int hit;
  int byte_off;

  hit = (((vtbl_entry *)(self->vtable))[3].fn)
              ((int)(uintptr_t)self + (int)((vtbl_entry *)(self->vtable))[3].adj, key_rec);
  if (hit != 0) {
    hit = (((vtbl_entry *)(*key_rec))[4].fn)
                ((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x1f);
    if (hit == 0) {
      byte_off = 0;
      do {
        hit = (((vtbl_entry *)(*key_rec))[5].fn)
                    ((int)((vtbl_entry *)(*key_rec))[5].adj + (int)key_rec,
                     *(uint32_t *)(byte_off + 0x105b3828/*ROM*/));
        if (hit != 0) {
          return self;
        }
        byte_off = byte_off + 4;
      } while (byte_off < 8);
      self = konami_fail_get_instance();
    }
    else {
      self = konami_s1_get_instance();
    }
  }
  return self;
}

/* @k10d konami_seq_check_hold_keys @ 0x1048967e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
uint32_t konami_seq_check_hold_keys(KonamiState *self, int *key_rec)
{
  int held;
  int byte_off;

  (void)self;
  byte_off = 0;
  do {
    held = (((vtbl_entry *)(*key_rec))[2].fn)
                  ((int)((vtbl_entry *)(*key_rec))[2].adj + (int)key_rec,
                   *(uint32_t *)(byte_off + 0x105b3828/*ROM*/));
    if (held == 0) {
      return 0;
    }
    byte_off = byte_off + 4;
  } while (byte_off < 8);
  return 1;
}

/* @k10d konami_s1_new @ 0x104896ba
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b3870; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3870 (vtable 0x105b3870, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b3870; returns param_1
 * @end */
KonamiState *konami_s1_new(KonamiState *self)
{
  if ((self != (KonamiState *)0x0) ||
      (self = (KonamiState *)heap_alloc((void *)sizeof(KonamiState)),
       self != (KonamiState *)0x0)) {
    konami_state_new(self);
    self->vtable = 0x105b3870u/*ROM*/;
  }
  return self;
}

/* @k10d konami_s1_delete @ 0x104896e8
 * name: verified (structural evidence: stores vtable 0x105b3870 to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3870 (vtable 0x105b3870): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3870 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void konami_s1_delete(KonamiState *self, uint flags)
{
  if (self != (KonamiState *)0x0) {
    self->vtable = 0x105b3870u/*ROM*/;
    konami_state_delete(self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d konami_s1_get_instance @ 0x10489718
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
KonamiState *konami_s1_get_instance(void)
{
  if (iRam80048c34 == 0) {
    iRam80048c34 = 1;
    konami_s1_new((KonamiState *)0x80048c1c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010398/*SDRAM*/);
  }
  return (KonamiState *)0x80048c1c/*SDRAM*/;
}

/* @k10d konami_s1_on_key @ 0x1048974a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 3 on param_1 and, if non-zero, virtual slot 4 on param_2 with arg
 *   0x1f, then returns one of two helper results.
 * summary:
 *   Performs a virtual call on param_1 via vtable offset 0x1c (slot 3) with this-adjustment
 *   from offset 0x18. If the result is non-zero, it makes a second virtual call on param_2
 *   via vtable offset 0x24 (slot 4) with argument 0x1f. Depending on whether that second
 *   call returns zero, it calls konami_fail_get_instance or
 *   konami_s2_get_instance and returns the result. The function is virtual slot 2
 *   of cls_105b3870.
 * @end */
KonamiState *konami_s1_on_key(KonamiState *self, int *key_rec)
{
  int hit;

  hit = (((vtbl_entry *)(self->vtable))[3].fn)
              ((int)(uintptr_t)self + (int)((vtbl_entry *)(self->vtable))[3].adj, key_rec);
  if (hit != 0) {
    hit = (((vtbl_entry *)(*key_rec))[4].fn)
                ((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x1f);
    if (hit == 0) {
      self = konami_fail_get_instance();
    }
    else {
      self = konami_s2_get_instance();
    }
  }
  return self;
}

/* @k10d konami_s2_new @ 0x10489794
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b38b0; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b38b0 (vtable 0x105b38b0, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b38b0; returns param_1
 * @end */
KonamiState *konami_s2_new(KonamiState *self)
{
  if ((self != (KonamiState *)0x0) ||
      (self = (KonamiState *)heap_alloc((void *)sizeof(KonamiState)),
       self != (KonamiState *)0x0)) {
    konami_state_new(self);
    self->vtable = 0x105b38b0u/*ROM*/;
  }
  return self;
}

/* @k10d konami_s2_delete @ 0x104897c2
 * name: verified (structural evidence: stores vtable 0x105b38b0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b38b0 (vtable 0x105b38b0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b38b0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void konami_s2_delete(KonamiState *self, uint flags)
{
  if (self != (KonamiState *)0x0) {
    self->vtable = 0x105b38b0u/*ROM*/;
    konami_state_delete(self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d konami_s2_get_instance @ 0x104897f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
KonamiState *konami_s2_get_instance(void)
{
  if (iRam80048c38 == 0) {
    iRam80048c38 = 1;
    konami_s2_new((KonamiState *)0x80048c20/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800103a8/*SDRAM*/);
  }
  return (KonamiState *)0x80048c20/*SDRAM*/;
}

/* @k10d konami_s2_on_key @ 0x10489824
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 3 of param_1 and, if nonzero, virtual slot 4 of param_2 with arg
 *   0xd, then returns one of two helper results.
 * summary:
 *   This is virtual method slot 2 of cls_105b38b0. It makes a virtual call through
 *   param_1's vtable at offset 0x1c (slot 3) with a this-adjustment from the short at 0x18.
 *   If that call returns nonzero, it makes a second virtual call through param_2's vtable
 *   at offset 0x24 (slot 4) with a this-adjustment from the short at 0x20 and a second
 *   argument of 0xd. Depending on whether the second call returns zero, it calls
 *   konami_fail_get_instance or konami_s3_get_instance and
 *   returns that result; otherwise it returns param_1 unchanged. No camera-specific
 *   subsystem is evident from the code or callees.
 * @end */
KonamiState *konami_s2_on_key(KonamiState *self, int *key_rec)
{
  int hit;

  hit = (((vtbl_entry *)(self->vtable))[3].fn)
              ((int)(uintptr_t)self + (int)((vtbl_entry *)(self->vtable))[3].adj, key_rec);
  if (hit != 0) {
    hit = (((vtbl_entry *)(*key_rec))[4].fn)
                ((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0xd);
    if (hit == 0) {
      self = konami_fail_get_instance();
    }
    else {
      self = konami_s3_get_instance();
    }
  }
  return self;
}

/* @k10d konami_s3_new @ 0x1048986e
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b38d0; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b38d0 (vtable 0x105b38d0, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b38d0; returns param_1
 * @end */
KonamiState *konami_s3_new(KonamiState *self)
{
  if ((self != (KonamiState *)0x0) ||
      (self = (KonamiState *)heap_alloc((void *)sizeof(KonamiState)),
       self != (KonamiState *)0x0)) {
    konami_state_new(self);
    self->vtable = 0x105b38d0u/*ROM*/;
  }
  return self;
}

/* @k10d konami_s3_delete @ 0x1048989c
 * name: verified (structural evidence: stores vtable 0x105b38d0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b38d0 (vtable 0x105b38d0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b38d0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void konami_s3_delete(KonamiState *self, uint flags)
{
  if (self != (KonamiState *)0x0) {
    self->vtable = 0x105b38d0u/*ROM*/;
    konami_state_delete(self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d konami_s3_get_instance @ 0x104898cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
KonamiState *konami_s3_get_instance(void)
{
  if (iRam80048c3c == 0) {
    iRam80048c3c = 1;
    konami_s3_new((KonamiState *)0x80048c24/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800103b8/*SDRAM*/);
  }
  return (KonamiState *)0x80048c24/*SDRAM*/;
}

/* @k10d konami_s3_on_key @ 0x104898fe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on param_1 and, if nonzero, invokes virtual slot 3 on param_2
 *   with argument 0x17, returning the result of one of two helper functions.
 * summary:
 *   This is virtual method slot 2 of cls_105b38d0. It performs a virtual call on param_1
 *   (slot 2, offset 0x1c) and, if the result is non-zero, performs a virtual call on
 *   param_2 (slot 3, offset 0x24) with the constant 0x17. Depending on the second call's
 *   result, it returns the value from konami_fail_get_instance or
 *   konami_match_get_instance. The specific camera subsystem role is not
 *   determinable from the pseudocode alone.
 * @end */
KonamiState *konami_s3_on_key(KonamiState *self, int *key_rec)
{
  int hit;

  hit = (((vtbl_entry *)(self->vtable))[3].fn)
              ((int)(uintptr_t)self + (int)((vtbl_entry *)(self->vtable))[3].adj, key_rec);
  if (hit != 0) {
    hit = (((vtbl_entry *)(*key_rec))[4].fn)
                ((int)((vtbl_entry *)(*key_rec))[4].adj + (int)key_rec, 0x17);
    if (hit == 0) {
      self = konami_fail_get_instance();
    }
    else {
      self = konami_match_get_instance();
    }
  }
  return self;
}

/* @k10d konami_fail_new @ 0x10489948
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b3890; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b3890 (vtable 0x105b3890, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b3890; returns param_1
 * @end */
KonamiState *konami_fail_new(KonamiState *self)
{
  if ((self != (KonamiState *)0x0) ||
      (self = (KonamiState *)heap_alloc((void *)sizeof(KonamiState)),
       self != (KonamiState *)0x0)) {
    konami_state_new(self);
    self->vtable = 0x105b3890u/*ROM*/;
  }
  return self;
}

/* @k10d konami_fail_delete @ 0x10489976
 * name: verified (structural evidence: stores vtable 0x105b3890 to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3890 (vtable 0x105b3890): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3890 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void konami_fail_delete(KonamiState *self, uint flags)
{
  if (self != (KonamiState *)0x0) {
    self->vtable = 0x105b3890u/*ROM*/;
    konami_state_delete(self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d konami_fail_get_instance @ 0x104899a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
KonamiState *konami_fail_get_instance(void)
{
  if (iRam80048c40 == 0) {
    iRam80048c40 = 1;
    konami_fail_new((KonamiState *)0x80048c28/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800103c8/*SDRAM*/);
  }
  return (KonamiState *)0x80048c28/*SDRAM*/;
}

/* @k10d konami_fail_on_key @ 0x104899d8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 184_settings_manager (address-natural: after konami_fail_get_instance 0x104899a6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
KonamiState *konami_fail_on_key(KonamiState *self)
{
  return self;
}

/* @k10d konami_match_new @ 0x104899da
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b38f0; returns param_1)
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b38f0 (vtable 0x105b38f0, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b38f0; returns param_1
 * @end */
KonamiState *konami_match_new(KonamiState *self)
{
  if ((self != (KonamiState *)0x0) ||
      (self = (KonamiState *)heap_alloc((void *)sizeof(KonamiState)),
       self != (KonamiState *)0x0)) {
    konami_state_new(self);
    self->vtable = 0x105b38f0u/*ROM*/;
  }
  return self;
}

/* @k10d konami_match_delete @ 0x10489a08
 * name: verified (structural evidence: stores vtable 0x105b38f0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b38f0 (vtable 0x105b38f0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b38f0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void konami_match_delete(KonamiState *self, uint flags)
{
  if (self != (KonamiState *)0x0) {
    self->vtable = 0x105b38f0u/*ROM*/;
    konami_state_delete(self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d konami_match_get_instance @ 0x10489a38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 184_settings_manager (unit names are model-proposed)
 * @end */
KonamiState *konami_match_get_instance(void)
{
  if (iRam80048c44 == 0) {
    iRam80048c44 = 1;
    konami_match_new((KonamiState *)0x80048c2c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800103d8/*SDRAM*/);
  }
  return (KonamiState *)0x80048c2c/*SDRAM*/;
}

/* @k10d konami_match_on_key @ 0x10489a6a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 184_settings_manager (address-natural: after konami_match_get_instance 0x10489a38)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
KonamiState *konami_match_on_key(KonamiState *self)
{
  return self;
}
