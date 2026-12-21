/* Target #99 Phase A: CpucomSciDriver (cls_105a04cc) verbatim consolidation (46 -> 1).
 * 0x1043bc1e..0x1043c1b4 (CPUCOM/Companion SCI serial channel driver) from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"
#include "irq_dispatcher.h"
#include "gpio_pin_driver.h"

/* @k10d cls_105a04cc_new @ 0x1043bc1e
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105a04cc; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a04cc (vtable 0x105a04cc, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105a04cc; returns param_1
 * @end */
/* WARNING: Struct "cls_105a04cc": ignoring multiple overlapping fields */

void * cls_105a04cc_new(cls_105a04cc *param_1,uint32_t *param_2)

{
  if ((param_1 != (cls_105a04cc *)0x0) || (param_1 = (cls_105a04cc *)heap_alloc((void *)0x28), param_1 != (cls_105a04cc *)0x0)) {
    timer_driver_base_new((TimerDriverBase *)(void *)((cls_105a0648 *)param_1));
    param_1->field_0x4 = 0x105a04cc/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a054c/*ROM*/);
    ((uint32_t *)&(param_1->field_0x8))[2] = (uint32_t)((void *)*param_2);
    ((uint32_t *)&(param_1->field_0x8))[3] = (uint32_t)((void *)param_2[1]);
    param_1->field_0x18 = param_2[2];
    param_1->field_0x1c = param_2[3];
    param_1->field_0x20 = param_2[5];
    param_1->field_0x24 = param_2[4];
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),param_2[6]);
    irq_source_driver_base_bind_irq((IrqSourceDriverBase *)param_1,param_2[7]);
  }
  return (void *)param_1;
}

/* @k10d cls_105a04cc_delete @ 0x1043bcaa
 * name: verified (structural evidence: stores vtable 0x105a04cc to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a04cc (vtable 0x105a04cc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a04cc to *this; heap_free(this) under (param_2 & 1)
 * @end */
/* WARNING: Struct "cls_105a04cc": ignoring multiple overlapping fields */

void cls_105a04cc_delete(cls_105a04cc *param_1,uint param_2)

{
  if (param_1 != (cls_105a04cc *)0x0) {
    param_1->field_0x4 = 0x105a04cc/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a054c/*ROM*/);
    timer_driver_base_delete((TimerDriverBase *)(void *)((cls_105a0648 *)param_1), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_constant_one_1043bcec @ 0x1043bcec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t return_constant_one_1043bcec(void)

{
  return 1;
}

/* @k10d invoke_virtual_slot_5_on_subobject @ 0x1043bcf0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105a04cc": ignoring multiple overlapping fields */

uint32_t invoke_virtual_slot_5_on_subobject(cls_105a04cc *param_1)

{
  (((vtbl_entry*)(param_1->field_0x4))[5].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj);
  return 1;
}

/* @k10d empty_stub_1043bd0c @ 0x1043bd0c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after invoke_virtual_slot_5_on_subobject 0x1043bcf0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1043bd0c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cpucom_rx_isr_method @ 0x1043bd0e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_rx_handler_and_clear_status)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on the object's sub-object at offset 8, then calls a status-
 *   clear routine on the object.
 * summary:
 *   The function takes an object pointer, calls irq_source_slot_dispatch ((IrqSourceSlot *)(virtual slot 2 of
 *   cls_1059e408)) with the sub-object at offset 8, and stores the return value. It then
 *   calls sci_clear_status with the original object pointer. The return value from the
 *   first call is returned to the caller. The prior notes suggest this is a CPUCOM RX ISR
 *   method, but the code itself only shows a virtual dispatch followed by a second call.
 * @end */
/* WARNING: Struct "cls_105a04cc": ignoring multiple overlapping fields */

uint32_t cpucom_rx_isr_method(cls_105a04cc *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = irq_source_slot_dispatch((IrqSourceSlot *)(&param_1->sub_1059e408),param_2);
  sci_clear_status((int)(param_1));
  return uVar1;
}

/* @k10d clear_word_at_offset_0x18 @ 0x1043bd2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105a04cc": ignoring multiple overlapping fields */

void clear_word_at_offset_0x18(cls_105a04cc *param_1)

{
  *(uint16_t *)param_1->field_0x18 = 0;
  return;
}

/* @k10d cpucom_sci_seek_cmd @ 0x1043bd36
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed send_scaled_value_if_below_limit)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   If param_2 is below 0x7c2, invokes a virtual method on an object and calls
 *   wait_for_sci_transmit_complete with a scaled value.
 * summary:
 *   The function checks if param_2 is less than 0x7c2. If true, it performs a virtual call
 *   on an object pointed to by *(param_1 + 4) using slot 0x2c, passing a this-adjusted
 *   pointer. It then calls wait_for_sci_transmit_complete with param_1, a value computed as
 *   (short)param_2 * 0x21 - 1, and 0. Finally, it returns the result of the initial
 *   comparison. The specific subsystem (e.g., CPUCOM/SCI) is not confirmed by the provided
 *   callee names, so a mechanical name is used.
 * @end */
/* WARNING: Struct "cls_105a04cc": ignoring multiple overlapping fields */

bool cpucom_sci_seek_cmd(cls_105a04cc *param_1,uint param_2)

{
  if (param_2 < 0x7c2) {
    (((vtbl_entry*)(param_1->field_0x4))[5].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj);
    wait_for_sci_transmit_complete(param_1,(short)param_2 * 0x21 + -1,0);
  }
  return param_2 < 0x7c2;
}

/* @k10d dispatch_virtual_and_call_helper @ 0x1043bd74
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   If param_2 is below 0x40, invokes a virtual method on an object and calls a helper with
 *   a computed value.
 * summary:
 *   The function checks if param_2 is less than 0x40. If true, it performs a virtual call
 *   on the object pointed to by param_1, using the vtable pointer at offset 4 and the
 *   method at offset 0x2c. It then calls wait_for_sci_transmit_complete with param_1, a
 *   value derived from param_2 (param_2 * 0x407 - 1), and the constant 0xa00. It returns
 *   the result of the initial check.
 * @end */
/* WARNING: Struct "cls_105a04cc": ignoring multiple overlapping fields */

bool dispatch_virtual_and_call_helper(cls_105a04cc *param_1,uint param_2)

{
  if (param_2 < 0x40) {
    (((vtbl_entry*)(param_1->field_0x4))[5].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj);
    wait_for_sci_transmit_complete(param_1,(short)param_2 * 0x407 + -1,0xa00);
  }
  return param_2 < 0x40;
}

/* @k10d configure_object_if_below_threshold @ 0x1043bdb4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
/* WARNING: Struct "cls_105a04cc": ignoring multiple overlapping fields */

bool configure_object_if_below_threshold(cls_105a04cc *param_1,uint param_2,uint32_t param_3,uint32_t param_4)

{
  if (param_2 < 0x7c2) {
    (((vtbl_entry*)(param_1->field_0x4))[5].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj);
    *(short *)param_1->field_0x1c = (short)((int)((param_2 & 0xffff) * 0x42) >> 1) + -1;
    set_flag_with_fixed_length(param_1,param_4);
    call_helper_with_0xc000_1043bffa(param_1,0);
    call_helper_with_0xe00(param_1,0);
    set_flag_via_helper(param_1,1);
    clear_or_set_flag_in_param1(param_1,param_3);
    set_flag_on_object_1043c0b2(param_1,1);
  }
  return param_2 < 0x7c2;
}

/* @k10d configure_object_with_six_params @ 0x1043be16
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Validates a size parameter and, if under 0x40, invokes a virtual method and six helper
 *   functions on the object.
 * summary:
 *   The function checks if param_2 is less than 0x40. If true, it performs a virtual call
 *   on an object pointer stored at offset 4 of param_1, writes a computed value to offset
 *   0x1c, and calls six unnamed helper functions passing param_1 and various constants or
 *   parameters. It returns the result of the initial size check. The specific subsystem or
 *   camera role is not determinable from the provided pseudocode and unnamed callees.
 * @end */
/* WARNING: Struct "cls_105a04cc": ignoring multiple overlapping fields */

bool configure_object_with_six_params(cls_105a04cc *param_1,uint param_2,uint32_t param_3,uint32_t param_4)

{
  if (param_2 < 0x40) {
    (((vtbl_entry*)(param_1->field_0x4))[5].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj);
    *(short *)param_1->field_0x1c = (short)param_2 * 0x407 + -1;
    set_flag_with_fixed_length(param_1,param_4);
    call_helper_with_0xc000_1043bffa(param_1,0);
    call_helper_with_0xe00(param_1,0xa00);
    set_flag_via_helper(param_1,1);
    clear_or_set_flag_in_param1(param_1,param_3);
    set_flag_on_object_1043c0b2(param_1,1);
  }
  return param_2 < 0x40;
}

/* @k10d call_single_helper_1043be78 @ 0x1043be78
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   The function consists solely of a call to test_bit2_of_vtable_offset_0x18 with no
 *   arguments and no local state manipulation. It acts as a thin wrapper or trampoline to
 *   the callee. No camera-specific behavior or side effects are visible in this function
 *   itself.
 * @end */
void call_single_helper_1043be78(uint32_t param_x0)
{
  test_bit2_of_vtable_offset_0x18((uint32_t)param_x0);
  return;
}

/* @k10d call_helper_and_return_one_1043be80 @ 0x1043be80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t call_helper_and_return_one_1043be80(uint32_t param_x0)
{
  clear_bit_2_at_offset_0x18((uint32_t)param_x0);
  return 1;
}

/* @k10d call_helper_with_zero_arg_1043be8a @ 0x1043be8a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first parameter and a zero second argument, then
 *   returns 1.
 * summary:
 *   The function takes a single pointer argument and passes it along with the constant 0 to
 *   set_flag_via_helper. It unconditionally returns the integer 1 after the call. No other
 *   side effects or global state modifications are visible in the pseudocode.
 * @end */
/* WARNING: Struct "cls_105a04cc": ignoring multiple overlapping fields */

uint32_t call_helper_with_zero_arg_1043be8a(cls_105a04cc *param_1)

{
  set_flag_via_helper(param_1,0);
  return 1;
}

/* @k10d return_constant_0x3f @ 0x1043be96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t return_constant_0x3f(void)

{
  return 0x3f;
}

/* @k10d return_0x7c1_stub_1043be9a @ 0x1043be9a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_constant_0x3f 0x1043be96)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x7c1_stub_1043be9a(void)

{
  return 0x7c1;
}

/* @k10d call_helper_with_fixed_0x1000 @ 0x1043bea0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void call_helper_with_fixed_0x1000(void *param_1,uint16_t param_2,uint32_t param_3,uint8_t param_4)

{
  configure_object_with_seven_params_1043c10c(param_1,param_2,0x1000,param_3,param_4);
  return;
}

/* @k10d call_helper_with_fixed_0x2000 @ 0x1043beb8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls configure_object_with_seven_params_1043c10c with param_1, param_2, a fixed
 *   0x2000, param_3, and param_4.
 * summary:
 *   This function is a thin wrapper that forwards its four arguments to
 *   configure_object_with_seven_params_1043c10c, substituting the constant 0x2000 for the
 *   third parameter. No other operations or side effects are visible in this function
 *   itself.
 * @end */
void call_helper_with_fixed_0x2000(void *param_1,uint16_t param_2,uint32_t param_3,uint8_t param_4)

{
  configure_object_with_seven_params_1043c10c(param_1,param_2,0x2000,param_3,param_4);
  return;
}

/* @k10d call_helper_with_fixed_0x3000 @ 0x1043bed0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its four arguments to configure_object_with_seven_params_1043c10c,
 *   substituting the constant 0x3000 for the third parameter.
 * summary:
 *   A thin wrapper that invokes configure_object_with_seven_params_1043c10c with param_1,
 *   param_2, the fixed value 0x3000, param_3, and param_4. No local state is modified and
 *   no other side effects are visible. The role of the callee is unknown, so the camera
 *   subsystem cannot be inferred.
 * @end */
void call_helper_with_fixed_0x3000(void *param_1,uint16_t param_2,uint32_t param_3,uint8_t param_4)

{
  configure_object_with_seven_params_1043c10c(param_1,param_2,0x3000,param_3,param_4);
  return;
}

/* @k10d dispatch_virtual_slot_12 @ 0x1043bef0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void dispatch_virtual_slot_12(int param_1)

{
  (((vtbl_entry*)(*(int *)(param_1 + 4)))[12].fn)(((vtbl_entry*)(*(int *)(param_1 + 4)))[12].adj + param_1);
  return;
}

/* @k10d free_pointer_at_offset_0x10_1043bf0a @ 0x1043bf0a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x10 of the given object if it is non-null.
 * summary:
 *   Reads the pointer at param_1 + 0x10 and, if it is not NULL, passes it to
 *   clear_flag_with_notify. The callee's role is unknown, but the pattern is a conditional
 *   release/cleanup of a single member pointer. No other fields are touched.
 * @end */
void free_pointer_at_offset_0x10_1043bf0a(int param_1)

{
  if (*(void **)(param_1 + 0x10) != 0) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  }
  return;
}

/* @k10d free_object_field_pointer_1043bf20 @ 0x1043bf20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x10 of the object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x10 and, if non-zero, passes it to
 *   set_flag_with_notify, which likely performs a deallocation or cleanup. The function
 *   acts as a small destructor or release helper for a single member of a struct. No other
 *   fields are touched.
 * @end */
void free_object_field_pointer_1043bf20(int param_1)

{
  if (*(void **)(param_1 + 0x10) != 0) {
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  }
  return;
}

/* @k10d free_object_field_pointer_1043bf36 @ 0x1043bf36
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x10 of the given object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x10; if non-null, passes it to clear_flag2_with_notify
 *   (likely a free/destroy helper) and returns. No other side effects are visible.
 * @end */
void free_object_field_pointer_1043bf36(int param_1)

{
  if (*(void **)(param_1 + 0x10) != 0) {
    gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  }
  return;
}

/* @k10d free_object_at_offset_0x10 @ 0x1043bf4c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x10 of the given object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x10; if non-null, passes it to set_flag2_with_notify
 *   (likely a free/destroy helper). No other side effects. The callee's role is not
 *   independently verified, so the operation is described mechanically as a conditional
 *   release of a sub-object.
 * @end */
void free_object_at_offset_0x10(int param_1)

{
  if (*(void **)(param_1 + 0x10) != 0) {
    gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10)));
  }
  return;
}

/* @k10d free_object_at_offset_0x14_1043bf62 @ 0x1043bf62
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x14 of the given object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x14; if non-null, passes it to clear_flag_with_notify
 *   (likely a free/destroy helper). No other side effects. The callee's exact role is
 *   unknown, so the operation is described mechanically as a conditional release of a sub-
 *   object.
 * @end */
void free_object_at_offset_0x14_1043bf62(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d free_object_field_at_offset_0x14_1043bf78 @ 0x1043bf78
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x14 of the object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x14; if non-null, calls set_flag_with_notify on it.
 *   set_flag_with_notify is unnamed, so the exact deallocation semantics are unknown, but
 *   the pattern is a conditional release of a single member pointer. No other side effects
 *   are visible.
 * @end */
void free_object_field_at_offset_0x14_1043bf78(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d free_object_at_offset_0x14_1043bf8e @ 0x1043bf8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x14 of the given object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x14; if non-null, passes it to clear_flag2_with_notify
 *   (likely a free/destroy helper). No other side effects. The callee's exact role is
 *   unknown, but the pattern is a conditional release of a sub-object.
 * @end */
void free_object_at_offset_0x14_1043bf8e(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d free_object_field_at_offset_0x14_1043bfa4 @ 0x1043bfa4
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x14 of the given object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x14; if non-null, passes it to set_flag2_with_notify
 *   (likely a free/destroy helper) and returns. No other side effects are visible. The
 *   callee's exact role is unknown, so the operation is described mechanically as
 *   freeing/releasing the referenced object.
 * @end */
void free_object_field_at_offset_0x14_1043bfa4(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d release_object_at_offset_0x14_1043bfba @ 0x1043bfba
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper on the pointer stored at offset 0x14 of the given object if it is non-
 *   null.
 * summary:
 *   Reads the pointer at param_1 + 0x14 and, if it is not NULL, passes it to
 *   clear_flag3_with_notify. The callee's role is unknown, so the operation is described
 *   mechanically as a conditional release/dispatch on a single embedded pointer. No other
 *   side effects are visible.
 * @end */
void release_object_at_offset_0x14_1043bfba(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_set_gpio_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d release_object_at_offset_0x14_1043bfd0 @ 0x1043bfd0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper on the pointer stored at offset 0x14 of the given object if it is non-
 *   null.
 * summary:
 *   Reads the pointer at param_1 + 0x14 and, if it is not NULL, passes it to
 *   set_flag3_with_notify. The callee's role is unknown, so the operation is described
 *   mechanically as a conditional release/dispose of a sub-object. No other side effects
 *   are visible.
 * @end */
void release_object_at_offset_0x14_1043bfd0(int param_1)

{
  if (*(void **)(param_1 + 0x14) != 0) {
    gpio_pin_driver_set_periph_mode((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  }
  return;
}

/* @k10d set_flag_with_fixed_length @ 0x1043bfe6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets a 16-bit value (0 or 0x10) at a fixed offset in a structure via a helper call.
 * summary:
 *   The function takes a pointer and an integer flag. It converts the flag to a 16-bit
 *   value (0x10 if non-zero, 0 if zero) and passes it along with a constant length of 0x10
 *   to sci_strobe_ctrl. The specific role of the helper and the data structure is unknown.
 * @end */
void set_flag_with_fixed_length(void *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = 0x10;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  sci_strobe_ctrl(param_1,uVar1,0x10);
  return;
}

/* @k10d call_helper_with_0xc000_1043bffa @ 0x1043bffa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls sci_strobe_ctrl with the two input parameters and a fixed third argument of
 *   0xc000.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to sci_strobe_ctrl, appending
 *   the constant 0xc000 as the third argument. No local state is modified and no other side
 *   effects are visible in the pseudocode. The role of sci_strobe_ctrl is unknown, so the
 *   camera subsystem cannot be determined.
 * @end */
void call_helper_with_0xc000_1043bffa(void *param_1,ushort param_2)

{
  sci_strobe_ctrl(param_1,param_2,0xc000);
  return;
}

/* @k10d call_helper_with_0xe00 @ 0x1043c008
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to sci_strobe_ctrl, appending the constant 0xe00 as a third
 *   parameter.
 * summary:
 *   A thin wrapper that invokes sci_strobe_ctrl with param_1, param_2, and the fixed value
 *   0xe00. No local state is modified and no other side effects are visible. The role of
 *   sci_strobe_ctrl is unknown, so the subsystem cannot be determined.
 * @end */
void call_helper_with_0xe00(void *param_1,ushort param_2)

{
  sci_strobe_ctrl(param_1,param_2,0xe00);
  return;
}

/* @k10d clear_or_set_flag_in_param1 @ 0x1043c016
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void clear_or_set_flag_in_param1(void *param_1,int param_2)

{
  if (param_2 == 0) {
    **(ushort **)((int)param_1 + 0x18) = **(ushort **)((int)param_1 + 0x18) & 0xff73;
  }
  else {
    sci_strobe_ctrl(param_1,8,8);
  }
  return;
}

/* @k10d set_flag_based_on_param_1043c03a @ 0x1043c03a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Selects a 16-bit value (0 or 0x100) based on param_2 and passes it to a helper.
 * summary:
 *   The function checks if param_2 is zero. If it is, it sets a local ushort to 0;
 *   otherwise, it sets it to 0x100. It then calls sci_strobe_ctrl with param_1, the
 *   selected ushort value, and the constant 0x100. The specific role of sci_strobe_ctrl is
 *   unknown, so the camera subsystem context cannot be determined.
 * @end */
void set_flag_based_on_param_1043c03a(void *param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x100;
  }
  sci_strobe_ctrl(param_1,uVar1,0x100);
  return;
}

/* @k10d set_flag_with_timeout @ 0x1043c054
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets a flag value (0x40 or 0) on param_1 via a helper with a 0x40 timeout.
 * summary:
 *   The function selects a 16-bit value based on param_2: 0x40 if param_2 is non-zero,
 *   otherwise 0. It then calls sci_strobe_ctrl with param_1, the selected value, and a
 *   constant 0x40 as the third argument. The specific role of param_1 and the helper is
 *   unknown, but the pattern suggests configuring a state or flag with a timeout or limit.
 * @end */
void set_flag_with_timeout(void *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = 0x40;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  sci_strobe_ctrl(param_1,uVar1,0x40);
  return;
}

/* @k10d call_helper_with_conditional_flag @ 0x1043c068
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Selects a 16-bit flag value based on param_2 and passes it to a helper function.
 * summary:
 *   The function sets a local ushort to 0x20, or 0 if param_2 is zero. It then calls
 *   sci_strobe_ctrl with param_1, the selected flag, and the constant 0x20. The specific
 *   role of the helper and the meaning of the flag are not determinable from the provided
 *   context.
 * @end */
void call_helper_with_conditional_flag(void *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = 0x20;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  sci_strobe_ctrl(param_1,uVar1,0x20);
  return;
}

/* @k10d clear_bit_2_at_offset_0x18 @ 0x1043c07c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void clear_bit_2_at_offset_0x18(int param_1)

{
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0xfffb;
  return;
}

/* @k10d sci_clear_status @ 0x1043c08c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed clear_status_bits_2_and_7)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears bits 2 and 7 of the 16-bit value at offset 0x18 in the object pointed to by
 *   param_1.
 * summary:
 *   The function performs a bitwise AND with 0xff7b on the ushort located at param_1 +
 *   0x18. This operation clears bit 2 (value 0x0004) and bit 7 (value 0x0080) while
 *   preserving all other bits. No other memory locations are accessed and no functions are
 *   called.
 * @end */
void sci_clear_status(int param_1)

{
  **(ushort **)(param_1 + 0x18) = **(ushort **)(param_1 + 0x18) & 0xff7b;
  return;
}

/* @k10d set_flag_via_helper @ 0x1043c09e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Maps a boolean parameter to 0 or 2 and passes it to a helper function.
 * summary:
 *   The function takes a pointer and an integer. It sets a local variable to 2, or 0 if the
 *   integer is zero. It then calls sci_strobe_ctrl with the pointer, the local variable,
 *   and the constant 2. The specific role of the helper is unknown, but this function acts
 *   as a wrapper that normalizes the second argument to either 0 or 2 before delegation.
 * @end */
void set_flag_via_helper(void *param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = 2;
  if (param_2 == 0) {
    uVar1 = 0;
  }
  sci_strobe_ctrl(param_1,uVar1,2);
  return;
}

/* @k10d set_flag_on_object_1043c0b2 @ 0x1043c0b2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Converts a boolean parameter into a 0/1 value and passes it to a callee with a fixed
 *   third argument.
 * summary:
 *   The function takes an object pointer and an integer, converts the integer to a boolean
 *   (1 if non-zero, else 0), and calls sci_strobe_ctrl with the object, the boolean, and
 *   the constant 1. The specific role of the flag or the object is not determinable from
 *   the pseudocode alone.
 * @end */
void set_flag_on_object_1043c0b2(void *param_1,int param_2)

{
  sci_strobe_ctrl(param_1,(ushort)(param_2 != 0),1);
  return;
}

/* @k10d test_bit2_of_vtable_offset_0x18 @ 0x1043c0c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
bool test_bit2_of_vtable_offset_0x18(int param_1)

{
  return (**(ushort **)(param_1 + 0x18) & 4) != 0;
}

/* @k10d call_helper_with_0x3000 @ 0x1043c0fe
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls sci_strobe_ctrl with the given parameters and a fixed third argument of 0x3000.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to sci_strobe_ctrl, appending
 *   the constant 0x3000 as the third argument. No other operations or side effects are
 *   visible in this function itself.
 * @end */
void call_helper_with_0x3000(void *param_1,ushort param_2)

{
  sci_strobe_ctrl(param_1,param_2,0x3000);
  return;
}

/* @k10d configure_object_with_seven_params_1043c10c @ 0x1043c10c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void configure_object_with_seven_params_1043c10c(void *param_1,uint16_t param_2,uint32_t param_3,uint32_t param_4,
                 uint8_t param_5)

{
  (((vtbl_entry*)(*(int *)((int)param_1 + 4)))[5].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_1 + 4)))[5].adj + (int)param_1,param_2,param_3,param_4);
  **(uint16_t **)((int)param_1 + 0x1c) = param_2;
  call_helper_with_0xe00(param_1,0xe00);
  call_helper_with_0x3000(param_1,param_3);
  set_flag_with_fixed_length(param_1,param_5);
  call_helper_with_0xc000_1043bffa(param_1,0);
  set_flag_via_helper(param_1,1);
  clear_or_set_flag_in_param1(param_1,param_4);
  set_flag_on_object_1043c0b2(param_1,1);
  return;
}

/* @k10d wait_for_sci_transmit_complete @ 0x1043c166
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets a status flag, triggers a transmit operation, and polls until the busy bit clears.
 * summary:
 *   The function writes a status word (param_3 | 2) to offset 0x18 and a data word
 *   (param_2) to offset 0x1c of the object pointed to by param_1. It then calls
 *   sci_strobe_ctrl with arguments (param_1, 1, 1), likely to initiate a transmission. It
 *   enters a busy-wait loop polling the bit 2 (value 4) of the status word at offset 0x18
 *   until it is cleared. Finally, it calls sci_strobe_ctrl with arguments (param_1, 0, 1),
 *   likely to signal completion or reset the state.
 * @end */
void wait_for_sci_transmit_complete(void *param_1,uint16_t param_2,ushort param_3)

{
  ushort uVar1;
  
  /* Bug #17 (d351): Stock FCC emitted a volatile 16-bit full-mask RMW
   * (lduh @r1, r0; and #0xffff0000, r0; or r6, r0; sth r0, @r1) before the write. */
  volatile ushort *ctrl = *(volatile ushort **)((int)param_1 + 0x18);
  (void)*ctrl;
  *ctrl = param_3 | 2;
  **(volatile uint16_t **)((int)param_1 + 0x1c) = param_2;
  sci_strobe_ctrl(param_1,1,1);
  uVar1 = **(volatile ushort **)((int)param_1 + 0x18);
  while ((uVar1 & 4) == 0) {
    uVar1 = **(volatile ushort **)((int)param_1 + 0x18);
  }
  sci_strobe_ctrl(param_1,0,1);
  return;
}

/* @k10d sci_strobe_ctrl @ 0x1043c1b4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed strobe_control_bits)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Updates specific bits in a 16-bit control word at offset 0x18 of an object based on two
 *   input parameters.
 * summary:
 *   The function performs a bitwise operation on the 16-bit value stored at param_1 + 0x18.
 *   It uses param_2 and param_3 to determine which bits to clear and set, with a fixed mask
 *   of 0x84 (bits 2 and 7) influencing the logic. No other memory locations are accessed
 *   and no functions are called.
 * @end */
void sci_strobe_ctrl(void *param_1,ushort param_2,ushort param_3)

{
  **(ushort **)((int)param_1 + 0x18) =
       **(ushort **)((int)param_1 + 0x18) & ((param_3 | 0x84) ^ 0xffff) |
       (param_2 | 0x84) & (param_3 | 0x84);
  return;
}
