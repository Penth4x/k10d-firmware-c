/* Target #93 Phase A: ReloadTimerChannel (cls_105a05a0) verbatim consolidation (20 -> 1).
 * 0x1043c1d4..0x1043c4d8 from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_dispatcher.h"
#include "irq_driver_base.h"

/* @k10d cpucom_ctx_init @ 0x1043c1d4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed zero_initialize_eight_word_block)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Zeroes eight 32-bit words of a caller-provided buffer, or heap-allocates and zeroes a
 *   0x20-byte block if the pointer is NULL.
 * summary:
 *   The function takes a pointer to an 8-word structure. If the pointer is non-NULL, it
 *   writes zero to all eight words in place. If the pointer is NULL, it calls heap_alloc
 *   for 0x20 bytes and zeroes the newly allocated block. The allocated pointer is not
 *   returned to the caller, so any allocation made in the NULL case is effectively lost.
 *   The caller is a virtual method slot 2 of an unknown class, providing no further context
 *   on the structure's role.
 * @end */
void cpucom_ctx_init(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x20), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
  }
  return;
}

/* @k10d free_if_flag_set_1043c20c @ 0x1043c20c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void free_if_flag_set_1043c20c(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105a05a0_new @ 0x1043c224
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105a05a0; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a05a0 (vtable 0x105a05a0, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105a05a0; returns param_1
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

void * cls_105a05a0_new(cls_105a05a0 *param_1,uint32_t *param_2)

{
  int iVar1;
  
  if ((param_1 != (cls_105a05a0 *)0x0) || (param_1 = (cls_105a05a0 *)heap_alloc((void *)0x28), param_1 != (cls_105a05a0 *)0x0)) {
    timer_driver_base_new((TimerDriverBase *)(void *)((cls_105a0648 *)param_1));
    param_1->field_0x4 = 0x105a05a0/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a0620/*ROM*/);
    ((uint32_t *)&(param_1->field_0x8))[2] = (uint32_t)((void *)*param_2);
    ((uint32_t *)&(param_1->field_0x8))[3] = (uint32_t)((void *)param_2[1]);
    param_1->field_0x18 = param_2[2];
    param_1->field_0x1c = param_2[3];
    param_1->field_0x20 = param_2[5];
    param_1->field_0x24 = param_2[4];
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),param_2[6]);
    iVar1 = *(int *)(param_2[8] + 8);
    (((vtbl_entry*)(iVar1))[3].fn)
              (param_2[8] + 8 + (int)((vtbl_entry*)(iVar1))[3].adj,&param_1->field_0x8,param_2[7]);
  }
  return (void *)param_1;
}

/* @k10d cls_105a05a0_delete @ 0x1043c2c2
 * name: verified (structural evidence: stores vtable 0x105a05a0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a05a0 (vtable 0x105a05a0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a05a0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

void cls_105a05a0_delete(cls_105a05a0 *param_1,uint param_2)

{
  if (param_1 != (cls_105a05a0 *)0x0) {
    param_1->field_0x4 = 0x105a05a0/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a0620/*ROM*/);
    timer_driver_base_delete((TimerDriverBase *)(void *)((cls_105a0648 *)param_1), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_true_stub_1043c304 @ 0x1043c304
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 2) of class cls_105a05a0. It contains no logic,
 *   memory access, or calls, simply returning 1. It likely serves as a default or no-op
 *   implementation for an interface method.
 * @end */
uint32_t return_true_stub_1043c304(void)

{
  return 1;
}

/* @k10d invoke_virtual_slot_5_1043c308 @ 0x1043c308
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

uint32_t invoke_virtual_slot_5_1043c308(cls_105a05a0 *param_1)

{
  (((vtbl_entry*)(param_1->field_0x4))[5].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj);
  return 1;
}

/* @k10d empty_stub_1043c324 @ 0x1043c324
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after invoke_virtual_slot_5_1043c308 0x1043c308)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1043c324(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_two_object_methods @ 0x1043c326
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions on the same object, passing the object and an offset
 *   pointer.
 * summary:
 *   The function takes a single object pointer (param_1) and calls
 *   clear_bit_2_of_word_at_offset_0x18_1043c6d8 with the object itself, then calls
 *   irq_source_slot_dispatch with param_1 + 8. irq_source_slot_dispatch is a verified virtual
 *   method slot 2 of class cls_1059e408. The role of
 *   clear_bit_2_of_word_at_offset_0x18_1043c6d8 is unknown. No camera-specific behavior is
 *   evident from the pseudocode alone.
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

void call_two_object_methods(cls_105a05a0 *param_1,uint32_t param_2)

{
  clear_bit_2_of_word_at_offset_0x18_1043c6d8((int)param_1);
  irq_source_slot_dispatch((void *)&param_1->field_0x8,param_2);
  return;
}

/* @k10d clear_offset_0x18_field @ 0x1043c348
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

void clear_offset_0x18_field(cls_105a05a0 *param_1)

{
  *(uint16_t *)param_1->field_0x18 = 0;
  return;
}

/* @k10d virtual_call_then_delay_1043c352 @ 0x1043c352
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

uint32_t virtual_call_then_delay_1043c352(cls_105a05a0 *param_1,uint param_2)

{
  if (param_2 < 0x7c1f07c) {
    (((vtbl_entry*)(param_1->field_0x4))[5].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj);
    timer_delay_busywait(param_1,(param_2 & 0xffff) * 0x21 + -1,0);
  }
  return 1;
}

/* @k10d virtual_call_then_delay_1043c38c @ 0x1043c38c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object if a size parameter is below a threshold, then
 *   performs a busy-wait delay.
 * summary:
 *   Checks if param_2 is less than 0x1fc668. If true, it performs a virtual function call
 *   on the object pointed to by param_1 (slot 5, offset 0x2c) and then calls
 *   timer_delay_busywait with a calculated count based on the lower 16 bits of param_2.
 *   Returns 1 unconditionally.
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

uint32_t virtual_call_then_delay_1043c38c(cls_105a05a0 *param_1,uint param_2)

{
  if (param_2 < 0x1fc668) {
    (((vtbl_entry*)(param_1->field_0x4))[5].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj);
    timer_delay_busywait(param_1,(param_2 & 0xffff) * 0x80e + -1,0x800);
  }
  return 1;
}

/* @k10d configure_object_with_virtual_call @ 0x1043c3ca
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a virtual call and sets object fields based on a parameter check.
 * summary:
 *   Checks if param_2 is less than 0x7c1f07c. If true, invokes a virtual method via the
 *   vtable at offset 4, calls update_status_word_bits_1043c816 twice with different
 *   arguments, calculates a value from param_2 and stores it at offset 0x1c, and calls
 *   three other functions with param_4, param_3, and 1. Returns 1.
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

uint32_t configure_object_with_virtual_call(cls_105a05a0 *param_1,uint param_2,int param_3,int param_4)

{
  if (param_2 < 0x7c1f07c) {
    (((vtbl_entry*)(param_1->field_0x4))[5].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj);
    update_status_word_bits_1043c816(param_1,0x1002,0xffff);
    *(int *)param_1->field_0x1c = ((int)((param_2 & 0xffff) * 0x42) >> 1) + -1;
    update_status_word_bits_1043c816(param_1,0,0x1000);
    set_flag_with_default(param_1,param_4);
    clear_or_set_flag_18(param_1,param_3);
    set_flag_on_object_1043c6fc(param_1,1);
  }
  return 1;
}

/* @k10d dispatch_event_if_below_threshold @ 0x1043c430
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   If param_2 is below a fixed threshold, invokes a virtual method and calls four helper
 *   functions with param_1 and the remaining arguments.
 * summary:
 *   The function checks if param_2 is less than 0x1fc668. If true, it performs a virtual
 *   call on an object pointed to by *(param_1+4) using slot 0x2c, then calls
 *   update_status_word_bits_1043c816 twice with specific constants, writes a computed value
 *   to *(param_1+0x1c), and finally calls set_flag_with_default, clear_or_set_flag_18, and
 *   set_flag_on_object_1043c6fc with param_1, param_4, param_3, and 1 respectively. It
 *   always returns 1.
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

uint32_t dispatch_event_if_below_threshold(cls_105a05a0 *param_1,uint param_2,int param_3,int param_4)

{
  if (param_2 < 0x1fc668) {
    (((vtbl_entry*)(param_1->field_0x4))[5].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj);
    update_status_word_bits_1043c816(param_1,0x1802,0xffff);
    *(uint *)param_1->field_0x1c = (param_2 & 0xffff) * 0x80e + -1;
    update_status_word_bits_1043c816(param_1,0,0x1000);
    set_flag_with_default(param_1,param_4);
    clear_or_set_flag_18(param_1,param_3);
    set_flag_on_object_1043c6fc(param_1,1);
  }
  return 1;
}

/* @k10d forward_bool_to_helper @ 0x1043c496
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes its single pointer argument to check_bit2_of_vtable_offset_0x18 and returns the
 *   resulting bool unchanged.
 * summary:
 *   A one-line wrapper that calls check_bit2_of_vtable_offset_0x18 with param_1 and returns
 *   the boolean result. No local state, side effects, or camera-specific behavior are
 *   visible in this function itself; the actual role depends entirely on the unnamed
 *   callee.
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

bool forward_bool_to_helper(cls_105a05a0 *param_1)

{
  bool bVar1;
  
  bVar1 = check_bit2_of_vtable_offset_0x18(param_1);
  return bVar1;
}

/* @k10d call_helper_and_return_one_1043c49e @ 0x1043c49e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

uint32_t call_helper_and_return_one_1043c49e(cls_105a05a0 *param_1)

{
  clear_bit_2_of_word_at_offset_0x18_1043c6c8((int)param_1);
  return 1;
}

/* @k10d call_helper_with_zero_arg_1043c4a8 @ 0x1043c4a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first parameter and zero, then returns 1.
 * summary:
 *   The function takes a single pointer argument, passes it along with the constant 0 to
 *   set_two_byte_state_flag, and returns the integer 1. The specific role of the callee is
 *   unknown, so the behavior is described mechanically as a wrapper call.
 * @end */
/* WARNING: Struct "cls_105a05a0": ignoring multiple overlapping fields */

uint32_t call_helper_with_zero_arg_1043c4a8(cls_105a05a0 *param_1)

{
  set_two_byte_state_flag(param_1,0);
  return 1;
}

/* @k10d return_0x1fc667_stub_1043c4b4 @ 0x1043c4b4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_helper_with_zero_arg_1043c4a8 0x1043c4a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x1fc667_stub_1043c4b4(void)

{
  return 0x1fc667;
}

/* @k10d return_0x7c1f07b_stub_1043c4bc @ 0x1043c4bc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after call_helper_with_zero_arg_1043c4a8 0x1043c4a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x7c1f07b_stub_1043c4bc(void)

{
  return 0x7c1f07b;
}

/* @k10d set_bit0_in_word_at_offset_0x18 @ 0x1043c4c4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void set_bit0_in_word_at_offset_0x18(int param_1)

{
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0xfffa | 1;
  return;
}

/* @k10d write_offset_to_object_field @ 0x1043c4d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Conditionally writes a computed 16-bit offset into a pointer field at offset 0x1c of an
 *   object.
 * summary:
 *   Checks if param_2 is less than 0x7c1f07c. If true, it takes the lower 16 bits of
 *   param_2, multiplies by 0x42 (66), shifts right by 1 (effectively multiplying by 33),
 *   subtracts 1, and stores the result as an integer at *(param_1 + 0x1c). No callees are
 *   invoked.
 * @end */
void write_offset_to_object_field(int param_1,uint param_2)

{
  if (param_2 < 0x7c1f07c) {
    **(int **)(param_1 + 0x1c) = ((int)((param_2 & 0xffff) * 0x42) >> 1) + -1;
  }
  return;
}

