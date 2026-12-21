#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "script_file_loader.h"
#include "script_key_monitor.h"
#include "script_runner_task.h"

/* @k10d cls_105b8354_new @ 0x104b47e4
 * name: verified (structural evidence: heap_alloc(0x78) when NULL; stores vtable 0x105b8354; returns param_1)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b8354 (vtable 0x105b8354, 0x78 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x78) when NULL; stores vtable 0x105b8354; returns param_1
 * @end */
/* WARNING: Struct "cls_105b8354": ignoring overlapping field "field_0x8" */
/* WARNING: Struct "cls_1059e128": ignoring overlapping field "field_0x8" */

ScriptRunnerTask *script_runner_task_new(ScriptRunnerTask *self)
{
  if ((self != (ScriptRunnerTask *)0x0) ||
     (self = (ScriptRunnerTask *)heap_alloc((void *)0x78), self != (ScriptRunnerTask *)0x0)) {
    cls_1059e128_new((cls_1059e128 *)self);
    cls_105a2a8c_new(&self->timer_obj);
    cls_105a2ab0_new(&self->msg_box);
    self->vtable_00 = (uintptr_t)(&DAT_105b8354/*ROM*/);
    self->vtable_04 = (uint32_t)(&DAT_105b841c/*ROM*/);
    self->vtable_18 = (uintptr_t)(&DAT_105b843c/*ROM*/);
    self->task.field_0x10 = (uintptr_t)(&DAT_105b846c/*ROM*/);
    self->vtable_30 = (uint32_t)(&DAT_105b8484/*ROM*/);
    self->vtable_34 = (uintptr_t)(&DAT_105b84a4/*ROM*/);
    self->timer_obj.field_0x4 = (uintptr_t)(&DAT_105b84e4/*ROM*/);
    self->msg_box.field_0x8 = (uintptr_t)(&DAT_105b84fc/*ROM*/);
    self->pending_mode = 0;
    self->engine = (void *)0x0;
    self->parser = (void *)0x0;
    self->loader = (void *)0x0;
    cls_105a2af8_new(&self->evt_flag);
    self->script_buf = (void *)0x0;
    self->work_buf_a = (void *)0x0;
    self->work_buf_b = (void *)0x0;
  }
  return self;
}

/* @k10d cls_105b8354_delete @ 0x104b48a0
 * name: verified (structural evidence: stores vtable 0x105b8354 to *this; heap_free(this) under (param_2 & 1))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b8354 (vtable 0x105b8354): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b8354 to *this; heap_free(this) under (param_2 & 1)
 * @end */
/* WARNING: Struct "cls_105b8354": ignoring overlapping field "field_0x8" */
/* WARNING: Struct "cls_1059e128": ignoring overlapping field "field_0x8" */

void script_runner_task_delete(ScriptRunnerTask *self, uint param_2)
{
  if (self != (ScriptRunnerTask *)0x0) {
    self->vtable_00 = (uintptr_t)(&DAT_105b8354/*ROM*/);
    self->vtable_04 = (uint32_t)(&DAT_105b841c/*ROM*/);
    self->vtable_18 = (uintptr_t)(&DAT_105b843c/*ROM*/);
    self->task.field_0x10 = (uintptr_t)(&DAT_105b846c/*ROM*/);
    self->vtable_30 = (uint32_t)(&DAT_105b8484/*ROM*/);
    self->vtable_34 = (uintptr_t)(&DAT_105b84a4/*ROM*/);
    self->timer_obj.field_0x4 = (uintptr_t)(&DAT_105b84e4/*ROM*/);
    self->msg_box.field_0x8 = (uintptr_t)(&DAT_105b84fc/*ROM*/);
    cls_105a2af8_delete((uint32_t *)&self->evt_flag, 2);
    cls_105a2ab0_delete((uint32_t *)&self->msg_box, 0);
    cls_105a2a8c_delete((uint32_t *)&self->timer_obj, 0);
    cls_1059e128_delete((cls_1059e128 *)self, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d init_object_with_three_pointers @ 0x104b4946
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting up internal pointers and calling helper functions to
 *   populate fields.
 * summary:
 *   The function calls alloc_pool_and_init_task to initialize a sub-structure at offset
 *   0x1c, then calls wait_flg_obj to zero out a field at offset 0x64. It retrieves three
 *   values from get_or_init_sram_buffer_104b7278, get_or_init_ram_buffer_104b590a, and
 *   get_or_init_sram_buffer_104b55a6, storing them at offsets 0x58, 0x5c, and 0x60
 *   respectively. Finally, it calls create_kernel_object and create_message_box_104594ea to
 *   complete the initialization, returning 1 on success.
 * @end */
/* WARNING: Struct "cls_105b8354": ignoring overlapping field "field_0x8" */

uint32_t script_runner_task_init(ScriptRunnerTask *self)
{
  uint32_t uVar1;
  int iVar2;

  alloc_pool_and_init_task(&self->task, 0xf, 0x1000, 4);
  wait_flg_obj((uint32_t *)&self->evt_flag, 0);
  uVar1 = script_key_monitor_get_instance();
  self->engine = (void *)(uintptr_t)uVar1;
  uVar1 = get_or_init_ram_buffer_104b590a();
  self->parser = (void *)(uintptr_t)uVar1;
  uVar1 = script_file_loader_get_instance();
  self->loader = (void *)(uintptr_t)uVar1;
  create_kernel_object((uint32_t *)&self->timer_obj);
  iVar2 = FUN_104b687e((int)(uintptr_t)self->parser);
  create_message_box_104594ea((uint32_t *)&self->msg_box, iVar2);
  return 1;
}

/* @k10d return_1_stub_104b49c2 @ 0x104b49c2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 215_settings_context_manager (address-natural: after init_object_with_three_pointers 0x104b4946)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t script_runner_task_stub_one_a(void)

{
  return 1;
}

/* @k10d empty_stub_104b49c6 @ 0x104b49c6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 215_settings_context_manager (address-natural: after return_1_stub_104b49c2 0x104b49c2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ScriptRunnerTask *script_runner_task_noop_a(ScriptRunnerTask *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return self;
}

/* @k10d call_function_with_offset_0x5c @ 0x104b49c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105b8354": ignoring overlapping field "field_0x8" */

void script_runner_task_reset_parser(ScriptRunnerTask *self)
{
  FUN_104b5c0c((int)(uintptr_t)self->parser);
  return;
}

/* @k10d set_flag_at_offset_100_104b49da @ 0x104b49da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105b8354": ignoring overlapping field "field_0x8" */

void script_runner_task_signal_step(ScriptRunnerTask *self)
{
  set_flg_obj((uint32_t *)&self->evt_flag, 0x2);
  return;
}

/* @k10d return_1_stub_104b49f0 @ 0x104b49f0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 215_settings_context_manager (address-natural: after set_flag_at_offset_100_104b49da 0x104b49da)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t script_runner_task_stub_one_b(void)

{
  return 1;
}

/* @k10d return_1_stub_104b49f4 @ 0x104b49f4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 215_settings_context_manager (address-natural: after set_flag_at_offset_100_104b49da 0x104b49da)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t script_runner_task_stub_one_c(void)

{
  return 1;
}

/* @k10d call_function_with_offset_0x58 @ 0x104b49f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 216_settings_validation (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105b8354": ignoring overlapping field "field_0x8" */

void script_runner_task_tick_engine(ScriptRunnerTask *self)
{
  script_key_monitor_is_active((int)(uintptr_t)self->engine);
  return;
}

/* @k10d store_value_and_set_flag_104b4a0a @ 0x104b4a0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 216_settings_validation (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105b8354": ignoring overlapping field "field_0x8" */

uint32_t script_runner_task_post_mode(ScriptRunnerTask *self, uint32_t mode)
{
  self->pending_mode = mode;
  set_flg_obj((uint32_t *)&self->evt_flag, 0x4);
  return 1;
}

/* @k10d return_0_stub_104b4a26 @ 0x104b4a26
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 216_settings_validation (address-natural: after store_value_and_set_flag_104b4a0a 0x104b4a0a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t script_runner_task_stub_zero(void)

{
  return 0;
}

/* @k10d call_subroutine_with_offset_0x60 @ 0x104b4a2a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 216_settings_validation (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x60 of the input structure and passes it to a helper
 *   function.
 * summary:
 *   The function extracts a 32-bit value from the memory location at param_1 + 0x60. It
 *   then calls call_helper_with_two_args_104b55d8 with this extracted value as its
 *   argument. The return value of call_helper_with_two_args_104b55d8 is returned directly
 *   by this function. The specific role of the data at offset 0x60 and the helper function
 *   is unknown.
 * @end */
uint32_t script_runner_task_has_script(ScriptRunnerTask *self)
{
  uint32_t uVar1;

  uVar1 = script_file_loader_has_script((int *)self->loader);
  return uVar1;
}

/* @k10d empty_stub_104b4a3c @ 0x104b4a3c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 216_settings_validation (address-natural: after call_subroutine_with_offset_0x60 0x104b4a2a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ScriptRunnerTask *script_runner_task_noop_b(ScriptRunnerTask *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return self;
}

/* @k10d call_helper_with_field_0x58 @ 0x104b4a3e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 216_settings_validation (unit names are model-proposed)
 * purpose:
 *   Reads the 32-bit value at offset 0x58 of the object in param_1 and passes it to a
 *   single callee.
 * summary:
 *   The function dereferences param_1 + 0x58 and forwards that value as the sole argument
 *   to clear_byte_at_offset_0x40. No other operations, loops, or side effects are visible.
 *   The role of the callee and the meaning of the 0x58 field are unknown.
 * @end */
/* WARNING: Struct "cls_105b8354": ignoring overlapping field "field_0x8" */

void script_runner_task_clear_engine_flag(ScriptRunnerTask *self)
{
  script_key_monitor_disarm((uint32_t)(uintptr_t)self->engine);
  return;
}

/* @k10d empty_stub_104b4a50 @ 0x104b4a50
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 216_settings_validation (address-natural: after call_helper_with_field_0x58 0x104b4a3e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ScriptRunnerTask *script_runner_task_noop_c(ScriptRunnerTask *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return self;
}

/* @k10d poll_state_machine_until_done @ 0x104b4a52
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 216_settings_validation (unit names are model-proposed)
 * purpose:
 *   Polls a state field in a struct, dispatching to handlers until a completion flag is
 *   set.
 * summary:
 *   The function initializes a local counter and calls an initialization routine on the
 *   object. It then enters a loop that reads a state value from offset 0x64 of the object
 *   using a helper function. Based on the bits of this state value, it calls either
 *   dispatch_event_by_type_104b4d1c or call_helper_with_two_offsets_104b50d2. The loop
 *   continues until the state value has bit 0 set or the handler returns 0. Finally, it
 *   calls a cleanup or reset function on the object.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Struct "cls_105b8354": ignoring overlapping field "field_0x8" */

void script_runner_task_run(ScriptRunnerTask *self)
{
  uint *puVar1;
  void *pvVar2;
  uint uVar3;
  uint uStack_c;

  uVar3 = 1;
  script_runner_task_prepare(self, self->field_08);
  uStack_c = 0;
  do {
    puVar1 = &uStack_c;
    pvVar2 = (void *)((uintptr_t)(_DAT_105a2af0/*ROM*/));
    eventflag_wai_flg((uint32_t *)&self->evt_flag, 7, &uStack_c, (int)_DAT_105a2af0/*ROM*/);
    eventflag_clr_flg((uint32_t *)&self->evt_flag, uStack_c);
    if ((uStack_c & 1) != 0) break;
    if ((uStack_c & 2) == 0) {
      if ((uStack_c & 4) != 0) {
        uVar3 = script_runner_task_handle_mode(self);
      }
    }
    else {
      uVar3 = script_runner_task_dispatch_opcode(self, (uint32_t)0, (uint32_t)(uintptr_t)puVar1, pvVar2);
    }
  } while (uVar3 != 0);
  script_runner_task_cleanup(self, (uint32_t)0);
  return;
}

/* @k10d set_flag_at_offset_100_104b4ac8 @ 0x104b4ac8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 216_settings_validation (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105b8354": ignoring overlapping field "field_0x8" */

void script_runner_task_signal_stop(ScriptRunnerTask *self)
{
  set_flg_obj((uint32_t *)&self->evt_flag, 0x1);
  return;
}

/* @k10d empty_stub_104b4ade @ 0x104b4ade
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 216_settings_validation (address-natural: after set_flag_at_offset_100_104b4ac8 0x104b4ac8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
ScriptRunnerTask *script_runner_task_noop_d(ScriptRunnerTask *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return self;
}

/* @k10d call_two_helpers_on_struct_104b4ae0 @ 0x104b4ae0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 216_settings_validation (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions using fields at offsets 0x5c and 0x40 of the object in
 *   param_1.
 * summary:
 *   The function dereferences param_1+0x5c and passes it to clear_struct_field_at_0x6c,
 *   then passes the pointer param_1+0x40 along with param_2 to check_heap_alloc_success. It
 *   performs no other operations or state modifications. The specific roles of the callees
 *   and the object structure are not provided.
 * @end */
void script_runner_task_start_timer(ScriptRunnerTask *self, int param_2)
{
  clear_struct_field_at_0x6c((uint32_t)(uintptr_t)self->parser);
  check_heap_alloc_success((int *)&self->timer_obj, param_2);
  return;
}

/* @k10d call_helper_with_offset_arg_104b4b08 @ 0x104b4b08
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 216_settings_validation (unit names are model-proposed)
 * purpose:
 *   Passes param_1 plus 0x40 to a single callee and returns.
 * summary:
 *   One-line wrapper that forwards its argument (offset by 0x40) to
 *   check_kernel_object_id_valid. No other operations, no globals touched. The callee's
 *   role is unknown, so no subsystem can be inferred.
 * @end */
void script_runner_task_stop_timer(ScriptRunnerTask *self)
{
  check_kernel_object_id_valid((int *)&self->timer_obj);
  return;
}

/* @k10d forward_call_with_offset_0x48 @ 0x104b4b1c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 216_settings_validation (unit names are model-proposed)
 * purpose:
 *   Calls manage_kernel_object_handle with param_1+0x48 and param_2, returning its result.
 * summary:
 *   This function is a thin wrapper that passes a pointer offset by 0x48 from param_1 along
 *   with param_2 to manage_kernel_object_handle. It returns the boolean result of that
 *   callee directly. No other operations or side effects are visible in the pseudocode.
 * @end */
bool script_runner_task_start_msg_box(ScriptRunnerTask *self, int param_2)
{
  bool bVar1;

  bVar1 = manage_kernel_object_handle((int *)&self->msg_box, param_2);
  return bVar1;
}

/* @k10d call_function_on_offset_field_104b4b30 @ 0x104b4b30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 216_settings_validation (unit names are model-proposed)
 * @end */
void script_runner_task_stop_msg_box(ScriptRunnerTask *self)
{
  FUN_10459608((int *)&self->msg_box);
  return;
}

/* @k10d init_object_with_heap_blocks_104b4b44 @ 0x104b4b44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 216_settings_validation (unit names are model-proposed)
 * @end */
void script_runner_task_prepare(ScriptRunnerTask *self, uint32_t param_x1)
{
  uint32_t uVar1;
  void *pvVar2;
  int iVar3;

  script_key_monitor_disarm((uint32_t)(uintptr_t)self->engine);
  script_runner_task_load_script(self);
  uVar1 = FUN_104b687e((int)(uintptr_t)self->parser);
  script_runner_task_start_msg_box(self, uVar1);
  pvVar2 = (void *)get_system_heap();
  uVar1 = mempool_get_block(pvVar2, (void *)0x96000, 0);
  self->work_buf_a = (void *)(uintptr_t)uVar1;
  pvVar2 = (void *)get_system_heap();
  iVar3 = mempool_get_block(pvVar2, (void *)0x96000, 0);
  self->work_buf_b = (void *)(uintptr_t)iVar3;
  if ((self->work_buf_a == (void *)0x0) || (iVar3 == 0)) {
    call_helper_with_0x50000((uint32_t)(uintptr_t)self, 0);
  }
  else {
    call_two_helpers_on_field_104b59c8((uint32_t)(uintptr_t)self->parser, (uint32_t)(uintptr_t)self->work_buf_a, (uint32_t)iVar3);
  }
  init_shutter_trigger_state((uint32_t *)self->parser);
  return;
}

/* @k10d release_object_resources_104b4bdc @ 0x104b4bdc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 216_settings_validation (unit names are model-proposed)
 * @end */
void script_runner_task_cleanup(ScriptRunnerTask *self, uint32_t param_x1)
{
  void *pvVar1;

  call_three_init_helpers_104b6972((uint32_t *)self->parser);
  script_runner_task_stop_msg_box(self);
  script_key_monitor_disarm((uint32_t)(uintptr_t)self->engine);
  call_helper_with_second_field_104b59ec((uint32_t)(uintptr_t)self->parser);
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1, self->work_buf_a);
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1, self->work_buf_b);
  self->work_buf_a = (void *)0x0;
  self->work_buf_b = (void *)0x0;
  if (self->script_buf != (void *)0x0) {
    heap_free_2(self->script_buf);
    self->script_buf = (void *)0x0;
  }
  call_helper_with_0x50000((uint32_t)(uintptr_t)self, 0);
  return;
}

/* @k10d read_and_store_buffer_data @ 0x104b4c62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 216_settings_validation (unit names are model-proposed)
 * @end */
uint32_t script_runner_task_load_script(ScriptRunnerTask *self)
{
  int iVar1;
  uint32_t uVar2;
  uint uStack_c;

  uStack_c = 0;
  FUN_104b5942((int)(uintptr_t)self->parser);
  iVar1 = script_file_loader_get_script_size((int *)self->loader, (uint32_t *)(&uStack_c));
  if (uStack_c < 0x4e21) {
    if (iVar1 != 0) {
      uVar2 = heap_alloc_2(uStack_c + 1);
      self->script_buf = (void *)(uintptr_t)uVar2;
      uVar2 = script_file_loader_read_script((int *)self->loader, (int)(uVar2), (int)(uStack_c));
      FUN_104b5c4e((uint32_t)(uintptr_t)self->parser, (uint32_t)(uintptr_t)self->script_buf, uStack_c);
      parse_colon_delimited_fields((uint32_t)(uintptr_t)self->parser);
      FUN_104b5d02((int)(uintptr_t)self->parser);
      FUN_104b5fe6((int)(uintptr_t)self->parser, (uint32_t)(0));
      return uVar2;
    }
  }
  else {
    call_helper_with_value_0x91((uint32_t)(uintptr_t)self->parser);
  }
  call_helper_with_0x50000((uint32_t)(uintptr_t)self, 0);
  return 0;
}

/* @k10d dispatch_event_by_type_104b4d1c @ 0x104b4d1c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 216_settings_validation (unit names are model-proposed)
 * purpose:
 *   Reads an event type from a struct and dispatches to one of 25 handler functions based
 *   on that type.
 * summary:
 *   Calls parse_and_store_error_code with a field at offset 0x5c of param_1, a stack
 *   buffer, and a pointer to a local int (iStack_c). If parse_and_store_error_code returns
 *   0, switches on the value stored in iStack_c (0-0x18) and calls the corresponding
 *   handler function, passing param_1 and optionally the stack buffer. The handlers are a
 *   contiguous block of functions (0x104b4e22-0x104b50c8) suggesting a unified
 *   event/message dispatch mechanism.
 * @end */
uint script_runner_task_dispatch_opcode(ScriptRunnerTask *self, uint32_t param_2, uint32_t param_3, void *param_4)
{
  int iVar1;
  uint uVar2;
  bool bVar3;
  int *piVar4;
  /* stock frame offsets 0x5c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_5c[80];
    int iStack_c;
  } frame_;
  frame_.iStack_c = 0;
  piVar4 = &frame_.iStack_c;
  iVar1 = parse_and_store_error_code((int)(uintptr_t)self->parser, frame_.auStack_5c, piVar4);
  if (iVar1 == 0) {
    switch(frame_.iStack_c) {
    case 0:
      uVar2 = script_runner_task_op_end_0(self);
      break;
    case 1:
      uVar2 = script_runner_task_op_end_1(self);
      break;
    case 2:
      uVar2 = script_runner_task_op_status_sync(self);
      break;
    case 3:
      uVar2 = script_runner_task_op_counter(self, frame_.auStack_5c);
      break;
    case 4:
      bVar3 = script_runner_task_op_match_verb(self, frame_.auStack_5c);
      uVar2 = (uint)bVar3;
      break;
    case 5:
      uVar2 = script_runner_task_op_cond_call(self, frame_.auStack_5c);
      break;
    case 6:
      uVar2 = script_runner_task_op_clear_state(self);
      break;
    case 7:
      uVar2 = script_runner_task_op_step_range(self, frame_.auStack_5c);
      break;
    case 8:
      uVar2 = script_runner_task_op_parse_path(self, frame_.auStack_5c, piVar4, param_4);
      break;
    case 9:
      uVar2 = script_runner_task_op_set_byte_20(self, frame_.auStack_5c);
      break;
    case 10:
      uVar2 = script_runner_task_op_set_field_24(self, (uint)(uintptr_t)frame_.auStack_5c);
      break;
    case 0xb:
      uVar2 = script_runner_task_op_repeat_shutter(self, (char *)frame_.auStack_5c);
      break;
    case 0xc:
      uVar2 = script_runner_task_op_compound_assign(self, (char *)frame_.auStack_5c);
      break;
    case 0xd:
      uVar2 = script_runner_task_op_push_and_match(self, frame_.auStack_5c);
      break;
    case 0xe:
      uVar2 = script_runner_task_op_cond_eval(self, (uint)(uintptr_t)frame_.auStack_5c);
      break;
    case 0xf:
      uVar2 = script_runner_task_op_pop_line(self);
      break;
    case 0x10:
      uVar2 = script_runner_task_op_check_store(self, frame_.auStack_5c);
      break;
    case 0x11:
      uVar2 = script_runner_task_op_if_cmd(self, (char *)frame_.auStack_5c);
      break;
    case 0x12:
      uVar2 = script_runner_task_op_two_stage(self, frame_.auStack_5c);
      break;
    case 0x13:
      uVar2 = script_runner_task_op_clamp_50(self, (uint)(uintptr_t)frame_.auStack_5c);
      break;
    case 0x14:
      uVar2 = script_runner_task_op_clamp_5000(self, (uint)(uintptr_t)frame_.auStack_5c);
      break;
    case 0x15:
      uVar2 = script_runner_task_op_open_autorun(self, frame_.auStack_5c, __frv_reg_unset(6), __frv_reg_unset(7));
      break;
    case 0x16:
      uVar2 = script_runner_task_op_query_trigger(self, frame_.auStack_5c);
      break;
    case 0x17:
      uVar2 = script_runner_task_op_wait_timer(self, frame_.auStack_5c, __frv_reg_unset(6), (void *)__frv_reg_unset(7));
      break;
    case 0x18:
      uVar2 = script_runner_task_op_stop_timer(self);
      break;
    default:
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d return_r4_passthrough_104b4e1a @ 0x104b4e1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
ScriptRunnerTask *script_runner_task_noop_e(ScriptRunnerTask *self)
{
  return self;
}

/* @k10d return_zero_stub_104b4e22 @ 0x104b4e22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
uint32_t script_runner_task_op_end_0(ScriptRunnerTask *self)
{
  (void)self;
  return 0;
}

/* @k10d return_zero_stub_104b4e26 @ 0x104b4e26
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
uint32_t script_runner_task_op_end_1(ScriptRunnerTask *self)
{
  (void)self;
  return 0;
}

/* @k10d dispatch_command_and_set_status @ 0x104b4e2a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Reads two values from a struct, calls a dispatch function, then sets a status based on
 *   a check.
 * summary:
 *   The function extracts pointers from offsets 0x58 and 0x5c of the input structure. It
 *   calls read_byte_at_offset_0x42 and read_offset_0x44 on the 0x58 pointer, then passes
 *   the 0x5c pointer and the results to toggle_state_flag_with_callback. After calling
 *   clear_two_struct_fields_104b73a4, it checks the result of
 *   read_byte_at_offset_0x18_104b5ff2 on the 0x5c pointer. Depending on whether this check
 *   is zero, it calls either clear_byte_at_offset_0x40 or set_two_flag_bytes on the 0x58
 *   pointer. The function always returns 1.
 * @end */
uint32_t script_runner_task_op_status_sync(ScriptRunnerTask *self)
{
  uint32_t uVar1;
  uint32_t uVar2;
  int iVar3;
  uint32_t uVar4;

  uVar4 = (uint32_t)(uintptr_t)self->parser;
  uVar1 = script_key_monitor_is_matched((uint32_t)(uintptr_t)self->engine);
  uVar2 = script_key_monitor_get_key_code((uint32_t)(uintptr_t)self->engine);
  toggle_state_flag_with_callback(uVar4, uVar1, uVar2);
  script_key_monitor_clear_match((uint32_t)(uintptr_t)self->engine);
  iVar3 = read_byte_at_offset_0x18_104b5ff2((uint32_t)(uintptr_t)self->parser);
  if (iVar3 == 0) {
    script_key_monitor_disarm((int)(uintptr_t)self->engine);
  }
  else {
    script_key_monitor_arm((int)(uintptr_t)self->engine);
  }
  return 1;
}

/* @k10d call_subroutine_with_offset_field_104b4e98 @ 0x104b4e98
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes the value at offset 0x5c of param_1 and param_2 to a callee, then returns 1.
 * summary:
 *   The function dereferences param_1 at offset 0x5c and passes that value along with
 *   param_2 to decrement_or_init_counter. It unconditionally returns 1 after the call. The
 *   specific role of the callee and the data structure is not determinable from the
 *   provided information.
 * @end */
uint32_t script_runner_task_op_counter(ScriptRunnerTask *self, void *param_2)
{
  decrement_or_init_counter((int)(uintptr_t)self->parser, param_2);
  return 1;
}

/* @k10d forward_field_5c_to_helper_104b4eac @ 0x104b4eac
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0x5c of the object in param_1 and passes it with
 *   param_2 to match_verb_in_table, returning the result.
 * summary:
 *   A thin wrapper that extracts a single int field (offset 0x5c) from the structure
 *   pointed to by param_1 and forwards it, along with param_2, to the callee
 *   match_verb_in_table. The boolean return value of the callee is passed through
 *   unchanged. No other side effects or globals are touched.
 * @end */
bool script_runner_task_op_match_verb(ScriptRunnerTask *self, void *param_2)
{
  bool bVar1;

  bVar1 = match_verb_in_table((int)(uintptr_t)self->parser, (int)(uintptr_t)param_2);
  return bVar1;
}

/* @k10d forward_param_to_callee_104b4ebe @ 0x104b4ebe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Reads a 4-byte value from offset 0x5c of param_1 and passes it with param_2 to
 *   check_condition_then_call_helper.
 * summary:
 *   This is a thin wrapper that extracts a field at offset 0x5c from the object pointed to
 *   by param_1 and forwards it as the first argument to check_condition_then_call_helper,
 *   along with param_2. No other operations or side effects are visible in the pseudocode.
 *   The caller is dispatch_event_by_type_104b4d1c.
 * @end */
uint script_runner_task_op_cond_call(ScriptRunnerTask *self, void *param_2)
{
  return check_condition_then_call_helper((int)(uintptr_t)self->parser, (int)(uintptr_t)param_2);
}

/* @k10d call_subroutine_on_offset_0x5c @ 0x104b4ed0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x5c to clear_field_and_call_helper and returns 1.
 * summary:
 *   The function dereferences the 4-byte value at offset 0x5c of the object pointed to by
 *   param_1 and passes it as the sole argument to clear_field_and_call_helper. It then
 *   returns the constant 1. The specific role of clear_field_and_call_helper and the object
 *   structure are unknown.
 * @end */
uint32_t script_runner_task_op_clear_state(ScriptRunnerTask *self)
{
  clear_field_and_call_helper((uint32_t)(uintptr_t)self->parser);
  return 1;
}

/* @k10d call_subroutine_with_offset_5c_104b4ee4 @ 0x104b4ee4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
uint32_t script_runner_task_op_step_range(ScriptRunnerTask *self, void *param_2)
{
  iterate_three_step_range((int)(uintptr_t)self->parser, param_2, (void *)__frv_reg_unset(6), (void *)__frv_reg_unset(7));
  return 1;
}

/* @k10d call_two_helpers_on_struct_field @ 0x104b4ef8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x5c of param_1 and passes it to two helper functions with
 *   param_2 and param_4.
 * summary:
 *   The function dereferences param_1 at offset 0x5c to obtain a pointer. It calls
 *   parse_quoted_path_segment with that pointer, param_2, a local stack buffer, and
 *   param_4. It then calls increment_and_call_with_struct_fields with the same pointer and
 *   the stack buffer. Finally, it returns 1. The specific roles of the callees and the
 *   struct at param_1 are unknown.
 * @end */
uint32_t script_runner_task_op_parse_path(ScriptRunnerTask *self, void *param_2, void *param_3, void *param_4)
{
  uint8_t auStack_58[80];

  parse_quoted_path_segment(self->parser, (int)(uintptr_t)param_2, auStack_58, param_4);
  increment_and_call_with_struct_fields((int)(uintptr_t)self->parser, auStack_58);
  return 1;
}

/* @k10d call_subroutine_with_offset_5c_104b4f2c @ 0x104b4f2c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes the value at offset 0x5c of param_1 and param_2 to a callee, then returns 1.
 * summary:
 *   The function reads an integer from param_1 + 0x5c and passes it along with param_2 to
 *   store_byte_at_offset_0x20. It unconditionally returns 1. The specific role of the data
 *   at offset 0x5c and the callee's behavior are unknown.
 * @end */
uint32_t script_runner_task_op_set_byte_20(ScriptRunnerTask *self, void *param_2)
{
  store_byte_at_offset_0x20((int)(uintptr_t)self->parser, param_2, __frv_reg_unset(6), (void *)(__frv_reg_unset(7)));
  return 1;
}

/* @k10d call_subroutine_with_offset_5c_104b4f40 @ 0x104b4f40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x5c to store_result_at_offset_0x24 and returns 1.
 * summary:
 *   The function reads an integer from offset 0x5c of the object pointed to by param_1 and
 *   passes it as the first argument to store_result_at_offset_0x24, along with the value in
 *   r5. It unconditionally returns 1. The specific role of store_result_at_offset_0x24 is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */
uint32_t script_runner_task_op_set_field_24(ScriptRunnerTask *self, uint32_t r5_in)
{
  store_result_at_offset_0x24((int)(uintptr_t)self->parser, (void *)(uintptr_t)r5_in, __frv_reg_unset(6), (void *)(__frv_reg_unset(7)));
  return 1;
}

/* @k10d call_helper_with_offset_5c_104b4f54 @ 0x104b4f54
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at param_1+0x5c to execute_repeat_shutter_script.
 * summary:
 *   This function is a thin wrapper that reads a 32-bit value from offset 0x5c of the
 *   object pointed to by param_1 and passes it as the first argument to
 *   execute_repeat_shutter_script. It also passes the value in register r5 (in_r5) as the
 *   second argument. The specific role of the data at offset 0x5c and the behavior of
 *   execute_repeat_shutter_script are unknown, so the camera subsystem cannot be
 *   determined.
 * @end */
uint script_runner_task_op_repeat_shutter(ScriptRunnerTask *self, char *r5_in)
{
  return (uint)execute_repeat_shutter_script((uint32_t *)self->parser, r5_in, __frv_reg_unset(6), (void *)(__frv_reg_unset(7)));
}

/* @k10d call_subroutine_with_offset_5c_104b4f66 @ 0x104b4f66
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x5c to apply_compound_assignment and returns 1.
 * summary:
 *   The function dereferences param_1 at offset 0x5c and passes that pointer as the first
 *   argument to apply_compound_assignment. It also passes the value in register r5 as the
 *   second argument. It unconditionally returns 1. The specific role of the data at offset
 *   0x5c and the behavior of apply_compound_assignment are unknown.
 * @end */
uint32_t script_runner_task_op_compound_assign(ScriptRunnerTask *self, char *r5_in)
{
  apply_compound_assignment((uint32_t *)self->parser, r5_in, __frv_reg_unset(6), (void *)(__frv_reg_unset(7)));
  return 1;
}

/* @k10d check_and_process_field_5c @ 0x104b4f7a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Checks a value at offset 0x5c of param_1 and conditionally calls a handler with
 *   param_2.
 * summary:
 *   Reads the 4-byte value at param_1 + 0x5c and passes it to push_entry_to_ring_buffer. If
 *   the result is non-zero, it calls match_verb_in_table with the same field value and
 *   param_2, returning the boolean result. If the first check returns zero, it returns 0.
 *   The specific role of the field at 0x5c and the callees is not determinable from the
 *   provided information.
 * @end */
uint script_runner_task_op_push_and_match(ScriptRunnerTask *self, void *param_2)
{
  int iVar1;
  bool bVar3;
  uint uVar2;

  iVar1 = push_entry_to_ring_buffer((uint32_t)(uintptr_t)self->parser);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    bVar3 = match_verb_in_table((int)(uintptr_t)self->parser, (int)(uintptr_t)param_2);
    uVar2 = (uint)bVar3;
  }
  return uVar2;
}

/* @k10d forward_field_5c_to_helper_104b4faa @ 0x104b4faa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0x5c of the object in param_1 and passes it to
 *   check_condition_then_evaluate.
 * summary:
 *   This is a thin wrapper that extracts a single 32-bit value from offset 0x5c of the
 *   structure pointed to by param_1 and forwards it as the first argument to
 *   check_condition_then_evaluate. It also passes the value in r5 (in_r5) as the second
 *   argument to the callee. No other side effects or global accesses are visible in this
 *   function.
 * @end */
uint script_runner_task_op_cond_eval(ScriptRunnerTask *self, uint32_t r5_in)
{
  return check_condition_then_evaluate((uint32_t)(uintptr_t)self->parser, r5_in);
}

/* @k10d call_subroutine_on_field_5c @ 0x104b4fbc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at offset 0x5c of the object pointed to by param_1 to
 *   pop_next_line_from_buffer.
 * summary:
 *   This is a one-line wrapper that dereferences param_1, reads the 32-bit field at offset
 *   0x5c, and forwards it as the sole argument to pop_next_line_from_buffer. No other state
 *   is touched and no return value is used. The role of the field and the callee is
 *   unknown, so no camera-subsystem term is applied.
 * @end */
uint script_runner_task_op_pop_line(ScriptRunnerTask *self)
{
  return (uint)pop_next_line_from_buffer((uint32_t)(uintptr_t)self->parser);
}

/* @k10d call_subroutine_with_offset_5c_104b4fce @ 0x104b4fce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes the value at param_1+0x5c to check_and_store_result.
 * summary:
 *   This function reads a 32-bit value from offset 0x5c of the object pointed to by param_1
 *   and passes it as the first argument to check_and_store_result. It also passes the value
 *   in register r5 as the second argument. The role of the object and the callee is not
 *   determinable from the provided information.
 * @end */
uint script_runner_task_op_check_store(ScriptRunnerTask *self, byte *r5_in)
{
  return check_and_store_result((uint32_t *)self->parser, r5_in);
}

/* @k10d call_helper_with_struct_field_104b4fe0 @ 0x104b4fe0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes a pointer to a field at offset 0x5c of param_1 to a helper function.
 * summary:
 *   The function extracts a 32-bit value from the structure pointed to by param_1 at offset
 *   0x5c and passes it as the first argument to process_if_command_string. It also passes
 *   the value in register r5 as the second argument. The role of the structure and the
 *   helper function is not determinable from the provided information.
 * @end */
uint script_runner_task_op_if_cmd(ScriptRunnerTask *self, char *r5_in)
{
  return process_if_command_string((uint32_t *)self->parser, r5_in);
}

/* @k10d call_helper_with_offset_5c_104b4ff2 @ 0x104b4ff2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Passes the 4-byte value at param_1+0x5c to process_two_stage_operation_104b6674.
 * summary:
 *   The function reads a 32-bit value from offset 0x5c of the object pointed to by param_1
 *   and passes it as the first argument to process_two_stage_operation_104b6674. It also
 *   passes the value in register r5 as the second argument. No other operations or side
 *   effects are visible in the pseudocode.
 * @end */
uint script_runner_task_op_two_stage(ScriptRunnerTask *self, byte *r5_in)
{
  return process_two_stage_operation_104b6674((uint32_t *)self->parser, r5_in);
}

/* @k10d call_subroutine_with_offset_5c_104b5004 @ 0x104b5004
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the value at param_1+0x5c and returns 1.
 * summary:
 *   Reads the 32-bit value at offset 0x5c of the object pointed to by param_1 and passes it
 *   as the first argument to clamp_value_to_max_50, along with the value in r5. The
 *   function unconditionally returns 1. The role of the callee and the object field are not
 *   determinable from the provided information.
 * @end */
uint32_t script_runner_task_op_clamp_50(ScriptRunnerTask *self, uint32_t r5_in)
{
  clamp_value_to_max_50((int)(uintptr_t)self->parser, (void *)(uintptr_t)r5_in, __frv_reg_unset(6), (void *)(__frv_reg_unset(7)));
  return 1;
}

/* @k10d call_sub_and_store_result @ 0x104b5018
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x5c of param_1, calls clamp_value_to_max_5000 with it and
 *   in_r5, then passes the result to forward_call_with_offset_0x48.
 * summary:
 *   The function dereferences param_1 + 0x5c to get an integer argument for
 *   clamp_value_to_max_5000, passing in_r5 as the second argument. The return value of
 *   clamp_value_to_max_5000 is then passed as the second argument to
 *   forward_call_with_offset_0x48 along with param_1. The function always returns 1. The
 *   specific roles of the callees are unknown, so the operation is described mechanically.
 * @end */
uint32_t script_runner_task_op_clamp_5000(ScriptRunnerTask *self, uint32_t r5_in)
{
  uint32_t uVar1;

  uVar1 = clamp_value_to_max_5000((int)(uintptr_t)self->parser, (void *)(uintptr_t)r5_in, __frv_reg_unset(6), (void *)(__frv_reg_unset(7)));
  script_runner_task_start_msg_box(self, uVar1);
  return 1;
}

/* @k10d process_param_with_two_helpers @ 0x104b5038
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a struct field and param_2, processes the result, then passes it to
 *   a second helper.
 * summary:
 *   The function reads a pointer from offset 0x5c of the object in param_1 and passes it,
 *   along with param_2, to parse_quoted_path_segment, which writes output to a local
 *   buffer. It then calls copy_string_to_buffer on that buffer with a constant data
 *   pointer. Finally, it reads a pointer from offset 0x60 of the object and passes the
 *   buffer to open_cf_autorun_file. The function always returns 1.
 * @end */
uint32_t script_runner_task_op_open_autorun(ScriptRunnerTask *self, void *param_2, uint32_t param_3, uint32_t r7_in)
{
  char acStack_58[80];

  parse_quoted_path_segment((uint32_t *)self->parser, (int)(uintptr_t)param_2, acStack_58, (void *)(uintptr_t)r7_in);
  copy_string_to_buffer(acStack_58, &DAT_105b8514/*ROM*/);
  script_file_loader_append_log((int *)self->loader, acStack_58);
  return 1;
}

/* @k10d query_and_store_bool_result @ 0x104b507c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a pointer from offset 0x60 and stores the boolean result at offset
 *   0x5c.
 * summary:
 *   The function dereferences the pointer at param_1 + 0x60 and passes it to
 *   invoke_virtual_method_with_result. It then passes the boolean return value of that call
 *   to set_shutter_trigger_state along with the value at param_1 + 0x5c. Finally, it
 *   returns 1. The specific roles of the callees and the object structure are unknown.
 * @end */
uint32_t script_runner_task_op_query_trigger(ScriptRunnerTask *self, void *r5_in)
{
  bool bVar1;

  bVar1 = script_file_loader_file_exists((int *)self->loader, r5_in);
  set_shutter_trigger_state((uint32_t *)self->parser, bVar1);
  return 1;
}

/* @k10d call_helper_and_store_result_104b50a4 @ 0x104b50a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from an object offset, calls a helper with it, and stores the result
 *   back into the object.
 * summary:
 *   The function dereferences the 4-byte value at param_1 + 0x5c and passes it as the first
 *   argument to parse_numeric_expression along with 0, param_2, and the incoming r7
 *   register. The return value of parse_numeric_expression is then passed to
 *   call_two_helpers_on_struct_104b4ae0 along with param_1. Finally, it returns 1. The
 *   specific roles of the callees and the object structure are unknown.
 * @end */
uint32_t script_runner_task_op_wait_timer(ScriptRunnerTask *self, void *param_2, uint32_t param_3, void *r7_in)
{
  uint uVar1;

  uVar1 = parse_numeric_expression((uint32_t *)self->parser, 0, param_2, r7_in);
  script_runner_task_start_timer(self, uVar1);
  return 1;
}

/* @k10d call_helper_and_return_one_104b50c8 @ 0x104b50c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * @end */
uint32_t script_runner_task_op_stop_timer(ScriptRunnerTask *self)
{
  script_runner_task_stop_timer(self);
  return 1;
}

/* @k10d call_helper_with_two_offsets_104b50d2 @ 0x104b50d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Reads two 32-bit values from offsets 0x54 and 0x58 of a struct and passes them to a
 *   helper, returning 1.
 * summary:
 *   The function takes a pointer in param_1, dereferences two consecutive 32-bit fields at
 *   offsets 0x54 and 0x58, and forwards them as arguments to copy_and_decode_status_flags.
 *   It unconditionally returns 1. The role of the struct and the callee is not determinable
 *   from the provided information.
 * @end */
uint32_t script_runner_task_handle_mode(ScriptRunnerTask *self)
{
  script_key_monitor_update((uint32_t)(uintptr_t)self->engine, self->pending_mode);
  return 1;
}
