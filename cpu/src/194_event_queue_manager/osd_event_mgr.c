/* @k10d osd_event_mgr_get_instance @ 0x10491b82
 * name: verified (structural evidence: lazy one-time init at 0x80048f1c; constructs event handler list; returns 0x80048ef8)
 * unit: 194_event_queue_manager
 * purpose:
 *   Returns the singleton OsdEventMgr pointer (0x80048ef8), lazily initializing it on
 *   first call: constructs the event handler list and links it into the global chain.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_triple_buffer.h"
#include "osd_event_mgr.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t osd_event_mgr_get_instance(void)
{
  if (_DAT_80048f1c == 0) {
    _DAT_80048f1c = 1;
    osd_event_mgr_construct((OsdEventMgr *)(uintptr_t)0x80048ef8);
    prepend_to_singly_linked_list((void *)(uintptr_t)0x8001048c);
  }
  return 0x80048ef8;
}

/* @k10d osd_event_mgr_construct @ 0x10491c66
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; constructs OsdEventEntry + cls_105a5c2c; registers 46 handlers from 0x2e-entry table)
 * unit: 194_event_queue_manager
 * purpose:
 *   Allocates and initializes the OsdEventMgr (0x24 bytes): constructs an embedded
 *   OsdEventEntry, sets the vtable to cls_105b4188, constructs an embedded vector, and
 *   registers 46 event handlers from a global table.
 * @end */
OsdEventMgr * osd_event_mgr_construct(OsdEventMgr *existing_obj)
{
  int handler_table;
  int entry_ptr;
  int table_offset;
  int handler_index;
  OsdEventMgr *obj;
  int remaining;

  obj = existing_obj;
  if ((existing_obj == (OsdEventMgr *)0x0) &&
     (obj = (OsdEventMgr *)heap_alloc((void *)0x24), obj == (OsdEventMgr *)0x0)) {
    return (OsdEventMgr *)0x0;
  }
  osd_event_entry_new(&obj->base);
  obj->base.vtable = (uint32_t)(&DAT_105b4188/*ROM*/);
  ptr_vec_new(&obj->handlers, NULL);
  handler_table = get_lens_fw_update_status(0, 0x2e, 0xc, (vec_ctor_fn)osd_event_entry_new);
  handler_index = 0;
  remaining = 0x16;
  table_offset = 0;
  do {
    entry_ptr = handler_table + table_offset;
    {
      vtbl_entry *vt = (vtbl_entry *)(*(int *)(entry_ptr + 8));
      vt[2].fn((int)vt[2].adj + entry_ptr, handler_index);
    }
    osd_event_mgr_register_handler(obj, entry_ptr);
    entry_ptr = handler_table + table_offset + 0xc;
    {
      vtbl_entry *vt = (vtbl_entry *)(*(int *)(entry_ptr + 8));
      vt[2].fn((int)vt[2].adj + entry_ptr, handler_index + 1);
    }
    osd_event_mgr_register_handler(obj, entry_ptr);
    handler_index = handler_index + 2;
    table_offset = table_offset + 0x18;
    remaining = remaining + -1;
  } while (-1 < remaining);
  return obj;
}

/* @k10d osd_event_mgr_register_handler @ 0x10491bb4
 * name: verified (structural evidence: stores entry pointer into vector at offset 0xc via ptr_vec_push_back)
 * unit: 194_event_queue_manager
 * purpose:
 *   Registers an event handler entry by appending it to the vector at offset 0xc.
 * @end */
void osd_event_mgr_register_handler(OsdEventMgr *self, uint32_t entry)
{
  uint32_t entry_val = entry;
  ptr_vec_push_back(&self->handlers, &entry_val);
}

/* @k10d osd_event_mgr_iterate_handlers @ 0x10491bce
 * name: verified (structural evidence: iterates vector [begin..end) at +0xc/+0x10, calls vtable slot 5 on each entry)
 * unit: 194_event_queue_manager
 * purpose:
 *   Iterates the event handler vector and calls vtable slot 5 on each entry with two
 *   additional parameters. Returns true if any call returned non-zero.
 * @end */
bool osd_event_mgr_iterate_handlers(OsdEventMgr *self, uint32_t arg1, uint32_t arg2)
{
  int *begin;
  int *end;
  bool any = false;

  begin = (int *)(uintptr_t)self->handlers.begin;
  end   = (int *)(uintptr_t)self->handlers.end;
  if (begin != end) {
    do {
      vtbl_entry *vt = (vtbl_entry *)(*(int *)(*begin + 8));
      int result = vt[5].fn((int)*begin + (int)vt[5].adj, arg1, arg2);
      any = (result != 0) || any;
      begin = begin + 1;
    } while (begin != end);
  }
  return any;
}

/* @k10d osd_event_mgr_dispatch_all @ 0x10491c22
 * name: verified (structural evidence: calls osd_event_entry_set_callback, then iterates vector calling vtable slot 4 on each entry)
 * unit: 194_event_queue_manager
 * purpose:
 *   Dispatches an event to all registered handlers: calls the pre-dispatch hook, then
 *   invokes vtable slot 4 on each handler entry with one argument.
 * @end */
void osd_event_mgr_dispatch_all(OsdEventMgr *self, uint32_t arg1)
{
  int *begin;
  int *end;

  osd_event_entry_set_callback((int)self, (uint32_t)arg1);
  begin = (int *)(uintptr_t)self->handlers.begin;
  end   = (int *)(uintptr_t)self->handlers.end;
  if (begin != end) {
    do {
      vtbl_entry *vt = (vtbl_entry *)(*(int *)(*begin + 8));
      vt[4].fn((int)*begin + (int)vt[4].adj, arg1);
      begin = begin + 1;
    } while (begin != end);
  }
}

/* @k10d osd_event_entry_new @ 0x10491d82
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b41d0; zeroes fields)
 * unit: 194_event_queue_manager
 * purpose:
 *   Constructor of OsdEventEntry (vtable 0x105b41d0, 0xc bytes): heap-allocates the
 *   object when self is NULL, stores the vtable, zeroes the handler fields, returns self.
 * @end */
OsdEventEntry * osd_event_entry_new(OsdEventEntry *obj)
{
  if (obj != NULL || (obj = (OsdEventEntry *)heap_alloc((void *)0xc), obj != NULL)) {
    obj->vtable = (uint32_t)&DAT_105b41d0;
    obj->handler_id = 0;
    obj->callback_ptr = 0;
  }
  return obj;
}

/* @k10d osd_event_entry_delete @ 0x10491dac
 * name: verified (structural evidence: stores vtable 0x105b41d0 to *this; heap_free under (flags & 1))
 * unit: 194_event_queue_manager
 * purpose:
 *   Deleting destructor of OsdEventEntry: resets the vtable, frees the object when flags&1.
 * @end */
void osd_event_entry_delete(OsdEventEntry *self, uint flags)
{
  if ((self != (OsdEventEntry *)0x0) && ((self->vtable = (uint32_t)&DAT_105b41d0/*ROM*/), (flags & 1) != 0)) {
    heap_free((void *)(self));
  }
}

/* @k10d osd_event_mgr_delete @ 0x10491d1c
 * name: verified (structural evidence: stores vtable 0x105b4188 to *this; frees all handler entries; calls base delete; heap_free under (flags & 1))
 * unit: 194_event_queue_manager
 * purpose:
 *   Deleting destructor of OsdEventMgr (cls_105b4188): resets the vtable, frees all
 *   registered handler entries, destroys the embedded vector, calls the base destructor,
 *   and frees the object when flags&1.
 * @end */
void osd_event_mgr_delete(OsdEventMgr *self, uint flags)
{
  int *begin;
  int *end;

  if (self != (OsdEventMgr *)0x0) {
    self->base.vtable = (uint32_t)&DAT_105b4188/*ROM*/;
    begin = (int *)(uintptr_t)self->handlers.begin;
    end   = (int *)(uintptr_t)self->handlers.end;
    if (begin != end) {
      do {
        heap_free((void *)*begin);
        begin = begin + 1;
      } while (begin != end);
    }
    ptr_vec_delete(&self->handlers, 2);
    osd_event_entry_delete(&self->base, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}


/* --- OsdEventEntry methods (cls_105b41d0) --- */

/* @k10d osd_event_entry_set_id @ 0x10491dce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Stores the second argument into the first word of the object pointed to by the first
 *   argument.
 * summary:
 *   The function performs a single 32-bit store of param_2 into the memory location
 *   referenced by param_1. It is a virtual method (slot 2) for two small classes
 *   (cls_105b4188 and cls_105b41d0), suggesting it is a simple setter or state-update
 *   operation within a polymorphic interface. No other side effects or callees are present.
 * @end */
void osd_event_entry_set_id(cls_105b41d0 *param_1,uint32_t param_2)

{
  param_1->field_0x0 = param_2;
  return;
}



/* @k10d osd_event_entry_get_id @ 0x10491dd2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 194_event_queue_manager (address-natural: after set_single_word_field 0x10491dce)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t osd_event_entry_get_id(uint32_t *param_1)

{
  return *param_1;
}



/* @k10d osd_event_entry_set_callback @ 0x10491dd6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 194_event_queue_manager (address-natural: after set_single_word_field 0x10491dce)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void osd_event_entry_set_callback(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  return;
}



/* @k10d osd_event_entry_dispatch @ 0x10491ddc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
uint32_t osd_event_entry_dispatch(cls_105b41d0 *param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = param_1->field_0x0;
  if (iVar1 == param_2) {
    (((vtbl_entry*)(param_1->field_0x8))[6].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x8))[6].adj,iVar1);
    uVar2 = 1;
  }
  else if (iVar1 + 200 == param_2) {
    (((vtbl_entry*)(param_1->field_0x8))[7].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x8))[7].adj,iVar1);
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}



/* @k10d osd_event_entry_invoke_slot6 @ 0x10491e2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
void osd_event_entry_invoke_slot6(cls_105b41d0 *param_1,uint32_t param_2)

{
  int *piVar1;
  
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[6].fn)((int)((vtbl_entry*)(*piVar1))[6].adj + (int)piVar1,param_2);
  }
  return;
}



/* @k10d osd_event_entry_invoke_slot7 @ 0x10491e4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */
void osd_event_entry_invoke_slot7(cls_105b41d0 *param_1,uint32_t param_2)

{
  int *piVar1;
  
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1,param_2);
  }
  return;
}



/* @k10d osd_event_entry_alloc_record @ 0x10491e6a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 12-byte zero-initialized record on the heap, reusing the caller's pointer
 *   if non-NULL.
 * summary:
 *   If param_1 is non-NULL it is used directly; otherwise heap_alloc(0xc) is called and the
 *   result checked. In either case the first three 32-bit words of the record are set to 0.
 *   Called by ui_post_input and ui_request_sync, suggesting it prepares a small UI
 *   message/state structure before posting to the UI task queue. No other side effects are
 *   visible.
 * @end */
void osd_event_entry_alloc_record(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}



/* @k10d osd_event_entry_destroy @ 0x10491e8e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 1 of an object and optionally frees the heap block if the flag bit
 *   is set.
 * summary:
 *   Checks if param_1 is non-NULL and dereferences it to get an object pointer. If the
 *   object is non-NULL, it calls virtual slot 1 (offset 0xc) with a this-adjustment from
 *   offset 8 and argument 3. If param_2 has bit 0 set, it calls heap_free on param_1. This
 *   follows the Cfront virtual call idiom and heap_free pattern for object destruction.
 * @end */
void osd_event_entry_destroy(int *param_1,uint param_2)

{
  int *piVar1;
  
  if (param_1 != (int *)0x0) {
    piVar1 = (int *)*param_1;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
