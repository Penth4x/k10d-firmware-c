#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sr_calibration.h"
#include "rtos_semaphore.h"
#include "object_base.h"
#include "rtos_mutex.h"
#include "osd_display_driver.h"
#include "osd_blitter.h"
#include "gui_bounds.h"
#include "sys_buf_state_ops_a.h"

/* @k10d initialize_twai_semaphore @ 0x1052b590
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0xc and initializes a semaphore object at offset 4.
 * summary:
 *   The function writes the value 1 to the memory location at param_1 + 0xc. It then calls
 *   twai_sem_obj with param_1 + 4 and the global constant _DAT_105a2bf0, likely
 *   initializing a semaphore structure. Finally, it returns the value stored at param_1 +
 *   0xc. The role of the 'twai' subsystem is not specified in the project brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t initialize_twai_semaphore(int param_1)

{
  *(uint32_t *)(param_1 + 0xc) = 1;
  rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)(param_1 + 4)), _DAT_105a2bf0/*ROM*/);
  return *(uint32_t *)(param_1 + 0xc);
}

/* @k10d cls_105f9bb0_new @ 0x1052b5b8
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105f9bb0; returns param_1)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105f9bb0 (vtable 0x105f9bb0, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105f9bb0; returns param_1
 * @end */

uint32_t * cls_105f9bb0_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1));
    *param_1 = 0x105f9bb0/*ROM*/;
    rtos_semaphore_new((RtosSemaphore *)(void *)(uintptr_t)((cls_105a2bf8 *)((param_1 + 1))));
    param_1[3] = 0;
    rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(param_1 + 1), 0, 1);
  }
  return param_1;
}

/* @k10d cls_105f9bb0_delete @ 0x1052b60e
 * name: verified (structural evidence: stores vtable 0x105f9bb0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f9bb0 (vtable 0x105f9bb0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f9bb0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105f9bb0_delete(cls_105f9bb0 *param_1,uint param_2)

{
  if (param_1 != (cls_105f9bb0 *)0x0) {
    param_1->field_0x0 = (uint32_t)0x105f9bb0/*ROM*/;
    rtos_semaphore_delete((RtosSemaphore *)(void *)&param_1->field_0x4, 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d get_or_init_sram_block_1052b652 @ 0x1052b652
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a SDRAM block, initializing it on first call via a flag.
 * summary:
 *   Checks the flag at 0x8005a81c; if zero, sets it to 1 and calls two initializers
 *   (alloc_one_byte_if_null_1052b6d0 with the block address and
 *   prepend_to_singly_linked_list with a different SDRAM address). Always returns the
 *   address 0x8005a818. This is a lazy-initialization accessor for a SDRAM region.
 * @end */

uint32_t get_or_init_sram_block_1052b652(void)

{
  if (iRam8005a81c == 0) {
    iRam8005a81c = 1;
    alloc_one_byte_if_null_1052b6d0(0x8005a818/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8001362c/*SDRAM*/);
  }
  return 0x8005a818/*SDRAM*/;
}

/* @k10d lookup_table_entry_by_key @ 0x1052b684
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Returns a 16-bit value from a small lookup table based on matching key and type
 *   parameters.
 * summary:
 *   The function searches a fixed-size table (3 entries) in ROM. If param_2 is 0, it
 *   returns a byte from a specific offset in param_3. Otherwise, it iterates through 3
 *   entries, comparing an int key and a byte type against param_2 and param_4. On a match,
 *   it returns a 16-bit value from a parallel array indexed by param_3 and the loop
 *   counter. No callees are invoked.
 * @end */

ushort lookup_table_entry_by_key(uint32_t param_1,int param_2,int param_3,uint param_4)

{
  uint uVar1;
  ushort uVar2;
  
  uVar2 = 0;
  if (param_2 == 0) {
    uVar2 = (ushort)*(byte *)(param_3 + 0x105f9bc9/*ROM*/);
  }
  else {
    uVar1 = 0;
    do {
      if ((*(int *)(uVar1 * 4 + 0x105f9bd0/*ROM*/) == param_2) &&
         (*(byte *)(uVar1 + 0x105f9be8/*ROM*/) == param_4)) {
        return *(ushort *)(param_3 * 2 + uVar1 * 4 + 0x105f9bdc/*ROM*/);
      }
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 3);
  }
  return uVar2;
}

/* @k10d alloc_one_byte_if_null_1052b6d0 @ 0x1052b6d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 286_sr_calibration (unit names are model-proposed)
 * @end */

void alloc_one_byte_if_null_1052b6d0(int param_1)

{
  if (param_1 == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_heap_if_flag_set_1052b6e4 @ 0x1052b6e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 286_sr_calibration (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1052b6e4(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d get_or_init_sram_block_1052b6fc @ 0x1052b6fc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a fixed SDRAM block, initializing it once via two unknown callees
 *   if a flag is unset.
 * summary:
 *   Checks the global flag at 0x8005a82c; if zero, sets it to 1 and calls
 *   allocate_and_init_object_1052ba8e with the block base 0x8005a820 and
 *   prepend_to_singly_linked_list with 0x80013640. Always returns the pointer 0x8005a820.
 *   The callees are unnamed, so the specific subsystem role of the block is not
 *   determinable from this code alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_init_sram_block_1052b6fc(void)

{
  if (_DAT_8005a82c == 0) {
    _DAT_8005a82c = 1;
    allocate_and_init_object_1052ba8e((uint32_t *)0x8005a820);
    prepend_to_singly_linked_list((uint32_t *)0x80013640);
  }
  return 0x8005a820;
}

/* @k10d call_three_helpers_on_struct_1052b72e @ 0x1052b72e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions on a struct pointer and its fields, then returns 1.
 * summary:
 *   The function takes a pointer param_1 and two scalar arguments. It calls
 *   call_kernel_with_short_id with param_1+1, then osd_display_driver_set_layer_b_alpha_key with *param_1,
 *   param_2, the constant 1, and param_3, followed by check_kernel_call_success_10459d88
 *   with param_1+1. It unconditionally returns 1. The callees are not named, so the
 *   specific subsystem role is not determinable from this code alone.
 * @end */

uint32_t call_three_helpers_on_struct_1052b72e(uint32_t *param_1,uint32_t param_2,uint32_t param_3)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  osd_display_driver_set_layer_b_alpha_key((OsdDisplayDriver *)(uintptr_t)(*param_1),param_2,1,param_3);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return 1;
}

/* @k10d dispatch_event_with_two_helpers @ 0x1052b768
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions on a struct member and one central function with the struct
 *   pointer and two parameters.
 * summary:
 *   The function takes a pointer to a structure (param_1) and two additional parameters. It
 *   calls call_kernel_with_short_id on the second word of the structure, then calls
 *   osd_display_driver_set_layer_a_alpha_key with the first word of the structure, param_2, the
 *   constant 1, and param_3. Finally, it calls check_kernel_call_success_10459d88 on the
 *   second word of the structure and returns 1. The specific roles of the callees are
 *   unknown, but the pattern suggests a state change or event dispatch involving a central
 *   operation.
 * @end */

uint32_t dispatch_event_with_two_helpers(uint32_t *param_1,uint32_t param_2,uint32_t param_3)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  osd_display_driver_set_layer_a_alpha_key((OsdDisplayDriver *)(uintptr_t)(*param_1),param_2,1,param_3);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return 1;
}

/* @k10d init_object_with_three_calls_1052b7a2 @ 0x1052b7a2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling three helper functions on its first and second fields.
 * summary:
 *   Takes a pointer to a structure, calls call_kernel_with_short_id on the second field,
 *   osd_blitter_set_stride on the first field, and
 *   check_kernel_call_success_10459d88 on the second field again. Returns 1
 *   unconditionally. The specific roles of the callees are unknown, so the operation is
 *   described mechanically as a sequence of initialization or setup calls on object
 *   members.
 * @end */

uint32_t init_object_with_three_calls_1052b7a2(uint32_t *param_1)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  osd_blitter_set_stride((void *)(uintptr_t)*param_1);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return 1;
}

/* @k10d apply_selected_language @ 0x1052b7d2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Applies the chosen language index to the text context and returns success.
 * summary:
 *   Calls get_or_init_static_buffer_103fe528 to obtain a text context object, then passes
 *   it and param_2 to text_set_language to set the active language. Always returns 1 to
 *   indicate success. Used by the power-on language screen event handler after the user
 *   confirms a selection.
 * @end */

uint32_t apply_selected_language(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = get_or_init_static_buffer_103fe528();
  text_set_language(uVar1,param_2);
  return 1;
}

/* @k10d call_three_helpers_on_struct_1052b7f2 @ 0x1052b7f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions on a struct pointer and a second parameter in a fixed
 *   sequence.
 * summary:
 *   The function takes a pointer to a 4-byte-aligned struct (param_1) and an undefined4
 *   value (param_2). It calls call_kernel_with_short_id with param_1+1, then
 *   osd_display_driver_set_brightness with *param_1 and param_2, and finally
 *   check_kernel_call_success_10459d88 with param_1+1. The specific roles of the callees
 *   are unknown, so the operation is described mechanically as a sequence of three calls on
 *   the provided arguments.
 * @end */

void call_three_helpers_on_struct_1052b7f2(uint32_t *param_1,uint32_t param_2)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  osd_display_driver_set_brightness((OsdDisplayDriver *)(uintptr_t)(*param_1),param_2);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return;
}

/* @k10d init_object_with_two_ids_1052b824 @ 0x1052b824
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Initializes an 8-byte object by copying data from two source buffers into local
 *   temporaries and then into the target.
 * summary:
 *   The function takes a target pointer (param_1) and a source pointer (param_2). It calls
 *   osd_display_driver_get_layer_b_rect and osd_display_driver_get_layer_a_rect to populate local stack
 *   buffers, copies 16 bytes between them, and then calls
 *   check_call_result_is_zero_1045bf0e, destroy_text_widget, and copy_struct_via_stack to
 *   process the data. Finally, it copies 8 bytes from the processed local buffer to the
 *   target object pointed to by param_1. The callers are constructors for two small classes
 *   (0x1c bytes), suggesting this function initializes the core 8-byte payload of these
 *   objects.
 * @end */

/* WARNING: Type propagation algorithm not settling */

void init_object_with_two_ids_1052b824(void *obj, uint32_t *id_ptr)

{
  uint32_t *cfg_word1;
  int next_off;
  int off;
  uint8_t id_buf[12];
  uint32_t cfg_block[5];
  uint8_t tmp_buf[20];
  uint32_t ctx_block[7];

  osd_display_driver_get_layer_b_rect(id_buf,(OsdDisplayDriver *)(uintptr_t)((void *)*id_ptr));
  osd_display_driver_get_layer_a_rect(ctx_block + 1,(OsdDisplayDriver *)(uintptr_t)((void *)*id_ptr));
  off = 0x10;
  do {
    next_off = off + -4;
    *(uint32_t *)((int)cfg_block + off) = *(uint32_t *)((int)ctx_block + off);
    off = next_off;
  } while (next_off != 0);
  cfg_word1 = cfg_block + 1;
  gui_bounds_not_equals((const GuiBounds *)(const void *)id_buf, (const GuiBounds *)(const void *)cfg_word1);
  gui_bounds_delete((GuiBounds *)(void *)cfg_word1, 2);
  gui_bounds_delete((GuiBounds *)(void *)id_buf, 2);
  osd_display_driver_get_layer_b_rect(cfg_block + 1,(OsdDisplayDriver *)(uintptr_t)((void *)*id_ptr));
  gui_bounds_get_size((GuiSize *)(void *)tmp_buf, (const GuiBounds *)(const void *)cfg_word1);
  gui_bounds_delete((GuiBounds *)(void *)cfg_word1, 2);
  /* the result is the 8-byte struct copy_struct_via_stack left in tmp_buf (stock: cfg_block and
   * tmp_buf are adjacent frame slots, and the decompile read it as cfg_block + 0x14 / + 0x18) */
  ((uint32_t *)obj)[1] = ((uint32_t *)tmp_buf)[1];
  ((uint32_t *)obj)[0] = ((uint32_t *)tmp_buf)[0];
  return;
}

/* @k10d call_three_helpers_on_struct_1052b8d6 @ 0x1052b8d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions on a struct pointer and its second field.
 * summary:
 *   The function takes a pointer to a structure (param_1). It calls
 *   call_kernel_with_short_id with the second field (param_1 + 1), then calls
 *   osd_display_driver_poll_tv_out with the first field (*param_1), and finally calls
 *   check_kernel_call_success_10459d88 with the second field again. The specific roles of
 *   the helpers and the structure are unknown.
 * @end */

void call_three_helpers_on_struct_1052b8d6(uint32_t *param_1)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  osd_display_driver_poll_tv_out((OsdDisplayDriver *)(uintptr_t)(*param_1));
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return;
}

/* @k10d display_on_locked @ 0x1052b904
 * name: verified (structural evidence: decomp: lock; if !FUN_1048f948 -> FUN_1048f826; unlock)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Under the display lock, turns the display output on (osd_display_driver_enable) unless
 *   already on (obj+0x37).
 * summary:
 *   VERIFIED: decomp: lock; if !osd_display_driver_is_on -> osd_display_driver_enable; unlock
 * @end */

void display_on_locked(uint32_t *param_1)

{
  int iVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  iVar1 = osd_display_driver_is_on((OsdDisplayDriver *)(uintptr_t)(*param_1));
  if (iVar1 == 0) {
    osd_display_driver_enable((OsdDisplayDriver *)(uintptr_t)(*param_1));
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return;
}

/* @k10d display_off_locked @ 0x1052b940
 * name: verified (structural evidence: decomp: lock; if FUN_1048f948 -> FUN_1048f8ac; unlock; emulator: runs when a screen closes into display-off)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Under the display lock, turns the display output off if it is on.
 * summary:
 *   VERIFIED: decomp: lock; if osd_display_driver_is_on -> osd_display_driver_disable; unlock;
 *   emulator: runs when a screen closes into display-off
 * @end */

void display_off_locked(uint32_t *param_1)

{
  int iVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  iVar1 = osd_display_driver_is_on((OsdDisplayDriver *)(uintptr_t)(*param_1));
  if (iVar1 != 0) {
    osd_display_driver_disable((OsdDisplayDriver *)(uintptr_t)(*param_1));
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return;
}

/* @k10d run_sr_state_machine @ 0x1052b97c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions on a struct pointer and two additional parameters.
 * summary:
 *   The function takes a pointer param_1 and two undefined4 parameters. It calls
 *   call_kernel_with_short_id with param_1+1, then osd_display_driver_configure_output with *param_1, param_2,
 *   and param_3, and finally check_kernel_call_success_10459d88 with param_1+1. The
 *   specific roles of the callees are unknown, so the operation is described mechanically
 *   as a sequence of three helper calls on a struct-like object.
 * @end */

void run_sr_state_machine(int *param_1,uint32_t param_2,uint32_t param_3)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  osd_display_driver_configure_output((OsdDisplayDriver *)(uintptr_t)(*param_1),param_2,param_3);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return;
}

/* @k10d call_three_helpers_on_struct_1052b9b2 @ 0x1052b9b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions on a struct pointer and a scalar argument in a fixed
 *   sequence.
 * summary:
 *   The function takes a pointer to a 4-byte-aligned struct (param_1) and an undefined4
 *   value (param_2). It calls call_kernel_with_short_id with param_1+1, then
 *   osd_display_driver_set_layer_a_fb with *param_1 and param_2, and finally
 *   check_kernel_call_success_10459d88 with param_1+1. The specific roles of the callees
 *   are unknown, so the mechanical behavior is a sequence of three calls on the provided
 *   data.
 * @end */

void call_three_helpers_on_struct_1052b9b2(uint32_t *param_1,uint32_t param_2)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  osd_display_driver_set_layer_a_fb((OsdDisplayDriver *)(uintptr_t)(*param_1),param_2);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return;
}

/* @k10d call_three_helpers_on_struct_1052b9e4 @ 0x1052b9e4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions on a struct pointer and its second field.
 * summary:
 *   The function takes a pointer to a structure, passes the second field (param_1 + 1) to
 *   call_kernel_with_short_id, passes the first field (*param_1) to
 *   osd_display_driver_set_layer_b_fb, and then passes the second field again to
 *   check_kernel_call_success_10459d88. The specific roles of the helpers and the structure
 *   are unknown.
 * @end */

void call_three_helpers_on_struct_1052b9e4(int *param_1, uint32_t param_x1)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  osd_display_driver_set_layer_b_fb((OsdDisplayDriver *)(uintptr_t)(*param_1),param_x1);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return;
}

/* @k10d transfer_sr_calibration_data @ 0x1052ba16
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Calls three helper functions in sequence, passing param_1+1 to the first and third, and
 *   the full parameter set to the middle one.
 * summary:
 *   The function takes a pointer (param_1) and two scalar values. It invokes
 *   call_kernel_with_short_id with param_1+1, then osd_display_driver_clear_fb with all three original
 *   arguments, and finally check_kernel_call_success_10459d88 with param_1+1. The first and
 *   third callees are adjacent in memory (0x10459d74 and 0x10459d88), suggesting they may
 *   be paired operations (e.g., lock/unlock or enable/disable) bracketing the main
 *   operation in osd_display_driver_clear_fb. No camera-specific behavior is evident from the
 *   pseudocode alone.
 * @end */

void transfer_sr_calibration_data(uint32_t *param_1,uint32_t param_2,uint32_t param_3)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  osd_display_driver_clear_fb((OsdDisplayDriver *)(uintptr_t)(*param_1),param_2,param_3);
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return;
}

/* @k10d call_single_helper_on_param @ 0x1052ba4c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Invokes osd_display_driver_is_on with the first argument passed through unchanged.
 * summary:
 *   One-line wrapper that forwards *param_1 to osd_display_driver_is_on and returns. No other
 *   operations, no side effects visible in this function. The role of osd_display_driver_is_on
 *   is unknown, so the camera subsystem cannot be inferred.
 * @end */

uint8_t call_single_helper_on_param(uint32_t *param_1)

{
  return osd_display_driver_is_on((OsdDisplayDriver *)(uintptr_t)(*param_1));
}

/* @k10d call_virtual_method_on_object_1052ba5c @ 0x1052ba5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 286_sr_calibration (unit names are model-proposed)
 * @end */

uint32_t call_virtual_method_on_object_1052ba5c(uint32_t *param_1)

{
  uint32_t uVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  uVar1 = osd_display_driver_is_lcd_mode((OsdDisplayDriver *)(uintptr_t)((int)(*param_1)));
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(param_1 + 1));
  return uVar1;
}

/* @k10d allocate_and_init_object_1052ba8e @ 0x1052ba8e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Allocates a 12-byte object on the heap, initializes its first field to zero, and
 *   constructs a sub-object at offset 4.
 * summary:
 *   The function either uses the provided pointer or allocates 12 bytes via heap_alloc. It
 *   sets the first 4 bytes to 0, calls cls_105a2be0_new on the second field, and then
 *   copies a value from osd_blitter_get_sensor into the first field. Finally, it calls
 *   forward_three_args_to_helper_10459d64 with arguments 1 and 0x1f on the second field.
 *   The role of the specific object being created is not determinable from the provided
 *   callees.
 * @end */

uint32_t * allocate_and_init_object_1052ba8e(uint32_t *obj_buf)

{
  uint32_t sensor_ptr;

  if ((obj_buf != (uint32_t *)0x0) ||
     (obj_buf = (uint32_t *)heap_alloc((void *)0xc), obj_buf != (uint32_t *)0x0)) {
    obj_buf[0] = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(obj_buf + 1)));
    sensor_ptr = osd_blitter_get_sensor();
    obj_buf[0] = ((uint32_t *)sensor_ptr)[1];
    rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(obj_buf + 1)), 1, 0x1f);
  }
  return obj_buf;
}

/* @k10d free_object_if_flag_set_1052bade @ 0x1052bade
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 1 on the object, then frees the heap block if the second argument's
 *   low bit is set.
 * summary:
 *   Takes a heap-allocated object pointer (param_1) and a flags word (param_2). If the
 *   object is non-NULL, it invokes virtual method slot 1 (cls_105a2be0_delete) on the
 *   object with argument 2, passing the address of the field at offset +4. If bit 0 of
 *   param_2 is set, it then releases the object via heap_free. This is a typical C++
 *   delete-with-conditional-cleanup pattern.
 * @end */

void free_object_if_flag_set_1052bade(int param_1,uint param_2)

{
  if ((param_1 != 0) && (rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)((void *)(param_1 + 4)), 2), (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105f9e98_new @ 0x1052bb0e
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105f9e98; returns param_1)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105f9e98 (vtable 0x105f9e98, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105f9e98; returns param_1
 * @end */

int cls_105f9e98_new(cls_105f9e98 *param_1)

{
  if ((param_1 != (cls_105f9e98 *)0x0) ||
     (param_1 = (cls_105f9e98 *)heap_alloc((void *)0x18), param_1 != (cls_105f9e98 *)0x0)) {
    cls_105bbbb4_new((cls_105bbbb4 *)param_1);
    ((cls_105bbbb4 *)param_1)->field_0x14 = (uintptr_t)((void *)0x105f9e98/*ROM*/);
  }
  return (int)(cls_105bbbb4 *)param_1;
}

/* @k10d cls_105f9e98_delete @ 0x1052bb44
 * name: verified (structural evidence: stores vtable 0x105f9e98 to *this; heap_free(this) under (param_2 & 1))
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f9e98 (vtable 0x105f9e98): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f9e98 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105f9e98_delete(cls_105f9e98 *param_1,uint param_2)

{
  if (param_1 != (cls_105f9e98 *)0x0) {
    param_1->field_0x14 = (uint32_t)0x105f9e98/*ROM*/;
    reset_vtable_and_free_if_owned_104df8f6((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_event_by_type_1052bb7c @ 0x1052bb7c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Routes an event object to a handler based on its type code, returning a status code.
 * summary:
 *   Calls release_object_members and validate_sequence_counter on the input object. If the
 *   second call returns non-zero, it checks the type via get_object_field_at_offset_0x14.
 *   If the type is 0x5011, it calls build_string_from_rodata_segments, passes the result to
 *   dispatch_virtual_slot_two_104df936, sets a field at offset 0x48 to 3, and returns 1.
 *   Otherwise, it calls initialize_linked_struct_fields with 0x200a and returns 9. If the
 *   initial check is zero, it returns 9.
 * @end */

uint32_t dispatch_event_by_type_1052bb7c(cls_105f9e98 *param_1)

{
  int iVar1;
  short sVar2;
  uint32_t uVar3;
  
  release_object_members(&param_1->base_105bbbb4);
  iVar1 = validate_sequence_counter(&param_1->base_105bbbb4);
  uVar3 = 9;
  if (iVar1 == 0) {
    uVar3 = 9;
  }
  else {
    sVar2 = get_object_field_at_offset_0x14(param_1->field_0x0);
    if (sVar2 == 0x5011) {
      iVar1 = build_string_from_rodata_segments((uint32_t)param_1);
      dispatch_virtual_slot_two_104df936(&param_1->base_105bbbb4,0x1015,iVar1 + 0xc);
      *(uint32_t *)(param_1->field_0x10 + 0x48) = 3;
      uVar3 = 1;
    }
    else {
      initialize_linked_struct_fields(&param_1->base_105bbbb4,0x200a);
    }
  }
  return uVar3;
}

/* @k10d build_string_from_rodata_segments @ 0x1052bbea
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Constructs a string buffer by appending multiple rodata segments and a value from an
 *   object member, returning the final length.
 * summary:
 *   Initializes a local buffer and appends several string segments (defined by pointers and
 *   lengths in rodata) using helper functions. It also incorporates a value from the
 *   object's member at offset 0xc via copy_bytes_if_flag_set. The final step calls
 *   call_indirect_and_return_double_plus_one to compute or finalize the string length,
 *   returning that value plus one.
 * @end */

int build_string_from_rodata_segments(int param_1)

{
  int iVar1;
  uint8_t *puVar2;
  /* stock frame offsets 0x2c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_2c[12];
    char acStack_20[23];
    uint8_t uStack_9;
  } frame_;
  frame_.auStack_2c[0] = 0;
  frame_.auStack_2c[1] = 0;
  frame_.auStack_2c[2] = 0;
  frame_.auStack_2c[3] = 0;
  frame_.auStack_2c[4] = 0;
  frame_.auStack_2c[5] = 0;
  frame_.auStack_2c[6] = 0;
  frame_.auStack_2c[7] = 0;
  frame_.auStack_2c[8] = 0;
  frame_.auStack_2c[9] = 0;
  frame_.auStack_2c[10] = 0;
  frame_.auStack_2c[11] = 0;
  fill_byte_array(frame_.acStack_20,0,0x14);
  frame_.uStack_9 = 0x10;
  puVar2 = (uint8_t *)0xc;
  copy_bytes_if_flag_set(*(int *)(param_1 + 0xc),&frame_.uStack_9,1,0xc);
  format_string_to_buffer_10545140(&frame_.auStack_2c[0],(char *)0x105f9eb8/*ROM*/,(void *)0x7d6,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[0]);
  format_string_to_buffer_10545140(&frame_.auStack_2c[6],(char *)0x105f9ec0/*ROM*/,(void *)0x5,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[6]);
  format_string_to_buffer_10545140(&frame_.auStack_2c[6],(char *)0x105f9ec8/*ROM*/,(void *)0x1b,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[6]);
  copy_string_to_buffer(frame_.acStack_20,(void *)0x105f9ed0/*ROM*/);
  format_string_to_buffer_10545140(&frame_.auStack_2c[6],(char *)0x105f9ed4/*ROM*/,(void *)0x11,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[6]);
  format_string_to_buffer_10545140(&frame_.auStack_2c[6],(char *)0x105f9edc/*ROM*/,(void *)0x19,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[6]);
  format_string_to_buffer_10545140(&frame_.auStack_2c[6],(char *)0x105f9ee4/*ROM*/,(void *)0xc,puVar2);
  copy_string_to_buffer(frame_.acStack_20,&frame_.auStack_2c[6]);
  iVar1 = call_indirect_and_return_double_plus_one(*(int *)(param_1 + 0xc),frame_.acStack_20,0xd,0xf);
  return iVar1 + 1;
}

/* @k10d cls_105f9f74_new @ 0x1052bd44
 * name: verified (structural evidence: heap_alloc(0x2b80) when NULL; stores vtable 0x105f9f74; returns param_1)
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105f9f74 (vtable 0x105f9f74, 0x2b80 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2b80) when NULL; stores vtable 0x105f9f74; returns param_1
 * @end */

int cls_105f9f74_new(void *param_1)

{
  if ((param_1 != 0) ||
     (param_1 = (void *)heap_alloc((void *)0x2b80), param_1 != (cls_105ba124 *)0x0)) {
    cls_105ba124_new(param_1);
    *(uint32_t *)&((cls_105ba124 *)((int)param_1 + 0x1d38))->field_0xde0 = 0x105f9f74/*ROM*/;
    ((uint32_t *)(((cls_105ba124 *)((int)param_1 + 0x1d38))))[910] = 1;
    *(uint16_t *)((uint8_t *)(((cls_105ba124 *)((int)param_1 + 0x1d38))) + 3642) = 0;
    *(uint16_t *)((uint32_t *)(((cls_105ba124 *)((int)param_1 + 0x1d38))) + 911) = 0;
    *(uint32_t *)((uint32_t *)(((cls_105ba124 *)((int)param_1 + 0x1d38))) + 912) = 0;
    ((uint32_t *)(((cls_105ba124 *)((int)param_1 + 0x1d38))))[913] = 0;
  }
  return (int)param_1;
}

/* @k10d cls_105f9f74_delete @ 0x1052bd98
 * name: verified (structural evidence: stores vtable 0x105f9f74 to *this; heap_free(this) under (param_2 & 1))
 * unit: 286_sr_calibration (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105f9f74 (vtable 0x105f9f74): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105f9f74 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105f9f74_delete(void *param_1,uint param_2)

{
  if (param_1 != 0) {
    *(uint32_t *)((int)param_1 + 0x2b18) = 0x105f9f74/*ROM*/;
    cls_105ba124_delete(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d FUN_1052bdd2 @ 0x1052bdd2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 286_sr_calibration (address-natural: after cls_105f9f74_delete 0x1052bd98)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1052bdd2(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x2b70) = param_2;
  return;
}

/* @k10d FUN_1052bdda @ 0x1052bdda
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 286_sr_calibration (address-natural: after cls_105f9f74_delete 0x1052bd98)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1052bdda(int param_1,uint16_t param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 0x2b72) = param_2;
  *(uint16_t *)(param_1 + 0x2b74) = param_3;
  return;
}
