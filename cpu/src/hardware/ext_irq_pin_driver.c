/* Target #92 Phase A: ExtIrqPinDriver (cls_105a0828) verbatim consolidation (32 -> 1).
 * 0x1043d4cc..0x1043d8ee from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"
#include "irq_dispatcher.h"
#include "irq_driver_base.h"
#include "rtos_mutex.h"

/* @k10d cls_105a0828_new @ 0x1043d4cc
 * name: verified (structural evidence: heap_alloc(0x12c) when NULL; stores vtable 0x105a0828; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0828 (vtable 0x105a0828, 0x12c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x12c) when NULL; stores vtable 0x105a0828; returns param_1
 * @end */
void * cls_105a0828_new(cls_105a0828 *param_1,uint32_t *param_2)

{
  int iVar1;
  uint8_t uVar2;
  
  if ((param_1 != (cls_105a0828 *)0x0) || (param_1 = (cls_105a0828 *)heap_alloc((void *)300), param_1 != (cls_105a0828 *)0x0)) {
    irq_mux_driver_base_new((IrqMuxDriverBase *)param_1);
    param_1->field_0x4 = 0x105a0828/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a08b8/*ROM*/);
    param_1->field_0x10c = 0;
    param_1->field_0x110 = 0;
    param_1->field_0x114 = 0;
    param_1->field_0x118 = 0;
    param_1->field_0x11c = 0;
    param_1->field_0x120 = 0;
    param_1->field_0x124 = 0;
    param_1->field_0x126 = 0;
    param_1->field_0x127 = 0;
    param_1->field_0x128 = 0;
    iVar1 = param_2[4];
    param_1->field_0x11c = iVar1;
    param_1->field_0x120 = iVar1 << 1;
    param_1->field_0x124 = (short)(3 << ((byte)(iVar1 << 1) & 0xf));
    uVar2 = (uint8_t)(1 << ((byte)iVar1 & 0xf));
    param_1->field_0x126 = uVar2;
    param_1->field_0x127 = uVar2;
    param_1->field_0x110 = param_2[1];
    param_1->field_0x114 = param_2[2];
    param_1->field_0x118 = param_2[3];
    param_1->field_0x10c = *param_2;
    irq_mux_driver_base_register_service((IrqMuxDriverBase *)param_1, param_2[5]);
    irq_mux_driver_base_bind_irq((IrqMuxDriverBase *)param_1,param_2[6]);
    param_1->field_0x128 = param_2[7];
  }
  return (void *)param_1;
}

/* @k10d cls_105a0828_delete @ 0x1043d5b0
 * name: verified (structural evidence: stores vtable 0x105a0828 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0828 (vtable 0x105a0828): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0828 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cls_105a0828_delete(cls_105a0828 *param_1,uint param_2)

{
  if (param_1 != (cls_105a0828 *)0x0) {
    param_1->field_0x4 = 0x105a0828/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a08b8/*ROM*/);
    irq_mux_driver_base_delete((IrqMuxDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_constant_one_1043d5f2 @ 0x1043d5f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t return_constant_one_1043d5f2(void)

{
  return 1;
}

/* @k10d return_true_stub_1043d5f6 @ 0x1043d5f6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_105a0828, which derives from cls_1059e330. No callees are present and no
 *   memory accesses occur, so the specific camera subsystem role cannot be determined from
 *   the code alone.
 * @end */
uint32_t return_true_stub_1043d5f6(void)

{
  return 1;
}

/* @k10d empty_stub_1043d5fa @ 0x1043d5fa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_true_stub_1043d5f6 0x1043d5f6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1043d5fa(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d invoke_virtual_slot_then_helper @ 0x1043d5fc
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object then calls a helper with the object and two
 *   parameters.
 * summary:
 *   The function first performs a virtual call through the vtable at offset 0x84 of the
 *   object pointed to by *(param_1+4), passing the this-adjusted object pointer. It then
 *   calls irq_dispatcher_broadcast ((IrqDispatcher *)(virtual slot 2 of cls_1059e430)) with param_1+8,
 *   param_2, and param_3. The prior note suggests a UART/serial context, but the code
 *   itself only shows two sequential calls with no explicit serial operations visible.
 * @end */
void invoke_virtual_slot_then_helper(cls_105a0828 *param_1,uint32_t param_2,uint32_t param_3)

{
  (((vtbl_entry*)(param_1->field_0x4))[16].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[16].adj,param_2,param_3);
  irq_dispatcher_broadcast((IrqDispatcher *)&param_1->field_0x8, param_2, param_3);
  return;
}

/* @k10d shift_and_call_helper @ 0x1043d62e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Computes a shifted value from param_2 using a 4-bit mask in param_1 and calls a helper
 *   with it.
 * summary:
 *   Reads a 4-bit field from offset 0x120 of the object pointed to by param_1. Shifts
 *   param_2 left by that amount and masks the result with the 16-bit value at offset 0x124.
 *   Passes the masked result and the 0x124 value to update_flag_bits_in_object. The
 *   callee's role is unknown, so the specific subsystem cannot be determined.
 * @end */
void shift_and_call_helper(cls_105a0828 *param_1,int param_2)

{
  update_flag_bits_in_object(param_1,(ushort)(param_2 << ((byte)param_1->field_0x120 & 0xf)) &
                       param_1->field_0x124,param_1->field_0x124);
  return;
}

/* @k10d call_helper_with_shifted_byte_1043d646 @ 0x1043d646
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Extracts a 4-bit field from a struct, shifts it, and passes it with a 16-bit value to a
 *   helper.
 * summary:
 *   The function reads a 32-bit word at offset 0x120 of the object pointed to by param_1,
 *   masks the low nibble, and uses it as a shift amount for zero. It then calls
 *   update_flag_bits_in_object with the object, the resulting zero value, and a 16-bit
 *   value read from offset 0x124. The specific role of the helper and the struct fields is
 *   not determinable from the provided information.
 * @end */
void call_helper_with_shifted_byte_1043d646(cls_105a0828 *param_1)

{
  update_flag_bits_in_object(param_1,(ushort)(0 << ((byte)param_1->field_0x120 & 0xf)),param_1->field_0x124);
  return;
}

/* @k10d call_helper_with_shifted_byte_1043d65e @ 0x1043d65e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Extracts a 4-bit field from an object and calls a helper with it shifted left.
 * summary:
 *   Reads a byte at offset 0x120 of the object pointed to by param_1, masks it with 0xf,
 *   and shifts the result left by that value. It then calls update_flag_bits_in_object with
 *   the object, the shifted value, and a 16-bit value at offset 0x124. The specific role of
 *   the helper and the object fields is not determinable from the available information.
 * @end */
void call_helper_with_shifted_byte_1043d65e(cls_105a0828 *param_1)

{
  update_flag_bits_in_object(param_1,(ushort)(1 << ((byte)param_1->field_0x120 & 0xf)),param_1->field_0x124);
  return;
}

/* @k10d call_helper_with_shifted_byte_1043d676 @ 0x1043d676
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a byte from param_1+0x120, shifts it left by 2, and passes it with a ushort from
 *   param_1+0x124 to update_flag_bits_in_object.
 * summary:
 *   The function extracts a byte at offset 0x120 of the object pointed to by param_1, masks
 *   it to 4 bits, shifts it left by 2, and casts to ushort. It also reads a ushort at
 *   offset 0x124. Both values are passed as the second and third arguments to
 *   update_flag_bits_in_object along with param_1. No other side effects are visible.
 * @end */
void call_helper_with_shifted_byte_1043d676(cls_105a0828 *param_1)

{
  update_flag_bits_in_object(param_1,(ushort)(2 << ((byte)param_1->field_0x120 & 0xf)),param_1->field_0x124);
  return;
}

/* @k10d call_helper_with_shifted_byte_1043d68e @ 0x1043d68e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a byte from param_1+0x120, shifts it left by 3, and passes it with a ushort from
 *   param_1+0x124 to update_flag_bits_in_object.
 * summary:
 *   The function extracts a byte at offset 0x120 from the object pointed to by param_1,
 *   masks it to the lower 4 bits, and shifts it left by 3 to form a ushort. It also reads a
 *   ushort from offset 0x124. Both values are passed as arguments to the callee
 *   update_flag_bits_in_object along with the original pointer. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */
void call_helper_with_shifted_byte_1043d68e(cls_105a0828 *param_1)

{
  update_flag_bits_in_object(param_1,(ushort)(3 << ((byte)param_1->field_0x120 & 0xf)),param_1->field_0x124);
  return;
}

/* @k10d extract_field_from_status_word @ 0x1043d6a6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Extracts a 16-bit field from a status word using a mask and shift stored in a struct.
 * summary:
 *   Calls read_offset_0x110 to obtain a status or data word. Reads a 16-bit mask from
 *   offset 0x124 and a shift amount (masked to 5 bits) from offset 0x120 of the object
 *   pointed to by param_1. Returns the extracted 16-bit field. The specific subsystem is
 *   not identifiable from the code alone.
 * @end */
uint extract_field_from_status_word(cls_105a0828 *param_1)

{
  uint uVar1;
  
  uVar1 = read_offset_0x110((int)(param_1)/* B-3: stock r4 = param_1 */);
  return (int)(uVar1 & (ushort)param_1->field_0x124) >> (param_1->field_0x120 & 0x1fU) & 0xffff;
}

/* @k10d call_helper_with_byte_at_offset_0x126 @ 0x1043d6c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper with param_1, zero, and the byte at offset 0x126 of param_1.
 * summary:
 *   Reads a single byte from offset 0x126 of the object pointed to by param_1 and passes
 *   it, along with param_1 and a zero constant, to update_byte_field_in_object. The
 *   function acts as a thin wrapper around that callee. No other side effects are visible
 *   in the pseudocode.
 * @end */
void call_helper_with_byte_at_offset_0x126(cls_105a0828 *param_1)

{
  update_byte_field_in_object(param_1,0,param_1->field_0x126);
  return;
}

/* @k10d toggle_byte_and_call_helper @ 0x1043d6d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Conditionally inverts a byte at offset 0x118 of a struct and calls a helper with a
 *   duplicated byte value.
 * summary:
 *   If param_2 is non-zero, the function writes the bitwise NOT of the byte at offset 0x127
 *   of param_1 into the pointer at offset 0x118. It then calls update_byte_field_in_object
 *   with param_1 and the byte at offset 0x126 passed twice as the second and third
 *   arguments. The role of the struct and the helper is not determinable from the provided
 *   information.
 * @end */
void toggle_byte_and_call_helper(cls_105a0828 *param_1,int param_2)

{
  if (param_2 != 0) {
    *(byte *)param_1->field_0x118 = param_1->field_0x127 ^ 0xff;
  }
  update_byte_field_in_object(param_1,param_1->field_0x126,param_1->field_0x126);
  return;
}

/* @k10d invoke_virtual_slot_and_toggle_byte @ 0x1043d6fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void invoke_virtual_slot_and_toggle_byte(cls_105a0828 *param_1,uint32_t param_2,int param_3)

{
  (((vtbl_entry*)(param_1->field_0x4))[6].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[6].adj,param_2,param_3);
  if (param_3 != 0) {
    *(byte *)param_1->field_0x118 = param_1->field_0x127 ^ 0xff;
  }
  update_byte_field_in_object(param_1,param_1->field_0x126,param_1->field_0x126);
  return;
}

/* @k10d test_flag_against_byte_mask @ 0x1043d73c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if a bit from an unknown status byte is set in a byte at offset 0x126 of
 *   param_1.
 * summary:
 *   Calls read_byte_at_offset_0x114 to obtain a byte value, then bitwise-ANDs it with the
 *   byte located at param_1 + 0x126. Returns a boolean indicating whether any common bits
 *   are set. The specific meaning of the status byte and the struct field at 0x126 is not
 *   determinable from the provided pseudocode and unknown callee.
 * @end */
bool test_flag_against_byte_mask(cls_105a0828 *param_1)

{
  byte bVar1;
  
  bVar1 = read_byte_at_offset_0x114((uint32_t)param_1);
  return (bVar1 & param_1->field_0x126) != 0;
}

/* @k10d invert_byte_at_offset_0x127 @ 0x1043d758
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void invert_byte_at_offset_0x127(cls_105a0828 *param_1)

{
  *(byte *)param_1->field_0x118 = param_1->field_0x127 ^ 0xff;
  return;
}

/* @k10d FUN_1043d76c @ 0x1043d76c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 126_companion_spi_driver (address-natural: after invert_byte_at_offset_0x127 0x1043d758)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool FUN_1043d76c(int param_1)

{
  return (**(byte **)(param_1 + 0x118) & *(byte *)(param_1 + 0x127)) != 0;
}

/* @k10d free_pointer_at_offset_0x10c_1043d782 @ 0x1043d782
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x10c of the given object if it is non-null.
 * summary:
 *   Checks the pointer at param_1 + 0x10c; if non-null, passes it to clear_flag_with_notify
 *   (likely a free/destroy helper) and returns. No other side effects are visible.
 * @end */
void free_pointer_at_offset_0x10c_1043d782(int param_1)

{
  if (*(void **)(param_1 + 0x10c) != 0) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10c)));
  }
  return;
}

/* @k10d free_pointer_at_offset_0x10c_1043d79a @ 0x1043d79a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Frees the pointer stored at offset 0x10c of the given object if it is non-null.
 * summary:
 *   Reads the pointer at param_1 + 0x10c and, if it is not NULL, passes it to
 *   set_flag_with_notify. The callee's role is unknown, so the operation is described
 *   mechanically as a conditional free/dispose of a single member pointer. No other fields
 *   are touched.
 * @end */
void free_pointer_at_offset_0x10c_1043d79a(int param_1)

{
  if (*(void **)(param_1 + 0x10c) != 0) {
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10c)));
  }
  return;
}

/* @k10d clear_flag_if_active @ 0x1043d7b2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed release_pointer_at_offset_0x10c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls clear_flag2_with_notify on the pointer stored at offset 0x10c of param_1 if it is
 *   non-null.
 * summary:
 *   Reads the pointer at param_1+0x10c. If it is not NULL, passes it as the sole argument
 *   to clear_flag2_with_notify. The callee's role is unknown, so the operation is described
 *   mechanically as a conditional call on a struct field. No other side effects are
 *   visible.
 * @end */
void clear_flag_if_active(void *obj)

{
  void *companion = *(void **)((int)obj + 0x10c);
  if (companion != 0) {
    gpio_pin_driver_set_input((GpioPinDriver *)(void *)companion);
  }
  return;
}

/* @k10d free_pointer_at_offset_0x10c_1043d7ca @ 0x1043d7ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void free_pointer_at_offset_0x10c_1043d7ca(int param_1)

{
  if (*(void **)(param_1 + 0x10c) != 0) {
    gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x10c)));
  }
  return;
}

/* @k10d test_flag_clear_if_active @ 0x1043d7e2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_pointer_at_offset_0x10c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns false if the pointer at offset 0x10c is null, otherwise returns the result of
 *   calling test_flag_clear on that pointer.
 * summary:
 *   The function dereferences param_1 at offset 0x10c. If the value is NULL, it returns
 *   false. If non-NULL, it passes that pointer to test_flag_clear and returns the boolean
 *   result. The specific role of the object at 0x10c and the check performed by
 *   test_flag_clear are not determinable from the provided context.
 * @end */
bool test_flag_clear_if_active(void *obj)

{
    void *sub_obj = *(void **)((int)obj + 0x10c);
    bool result;

    if (sub_obj == 0) {
        result = false;
    }
    else {
        result = gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)sub_obj);
    }
    return result;
}

/* @k10d test_flag_set_if_active @ 0x1043d800
 * name: earlier (carried from an earlier Ghidra session, not re-verified)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns true if the flag object at param_1+0x10c is non-null and its underlying flag is
 *   set.
 * summary:
 *   Checks whether the pointer at offset 0x10c of the passed object is null; if so returns
 *   false. Otherwise calls test_flag_set on that pointer and returns its boolean result.
 *   The caller context (cpucom_request_line_asserted) suggests this tests a GPIO/handshake
 *   flag state, but the callee test_flag_set is unnamed so the exact flag semantics are not
 *   independently confirmed.
 * @end */
bool test_flag_set_if_active(void *param_1)

{
  bool bVar1;
  
  if (*(void **)((int)param_1 + 0x10c) == 0) {
    bVar1 = false;
  }
  else {
    bVar1 = gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)((int)param_1 + 0x10c)));
  }
  return bVar1;
}

/* @k10d call_helper_on_struct_field_1043d81e @ 0x1043d81e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void call_helper_on_struct_field_1043d81e(void *param_1)

{
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)(*(uint32_t **)((int)param_1 + 0x128)));
  return;
}

/* @k10d call_helper_on_struct_field_1043d832 @ 0x1043d832
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x128 of param_1 to
 *   check_kernel_call_success_10459d88.
 * summary:
 *   The function dereferences param_1, reads the 4-byte value at offset 0x128, and passes
 *   it as the sole argument to check_kernel_call_success_10459d88. It acts as a thin
 *   wrapper or thunk that forwards a specific member of a structure to another routine. No
 *   other side effects or state modifications are visible in the pseudocode.
 * @end */
void call_helper_on_struct_field_1043d832(void *param_1)

{
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)(*(uint32_t **)((int)param_1 + 0x128)));
  return;
}

/* @k10d update_flag_bits_in_object @ 0x1043d846
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void update_flag_bits_in_object(void *param_1,ushort param_2,ushort param_3)

{
  call_helper_on_struct_field_1043d81e(param_1);
  **(ushort **)((int)param_1 + 0x110) =
       **(ushort **)((int)param_1 + 0x110) & (param_3 ^ 0xffff) | param_2 & param_3;
  call_helper_on_struct_field_1043d832(param_1);
  return;
}

/* @k10d read_offset_0x110 @ 0x1043d874
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint16_t read_offset_0x110(int param_1)

{
  return **(uint16_t **)(param_1 + 0x110);
}

/* @k10d update_byte_field_in_object @ 0x1043d87e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a byte at offset 0x114 of param_1, merges it with param_2 using param_3 as a
 *   mask, and writes the result back.
 * summary:
 *   The function calls call_helper_on_struct_field_1043d81e before and
 *   call_helper_on_struct_field_1043d832 after modifying a byte in the object pointed to by
 *   param_1. The modification uses param_3 as a bitmask to select which bits of the byte at
 *   offset 0x114 are replaced by the corresponding bits from param_2. The specific roles of
 *   the surrounding functions and the object structure are not determinable from the
 *   provided information.
 * @end */
void update_byte_field_in_object(void *param_1,byte param_2,byte param_3)

{
  call_helper_on_struct_field_1043d81e(param_1);
  **(byte **)((int)param_1 + 0x114) =
       **(byte **)((int)param_1 + 0x114) & (param_3 ^ 0xff) | param_2 & param_3;
  call_helper_on_struct_field_1043d832(param_1);
  return;
}

/* @k10d read_byte_at_offset_0x114 @ 0x1043d8aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint8_t read_byte_at_offset_0x114(int param_1)

{
  return **(uint8_t **)(param_1 + 0x114);
}

/* @k10d initialize_eight_word_struct @ 0x1043d8b4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Zeroes an 8-word (0x20 byte) structure, allocating it from the heap if the input
 *   pointer is NULL.
 * summary:
 *   Accepts a pointer to an 8-word block; if NULL, allocates 0x20 bytes via heap_alloc.
 *   Zeroes all 8 words of the block. The return value (r4) holds the valid pointer to the
 *   zeroed block, though the function is typed void. Called as virtual slot 2 of
 *   cls_105a08e0.
 * @end */
void initialize_eight_word_struct(uint32_t *param_1)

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

/* @k10d free_heap_block_if_flagged_1043d8ee @ 0x1043d8ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
void free_heap_block_if_flagged_1043d8ee(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

