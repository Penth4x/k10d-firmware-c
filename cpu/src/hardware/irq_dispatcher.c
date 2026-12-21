#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_dispatcher.h"

/* @k10d irq_handler_base_new @ 0x10427c76
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x1059e3e0; returns param_1)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e3e0 (vtable 0x1059e3e0, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x1059e3e0; returns param_1
 * @end */

void irq_handler_base_new(cls_1059e3e0 *this_ptr)

{
  if ((this_ptr != NULL) ||
     (this_ptr = (cls_1059e3e0 *)heap_alloc((void *)4), this_ptr != NULL)) {
    this_ptr->field_0x0 = (uint32_t)&DAT_1059e3e0/*ROM*/;  /* vtable pointer */
  }
  return;
}

/* @k10d irq_handler_base_delete @ 0x10427c96
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_1059e3e0: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   Sets the object's first word to the vtable address 0x1059e3e0 (marking it deleted). If
 *   param_2 bit 0 is set, calls heap_free on the object. Called by the deleting destructors
 *   of cls_1059e408 and cls_1059e430 as a base-class cleanup step. The class is 4 bytes
 *   (vtable pointer only), so no member destruction is needed.
 * @end */

void irq_handler_base_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = (uint32_t)&DAT_1059e3e0/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d irq_source_slot_new @ 0x10427cb6
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x1059e408; returns param_1)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e408 (vtable 0x1059e408, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x1059e408; returns param_1
 * @end */

cls_1059e3e0 * irq_source_slot_new(cls_1059e408 *obj)
{
    cls_1059e3e0 *base;

    if ((obj != (cls_1059e408 *)0x0) ||
        (obj = (cls_1059e408 *)heap_alloc((void *)8), (cls_1059e3e0 *)obj != (cls_1059e3e0 *)0x0)) {
        base = (cls_1059e3e0 *)obj;
        irq_handler_base_new(base);
        base->field_0x0 = (uint32_t)&DAT_1059e408/*ROM*/;
        base->field1_0x4 = (uint32_t)(void *)0x0;
    }
    return (cls_1059e3e0 *)obj;
}

/* @k10d irq_source_slot_delete @ 0x10427cf0
 * name: verified (structural evidence: stores vtable 0x1059e408 to *this; heap_free(this) under (param_2 & 1))
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e408 (vtable 0x1059e408): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e408 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void irq_source_slot_delete(cls_1059e408 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e408 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_1059e408/*ROM*/);
    irq_handler_base_delete((uint32_t *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d irq_source_slot_dispatch @ 0x10427d26
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_subobject_slot_two)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 of the sub-object stored at offset 4 of the given object.
 * summary:
 *   Reads the pointer at param_1+4. If non-null, performs a Cfront virtual call to slot 2
 *   (vtable offset 0x14) of that sub-object, passing the this-adjusted pointer as the sole
 *   argument. Returns the callee's return value, or 0 if the sub-object pointer is null. No
 *   other side effects are visible.
 * @end */

uint32_t irq_source_slot_dispatch(cls_1059e408 *param_1,uint32_t param_2)

{
  int *piVar1;
  uint32_t uVar2;
  
  piVar1 = (void*)(param_1->field_0x4);
  if (piVar1 == (int *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2);
  }
  return uVar2;
}

/* @k10d irq_source_slot_set_listener @ 0x10427d4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

uint32_t irq_source_slot_set_listener(cls_105d6d68 *param_1,void *param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_1->field_0x4 == 0) && (param_2 != param_1)) {
    param_1->field_0x4 = (uintptr_t)(param_2);
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d irq_source_slot_clear_listener @ 0x10427d64
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 107_settings_manager (address-natural: after irq_source_slot_set_listener 0x10427d4c)
 * purpose:
 *   Reached from the candidate only through 75 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool irq_source_slot_clear_listener(int param_1,int param_2)

{
  bool bVar1;
  
  bVar1 = *(int *)(param_1 + 4) == param_2;
  if (bVar1) {
    *(uint32_t *)(param_1 + 4) = 0;
  }
  return bVar1;
}

/* @k10d irq_dispatcher_new @ 0x10427d7a
 * name: verified (structural evidence: heap_alloc(0x104) when NULL; stores vtable 0x1059e430; returns param_1)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e430 (vtable 0x1059e430, 0x104 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x104) when NULL; stores vtable 0x1059e430; returns param_1
 * @end */

cls_1059e3e0 * irq_dispatcher_new(cls_1059e430 *param_1)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != (cls_1059e430 *)0x0) ||
     (param_1 = (cls_1059e430 *)heap_alloc((void *)0x104), (cls_1059e3e0 *)param_1 != (cls_1059e3e0 *)0x0))
  {
    irq_handler_base_new((cls_1059e3e0 *)param_1);
    ((cls_1059e3e0 *)param_1)->field_0x0 = (uintptr_t)((void *)0x1059e430/*ROM*/);
    iVar2 = 7;
    iVar1 = 0;
    do {
      /* All eight stores are BYTE-addressed: the original clears the whole 0x104-byte object with a
       * uniform base+fieldoff+iVar1 stride (iVar1 steps 0x10; low block 0x4..0x80 and high block
       * 0x84..0x100). Ghidra emitted `&field + iVar1` for six of them, and field being uint32_t that
       * SCALES iVar1 by 4, turning the 0x10 step into a 0x40 stride that overruns the object and
       * zeroes the adjacent object's vtable slots (the deactivate_dual_object_pair null-vtable crash:
       * P+8 at 0x805527d8). Cast each `&field` to (int) before the add, exactly as the two faithful
       * stores already do. Bug class B-9 pointer-arith-scaling: `&field + idx` for `(int)&field + idx`. */
      *(uint32_t *)((int)&((cls_1059e3e0 *)param_1)->field1_0x4 + iVar1) = 0;
      *(uint32_t *)((int)&((cls_1059e3e0 *)param_1)->field_0x84 + iVar1) = 0;
      *(uint32_t *)((int)&((cls_1059e3e0 *)param_1)->field_0x8 + iVar1) = 0;
      *(uint32_t *)((int)&((cls_1059e3e0 *)param_1)->field_0x88 + iVar1) = 0;
      *(uint32_t *)((int)&((cls_1059e3e0 *)param_1)->field_0xc + iVar1) = 0;
      *(uint32_t *)((int)&((cls_1059e3e0 *)param_1)->field_0x8c + iVar1) = 0;
      *(uint32_t *)((int)&((cls_1059e3e0 *)param_1)->field_0x10 + iVar1) = 0;
      *(uint32_t *)((int)&((cls_1059e3e0 *)((int)param_1 + 0x90))->field_0x0 + iVar1) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0x10;
    } while (-1 < iVar2);
  }
  return (cls_1059e3e0 *)param_1;
}

/* @k10d irq_dispatcher_delete @ 0x10427de6
 * name: verified (structural evidence: stores vtable 0x1059e430 to *this; heap_free(this) under (param_2 & 1))
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e430 (vtable 0x1059e430): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059e430 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void irq_dispatcher_delete(cls_1059e430 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e430 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1059e430/*ROM*/);
    irq_handler_base_delete((uint32_t *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d irq_dispatcher_broadcast @ 0x10427e1c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed broadcast_virtual_slot_two)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over 32 object pointers and invokes virtual slot 2 on each non-null object.
 * summary:
 *   The function loops 7 times, processing 4 object pointers per iteration (32 total)
 *   starting at param_1 + 4. For each non-null pointer, it performs a virtual call to slot
 *   2 (offset 0x14) with a this-adjustment derived from the object's vtable. It passes
 *   param_2 and param_3 as the method arguments. No specific camera subsystem is
 *   identifiable from the code alone.
 * @end */

void irq_dispatcher_broadcast(cls_1059e430 *param_1,uint32_t param_2,uint32_t param_3)

{
  int *piVar1;
  int iVar2;
  int iStack_c;
  
  iStack_c = 7;
  iVar2 = 0;
  do {
    piVar1 = *(int **)((int)&param_1->field_0x4 + iVar2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    piVar1 = *(int **)((int)&param_1[1].field_0x0 + iVar2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    piVar1 = *(int **)((int)&param_1[1].field_0x4 + iVar2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    piVar1 = *(int **)((int)&param_1[2].field_0x0 + iVar2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    iStack_c = iStack_c + -1;
    iVar2 = iVar2 + 0x10;
  } while (-1 < iStack_c);
  return;
}

/* @k10d irq_dispatcher_add_listener @ 0x10427ec6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Finds the first zeroed entry in a 32-entry table and stores two values into it.
 * summary:
 *   Iterates through 32 slots (0x80 bytes) of the object pointed to by param_1, checking
 *   the 4-byte field at offset 4 of each slot. When a zero value is found, it writes
 *   param_2 to that offset and param_3 to offset 0x84 of the same slot, then returns 1. If
 *   no zero entry is found, it returns 0. No callees are invoked.
 * @end */

uint32_t irq_dispatcher_add_listener(cls_1059e430 *param_1,void *param_2,void *param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = 0;
  do {
    if (*(int *)((int)&param_1->field_0x4 + iVar1) == 0) {
      ((uint32_t *)((uint8_t *)param_1 + 0x4))[iVar2] = (uint32_t)(uintptr_t)param_2;
      (&param_1[0x10].field_0x4)[iVar2] = (uint32_t)(uintptr_t)param_3;
      return 1;
    }
    iVar1 = iVar1 + 4;
    iVar2 = iVar2 + 1;
  } while (iVar1 < 0x80);
  return 0;
}

/* @k10d irq_dispatcher_remove_listener @ 0x10427ef6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 107_settings_manager (address-natural: after irq_dispatcher_add_listener 0x10427ec6)
 * purpose:
 *   Reached from the candidate only through 9 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t irq_dispatcher_remove_listener(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = 0;
  do {
    if (*(int *)(param_1 + 4 + iVar1) == param_2) {
      *(uint32_t *)(iVar2 * 4 + param_1 + 4) = 0;
      *(uint32_t *)(iVar2 * 4 + param_1 + 0x84) = 0;
      return 1;
    }
    iVar1 = iVar1 + 4;
    iVar2 = iVar2 + 1;
  } while (iVar1 < 0x80);
  return 0;
}

/* @k10d irq_dispatch_prologue @ 0x10427f2a
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_or_init_dispatch_state)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Lazily initializes a state object at 0x8001ded4 on first call and returns its address.
 * summary:
 *   Checks the flag at 0x8001ded8; if zero, sets it to 1 and calls
 *   zero_initialize_twelve_words with the state pointer and prepend_to_singly_linked_list
 *   with 0x8000fc40. Returns the pointer 0x8001ded4 in all cases. The callees are unnamed,
 *   so the specific subsystem role is not determinable from the code alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t irq_dispatch_prologue(void)

{
  /* Lazy singleton: first caller zeroes the 12-word state block and links the node */
  if (_DAT_8001ded8/*SDRAM*/ == 0) {
    _DAT_8001ded8/*SDRAM*/ = 1;
    zero_initialize_twelve_words(0x8001ded4/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x8000fc40/*SDRAM*/);
  }
  return 0x8001ded4/*SDRAM*/;
}

/* @k10d irq_dispatch_single @ 0x10427f5c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_virtual_handler)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Looks up a handler object by index and invokes its virtual method slot 2 if the pointer
 *   is non-null.
 * summary:
 *   The function indexes into a table at 0x8001de28 using param_1 to retrieve a pointer to
 *   an object. If the object is not null, it performs a Cfront-style virtual call to slot 2
 *   (offset 0x14) of the object's vtable, passing the adjusted object pointer and the
 *   original index as arguments. It returns the original index regardless of whether the
 *   call was made.
 * @end */

int irq_dispatch_single(int irq_index)
{
    int *handler_obj = *(int **)(0x8001de28 + irq_index * 4);
    if (handler_obj != NULL) {
        vtbl_entry *vt = (vtbl_entry *)*handler_obj;
        irq_index = vt[2].fn((int)(vt[2].adj + (int)handler_obj), irq_index, 0);
    }
    return irq_index;
}

/* @k10d irq_table_register_slot @ 0x10427f88
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a table entry to param_3 if it is currently zero, returning true when it was zero.
 * summary:
 *   The function indexes a global table at param_2*4 - 0x7ffe21d8 and checks if the 32-bit
 *   value is zero. If zero, it stores param_3 into that slot and returns true; otherwise it
 *   returns false. No callees are invoked, and the specific role of the table or the stored
 *   value is not determinable from the pseudocode alone.
 * @end */

bool irq_table_register_slot(uint32_t param_1,int param_2,uint32_t param_3)

{
  bool bVar1;
  
  bVar1 = *(int *)(param_2 * 4 + -0x7ffe21d8) == 0;
  if (bVar1) {
    *(uint32_t *)(param_2 * 4 + -0x7ffe21d8) = param_3;
  }
  return bVar1;
}

/* @k10d intc_init @ 0x10427fb4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_interrupt_controller_registers)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes initial priority and enable values to a contiguous block of 48 interrupt
 *   controller registers.
 * summary:
 *   The function performs a sequence of byte writes to memory addresses 0x440 through
 *   0x46e, setting specific values (0x1f, 0x1b, 0x13, 0x14, 0x18, 0x1a, 0x17) to each
 *   location. This pattern is consistent with initializing interrupt controller registers
 *   (ICRs) to set interrupt priorities and enable bits. No other functions are called, and
 *   the side effect is the modification of these 48 memory locations.
 * @end */

void intc_init(void)

{
  DAT_00000440 = 0x1f;
  DAT_00000441 = 0x1f;
  DAT_00000442 = 0x1f;
  DAT_00000443 = 0x1f;
  DAT_00000444 = 0x1f;
  DAT_00000445 = 0x1f;
  DAT_00000446 = 0x1f;
  DAT_00000447 = 0x1f;
  DAT_00000449 = 0x1b;
  DAT_0000044a = 0x1b;
  DAT_0000044b = 0x1f;
  DAT_0000044c = 0x1f;
  DAT_0000044d = 0x1f;
  DAT_0000044e = 0x13;
  DAT_0000044f = 0x13;
  DAT_00000450 = 0x13;
  DAT_00000451 = 0x1f;
  DAT_00000452 = 0x14;
  DAT_00000453 = 0x14;
  DAT_00000454 = 0x14;
  DAT_00000455 = 0x14;
  DAT_00000456 = 0x14;
  DAT_00000457 = 0x14;
  DAT_00000458 = 0x14;
  DAT_00000459 = 0x14;
  DAT_0000045a = 0x14;
  DAT_0000045b = 0x14;
  DAT_0000045c = 0x14;
  DAT_00000460 = 0x18;
  DAT_00000461 = 0x18;
  DAT_00000462 = 0x14;
  DAT_00000463 = 0x1f;
  DAT_00000464 = 0x1f;
  DAT_00000465 = 0x1f;
  DAT_00000466 = 0x1f;
  DAT_00000467 = 0x1f;
  DAT_00000468 = 0x1b;
  DAT_00000469 = 0x1f;
  DAT_0000046a = 0x1a;
  DAT_0000046b = 0x17;
  DAT_0000046c = 0x17;
  DAT_0000046d = 0x1a;
  DAT_0000046e = 0x1f;
  return;
}
