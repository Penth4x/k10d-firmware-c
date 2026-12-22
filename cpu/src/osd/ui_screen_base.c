/* ──────────────────────────────────────────────────────────────────────
 * ui_screen_base.c — UiScreenBase (cls_105b4254) + UiRequestMsg
 * Unit 194 Batch 3: 36 functions consolidated from individual .c files.
 * Sorted by ROM VA. Verbatim headers preserved.
 * ────────────────────────────────────────────────────────────────────── */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "event_queue_mgr_285.h"
#include "sr_calibration.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "rtos_msg_task.h"
#include "ui_screen_iface.h"
#include "osd_event_mgr.h"
#include "osd_surface_mgr.h"
#include "ui_screen_base.h"
#include "osd_triple_buffer.h"
#include "ui_event_task.h"

/* @k10d ui_screen_set_record @ 0x10491ec8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 194_event_queue_manager (address-natural: after osd_event_entry_destroy 0x10491e8e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

void ui_screen_set_record(UiRequestMsg *msg,uint32_t payload)

{
  msg->flags = 1;
  msg->payload = payload;
  return;
}

/* @k10d ui_screen_get_msg_ptr @ 0x10491ed2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

uint32_t ui_screen_get_msg_ptr(UiRequestMsg *msg)

{
  return msg->payload;
}

/* @k10d ui_screen_set_msg_target @ 0x10491ed6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Stores the pointer param_2 into the field at offset 4 of the object pointed to by
 *   param_1.
 * summary:
 *   The function performs a single 32-bit store of param_2 to the memory location param_1 +
 *   4. It has no callees and no other side effects. Both callers (ui_post_input and
 *   ui_request_sync) are UI-queue related, but the function itself is a generic pointer
 *   assignment with no camera-specific behavior visible in the code.
 * @end */

void ui_screen_set_msg_target(UiRequestMsg *msg,void *target)

{
  msg->target = target;
  return;
}

/* @k10d ui_screen_get_msg_code @ 0x10491edc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 194_event_queue_manager (address-natural: after ui_screen_set_msg_target 0x10491ed6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t ui_screen_get_msg_code(UiRequestMsg *msg)

{
  return (uint32_t)(uintptr_t)msg->target;
}

/* @k10d ui_screen_set_flags @ 0x10491ee2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

void ui_screen_set_flags(UiRequestMsg *msg,uint32_t flags)

{
  msg->flags = flags;
  return;
}

/* @k10d ui_screen_test_flag @ 0x10491ee8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

bool ui_screen_test_flag(UiRequestMsg *msg,uint mask)

{
  return (msg->flags & mask) != 0;
}

/* @k10d ui_screen_set_event_ctx @ 0x10491ef6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

void ui_screen_set_event_ctx(UiScreenBase *self,void *value)

{
  self->active_view = value;
  return;
}

/* @k10d menu_item_register @ 0x10491efc
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed invoke_virtual_method_on_nested_object)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual method slot 20 on an object nested within the input structure.
 * summary:
 *   The function retrieves a pointer from offset 0x10 of the input parameter, then fetches
 *   another pointer from offset 0xc of that object. It performs a virtual call to slot 20
 *   (offset 0xcc) on this nested object, passing the object itself as the argument. The
 *   return value of the virtual call is returned directly. No specific camera subsystem
 *   behavior is evident from the code alone.
 * @end */

/* Menu item registration (list builders; SR FL menu uses via 0x1840012/0x1840014 items). */

uint32_t menu_item_register(int screen_ctx, uint32_t item_desc)
{
  uint32_t res;
  int vt;

  vt = *(int *)(*(int *)(screen_ctx + 0x10) + 0xc);
  res = (((vtbl_entry *)(vt))[25].fn)(*(int *)(screen_ctx + 0x10) + (int)*(short *)(vt + 200), item_desc);
  return res;
}

/* @k10d ui_screen_request_sync_code8 @ 0x10491f1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

uint32_t ui_screen_request_sync_code8(UiScreenBase *self)

{
  ui_screen_stub_ret(0);
  ui_request_sync(self, 8);
  return 1;
}

/* @k10d ui_screen_request_sync_pair_a @ 0x10491f36
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

uint32_t ui_screen_request_sync_pair_a(UiScreenBase *self, int arg)
{
  int code;

  ui_screen_stub_ret(0);
  if (arg == 0) {
    code = 0x40;
  }
  else {
    code = 0x20;
  }
  ui_request_sync(self, code);
  return 1;
}

/* @k10d ui_screen_request_sync_pair_b @ 0x10491f5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

uint32_t ui_screen_request_sync_pair_b(UiScreenBase *self, int arg)
{
  int code;

  ui_screen_stub_ret(0);
  if (arg == 0) {
    code = 0x100;
  }
  else {
    code = 0x80;
  }
  ui_request_sync(self, code);
  return 1;
}

/* @k10d ui_screen_set_active_byte @ 0x10491f84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

uint32_t ui_screen_set_active_byte(UiScreenBase *self,uint8_t value)

{
  self->visible_byte = value;
  return 1;
}

/* @k10d ui_screen_request_sync_code4 @ 0x10491f8c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

uint32_t ui_screen_request_sync_code4(UiScreenBase *self)

{
  ui_screen_stub_ret(0);
  ui_request_sync(self, 4);
  check_kernel_call_success_10459fea(0x8);
  return 1;
}

/* @k10d ui_screen_dispatch_state_update @ 0x10491fb2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Calls an initialization helper, conditionally updates a parameter, and forwards a
 *   struct field to a second helper.
 * summary:
 *   The function first calls ui_screen_stub_ret unconditionally. If param_2 is non-zero,
 *   it calls ui_screen_destroy_event_ctx with param_1. Finally, it reads the
 *   4-byte value at offset 0x18 of the object pointed to by param_1 and passes it along
 *   with param_2 to ui_event_task_signal_or_wait. The specific roles of the callees and the
 *   object structure are unknown.
 * @end */

void ui_screen_dispatch_state_update(UiScreenBase *self,uint32_t arg)

{
  ui_screen_stub_ret(0);
  if (arg != 0) {
    ui_screen_destroy_event_ctx(self);
  }
  ui_event_task_signal_or_wait((UiEventTask *)(uintptr_t)self->event_ctx,arg);
  return;
}

/* @k10d ui_screen_query_sem_state @ 0x10491fde
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0x18 of the object in param_1 and passes it to
 *   ui_event_task_read_state_byte, returning the result.
 * summary:
 *   This is a one-line wrapper that dereferences param_1 + 0x18 and forwards that value as
 *   the sole argument to ui_event_task_read_state_byte. The return value of
 *   ui_event_task_read_state_byte is returned directly to the caller. No other side
 *   effects or globals are touched in this function.
 * @end */

uint32_t ui_screen_query_sem_state(UiScreenBase *self)
{
  return ui_event_task_read_state_byte((UiEventTask *)(uintptr_t)self->event_ctx);
}

/* @k10d ui_screen_init_sram_block @ 0x10491ff0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Calls get_or_init_sram_block_1052b6fc, passes its result to
 *   call_single_helper_on_param, and returns the second helper's value.
 * summary:
 *   The function performs a two-step operation: it invokes get_or_init_sram_block_1052b6fc
 *   to obtain a pointer or value, then immediately passes that result as the sole argument
 *   to call_single_helper_on_param. The return value of call_single_helper_on_param is
 *   propagated back to the caller. No other logic, branching, or memory operations are
 *   present in this function.
 * @end */

uint32_t ui_screen_init_sram_block(void)
{
  uint32_t *sram_blk = (uint32_t *)get_or_init_sram_block_1052b6fc();
  return call_single_helper_on_param(sram_blk);
}

/* @k10d ui_screen_get_active_byte @ 0x10492006
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

uint8_t ui_screen_get_active_byte(UiScreenBase *self)

{
  return self->active_byte;
}

/* @k10d ui_screen_get_visible_byte @ 0x1049200c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 194_event_queue_manager (address-natural: after ui_screen_get_active_byte 0x10492006)
 * purpose:
 *   Reached from the candidate only through 46 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint8_t ui_screen_get_visible_byte(UiScreenBase *self)

{
  return self->visible_byte;
}

/* @k10d ui_screen_create_menu_item @ 0x10492012
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

uint32_t ui_screen_create_menu_item(int screen_ctx, uint32_t item_id, uint32_t item_arg1, uint32_t item_arg2)
{
  uint32_t item;
  int entry;
  int vt;

  item = get_ui_root_object();
  item = FUN_1052affe((int *)(item), (int)(item_id), (int)(item_arg1), (int)(item_arg2));
  entry = (int)(uintptr_t)osd_event_entry_new((OsdEventEntry *)0x0);
  (((vtbl_entry *)(*(int *)(entry + 8)))[2].fn)(((vtbl_entry *)(*(int *)(entry + 8)))[2].adj + entry, item);
  vt = *(int *)(*(int *)(screen_ctx + 0xc) + 8);
  (((vtbl_entry *)(vt))[8].fn)(*(int *)(screen_ctx + 0xc) + (int)((vtbl_entry *)(vt))[8].adj, entry);
  return item;
}

/* @k10d ui_screen_upsert_table_entry @ 0x1049207a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves a pointer from get_ui_root_object and passes it with two parameters to
 *   update_or_add_entry_in_table.
 * summary:
 *   This function acts as a thin wrapper. It calls get_ui_root_object to obtain a void
 *   pointer, then immediately calls update_or_add_entry_in_table with that pointer along
 *   with the original integer and unsigned integer parameters. No other logic or side
 *   effects are visible in the pseudocode.
 * @end */

void ui_screen_upsert_table_entry(void *screen_ctx, int entry_id, uint entry_val)
{
  void *ui_root = (void *)get_ui_root_object();
  (void)screen_ctx;
  update_or_add_entry_in_table(ui_root, entry_id, entry_val);
}

/* @k10d ui_screen_remove_table_entry @ 0x1049209c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Fetches an object pointer from get_ui_root_object and passes it with param_2 to
 *   remove_entry_from_array_1052b11c.
 * summary:
 *   The function ignores param_1. It calls get_ui_root_object to obtain a pointer, then
 *   calls remove_entry_from_array_1052b11c with that pointer and param_2. No other
 *   operations or side effects are visible in the pseudocode.
 * @end */

void ui_screen_remove_table_entry(void *screen_ctx, int entry_id)
{
  void *ui_root = (void *)get_ui_root_object();
  (void)screen_ctx;
  remove_entry_from_array_1052b11c(ui_root, entry_id);
}

/* @k10d ui_screen_process_pair_array @ 0x104920ba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Fetches a pointer from an unknown helper and passes it to a second unknown helper.
 * summary:
 *   The function calls get_ui_root_object to obtain a pointer, then immediately passes that
 *   pointer as the sole argument to process_two_entry_state_array. Both callees are
 *   unnamed, so the specific subsystem or data being manipulated cannot be determined from
 *   the pseudocode alone. It acts as a thin wrapper or trampoline between these two
 *   operations.
 * @end */

void ui_screen_process_pair_array(void)
{
  void *ui_root = (void *)get_ui_root_object();
  process_two_entry_state_array(ui_root);
}

/* @k10d ui_screen_upsert_key_value @ 0x104920d0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed getter then forwards its result plus two parameters to another unnamed
 *   function.
 * summary:
 *   The function takes three parameters (param_1, param_2, param_3). It calls
 *   get_ui_root_object with no arguments to obtain a value, then calls
 *   upsert_key_value_pair passing that value along with param_2 and param_3. param_1 is not
 *   used in the visible pseudocode. Both callees are unnamed, so the specific subsystem or
 *   behavior cannot be determined.
 * @end */

void ui_screen_upsert_key_value(void *screen_ctx, uint32_t key, uint32_t val)
{
  uint32_t ui_root = get_ui_root_object();
  (void)screen_ctx;
  upsert_key_value_pair(ui_root, key, val);
}

/* @k10d ui_screen_clear_pair_array @ 0x104920f2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper and passes its return value to a second unnamed helper.
 * summary:
 *   The function invokes get_ui_root_object, captures its return value in r4, and
 *   immediately passes that value as the sole argument to clear_pair_array. No other
 *   operations, memory accesses, or state changes are visible in the pseudocode. The
 *   specific roles of the two callees are unknown, so the camera subsystem cannot be
 *   determined.
 * @end */

void ui_screen_clear_pair_array(uint32_t unused_arg)
{
  int ui_root = get_ui_root_object();
  (void)unused_arg;
  clear_pair_array(ui_root);
}

/* @k10d ui_screen_new @ 0x10492108
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b4254; returns param_1)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b4254 (vtable 0x105b4254, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b4254; returns param_1
 * @end */

UiScreenBase * ui_screen_new(UiScreenBase *obj)

{
  uint32_t singleton_handle;

  if ((obj != (UiScreenBase *)0x0) ||
     (obj = (UiScreenBase *)heap_alloc((void *)0x20), obj != (UiScreenBase *)0x0)) {
    ui_screen_iface_new((UiScreenInterface *)obj);
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)((char *)obj + 4)));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)((char *)obj + 8)));
    *(uint32_t *)((char *)obj + 0) = (uint32_t)&DAT_105b4254/*ROM*/;
    *(uint32_t *)((char *)obj + 4) = (uint32_t)&DAT_105b42b4/*ROM*/;
    *(uint32_t *)((char *)obj + 8) = (uint32_t)&DAT_105b42dc/*ROM*/;
    *(uint32_t *)((char *)obj + 0xc) = 0;
    *(uint32_t *)((char *)obj + 0x10) = 0;
    *(uint32_t *)((char *)obj + 0x14) = 0;
    *(uint32_t *)((char *)obj + 0x18) = 0;
    *(uint8_t *)((char *)obj + 0x1c) = 1;
    *(uint8_t *)((char *)obj + 0x1d) = 0;
    singleton_handle = osd_event_mgr_get_instance();
    *(uint32_t *)((char *)obj + 0xc) = singleton_handle;
  }
  return obj;
}

/* @k10d ui_screen_delete @ 0x10492192
 * name: verified (structural evidence: stores vtable 0x105b4254 to *this; heap_free(this) under (param_2 & 1))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b4254 (vtable 0x105b4254): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b4254 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void ui_screen_delete(UiScreenBase *self, uint flags)
{
  int view;

  if (self != (UiScreenBase *)0x0) {
    self->vtable = (const vtbl_entry *)&DAT_105b4254/*ROM*/;
    *(uint32_t *)&self->base_1059e4e0 = (uint32_t)&DAT_105b42b4/*ROM*/;
    *(uint32_t *)&self->base_1059e458 = (uint32_t)&DAT_105b42dc/*ROM*/;
    view = (int)(uintptr_t)self->active_view;
    if (view != 0) {
      (((vtbl_entry *)(*(int *)(view + 0xc)))[6].fn)
                (((vtbl_entry *)(*(int *)(view + 0xc)))[6].adj + view, 3);
    }
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&self->base_1059e458), 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&self->base_1059e4e0), 0);
    ui_screen_iface_delete((UiScreenInterface *)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d ui_screen_request_sync_set_active @ 0x10492216
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unknown helper, posts a UI sync request with code 2, and sets byte offset 0x1d
 *   of the context to 1.
 * summary:
 *   The function takes a context pointer, calls ui_screen_stub_ret, then calls
 *   ui_request_sync with the context and code 2. It sets the byte at offset 0x1d of the
 *   context to 1 and returns 1. The role of ui_screen_stub_ret is unknown, and the
 *   specific meaning of the context structure is not determinable from the pseudocode
 *   alone.
 * @end */

uint32_t ui_screen_request_sync_set_active(UiScreenBase *self)

{
  ui_screen_stub_ret(0);
  ui_request_sync(self, 2);
  self->active_byte = 1;
  return 1;
}

/* @k10d ui_screen_reset_active_sync @ 0x10492232
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Clears a byte at offset 0x1d in the object, calls two helpers, and posts a UI sync
 *   request with code 0x10.
 * summary:
 *   The function first calls ui_screen_stub_ret, then writes 0 to the byte at self +
 *   0x1d. It subsequently calls ui_screen_destroy_event_ctx with the object
 *   pointer and finally invokes ui_request_sync with code 0x10. It returns 1
 *   unconditionally.
 * @end */

uint32_t ui_screen_reset_active_sync(UiScreenBase *self)

{
  ui_screen_stub_ret(0);
  self->active_byte = 0;
  ui_screen_destroy_event_ctx(self);
  ui_request_sync(self, 0x10);
  return 1;
}

/* @k10d ui_screen_dispatch_event @ 0x10492252
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Sends flags to two virtual methods on objects referenced by self.
 * summary:
 *   The function reads two pointers from self (at offsets 0x10 and 0xc). It performs a
 *   virtual call on the first object (slot 15) if the pointer is non-null, and a virtual
 *   call on the second object (slot 4) unconditionally. It returns 1. The specific objects
 *   and the meaning of flags are not identifiable from the pseudocode or callees.
 * @end */

uint32_t ui_screen_dispatch_event(UiScreenBase *self, void *arg)
{
  int view;
  int vt;

  view = (int)(uintptr_t)self->active_view;
  if (view != 0) {
    (((vtbl_entry *)(*(int *)(view + 0xc)))[19].fn)
              (((vtbl_entry *)(*(int *)(view + 0xc)))[19].adj + view, arg);
  }
  vt = *(int *)((char *)self->event_mgr + 8);
  (((vtbl_entry *)(vt))[4].fn)((char *)self->event_mgr + (int)((vtbl_entry *)(vt))[4].adj, arg);
  return 1;
}

/* @k10d ui_screen_stub_true @ 0x1049229a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

uint32_t ui_screen_stub_true(uint32_t unused0, uint32_t unused1)
{
  (void)unused0;
  (void)unused1;
  return 1;
}

/* @k10d ui_screen_init_sram_regions @ 0x1049229e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Initializes two SDRAM regions and allocates a heap object, returning success.
 * summary:
 *   Calls wait_flg_obj to zero or initialize the 4-byte region at 0x80048f20. Calls
 *   forward_three_args_to_helper_10459d64 to initialize the region at 0x80048f28 with
 *   parameters 1 and 0x1f. Allocates an object via get_ui_root_object and passes it to
 *   process_two_entry_state_array, likely for construction or registration. Returns 1 to
 *   indicate success.
 * @end */

uint32_t ui_screen_init_sram_regions(void)
{
  void *ui_root;

  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((void *)0x80048f20/*SDRAM*/), 0);
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((void *)0x80048f28/*SDRAM*/), 1, 0x1f);
  ui_root = (void *)get_ui_root_object();
  process_two_entry_state_array(ui_root);
  return 1;
}

/* @k10d ui_screen_bind_singletons @ 0x104922d8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Writes return values of two helper functions into a struct at offsets 0x14 and 0x18.
 * summary:
 *   The function calls ui_event_task_get_instance and stores the result at
 *   self + 0x18. It then calls osd_surface_mgr_get_instance and stores the result at
 *   self + 0x14. It returns 1 unconditionally. The specific roles of the callee
 *   functions and the struct fields are not determinable from the provided pseudocode.
 * @end */

uint32_t ui_screen_bind_singletons(UiScreenBase *self)
{
  int evt_ctx;
  uint32_t *surf_mgr;

  evt_ctx = ui_event_task_get_instance();
  self->event_ctx = (void *)evt_ctx;
  surf_mgr = (uint32_t *)osd_surface_mgr_get_instance();
  self->surface_mgr = (void *)surf_mgr;
  return 1;
}

/* @k10d ui_screen_invalidate_event_ctx @ 0x104922fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

void ui_screen_invalidate_event_ctx(UiScreenBase *self)
{
  int view;

  view = (int)(uintptr_t)self->active_view;
  if (view != 0) {
    (((vtbl_entry *)(*(int *)(view + 0xc)))[6].fn)(((vtbl_entry *)(*(int *)(view + 0xc)))[6].adj + view, 3);
  }
}

/* @k10d ui_post_input @ 0x10492322
 * name: verified (structural evidence: emulator: runs once per companion 'A' button record; each one reaches the screen's event handler)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Posts a key-state record (copied by 0x1052a77a) to the UI task queue as an input
 *   message, if the UI root is active.
 * summary:
 *   VERIFIED: emulator: runs once per companion 'A' button record; each one reaches the
 *   screen's event handler
 * @end */

uint32_t ui_post_input(UiScreenBase *self, uint32_t arg)
{
  void *alloc_rec;
  int rec_addr;
  uint32_t res;

  rec_addr = (((vtbl_entry *)(uintptr_t)(const void *)self->vtable)[2].fn)
                    ((int)(void *)self + (int)((vtbl_entry *)(uintptr_t)(const void *)self->vtable)[2].adj, arg);
  res = 0;
  if (rec_addr != 0) {
    res = get_ui_root_object();
    res = (uint32_t)(allocate_and_init_ui_event(res, arg));
    alloc_rec = heap_alloc((void *)0xc);
    rec_addr = (int)(uintptr_t)alloc_rec;
    if (rec_addr != 0) {
      osd_event_entry_alloc_record((void *)(rec_addr));
      ui_screen_set_record((UiRequestMsg *)(uintptr_t)rec_addr, res);
      ui_screen_set_msg_target((UiRequestMsg *)(uintptr_t)rec_addr, &self->base_1059e458);
    }
    ui_event_task_send_request((UiEventTask *)(uintptr_t)self->event_ctx, rec_addr, 2);
    res = 1;
  }
  return res;
}

/* @k10d ui_request_dispatch @ 0x104923aa
 * name: verified (structural evidence: decomp + emulator: codes from table 0x105b4214; input path reaches the screen's event handler)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   UI task: executes one queued request by code (2 init, 4/8/0x10 screen ops, 0x20/0x40,
 *   0x80/0x100 display on/off); any other message is input and goes to the key translator
 *   and the active screen.
 * summary:
 *   VERIFIED: decomp + emulator: codes from table 0x105b4214; input path reaches the
 *   screen's event handler
 * @end */

uint32_t ui_request_dispatch(UiScreenBase *self, uint32_t arg, UiRequestMsg *msg)
{
  bool matched;
  uint32_t bit;   /* stock: each branch raises the flag bit it tested */
  int ready;
  int *payload_ptr;

  (void)arg;
  matched = ui_screen_test_flag(msg, 2);
  if (matched) {
    ui_dispatch_request_handler(self);
    bit = 0x2;
  }
  else {
    matched = ui_screen_test_flag(msg, 4);
    if (matched) {
      ui_invalidate_active_view(self);
      bit = 0x4;
    }
    else {
      matched = ui_screen_test_flag(msg, 8);
      if (matched) {
        ui_deactivate_request(self);
        bit = 0x8;
      }
      else {
        matched = ui_screen_test_flag(msg, 0x10);
        if (matched) {
          ui_deactivate_screen(self);
          bit = 0x10;
        }
        else {
          matched = ui_screen_test_flag(msg, 0x20);
          if (matched) {
            ui_set_event_ctx_byte(self, 1);
            bit = 0x20;
          }
          else {
            matched = ui_screen_test_flag(msg, 0x40);
            if (matched) {
              ui_set_event_ctx_byte(self, 0);
              bit = 0x40;
            }
            else {
              matched = ui_screen_test_flag(msg, 0x80);
              if (matched) {
                ui_set_display(self, 1);
                bit = 0x80;
              }
              else {
                matched = ui_screen_test_flag(msg, 0x100);
                if (!matched) {
                  ready = (((vtbl_entry *)(uintptr_t)(const void *)self->vtable)[2].fn)
                                    ((int)(void *)self +
                                     (int)((vtbl_entry *)(uintptr_t)(const void *)self->vtable)[2].adj);
                  if (ready != 0) {
                    payload_ptr = (int *)ui_screen_get_msg_ptr(msg);
                    ui_poll_input_dispatch(self, payload_ptr);
                  }
                  goto done_dispatch;
                }
                ui_set_display(self, 0);
                bit = 0x100;
              }
            }
          }
        }
      }
    }
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)0x80048f20/*SDRAM*/), bit);
done_dispatch:
  matched = ui_screen_test_flag(msg, 0x10);
  if (!matched) {
    ui_invalidate_active_view(self);
  }
  return 1;
}

/* @k10d ui_screen_stub_true_noarg @ 0x104924d0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 194_event_queue_manager (address-natural: after ui_request_dispatch 0x104923aa)
 * purpose:
 *   Reached from the candidate only through 46 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */

uint32_t ui_screen_stub_true_noarg(void)

{
  return 1;
}

/* @k10d ui_screen_destroy_event_ctx @ 0x104924d4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Reads the 32-bit value at offset 0x18 of the object in param_1 and passes it to
 *   ui_event_task_destroy_sem.
 * summary:
 *   A one-line wrapper that dereferences param_1 + 0x18 and forwards that value as the sole
 *   argument to ui_event_task_destroy_sem. No other side effects or state changes are visible
 *   in this function. The role of the callee and the meaning of the 0x18 field are not
 *   established by the available information.
 * @end */

void ui_screen_destroy_event_ctx(UiScreenBase *self)

{
  ui_event_task_destroy_sem((UiEventTask *)(uintptr_t)self->event_ctx);
  return;
}

/* @k10d ui_request_sync @ 0x104924e6
 * name: verified (structural evidence: decomp + emulator flag log: set by 0x1049248a in ui_request_dispatch, waited here)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Posts a UI request (code 2/4/8/0x10/0x20/0x40/0x80/0x100) to the UI task queue and
 *   waits on flag 0x80048f20 for that code to complete.
 * summary:
 *   VERIFIED: decomp + emulator flag log: set by 0x1049248a in ui_request_dispatch, waited
 *   here
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ui_request_sync(UiScreenBase *self, int code)

{
  void *pv_alloc_;
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  uint32_t uStack_c;
  
  uVar3 = 0;
  iVar2 = 1;
  iVar1 = 0;
  do {
    if (*(int *)(DAT_105b4214/*ROM*/ + iVar1) == code) {
      uVar3 = *(uint32_t *)(DAT_105b4218/*ROM*/ + iVar1);
    }
    if (*(int *)(DAT_105b421c/*ROM*/ + iVar1) == code) {
      uVar3 = *(uint32_t *)(DAT_105b4220/*ROM*/ + iVar1);
    }
    if (*(int *)(DAT_105b4224/*ROM*/ + iVar1) == code) {
      uVar3 = *(uint32_t *)(DAT_105b4228/*ROM*/ + iVar1);
    }
    if (*(int *)(DAT_105b422c/*ROM*/ + iVar1) == code) {
      uVar3 = *(uint32_t *)(DAT_105b4230/*ROM*/ + iVar1);
    }
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 0x20;
  } while (-1 < iVar2);
  pv_alloc_ = heap_alloc((void *)0xc);
  iVar1 = (uintptr_t)pv_alloc_;
  if (iVar1 != 0) {
    osd_event_entry_alloc_record((uint32_t *)(iVar1));
    ui_screen_set_flags((UiRequestMsg *)(uintptr_t)iVar1,uVar3);
    ui_screen_set_msg_target((UiRequestMsg *)(uintptr_t)iVar1,(char *)self + 8);
  }
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)0x80048f28/*SDRAM*/));
  ui_event_task_set_active_byte((UiEventTask *)(uintptr_t)self->event_ctx);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x80048f20/*SDRAM*/)), (uint)(code));
  if ((code == 2) || (code == 0x10)) {
    uVar3 = 1;
  }
  else {
    uVar3 = 0;
  }
  ui_event_task_send_request((UiEventTask *)(uintptr_t)self->event_ctx,iVar1,uVar3);
  uStack_c = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)0x80048f20/*SDRAM*/), code, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(0x80048f20/*SDRAM*/)), (uint)(code));
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)0x80048f28/*SDRAM*/));
  return;
}

/* @k10d ui_dispatch_request_handler @ 0x104925fe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Executes a UI request by branching on a state field and invoking virtual methods or
 *   helper functions.
 * summary:
 *   The function reads a state pointer from offset 0x10 of the input object. If the state
 *   is null, it calls three helper functions (get_or_init_sram_block_1052b6fc,
 *   osd_tb_select_buffer, transfer_sr_calibration_data/run_sr_state_machine) with
 *   arguments derived from offset 0x14. If the state is non-null, it performs virtual calls
 *   on the state object (slots at 0xac, 0x3c, 0x54), sets a global flag DAT_8001049c, and
 *   calls osd_surface_mgr_invalidate_both and osd_surface_mgr_dispatch. It
 *   always returns 1.
 * @end */

uint32_t ui_dispatch_request_handler(UiScreenBase *self)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  
  iVar1 = *(int *)&self->active_view;
  if (iVar1 == 0) {
    uVar2 = get_or_init_sram_block_1052b6fc();
    uVar3 = osd_tb_select_buffer((OsdTripleBuffer *)(void *)(*(uint32_t *)((char *)self->surface_mgr + 4)));
    transfer_sr_calibration_data((uint32_t *)(uVar2),(uint32_t)(uVar3),(uint32_t)(1));
    uVar2 = get_or_init_sram_block_1052b6fc();
    uVar3 = osd_tb_select_buffer((OsdTripleBuffer *)(void *)(*(uint32_t *)self->surface_mgr));
    transfer_sr_calibration_data((uint32_t *)(uVar2),(uint32_t)(uVar3),(uint32_t)(0));
    uVar2 = get_or_init_sram_block_1052b6fc();
    uVar3 = osd_tb_select_buffer((OsdTripleBuffer *)(void *)(*(uint32_t *)((char *)self->surface_mgr + 4)));
    uVar4 = osd_tb_select_buffer((OsdTripleBuffer *)(void *)(*(uint32_t *)self->surface_mgr));
    run_sr_state_machine((int *)(uVar2),(uint32_t)(uVar3),(uint32_t)(uVar4));
  }
  else {
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[21].fn)(((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[21].adj + iVar1,0);
    if (DAT_8001049c/*SDRAM*/ == '\0') {
      osd_surface_mgr_invalidate_both((OsdSurfaceMgr *)(void *)(*(uint32_t *)&self->surface_mgr));
      DAT_8001049c/*SDRAM*/ = '\x01';
    }
    iVar1 = *(int *)(*(int *)&self->active_view + 0xc);
    (((vtbl_entry*)(iVar1))[7].fn)(*(int *)&self->active_view + (int)((vtbl_entry*)(iVar1))[7].adj);
    iVar1 = *(int *)(*(int *)&self->active_view + 0xc);
    (((vtbl_entry*)(iVar1))[10].fn)(*(int *)&self->active_view + (int)((vtbl_entry*)(iVar1))[10].adj);
    osd_surface_mgr_dispatch((OsdSurfaceMgr *)(void *)(*(uint32_t *)&self->surface_mgr),(int)(1));
  }
  return 1;
}

/* @k10d ui_deactivate_request @ 0x1049270e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on a sub-object and calls a cleanup helper if the object is
 *   active.
 * summary:
 *   Checks if the field at offset 0x10 of the input object is non-zero. If so, it performs
 *   a virtual call on the sub-object at offset 0xc (slot 7) and then calls
 *   ui_invalidate_active_view with the original object. Returns 1
 *   unconditionally. Likely part of a UI request lifecycle management.
 * @end */

uint32_t ui_deactivate_request(UiScreenBase *self)

{
  int iVar1;
  
  iVar1 = *(int *)&self->active_view;
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[7].fn)(((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[7].adj + iVar1);
    ui_invalidate_active_view(self);
  }
  return 1;
}

/* @k10d ui_invalidate_active_view @ 0x1049273c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Checks a nested object pointer and invokes two virtual methods on it if a condition is
 *   met.
 * summary:
 *   Reads a pointer from offset 0x10 of the input parameter. If non-null, it performs a
 *   virtual call on the object at offset 0xc of that nested pointer. If the result is non-
 *   zero, it performs a second virtual call on the nested pointer and calls
 *   osd_surface_mgr_dispatch with the value at offset 0x14 of the input parameter and
 *   0. Returns 1 unconditionally.
 * @end */

uint32_t ui_invalidate_active_view(UiScreenBase *self)

{
  int iVar1;
  
  iVar1 = *(int *)&self->active_view;
  if ((iVar1 != 0) &&
     (iVar1 = (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[9].fn)
                        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[9].adj + iVar1), iVar1 != 0)) {
    iVar1 = *(int *)(*(int *)&self->active_view + 0xc);
    (((vtbl_entry*)(iVar1))[10].fn)(*(int *)&self->active_view + (int)((vtbl_entry*)(iVar1))[10].adj);
    osd_surface_mgr_dispatch((OsdSurfaceMgr *)(void *)(*(uint32_t *)&self->surface_mgr),0);
  }
  return 1;
}

/* @k10d ui_deactivate_screen @ 0x10492790
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Deactivates a UI screen object by calling two helpers and invoking a virtual method on
 *   a sub-object.
 * summary:
 *   The function takes a pointer to a UI screen object. It calls ui_event_task_clear_active_byte
 *   with the value at offset 0x18, then calls ui_wait_copy_status with the object
 *   pointer. It then checks the pointer at offset 0x10; if non-null, it performs a virtual
 *   call on the object at that pointer using the vtable entry at offset 0x5c. The caller is
 *   ui_request_dispatch, suggesting this handles a screen deactivation or close request.
 * @end */

uint32_t ui_deactivate_screen(UiScreenBase *self)

{
  int iVar1;
  
  ui_event_task_clear_active_byte((UiEventTask *)(uintptr_t)self->event_ctx);
  ui_wait_copy_status(self);
  iVar1 = *(int *)&self->active_view;
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[11].fn)(((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[11].adj + iVar1);
  }
  return 1;
}

/* @k10d ui_process_pointer_event @ 0x104927ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Retrieves a pointer from an unknown helper and passes it to a second unknown helper.
 * summary:
 *   The function calls get_or_init_sram_block_1052b6fc to obtain a pointer, then passes
 *   that pointer as an argument to call_three_helpers_on_struct_1052b8d6. It finally
 *   returns the constant 1. The specific roles of the callees are unknown, so the
 *   mechanical behavior is a simple get-and-process sequence.
 * @end */

uint32_t ui_process_pointer_event(UiScreenBase *self)

{
  uint32_t *puVar1;
  
  puVar1 = (uint32_t *)get_or_init_sram_block_1052b6fc();
  call_three_helpers_on_struct_1052b8d6(puVar1);
  return 1;
}

/* @k10d ui_set_event_ctx_byte @ 0x104927e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * @end */

uint32_t ui_set_event_ctx_byte(UiScreenBase *self, uint8_t value)

{
  ui_event_task_set_state_byte((UiEventTask *)(uintptr_t)self->event_ctx, value);
  return 1;
}

/* @k10d ui_set_display @ 0x104927f6
 * name: verified (structural evidence: decomp: display_on_locked / display_off_locked on the global display object (0x1052b6fc))
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   UI request handler for codes 0x80/0x100: display on (param_2 != 0) or off.
 * summary:
 *   VERIFIED: decomp: display_on_locked / display_off_locked on the global display object
 *   (0x1052b6fc)
 * @end */

uint32_t ui_set_display(UiScreenBase *self, int on)

{
  uint32_t *puVar1;
  
  puVar1 = (uint32_t *)get_or_init_sram_block_1052b6fc();
  if (on == 0) {
    display_off_locked(puVar1);
  }
  else {
    display_on_locked(puVar1);
  }
  return 1;
}

/* @k10d ui_poll_input_dispatch @ 0x10492824
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Polls an input source in a loop, dispatches valid events to the UI object, and triggers
 *   a state change on specific event codes.
 * summary:
 *   The function initializes an input context via get_ui_root_object and checks readiness
 *   with build_key_event_queue. It enters a loop that reads input data into a local buffer
 *   using pop_stack_frame_and_swap and copies 8 bytes to a stack structure. It then
 *   performs a virtual call on param_1 (slot 2) and, if successful, checks additional
 *   object fields. If specific event codes (0x1e or 0xe6) are detected, it calls
 *   ui_process_pointer_event. The function returns 1 upon completion.
 * @end */

uint32_t ui_poll_input_dispatch(UiScreenBase *self, int *input_ctx)

{
  int iVar1;
  int iVar2;
  int aiStack_1c [3];
  uint8_t local_10 [8];
  char *event_mgr;
  
  aiStack_1c[0] = get_ui_root_object();
  iVar2 = build_key_event_queue(aiStack_1c[0],input_ctx);
  if (iVar2 != 0) {
    while( true ) {
      pop_stack_frame_and_swap(local_10,aiStack_1c[0]);
      aiStack_1c[2] = *(int *)(local_10 + 4);
      aiStack_1c[1] = *(int *)local_10;
      iVar1 = aiStack_1c[1];
      if ((aiStack_1c[1] == 0xffff) ||
         (iVar2 = (((vtbl_entry*)(*(int *)self))[2].fn)((int)((vtbl_entry*)(*(int *)self))[2].adj + (int)(uintptr_t)self),
         iVar2 == 0)) break;
      iVar2 = *(int *)&self->active_view;
      if (((iVar2 == 0) ||
          (iVar2 = (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[20].fn)
                             (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[20].adj + iVar2,iVar1), iVar2 == 0))
         && ((event_mgr = (char *)self->event_mgr,
             iVar2 = *(int *)(event_mgr + 8),
             (**(code **)(iVar2 + 0x2c))
                       (event_mgr + (int)*(short *)(iVar2 + 0x28),iVar1,aiStack_1c[2]),
             iVar1 == 0x1e || (iVar1 == 0xe6)))) {
        ui_process_pointer_event(self);
      }
    }
  }
  return 1;
}

/* @k10d ui_screen_stub_ret @ 0x104928e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * @end */

uint32_t ui_screen_stub_ret(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d ui_wait_copy_status @ 0x104928e2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Polls a status flag until clear, then loops reading and copying an 8-byte value until a
 *   sentinel is reached.
 * summary:
 *   The function first calls rtos_msg_task_recv_poll with an offset from param_1 in a
 *   loop until it returns 0, calling osd_event_entry_destroy in between. It then enters a
 *   do-while loop that calls get_ui_root_object to get a value, passes it to
 *   pop_stack_frame_and_swap to fill a local buffer, and copies 8 bytes from that buffer to
 *   the stack. The loop continues until local_1c equals 0xffff. The specific subsystem is
 *   not identifiable from the provided callees.
 * @end */

void ui_wait_copy_status(UiScreenBase *self)

{
  int iVar1;
  int local_1c;
  uint8_t local_14 [8];
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar1 = rtos_msg_task_recv_poll((RtosMsgTask *)(*(int *)&self->event_ctx + 4),&uStack_c);
  while (iVar1 != 0) {
    osd_event_entry_destroy((int *)(uStack_c),(uint)(3));
    iVar1 = rtos_msg_task_recv_poll((RtosMsgTask *)(*(int *)&self->event_ctx + 4),&uStack_c);
  }
  do {
    iVar1 = get_ui_root_object();
    pop_stack_frame_and_swap(local_14,iVar1);
    local_1c = *(int *)(local_14 + 0);
  } while (local_1c != 0xffff);
  return;
}

/* @k10d ui_init_event_flag_objects @ 0x10492962
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Constructs two objects at fixed SDRAM addresses and passes two other SDRAM addresses to
 *   an unknown helper.
 * summary:
 *   The function calls cls_105a2af8_new and cls_105a2be0_new with pointers 0x80048f20 and
 *   0x80048f28 respectively, likely initializing object instances in SDRAM. It also calls
 *   prepend_to_singly_linked_list twice with addresses 0x800104a4 and 0x800104b4. The
 *   specific roles of these objects and the helper function are not determinable from the
 *   provided pseudocode and callee list.
 * @end */

void ui_init_event_flag_objects(void)

{
  rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)0x80048f20/*SDRAM*/));
  prepend_to_singly_linked_list((void *)0x800104a4/*SDRAM*/);
  rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)0x80048f28/*SDRAM*/));
  prepend_to_singly_linked_list((void *)0x800104b4/*SDRAM*/);
  return;
}
