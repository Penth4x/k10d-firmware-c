#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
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

void irq_handler_base_new(IrqHandlerBase *self)
{
  if ((self != (IrqHandlerBase *)0x0) ||
     (self = (IrqHandlerBase *)heap_alloc((void *)sizeof(IrqHandlerBase)), self != (IrqHandlerBase *)0x0)) {
    self->vtable = (uint32_t)&DAT_1059e3e0/*ROM*/;  /* vtable pointer */
  }
  return;
}

/* @k10d irq_handler_base_delete @ 0x10427c96
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_1059e3e0: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * @end */

void irq_handler_base_delete(IrqHandlerBase *self, uint flags)
{
  if ((self != (IrqHandlerBase *)0x0) &&
      (self->vtable = (uint32_t)&DAT_1059e3e0/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d irq_source_slot_new @ 0x10427cb6
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x1059e408; returns param_1)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e408 (vtable 0x1059e408, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * @end */

IrqSourceSlot *irq_source_slot_new(IrqSourceSlot *self)
{
  if ((self != (IrqSourceSlot *)0x0) ||
      (self = (IrqSourceSlot *)heap_alloc((void *)sizeof(IrqSourceSlot)), self != (IrqSourceSlot *)0x0)) {
    irq_handler_base_new((IrqHandlerBase *)self);
    self->vtable = (uint32_t)&DAT_1059e408/*ROM*/;
    self->listener = (void *)0x0;
  }
  return self;
}

/* @k10d irq_source_slot_delete @ 0x10427cf0
 * name: verified (structural evidence: stores vtable 0x1059e408 to *this; heap_free(this) under (param_2 & 1))
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e408 (vtable 0x1059e408): resets the vtable,
 *   destroys base, frees the object when flags&1.
 * @end */

void irq_source_slot_delete(IrqSourceSlot *self, uint flags)
{
  if (self != (IrqSourceSlot *)0x0) {
    self->vtable = (uint32_t)&DAT_1059e408/*ROM*/;
    irq_handler_base_delete((IrqHandlerBase *)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d irq_source_slot_dispatch @ 0x10427d26
 * name: earlier (carried from an earlier Ghidra session)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 of self->listener if non-NULL, forwarding arg.
 * @end */

uint32_t irq_source_slot_dispatch(IrqSourceSlot *self, uint32_t arg)
{
  int *piVar1;
  uint32_t uVar2;

  piVar1 = (int *)self->listener;
  if (piVar1 == (int *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry *)(*piVar1))[2].fn)((int)((vtbl_entry *)(*piVar1))[2].adj + (int)piVar1, arg);
  }
  return uVar2;
}

/* @k10d irq_source_slot_set_listener @ 0x10427d4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 107_settings_manager (unit names are model-proposed)
 * @end */

uint32_t irq_source_slot_set_listener(IrqSourceSlot *self, void *listener)
{
  uint32_t uVar1;

  uVar1 = 0;
  if ((self->listener == (void *)0x0) && (listener != (void *)self)) {
    self->listener = listener;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d irq_source_slot_clear_listener @ 0x10427d64
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 107_settings_manager (address-natural: after irq_source_slot_set_listener 0x10427d4c)
 * purpose:
 *   Reached from the candidate only through 75 vtable slots; clears self->listener if it matches.
 * @end */
bool irq_source_slot_clear_listener(IrqSourceSlot *self, void *listener)
{
  bool bVar1;

  bVar1 = (self->listener == listener);
  if (bVar1) {
    self->listener = (void *)0x0;
  }
  return bVar1;
}

/* @k10d irq_dispatcher_new @ 0x10427d7a
 * name: verified (structural evidence: heap_alloc(0x104) when NULL; stores vtable 0x1059e430; returns param_1)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e430 (vtable 0x1059e430, 0x104 bytes): heap-allocates the
 *   object when this is NULL, zeroes all 32 listener and 32 context slots, returns it.
 * @end */

IrqDispatcher *irq_dispatcher_new(IrqDispatcher *self)
{
  int i;

  if ((self != (IrqDispatcher *)0x0) ||
      (self = (IrqDispatcher *)heap_alloc((void *)sizeof(IrqDispatcher)), self != (IrqDispatcher *)0x0)) {
    irq_handler_base_new((IrqHandlerBase *)self);
    self->vtable = (uint32_t)(void *)0x1059e430/*ROM*/;
    for (i = 0; i < 32; i += 4) {
      self->listeners[i]     = (void *)0x0;
      self->contexts[i]      = (void *)0x0;
      self->listeners[i + 1] = (void *)0x0;
      self->contexts[i + 1]  = (void *)0x0;
      self->listeners[i + 2] = (void *)0x0;
      self->contexts[i + 2]  = (void *)0x0;
      self->listeners[i + 3] = (void *)0x0;
      self->contexts[i + 3]  = (void *)0x0;
    }
  }
  return self;
}

/* @k10d irq_dispatcher_delete @ 0x10427de6
 * name: verified (structural evidence: stores vtable 0x1059e430 to *this; heap_free(this) under (param_2 & 1))
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059e430 (vtable 0x1059e430): resets the vtable,
 *   destroys base, frees the object when flags&1.
 * @end */

void irq_dispatcher_delete(IrqDispatcher *self, uint flags)
{
  if (self != (IrqDispatcher *)0x0) {
    self->vtable = (uint32_t)(void *)0x1059e430/*ROM*/;
    irq_handler_base_delete((IrqHandlerBase *)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d irq_dispatcher_broadcast @ 0x10427e1c
 * name: earlier (carried from an earlier Ghidra session)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over all 32 listener slots and invokes virtual slot 2 on each non-NULL entry.
 * @end */

void irq_dispatcher_broadcast(IrqDispatcher *self, uint32_t arg1, uint32_t arg2)
{
  int i;

  for (i = 0; i < 32; i++) {
    int *piVar1 = (int *)self->listeners[i];
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry *)(*piVar1))[2].fn)((int)((vtbl_entry *)(*piVar1))[2].adj + (int)piVar1, arg1, arg2);
    }
  }
  return;
}

/* @k10d irq_dispatcher_add_listener @ 0x10427ec6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Finds the first empty slot in listeners[0..31] and stores listener + ctx, returning 1
 *   on success or 0 if full.
 * @end */

uint32_t irq_dispatcher_add_listener(IrqDispatcher *self, void *listener, void *ctx)
{
  int i;

  for (i = 0; i < 32; i++) {
    if (self->listeners[i] == (void *)0x0) {
      self->listeners[i] = listener;
      self->contexts[i]  = ctx;
      return 1;
    }
  }
  return 0;
}

/* @k10d irq_dispatcher_remove_listener @ 0x10427ef6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 107_settings_manager (address-natural: after irq_dispatcher_add_listener 0x10427ec6)
 * purpose:
 *   Removes the first matching listener from listeners[0..31] and clears its context slot.
 * @end */
uint32_t irq_dispatcher_remove_listener(IrqDispatcher *self, void *listener)
{
  int i;

  for (i = 0; i < 32; i++) {
    if (self->listeners[i] == listener) {
      self->listeners[i] = (void *)0x0;
      self->contexts[i]  = (void *)0x0;
      return 1;
    }
  }
  return 0;
}

/* @k10d irq_dispatch_prologue @ 0x10427f2a
 * name: earlier (carried from an earlier Ghidra session)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Lazy singleton accessor for the IRQ controller state block at SDRAM 0x8001ded4.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t irq_dispatch_prologue(void)
{
  /* Lazy singleton: first caller zeroes the 12-word state block and links the node */
  if (_DAT_8001ded8/*SDRAM*/ == 0) {
    _DAT_8001ded8/*SDRAM*/ = 1;
    irq_table_new((void *)0x8001ded4/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x8000fc40/*SDRAM*/);
  }
  return 0x8001ded4/*SDRAM*/;
}

/* @k10d irq_dispatch_single @ 0x10427f5c
 * name: earlier (carried from an earlier Ghidra session)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Looks up a handler object by irq_index in the SDRAM table at 0x8001de28 and invokes
 *   its virtual method slot 2 if non-NULL.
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
 *   Registers handler into SDRAM IRQ table slot 0x8001de28 + irq_index * 4 if empty,
 *   returning true when newly registered.
 * @end */

bool irq_table_register_slot(uint32_t unused, int irq_index, void *handler)
{
  bool bVar1;
  void **slot = (void **)(0x8001de28 + irq_index * 4);

  (void)unused;
  bVar1 = (*slot == (void *)0x0);
  if (bVar1) {
    *slot = handler;
  }
  return bVar1;
}

/* @k10d intc_init @ 0x10427fb4
 * name: earlier (carried from an earlier Ghidra session)
 * unit: 107_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes initial priority and enable values to the 48 interrupt controller ICR registers
 *   (MMIO 0x440..0x46e).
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

/* @k10d zero_initialize_twelve_words @ 0x104280c8
 * name: verified (IrqTable constructor: zeroes all 43 global IRQ handler slots at SDRAM 0x8001de28..0x8001ded3)
 * unit: hardware
 * @end */
void irq_table_new(void *self)
{
    if ((self != (void *)0) || (heap_alloc((void *)1) != (void *)0)) {
        volatile uint32_t *slots = (volatile uint32_t *)0x8001de28U/*SDRAM*/;
        int i;
        for (i = 0; i < 43; i++) {
            slots[i] = 0U;
        }
    }
}

/* @k10d free_heap_if_flag_set_1042810a @ 0x1042810a
 * name: verified (IrqTable deleting destructor: frees self when flags & 1)
 * unit: hardware
 * @end */
void irq_table_delete(void *self, uint32_t flags)
{
    if ((self != (void *)0) && ((flags & 1U) != 0U)) {
        heap_free(self);
    }
}
