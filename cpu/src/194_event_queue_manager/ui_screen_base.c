/* ──────────────────────────────────────────────────────────────────────
 * ui_screen_base.c — UiScreenBase (cls_105b4254) + UiRequestMsg
 * Unit 194 Batch 3: 36 functions consolidated from individual .c files.
 * Sorted by ROM VA. Verbatim headers preserved.
 * ────────────────────────────────────────────────────────────────────── */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_event_mgr.h"
#include "osd_surface_mgr.h"
#include "ui_screen_base.h"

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
  empty_stub_104928e0(0);
  ui_request_sync((int)(uintptr_t)self,8);
  return 1;
}

/* @k10d ui_screen_request_sync_pair_a @ 0x10491f36
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

uint32_t ui_screen_request_sync_pair_a(UiScreenBase *self, int arg)
{
  int code;

  empty_stub_104928e0(0);
  if (arg == 0) {
    code = 0x40;
  }
  else {
    code = 0x20;
  }
  ui_request_sync((int)(uintptr_t)self, code);
  return 1;
}

/* @k10d ui_screen_request_sync_pair_b @ 0x10491f5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * @end */

uint32_t ui_screen_request_sync_pair_b(UiScreenBase *self, int arg)
{
  int code;

  empty_stub_104928e0(0);
  if (arg == 0) {
    code = 0x100;
  }
  else {
    code = 0x80;
  }
  ui_request_sync((int)(uintptr_t)self, code);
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
  empty_stub_104928e0(0);
  ui_request_sync((int)(uintptr_t)self,4);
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
 *   The function first calls empty_stub_104928e0 unconditionally. If param_2 is non-zero,
 *   it calls call_subroutine_on_field_0x18_104924d4 with param_1. Finally, it reads the
 *   4-byte value at offset 0x18 of the object pointed to by param_1 and passes it along
 *   with param_2 to signal_or_wait_on_semaphore. The specific roles of the callees and the
 *   object structure are unknown.
 * @end */

void ui_screen_dispatch_state_update(UiScreenBase *self,uint32_t arg)

{
  empty_stub_104928e0(0);
  if (arg != 0) {
    call_subroutine_on_field_0x18_104924d4((int)(uintptr_t)self);
  }
  signal_or_wait_on_semaphore((uint32_t)(uintptr_t)self->event_ctx,arg);
  return;
}

/* @k10d ui_screen_query_sem_state @ 0x10491fde
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 194_event_queue_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0x18 of the object in param_1 and passes it to
 *   read_byte_at_offset_0x20_10492b76, returning the result.
 * summary:
 *   This is a one-line wrapper that dereferences param_1 + 0x18 and forwards that value as
 *   the sole argument to read_byte_at_offset_0x20_10492b76. The return value of
 *   read_byte_at_offset_0x20_10492b76 is returned directly to the caller. No other side
 *   effects or globals are touched in this function.
 * @end */

uint32_t ui_screen_query_sem_state(UiScreenBase *self)
{
  return read_byte_at_offset_0x20_10492b76((uint32_t)(uintptr_t)self->event_ctx);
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
    cls_105b51ec_new((void *)obj);
    cls_1059e4e0_new((uint32_t *)((char *)obj + 4));
    cls_1059e458_new((cls_1059e458 *)((char *)obj + 8));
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
    reset_vtable_and_free_if_owned_10428142(&self->base_1059e458, 0);
    reset_vtable_and_free_if_flagged_10428264(&self->base_1059e4e0, 0);
    cls_105b51ec_delete((cls_105b51ec *)self, 0);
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
 *   The function takes a context pointer, calls empty_stub_104928e0, then calls
 *   ui_request_sync with the context and code 2. It sets the byte at offset 0x1d of the
 *   context to 1 and returns 1. The role of empty_stub_104928e0 is unknown, and the
 *   specific meaning of the context structure is not determinable from the pseudocode
 *   alone.
 * @end */

uint32_t ui_screen_request_sync_set_active(UiScreenBase *self)

{
  empty_stub_104928e0(0);
  ui_request_sync((int)self,2);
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
 *   The function first calls empty_stub_104928e0, then writes 0 to the byte at self +
 *   0x1d. It subsequently calls call_subroutine_on_field_0x18_104924d4 with the object
 *   pointer and finally invokes ui_request_sync with code 0x10. It returns 1
 *   unconditionally.
 * @end */

uint32_t ui_screen_reset_active_sync(UiScreenBase *self)

{
  empty_stub_104928e0(0);
  self->active_byte = 0;
  call_subroutine_on_field_0x18_104924d4((int)self);
  ui_request_sync((int)self,0x10);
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

  wait_flg_obj((void *)0x80048f20/*SDRAM*/, 0);
  forward_three_args_to_helper_10459d64((void *)0x80048f28/*SDRAM*/, 1, 0x1f);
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
 *   The function calls get_or_create_singleton_object_10492ade and stores the result at
 *   self + 0x18. It then calls osd_surface_mgr_get_instance and stores the result at
 *   self + 0x14. It returns 1 unconditionally. The specific roles of the callee
 *   functions and the struct fields are not determinable from the provided pseudocode.
 * @end */

uint32_t ui_screen_bind_singletons(UiScreenBase *self)
{
  int evt_ctx;
  uint32_t *surf_mgr;

  evt_ctx = get_or_create_singleton_object_10492ade();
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
    read_ui_state_field((uintptr_t)self->event_ctx, rec_addr, 2);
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
    dispatch_ui_request_handler(self);
    bit = 0x2;
  }
  else {
    matched = ui_screen_test_flag(msg, 4);
    if (matched) {
      invoke_virtual_method_on_nested_object_1049273c(self);
      bit = 0x4;
    }
    else {
      matched = ui_screen_test_flag(msg, 8);
      if (matched) {
        deactivate_ui_request_object(self);
        bit = 0x8;
      }
      else {
        matched = ui_screen_test_flag(msg, 0x10);
        if (matched) {
          deactivate_ui_screen(self);
          bit = 0x10;
        }
        else {
          matched = ui_screen_test_flag(msg, 0x20);
          if (matched) {
            set_field_at_offset_0x18(self, 1);
            bit = 0x20;
          }
          else {
            matched = ui_screen_test_flag(msg, 0x40);
            if (matched) {
              set_field_at_offset_0x18(self, 0);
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
                    poll_input_and_dispatch_event((int *)self, payload_ptr);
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
  set_flg_obj((uint32_t *)0x80048f20/*SDRAM*/, bit);
done_dispatch:
  matched = ui_screen_test_flag(msg, 0x10);
  if (!matched) {
    invoke_virtual_method_on_nested_object_1049273c(self);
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
