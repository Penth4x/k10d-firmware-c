/* Target #104 Phase A: SpiRegDriver (cls_105a0f08) verbatim consolidation (123 -> 1).
 * 0x104434d2..0x1044411a (NDX-2240 AFE / Sony CCD Timing Generator SPI register driver, owned by SpiRegSubsysMgr)
 * consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "irq_driver_base.h"
#include "service_registry.h"
#include "gpio_pin_driver.h"
#include "spi_port_driver.h"

/* @k10d cls_105a0f08_new @ 0x104434d2
 * name: verified (structural evidence: heap_alloc(0x88) when NULL; stores vtable 0x105a0f08; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0f08 (vtable 0x105a0f08, 0x88 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x88) when NULL; stores vtable 0x105a0f08; returns param_1
 * @end */

int cls_105a0f08_new(cls_105a0f08 *param_1)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  void *pvVar4;
  uint32_t uVar5;
  
  if ((param_1 != (cls_105a0f08 *)0x0) || (param_1 = (cls_105a0f08 *)heap_alloc((void *)0x88), param_1 != (cls_105a0f08 *)0x0)) {
    irq_source_driver_base_new((IrqSourceDriverBase *)param_1);
    param_1->field_0x4 = 0x105a0f08/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a0f30/*ROM*/);
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)&((uint32_t *)&(param_1->field_0x8))[2]));
    pvVar3 = (void *)service_registry_get_instance();
    pvVar4 = (void *)service_registry_lookup(pvVar3,0x2c);
    param_1->field_0x1c = (uintptr_t)(pvVar4);
    uVar5 = service_registry_lookup(pvVar3,0x2a);
    param_1->field_0x20 = uVar5;
    uVar5 = service_registry_lookup(pvVar3,0xb4);
    *(uint32_t *)&param_1->field_0x18 = uVar5;
    iVar1 = 0;
    param_1->field_0x83 = 0;
    param_1->field_0x84 = 0;
    iVar2 = 0x1e;
    do {
      ((uint8_t *)((uint8_t *)param_1 + 0x24))[iVar1] = 0;
      ((uint8_t *)((uint8_t *)param_1 + 0x25))[iVar1] = 0;
      ((uint8_t *)((uint8_t *)param_1 + 0x26))[iVar1] = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 3;
    } while (-1 < iVar2);
    param_1->field_0x81 = 0;
    param_1->field_0x82 = 0x80;
    irq_source_driver_base_register_service((IrqSourceDriverBase *)(&param_1->base_1059e2b8),0xa9);
  }
  return (int)param_1;
}

/* @k10d cls_105a0f08_delete @ 0x10443598
 * name: verified (structural evidence: stores vtable 0x105a0f08 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0f08 (vtable 0x105a0f08): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0f08 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a0f08_delete(cls_105a0f08 *param_1,uint param_2)

{
  if (param_1 != (cls_105a0f08 *)0x0) {
    param_1->field_0x4 = 0x105a0f08/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = (uint32_t)((void *)0x105a0f30/*ROM*/);
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x8))[2]), 2);
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_four_initializers_104435e8 @ 0x104435e8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes four consecutive helper functions, passing the same pointer argument to each.
 * summary:
 *   The function takes a single void pointer and forwards it to four callees (0x10443e3c,
 *   0x10443e72, 0x10443e96, 0x10443eba) in sequence. No local state is modified and no
 *   return value is produced. The specific roles of the callees are unknown, so the overall
 *   subsystem cannot be determined.
 * @end */

void call_four_initializers_104435e8(void *param_1)

{
  call_helper_on_field_2c_10443e3c(param_1);
  call_helper_on_object_field_10443e72(param_1);
  call_helper_on_field_0x20_10443e96(param_1);
  call_subobject_method_at_offset_0x20(param_1);
  return;
}

/* @k10d copy_bytes_into_struct_offset @ 0x10443628
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void copy_bytes_into_struct_offset(void *param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  *(uint8_t *)((int)param_1 + 0x24) = 0;
  iVar2 = 1;
  if (1 < param_3) {
    iVar1 = param_3 + -4;
    iVar3 = iVar2;
    if (2 < iVar1) {
      do {
        *(uint8_t *)((int)param_1 + iVar3 + 0x24) = *(uint8_t *)(iVar3 + param_2);
        *(uint8_t *)((int)param_1 + iVar3 + 0x25) = *(uint8_t *)(iVar3 + 1 + param_2);
        iVar2 = iVar3 + 3;
        iVar1 = iVar1 + -3;
        *(uint8_t *)((int)param_1 + iVar3 + 0x26) = *(uint8_t *)(iVar3 + 2 + param_2);
        iVar3 = iVar2;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      *(uint8_t *)((int)param_1 + iVar2 + 0x24) = *(uint8_t *)(iVar2 + param_2);
      iVar2 = iVar2 + 1;
    }
  }
  return;
}

/* @k10d init_struct_with_copy_and_flag @ 0x1044367a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies 0x5d bytes into a struct field and sets a flag byte at offset 0x83.
 * summary:
 *   Calls write_byte_pairs_to_stream to copy 0x5d bytes from DAT_105a0ea8 into the memory
 *   at param_1 + 0x24. Then sets the byte at param_1 + 0x83 to 1. The specific role of the
 *   struct or the flag is not determinable from the pseudocode alone.
 * @end */

void init_struct_with_copy_and_flag(int param_1)

{
  write_byte_pairs_to_stream(param_1,&DAT_105a0ea8/*ROM*/,(byte *)(param_1 + 0x24),0x5d);
  *(uint8_t *)(param_1 + 0x83) = 1;
  return;
}

/* @k10d call_helper_with_zero_104436a0 @ 0x104436a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_helper_with_zero_104436a0(void *param_1)

{
  call_helper_with_constant_0x11(param_1,0);
  return;
}

/* @k10d call_helper_with_flag_one_104436aa @ 0x104436aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void call_helper_with_flag_one_104436aa(void *param_1)

{
  call_helper_with_constant_0x11(param_1,1);
  return;
}

/* @k10d dispatch_on_flag_param @ 0x104436b4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls one of two adjacent helper functions based on whether the second integer
 *   parameter is zero.
 * summary:
 *   The function branches on param_2. If param_2 is 0, it calls
 *   call_helper_with_zero_104436a0 with param_1; otherwise it calls
 *   call_helper_with_flag_one_104436aa with param_1. The callees are unnamed, so the
 *   specific subsystem behavior is not determinable from this code alone.
 * @end */

void dispatch_on_flag_param(void *param_1,int param_2)

{
  if (param_2 == 0) {
    call_helper_with_zero_104436a0(param_1);
  }
  else {
    call_helper_with_flag_one_104436aa(param_1);
  }
  return;
}

/* @k10d dispatch_on_zero_flag @ 0x104436c8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls one of two helper functions depending on whether the second argument is zero.
 * summary:
 *   The function takes a pointer and an integer flag. If the flag is zero, it calls
 *   call_helper_on_field_0x20_10443e96 with the pointer; otherwise, it calls
 *   call_helper_on_field_0x20_10443e84 with the pointer cast to an integer. The specific
 *   roles of the callees are unknown, so the function acts as a simple conditional
 *   dispatcher.
 * @end */

void dispatch_on_zero_flag(void *param_1,int param_2)

{
  if (param_2 == 0) {
    call_helper_on_field_0x20_10443e96(param_1);
  }
  else {
    call_helper_on_field_0x20_10443e84((int)param_1);
  }
  return;
}

/* @k10d call_single_helper_with_param_104436da @ 0x104436da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its single integer argument to call_helper_on_field_0x20_10443e84 and returns.
 * summary:
 *   A one-line wrapper that invokes call_helper_on_field_0x20_10443e84 with param_1 and
 *   returns void. No local state, no side effects beyond the callee. The callee's role is
 *   unknown, so the wrapper's subsystem cannot be determined from its own code.
 * @end */

void call_single_helper_with_param_104436da(int param_1)

{
  call_helper_on_field_0x20_10443e84(param_1);
  return;
}

/* @k10d call_single_helper_with_param_104436e2 @ 0x104436e2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its single pointer argument to call_helper_on_field_0x20_10443e96 and returns.
 * summary:
 *   A one-line wrapper that passes param_1 to the callee call_helper_on_field_0x20_10443e96
 *   and returns void. No local state, no side effects beyond the callee. The callee's role
 *   is unknown, so no camera-subsystem term is applied.
 * @end */

void call_single_helper_with_param_104436e2(void *param_1)

{
  call_helper_on_field_0x20_10443e96(param_1);
  return;
}

/* @k10d set_bit5_at_offset_0x2a @ 0x104436ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets or clears bit 5 of the byte at offset 0x2a in the object pointed to by param_1.
 * summary:
 *   The function reads the byte at param_1 + 0x2a. If param_2 is zero, it clears bit 5
 *   (mask 0xdf); otherwise it sets bit 5 (mask 0xdf | 0x20). It then calls
 *   call_helper_with_fixed_args_104437e0 with the object pointer and the modified byte
 *   value, likely to write the value back or trigger an update. The specific role of the
 *   flag at offset 0x2a is not determinable from the pseudocode alone.
 * @end */

void set_bit5_at_offset_0x2a(void *param_1,int param_2)

{
  byte bVar1;
  
  if (param_2 == 0) {
    bVar1 = *(byte *)((int)param_1 + 0x2a) & 0xdf;
  }
  else {
    bVar1 = *(byte *)((int)param_1 + 0x2a) & 0xdf | 0x20;
  }
  call_helper_with_fixed_args_104437e0(param_1,(uint)bVar1);
  return;
}

/* @k10d call_single_helper_10443718 @ 0x10443718
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards two arguments to a single callee and returns.
 * summary:
 *   The function takes a pointer and an undefined4 value and immediately passes them to
 *   call_helper_with_fixed_args_104438ea. It performs no other operations, local state
 *   changes, or side effects. It acts as a thin wrapper or trampoline around the callee.
 * @end */

void call_single_helper_10443718(void *param_1,uint32_t param_2)

{
  call_helper_with_fixed_args_104438ea(param_1,param_2);
  return;
}

/* @k10d clamp_and_write_byte_field @ 0x10443720
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void clamp_and_write_byte_field(void *param_1,int param_2)

{
  uint uVar1;
  
  *(signed char *)((int)param_1 + 0x81) = (signed char)param_2;
  if (param_2 < 1) {
    uVar1 = ((uint)*(byte *)((int)param_1 + 0x82) + *(signed char *)((int)param_1 + 0x81) * -2) - 0x80;
  }
  else {
    uVar1 = *(signed char *)((int)param_1 + 0x81) * 2 + (uint)*(byte *)((int)param_1 + 0x82);
  }
  if (0xff < (int)uVar1) {
    uVar1 = 0xff;
  }
  call_helper_with_fixed_args_104438ea(param_1,uVar1 & 0xff);
  return;
}

/* @k10d call_helper_on_field_0x20_10443768 @ 0x10443768
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x20 of param_1 to test_flag_set.
 * summary:
 *   The function dereferences param_1 + 0x20 and passes that value as the sole argument to
 *   test_flag_set. No other operations, side effects, or flags are visible in the
 *   pseudocode. The role of test_flag_set is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */

void call_helper_on_field_0x20_10443768(int param_1)

{
  gpio_pin_driver_is_high((const GpioPinDriver *)(const void *)(uintptr_t)(*(void **)(param_1 + 0x20)));
  return;
}

/* @k10d call_helper_with_constant_0x11 @ 0x1044378c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Forwards its two arguments to write_byte_to_device_register with a fixed second
 *   argument of 0x11 and a fixed fourth argument of 0.
 * summary:
 *   This is a thin wrapper that calls write_byte_to_device_register(param_1, 0x11, param_2,
 *   0). It does not perform any local computation or memory access beyond passing through
 *   the caller's first and second parameters. The role of write_byte_to_device_register is
 *   unknown, so the specific subsystem cannot be determined from this function alone.
 * @end */

void call_helper_with_constant_0x11(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x11,param_2,0);
  return;
}

/* @k10d call_helper_with_fixed_args_1044379a @ 0x1044379a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, constant 4, param_2, and constant 1.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register, inserting the constant values 4 and 1 as the second and
 *   fourth parameters. No other operations, state changes, or side effects are visible in
 *   the pseudocode. The role of the callee is unknown, so the wrapper's specific subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_fixed_args_1044379a(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,4,param_2,1);
  return;
}

/* @k10d call_helper_with_fixed_args_104437a8 @ 0x104437a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, constant 5, the second argument, and
 *   constant 2.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register, inserting the literal constants 5 and 2 as the second
 *   and fourth arguments. No other logic, state changes, or side effects are visible in
 *   this function itself. The role of the callee is unknown, so the camera subsystem cannot
 *   be determined.
 * @end */

void call_helper_with_fixed_args_104437a8(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,5,param_2,2);
  return;
}

/* @k10d call_helper_with_fixed_args_104437b6 @ 0x104437b6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, constant 0x10, param_2, and constant 3.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register, inserting the constant 0x10 as the second argument and
 *   the constant 3 as the fourth argument. It performs no other operations and returns
 *   void. The role of the callee is unknown, so the specific subsystem cannot be
 *   determined.
 * @end */

void call_helper_with_fixed_args_104437b6(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x10,param_2,3);
  return;
}

/* @k10d call_helper_with_30_and_4 @ 0x104437c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper passing param_1, constant 0x1e, param_2, and constant 4.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register, inserting the constants 0x1e (30) and 4 as the second
 *   and fourth parameters. No other logic, state changes, or side effects are visible in
 *   this function itself.
 * @end */

void call_helper_with_30_and_4(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x1e,param_2,4);
  return;
}

/* @k10d call_helper_with_fixed_args_104437d2 @ 0x104437d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, constant 0x1f, param_2, and constant 5.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to write_byte_to_device_register
 *   along with two fixed constants (0x1f and 5). No other logic, state changes, or side
 *   effects are visible in this function itself. The role of the callee is unknown, so the
 *   camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_104437d2(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x1f,param_2,5);
  return;
}

/* @k10d call_helper_with_fixed_args_104437e0 @ 0x104437e0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first argument, a constant 0x20, the second argument,
 *   and a constant 6.
 * summary:
 *   This function is a thin wrapper that forwards its two parameters to
 *   write_byte_to_device_register, inserting the constant 0x20 as the second argument and 6
 *   as the fourth argument. It performs no other operations or state changes.
 * @end */

void call_helper_with_fixed_args_104437e0(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x20,param_2,6);
  return;
}

/* @k10d call_helper_with_fixed_args_104437ee @ 0x104437ee
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, constant 0x21, param_2, and constant 7.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0x21 and 7). No other
 *   operations, memory accesses, or side effects are visible in the pseudocode. The role of
 *   the callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_104437ee(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x21,param_2,7);
  return;
}

/* @k10d call_helper_with_constant_0x22 @ 0x104437fc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function passing param_1, the constant 0x22, param_2, and 8.
 * summary:
 *   This function is a thin wrapper that invokes write_byte_to_device_register with four
 *   arguments: the first parameter, the immediate value 0x22 (34), the second parameter,
 *   and the immediate value 8. It performs no other operations and returns void. The
 *   specific role of the callee is unknown, so the behavior is described mechanically.
 * @end */

void call_helper_with_constant_0x22(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x22,param_2,8);
  return;
}

/* @k10d call_helper_with_fixed_args_1044380a @ 0x1044380a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, constant 0x23, param_2, and constant 9.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0x23 and 9). No other
 *   operations, side effects, or state changes are visible in the pseudocode. The role of
 *   the callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_1044380a(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x23,param_2,9);
  return;
}

/* @k10d call_helper_with_fixed_args_10443818 @ 0x10443818
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, constant 0x24, param_2, and constant 10.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0x24 and 10). It performs
 *   no other operations and returns immediately after the call. The specific role of the
 *   helper is unknown as it is not named.
 * @end */

void call_helper_with_fixed_args_10443818(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x24,param_2,10);
  return;
}

/* @k10d call_helper_with_fixed_args_10443826 @ 0x10443826
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x25, param_2, and 0xb as fixed arguments.
 * summary:
 *   This function is a thin wrapper that forwards its two input parameters to
 *   write_byte_to_device_register along with the constant values 0x25 and 0xb. It performs
 *   no other operations and returns immediately after the call. The specific role of the
 *   helper and the meaning of the constants are not determinable from this code alone.
 * @end */

void call_helper_with_fixed_args_10443826(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x25,param_2,0xb);
  return;
}

/* @k10d call_helper_with_fixed_args_10443834 @ 0x10443834
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x26, param_2, and 0xc as fixed arguments.
 * summary:
 *   This function is a thin wrapper that forwards its two input parameters to
 *   write_byte_to_device_register along with the constant values 0x26 and 0xc. It performs
 *   no other operations and returns immediately after the call. The specific role of the
 *   helper and the meaning of the constants are not determinable from this pseudocode
 *   alone.
 * @end */

void call_helper_with_fixed_args_10443834(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x26,param_2,0xc);
  return;
}

/* @k10d call_helper_with_fixed_args_10443842 @ 0x10443842
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x27, param_2, and 0xd as fixed arguments.
 * summary:
 *   This function is a thin wrapper that forwards its two input parameters to
 *   write_byte_to_device_register along with two constant values (0x27 and 0xd). It
 *   performs no other operations and returns immediately after the call. The specific role
 *   of the helper and the meaning of the constants are not determinable from this code
 *   alone.
 * @end */

void call_helper_with_fixed_args_10443842(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x27,param_2,0xd);
  return;
}

/* @k10d call_helper_with_fixed_args_10443850 @ 0x10443850
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x28, param_2, and 0xe as fixed arguments.
 * summary:
 *   This function is a thin wrapper that forwards its two input parameters to
 *   write_byte_to_device_register along with two constant values (0x28 and 0xe). It
 *   performs no other operations and returns immediately after the call. The specific role
 *   of the callee is unknown, so the wrapper's behavior is described mechanically.
 * @end */

void call_helper_with_fixed_args_10443850(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x28,param_2,0xe);
  return;
}

/* @k10d call_helper_with_fixed_args_1044385e @ 0x1044385e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper passing param_1, constant 0x29, param_2, and constant 0xf.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register, inserting the fixed constants 0x29 and 0xf as the second
 *   and fourth parameters. No other logic, state changes, or side effects are visible in
 *   this function itself. The role of the callee is unknown, so the specific subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_fixed_args_1044385e(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x29,param_2,0xf);
  return;
}

/* @k10d call_helper_with_fixed_args_1044386c @ 0x1044386c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, 0x2a, the second argument, and 0x10.
 * summary:
 *   Thin wrapper that forwards param_1 and param_2 to write_byte_to_device_register with
 *   the constant middle arguments 0x2a and 0x10. No other logic, state changes, or side
 *   effects are visible in this function itself.
 * @end */

void call_helper_with_fixed_args_1044386c(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x2a,param_2,0x10);
  return;
}

/* @k10d call_helper_with_fixed_args_1044387a @ 0x1044387a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, 0x2f, the second argument, and 0x11.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register with two fixed constants (0x2f and 0x11) inserted as the
 *   second and fourth arguments. No other operations, state changes, or side effects are
 *   visible in the pseudocode. The role of the callee is unknown, so the camera subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_fixed_args_1044387a(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x2f,param_2,0x11);
  return;
}

/* @k10d call_helper_with_fixed_args_10443888 @ 0x10443888
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x60, param_2, and 0x12.
 * summary:
 *   Thin wrapper that forwards its two arguments to write_byte_to_device_register with two
 *   fixed constants (0x60 and 0x12). No other operations or side effects are visible in
 *   this function.
 * @end */

void call_helper_with_fixed_args_10443888(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x60,param_2,0x12);
  return;
}

/* @k10d call_helper_with_fixed_args_10443896 @ 0x10443896
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first argument, a fixed 0x61, the second argument, and
 *   a fixed 0x13.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register, inserting the constant 0x61 as the second argument and
 *   0x13 as the fourth argument. No other logic or side effects are visible in this
 *   function itself.
 * @end */

void call_helper_with_fixed_args_10443896(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x61,param_2,0x13);
  return;
}

/* @k10d call_helper_with_0x62_0x14 @ 0x104438a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x62, param_2, and 0x14 as arguments.
 * summary:
 *   This function is a thin wrapper that forwards its two input parameters to
 *   write_byte_to_device_register along with the constants 0x62 and 0x14. No other
 *   operations, memory accesses, or state changes are visible in the pseudocode. The role
 *   of the callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_0x62_0x14(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x62,param_2,0x14);
  return;
}

/* @k10d call_helper_with_fixed_args_104438b2 @ 0x104438b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, the constant 99, param_2, and the constant 0x15.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to write_byte_to_device_register
 *   along with two fixed constants (99 and 0x15). No other logic, state changes, or side
 *   effects are visible in this function itself. The role of the callee is unknown, so the
 *   camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_104438b2(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,99,param_2,0x15);
  return;
}

/* @k10d call_helper_with_fixed_args_104438c0 @ 0x104438c0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, the constant 100, param_2, and 0x16.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to write_byte_to_device_register
 *   along with the fixed constants 100 and 0x16. No other operations, state changes, or
 *   side effects are visible in this function itself. The role of the callee is unknown, so
 *   the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_104438c0(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,100,param_2,0x16);
  return;
}

/* @k10d call_helper_with_fixed_args_104438ce @ 0x104438ce
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x65, param_2, and 0x17 as fixed arguments.
 * summary:
 *   This is a thin wrapper that forwards its two parameters to
 *   write_byte_to_device_register along with two hardcoded constants (0x65 and 0x17). No
 *   other logic, state changes, or side effects are visible in this function itself. The
 *   role of the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_104438ce(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x65,param_2,0x17);
  return;
}

/* @k10d call_helper_with_fixed_args_104438dc @ 0x104438dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x70, param_2, and 0x18.
 * summary:
 *   Thin wrapper that forwards its two arguments to write_byte_to_device_register with two
 *   fixed constants (0x70 and 0x18) inserted as the second and fourth parameters. No other
 *   logic, state changes, or side effects are visible in this function itself.
 * @end */

void call_helper_with_fixed_args_104438dc(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x70,param_2,0x18);
  return;
}

/* @k10d call_helper_with_fixed_args_104438ea @ 0x104438ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first argument, a fixed 0x8e, the second argument, and
 *   a fixed 0x19.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register, inserting the constant values 0x8e and 0x19 as the
 *   second and fourth arguments respectively. It performs no other operations or state
 *   changes.
 * @end */

void call_helper_with_fixed_args_104438ea(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x8e,param_2,0x19);
  return;
}

/* @k10d call_helper_with_fixed_args_104438f8 @ 0x104438f8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x90, param_2, and 0x1a.
 * summary:
 *   Thin wrapper that forwards its two arguments to write_byte_to_device_register along
 *   with the constants 0x90 and 0x1a. No other logic, loops, or side effects are visible in
 *   this function. The role of the callee is unknown, so no camera subsystem can be
 *   inferred.
 * @end */

void call_helper_with_fixed_args_104438f8(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x90,param_2,0x1a);
  return;
}

/* @k10d call_helper_with_fixed_args_10443906 @ 0x10443906
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first argument, a fixed 0x91, the second argument, and
 *   a fixed 0x1b.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register, inserting the constant values 0x91 and 0x1b as the
 *   second and fourth arguments respectively. No other logic or state manipulation is
 *   visible in the pseudocode.
 * @end */

void call_helper_with_fixed_args_10443906(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x91,param_2,0x1b);
  return;
}

/* @k10d call_helper_with_fixed_args_10443914 @ 0x10443914
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x92, param_2, and 0x1c.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the constants 0x92 and 0x1c. No other
 *   operations or side effects are visible in the pseudocode. The role of the callee is
 *   unknown, so the subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443914(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x92,param_2,0x1c);
  return;
}

/* @k10d call_helper_with_fixed_args_10443922 @ 0x10443922
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, a fixed 0x93, the second argument,
 *   and a fixed 0x1d.
 * summary:
 *   Thin wrapper that forwards param_1 and param_2 to write_byte_to_device_register with
 *   two hardcoded constants (0x93 and 0x1d). No other logic, no side effects beyond the
 *   callee. The callee's role is unknown, so no camera subsystem can be inferred.
 * @end */

void call_helper_with_fixed_args_10443922(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x93,param_2,0x1d);
  return;
}

/* @k10d call_helper_with_fixed_args_10443930 @ 0x10443930
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x94, param_2, and 0x1e.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the constants 0x94 and 0x1e. No other
 *   operations or side effects are visible in the pseudocode. The role of the callee is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443930(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x94,param_2,0x1e);
  return;
}

/* @k10d call_helper_with_fixed_args_1044393e @ 0x1044393e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0x9f, param_2, and 0x1f.
 * summary:
 *   Thin wrapper that forwards its two arguments to write_byte_to_device_register with two
 *   fixed constants (0x9f and 0x1f) inserted as the second and fourth parameters. No other
 *   logic, state changes, or side effects are visible in this function itself.
 * @end */

void call_helper_with_fixed_args_1044393e(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0x9f,param_2,0x1f);
  return;
}

/* @k10d call_helper_with_fixed_args_1044394c @ 0x1044394c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xa0, param_2, and 0x20.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the constants 0xa0 and 0x20. No other
 *   operations, memory accesses, or state changes are visible in the pseudocode. The role
 *   of the callee is unknown, so the wrapper's specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_1044394c(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xa0,param_2,0x20);
  return;
}

/* @k10d call_helper_with_fixed_args_1044395a @ 0x1044395a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xa1, param_2, and 0x21.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0xa1 and 0x21). It
 *   performs no other operations and returns immediately. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_1044395a(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xa1,param_2,0x21);
  return;
}

/* @k10d call_helper_with_fixed_args_10443968 @ 0x10443968
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xa2, param_2, and 0x22.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0xa2 and 0x22). No other
 *   logic, state changes, or side effects are visible in the pseudocode. The role of the
 *   callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443968(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xa2,param_2,0x22);
  return;
}

/* @k10d call_helper_with_fixed_args_10443976 @ 0x10443976
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xa3, param_2, and 0x23 as fixed arguments.
 * summary:
 *   This function is a thin wrapper that forwards its two input parameters to
 *   write_byte_to_device_register along with two constant values (0xa3 and 0x23). It
 *   performs no other operations and returns immediately after the call. The specific role
 *   of the helper and the meaning of the constants are not determinable from this
 *   pseudocode alone.
 * @end */

void call_helper_with_fixed_args_10443976(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xa3,param_2,0x23);
  return;
}

/* @k10d call_helper_with_fixed_args_10443984 @ 0x10443984
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, constant 0xa4, param_2, and constant 0x24.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to write_byte_to_device_register
 *   along with two fixed constants (0xa4 and 0x24). No other logic, state changes, or side
 *   effects are visible in this function itself. The role of the callee is unknown, so the
 *   camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443984(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xa4,param_2,0x24);
  return;
}

/* @k10d call_helper_with_fixed_args_10443992 @ 0x10443992
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, 0xa5, the second argument, and 0x25.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register with two fixed constants (0xa5 and 0x25) inserted as the
 *   second and fourth arguments. No other logic, state changes, or side effects are visible
 *   in this function itself. The role of the callee is unknown, so the camera subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443992(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xa5,param_2,0x25);
  return;
}

/* @k10d call_helper_with_fixed_args_104439a0 @ 0x104439a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xa6, param_2, and 0x26.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0xa6 and 0x26). No other
 *   logic, loops, or side effects are present. The role of the callee is unknown, so the
 *   camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_104439a0(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xa6,param_2,0x26);
  return;
}

/* @k10d call_helper_with_fixed_args_104439ae @ 0x104439ae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xa7, param_2, and 0x27.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the constant values 0xa7 and 0x27. No other
 *   operations, memory accesses, or side effects are visible in the pseudocode. The role of
 *   the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_104439ae(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xa7,param_2,0x27);
  return;
}

/* @k10d call_helper_with_fixed_offsets_104439bc @ 0x104439bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper passing the first argument, a 0xa8 offset, the second argument,
 *   and a 0x28 offset.
 * summary:
 *   This is a thin wrapper that forwards its two parameters to
 *   write_byte_to_device_register along with the constant values 0xa8 and 0x28. No other
 *   logic, state changes, or side effects are visible in this function itself. The role of
 *   the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_offsets_104439bc(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xa8,param_2,0x28);
  return;
}

/* @k10d call_helper_with_fixed_args_104439ca @ 0x104439ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, 0xa9, the second argument, and 0x29.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register with the fixed constants 0xa9 and 0x29 inserted as the
 *   second and fourth arguments. No other operations, state changes, or side effects are
 *   visible in this function itself. The role of the callee is unknown, so the camera
 *   subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_104439ca(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xa9,param_2,0x29);
  return;
}

/* @k10d call_helper_with_fixed_args_104439d8 @ 0x104439d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xaa, param_2, and 0x2a.
 * summary:
 *   Thin wrapper that forwards its two arguments to write_byte_to_device_register along
 *   with the constants 0xaa and 0x2a. No local state is modified and no return value is
 *   used. The role of the callee is unknown, so the camera subsystem cannot be inferred.
 * @end */

void call_helper_with_fixed_args_104439d8(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xaa,param_2,0x2a);
  return;
}

/* @k10d call_helper_with_fixed_args_104439e6 @ 0x104439e6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xab, param_2, and 0x2b.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the constant values 0xab and 0x2b. No other
 *   operations, memory accesses, or state changes are visible in the pseudocode. The role
 *   of the callee is unknown, so the subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_104439e6(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xab,param_2,0x2b);
  return;
}

/* @k10d call_helper_with_fixed_offsets_104439f4 @ 0x104439f4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xac, param_2, and 0x2c as fixed arguments.
 * summary:
 *   This is a thin wrapper that forwards its two parameters to
 *   write_byte_to_device_register along with two constant values (0xac and 0x2c). No other
 *   logic, loops, or state changes are visible in this function. The role of the callee is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_offsets_104439f4(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xac,param_2,0x2c);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a02 @ 0x10443a02
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xb0, param_2, and 0x2d.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0xb0 and 0x2d). No other
 *   logic, state changes, or side effects are visible in the pseudocode. The role of the
 *   callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443a02(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xb0,param_2,0x2d);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a10 @ 0x10443a10
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xb1, param_2, and 0x2e as fixed arguments.
 * summary:
 *   This function is a thin wrapper that forwards its two input parameters to
 *   write_byte_to_device_register along with two constant values (0xb1 and 0x2e). It
 *   performs no other operations and returns immediately after the call. The specific role
 *   of the helper and the meaning of the constants are not determinable from this code
 *   alone.
 * @end */

void call_helper_with_fixed_args_10443a10(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xb1,param_2,0x2e);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a1e @ 0x10443a1e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, a fixed 0xb2, the second argument,
 *   and a fixed 0x2f.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register, inserting the constant 0xb2 as the second parameter and
 *   0x2f as the fourth. No other logic, state changes, or side effects are visible in this
 *   function itself. The role of the callee is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */

void call_helper_with_fixed_args_10443a1e(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xb2,param_2,0x2f);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a2c @ 0x10443a2c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first argument, a constant 0xb3, the second argument,
 *   and a constant 0x30.
 * summary:
 *   This function is a thin wrapper that forwards its two parameters to
 *   write_byte_to_device_register, inserting the constant 0xb3 as the second argument and
 *   0x30 as the fourth argument. No other operations or side effects are visible in the
 *   pseudocode. The specific role of the callee is unknown, so the wrapper's behavior is
 *   described mechanically.
 * @end */

void call_helper_with_fixed_args_10443a2c(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xb3,param_2,0x30);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a3a @ 0x10443a3a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xb4, param_2, and 0x31.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0xb4 and 0x31). No other
 *   operations or side effects are visible in the pseudocode. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443a3a(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xb4,param_2,0x31);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a48 @ 0x10443a48
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first argument, a fixed value 0xb5, the second
 *   argument, and a fixed value 0x32.
 * summary:
 *   This function is a thin wrapper that forwards its two parameters to
 *   write_byte_to_device_register, inserting the constant 0xb5 as the second argument and
 *   0x32 as the fourth argument. No other operations or side effects are visible in the
 *   pseudocode.
 * @end */

void call_helper_with_fixed_args_10443a48(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xb5,param_2,0x32);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a56 @ 0x10443a56
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xb6, param_2, and 0x33.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the fixed constants 0xb6 and 0x33. It performs
 *   no other operations and returns immediately after the call. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443a56(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xb6,param_2,0x33);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a64 @ 0x10443a64
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, constant 0xb7, the second argument,
 *   and constant 0x34.
 * summary:
 *   Thin wrapper that forwards param_1 and param_2 to write_byte_to_device_register with
 *   two fixed integer constants (0xb7 and 0x34). No other logic, no side effects visible in
 *   this function. The role of the callee is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */

void call_helper_with_fixed_args_10443a64(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xb7,param_2,0x34);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a72 @ 0x10443a72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, a 0xb8 constant, the second argument,
 *   and a 0x35 constant.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register, inserting the fixed constants 0xb8 and 0x35 as the
 *   second and fourth arguments. No other logic, state changes, or side effects are visible
 *   in this function itself. The role of write_byte_to_device_register is unknown, so the
 *   camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443a72(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xb8,param_2,0x35);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a80 @ 0x10443a80
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, 0xb9, the second argument, and 0x36.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register with two fixed constants (0xb9 and 0x36). No other logic,
 *   state changes, or side effects are visible in this function itself. The role of the
 *   callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443a80(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xb9,param_2,0x36);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a8e @ 0x10443a8e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xba, param_2, and 0x37 as fixed arguments.
 * summary:
 *   This function is a thin wrapper that forwards its two input parameters to
 *   write_byte_to_device_register, inserting the constant values 0xba and 0x37 as the
 *   second and fourth arguments. No other operations, memory accesses, or state changes are
 *   visible in the pseudocode. The role of the callee is unknown, so the specific subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443a8e(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xba,param_2,0x37);
  return;
}

/* @k10d call_helper_with_fixed_args_10443a9c @ 0x10443a9c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, 0xbb, the second argument, and 0x38.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register, inserting the constant 0xbb as the second parameter and
 *   0x38 as the fourth. No other logic, state changes, or side effects are visible in this
 *   function itself. The role of the callee is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */

void call_helper_with_fixed_args_10443a9c(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xbb,param_2,0x38);
  return;
}

/* @k10d call_helper_with_fixed_args_10443aaa @ 0x10443aaa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xbc, param_2, and 0x39.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0xbc and 0x39). No other
 *   operations, memory accesses, or side effects are visible in the pseudocode. The role of
 *   the callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443aaa(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xbc,param_2,0x39);
  return;
}

/* @k10d call_helper_with_fixed_args_10443ab8 @ 0x10443ab8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xbd, param_2, and 0x3a as fixed arguments.
 * summary:
 *   This function is a thin wrapper that forwards its two input parameters to
 *   write_byte_to_device_register, inserting the constant values 0xbd and 0x3a as the
 *   second and fourth arguments. No other operations, state changes, or side effects are
 *   visible in the pseudocode. The role of the callee is unknown, so the specific subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443ab8(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xbd,param_2,0x3a);
  return;
}

/* @k10d call_helper_with_fixed_args_10443ac6 @ 0x10443ac6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xbe, param_2, and 0x3b.
 * summary:
 *   Thin wrapper that forwards its two arguments to write_byte_to_device_register along
 *   with the constants 0xbe and 0x3b. No other logic, side effects, or state changes are
 *   visible in this function. The role of the callee is unknown, so the camera subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443ac6(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xbe,param_2,0x3b);
  return;
}

/* @k10d call_helper_with_fixed_args_10443ad4 @ 0x10443ad4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first two parameters and two fixed constants.
 * summary:
 *   This function is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register, inserting the constant 0xbf as the second argument and
 *   0x3c as the fourth argument. It performs no other operations or side effects.
 * @end */

void call_helper_with_fixed_args_10443ad4(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xbf,param_2,0x3c);
  return;
}

/* @k10d call_helper_with_fixed_args_10443ae2 @ 0x10443ae2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xc0, param_2, and 0x3d.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the constants 0xc0 and 0x3d. No other
 *   operations or side effects are visible in the pseudocode. The role of the callee is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443ae2(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xc0,param_2,0x3d);
  return;
}

/* @k10d call_helper_with_fixed_args_10443af0 @ 0x10443af0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, 0xc1, the second argument, and 0x3e.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register with two fixed constants (0xc1 and 0x3e) inserted as the
 *   second and fourth arguments. No other operations, state changes, or side effects are
 *   visible in this function itself. The role of the callee is unknown, so the camera
 *   subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443af0(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xc1,param_2,0x3e);
  return;
}

/* @k10d call_helper_with_fixed_args_10443afe @ 0x10443afe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, constant 0xc2, param_2, and constant 0x3f.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register, inserting the fixed constants 0xc2 and 0x3f as the
 *   second and fourth parameters. No other logic, state changes, or side effects are
 *   visible in this function itself.
 * @end */

void call_helper_with_fixed_args_10443afe(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xc2,param_2,0x3f);
  return;
}

/* @k10d call_helper_with_fixed_args_10443b0c @ 0x10443b0c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, constant 0xc3, the second argument,
 *   and constant 0x40.
 * summary:
 *   Thin wrapper that forwards param_1 and param_2 to write_byte_to_device_register with
 *   two fixed constants (0xc3 and 0x40). No other logic, no side effects visible in this
 *   function. The role of the callee is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */

void call_helper_with_fixed_args_10443b0c(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xc3,param_2,0x40);
  return;
}

/* @k10d call_helper_with_fixed_args_10443b1a @ 0x10443b1a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, 0xc4, the second argument, and 0x41.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register with two fixed constants (0xc4 and 0x41) inserted as the
 *   second and fourth arguments. No other operations, state changes, or side effects are
 *   visible in this function itself. The role of the callee is unknown, so the camera
 *   subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443b1a(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xc4,param_2,0x41);
  return;
}

/* @k10d call_helper_with_fixed_args_10443b28 @ 0x10443b28
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, 0xc5, the second argument, and 0x42.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register with two additional fixed constants (0xc5 and 0x42). No
 *   other operations, state changes, or side effects are visible in this function itself.
 *   The role of the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443b28(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xc5,param_2,0x42);
  return;
}

/* @k10d call_helper_with_fixed_args_10443b36 @ 0x10443b36
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xc6, param_2, and 0x43.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the constants 0xc6 and 0x43. No other
 *   operations, memory accesses, or state changes are visible in the pseudocode. The role
 *   of the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443b36(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xc6,param_2,0x43);
  return;
}

/* @k10d call_helper_with_fixed_args_10443b44 @ 0x10443b44
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, the constant 199, param_2, and the constant
 *   0x44.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to write_byte_to_device_register
 *   along with two fixed constants (199 and 0x44). No other logic, state changes, or side
 *   effects are visible in this function itself. The role of the callee is unknown, so the
 *   camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443b44(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,199,param_2,0x44);
  return;
}

/* @k10d call_helper_with_fixed_args_10443b52 @ 0x10443b52
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, the constant 200, param_2, and 0x45.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to write_byte_to_device_register
 *   along with the fixed values 200 and 0x45. No other logic, state changes, or side
 *   effects are visible in this function itself. The role of the callee is unknown, so the
 *   camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443b52(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,200,param_2,0x45);
  return;
}

/* @k10d call_helper_with_fixed_args_10443b60 @ 0x10443b60
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, 0xc9, the second argument, and 0x46.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register with two fixed constants (0xc9 and 0x46) inserted as the
 *   second and fourth arguments. No other logic, state changes, or side effects are visible
 *   in this function itself. The role of the callee is unknown, so the camera subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443b60(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xc9,param_2,0x46);
  return;
}

/* @k10d call_helper_with_fixed_args_10443b6e @ 0x10443b6e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xca, param_2, and 0x47.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the constants 0xca and 0x47. No other
 *   operations or side effects are visible in the pseudocode. The role of the callee is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443b6e(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xca,param_2,0x47);
  return;
}

/* @k10d call_helper_with_fixed_args_10443b7c @ 0x10443b7c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, constant 0xcb, param_2, and constant 0x48.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to write_byte_to_device_register
 *   along with two fixed constants (0xcb and 0x48). No other logic, loops, or side effects
 *   are present in this function. The role of the callee is unknown, so the camera
 *   subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443b7c(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xcb,param_2,0x48);
  return;
}

/* @k10d call_helper_with_fixed_args_10443b8a @ 0x10443b8a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xcc, param_2, and 0x49.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two hardcoded constants (0xcc and 0x49). It
 *   performs no other operations and returns void. The role of the callee is unknown, so
 *   the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443b8a(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xcc,param_2,0x49);
  return;
}

/* @k10d call_helper_with_fixed_args_10443b98 @ 0x10443b98
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xcd, param_2, and 0x4a.
 * summary:
 *   Thin wrapper that forwards its two arguments to write_byte_to_device_register along
 *   with the constants 0xcd and 0x4a. No other logic, state changes, or side effects are
 *   visible in this function. The role of the callee is unknown, so the camera subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443b98(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xcd,param_2,0x4a);
  return;
}

/* @k10d call_helper_with_fixed_args_10443ba6 @ 0x10443ba6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xce, param_2, and 0x4b.
 * summary:
 *   Thin wrapper that forwards its two arguments to write_byte_to_device_register along
 *   with the constants 0xce and 0x4b. No other logic, state changes, or side effects are
 *   visible in this function. The role of the callee is unknown, so the camera subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443ba6(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xce,param_2,0x4b);
  return;
}

/* @k10d call_helper_with_fixed_args_10443bb4 @ 0x10443bb4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xcf, param_2, and 0x4c.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the fixed constants 0xcf and 0x4c. No other
 *   operations, memory accesses, or side effects are visible in the pseudocode. The role of
 *   the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443bb4(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xcf,param_2,0x4c);
  return;
}

/* @k10d call_helper_with_fixed_args_10443bc2 @ 0x10443bc2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xd0, param_2, and 0x4d.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register, inserting the constant 0xd0 as the second argument and
 *   0x4d as the fourth. No other operations or side effects are visible in the pseudocode.
 *   The role of the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443bc2(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xd0,param_2,0x4d);
  return;
}

/* @k10d call_helper_with_fixed_args_10443bd0 @ 0x10443bd0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xd1, param_2, and 0x4e.
 * summary:
 *   Thin wrapper that forwards its two arguments to write_byte_to_device_register along
 *   with the constants 0xd1 and 0x4e. No other logic, loops, or side effects are visible in
 *   this function. The role of the callee is unknown, so the camera subsystem cannot be
 *   determined.
 * @end */

void call_helper_with_fixed_args_10443bd0(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xd1,param_2,0x4e);
  return;
}

/* @k10d call_helper_with_fixed_args_10443bde @ 0x10443bde
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xd2, param_2, and 0x4f.
 * summary:
 *   Thin wrapper that forwards its two arguments to write_byte_to_device_register along
 *   with the constants 0xd2 and 0x4f. No other operations or side effects are visible in
 *   this function.
 * @end */

void call_helper_with_fixed_args_10443bde(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xd2,param_2,0x4f);
  return;
}

/* @k10d call_helper_with_fixed_args_10443bec @ 0x10443bec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, constant 0xd3, param_2, and constant 0x50.
 * summary:
 *   This is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register, inserting the fixed constants 0xd3 and 0x50 as the
 *   second and fourth parameters. No other logic, state changes, or side effects are
 *   visible in this function itself. The role of the callee is unknown, so the camera
 *   subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443bec(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xd3,param_2,0x50);
  return;
}

/* @k10d call_helper_with_fixed_args_10443bfa @ 0x10443bfa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xd4, param_2, and 0x51.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0xd4 and 0x51). No other
 *   operations or side effects are visible in the pseudocode. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443bfa(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xd4,param_2,0x51);
  return;
}

/* @k10d call_helper_with_fixed_args_10443c08 @ 0x10443c08
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xd5, param_2, and 0x52.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0xd5 and 0x52). No other
 *   operations, side effects, or state changes are visible in the pseudocode. The role of
 *   the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443c08(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xd5,param_2,0x52);
  return;
}

/* @k10d call_helper_with_fixed_args_10443c16 @ 0x10443c16
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing the first argument, 0xd6, the second argument, and 0x53.
 * summary:
 *   This is a thin wrapper that forwards param_1 and param_2 to
 *   write_byte_to_device_register, inserting the constant 0xd6 as the second parameter and
 *   0x53 as the fourth. No other logic, state changes, or side effects are visible in this
 *   function itself. The role of the underlying helper is unknown, so the camera subsystem
 *   cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443c16(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xd6,param_2,0x53);
  return;
}

/* @k10d call_helper_with_fixed_args_10443c24 @ 0x10443c24
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xd7, param_2, and 0x54.
 * summary:
 *   The function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the constants 0xd7 and 0x54. No other
 *   operations or side effects are visible in the pseudocode. The role of the callee is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443c24(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xd7,param_2,0x54);
  return;
}

/* @k10d call_helper_with_fixed_args_10443c32 @ 0x10443c32
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xd8, param_2, and 0x55.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants, 0xd8 and 0x55. No other
 *   operations or side effects are visible in the pseudocode. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443c32(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xd8,param_2,0x55);
  return;
}

/* @k10d call_helper_with_fixed_args_10443c40 @ 0x10443c40
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xd9, param_2, and 0x56.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with two fixed constants (0xd9 and 0x56). No other
 *   operations, memory accesses, or side effects are visible in the pseudocode. The role of
 *   the callee is unknown, so the specific subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443c40(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xd9,param_2,0x56);
  return;
}

/* @k10d call_helper_with_fixed_args_10443c4e @ 0x10443c4e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first argument, a fixed 0xda value, the second
 *   argument, and a fixed 0x57 value.
 * summary:
 *   This function is a thin wrapper that forwards its two parameters to
 *   write_byte_to_device_register, inserting the constant 0xda as the second argument and
 *   0x57 as the fourth argument. It performs no other operations or side effects. The
 *   specific role of the underlying helper is unknown as it is not named.
 * @end */

void call_helper_with_fixed_args_10443c4e(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xda,param_2,0x57);
  return;
}

/* @k10d call_helper_with_fixed_args_10443c5c @ 0x10443c5c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first argument, a fixed 0xdb value, the second
 *   argument, and a fixed 0x58 value.
 * summary:
 *   This function is a thin wrapper that forwards its two parameters to
 *   write_byte_to_device_register, inserting the constant 0xdb as the second argument and
 *   0x58 as the fourth argument. No other operations or side effects are visible in the
 *   pseudocode. The specific role of the callee is unknown, so the wrapper's behavior is
 *   described mechanically.
 * @end */

void call_helper_with_fixed_args_10443c5c(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xdb,param_2,0x58);
  return;
}

/* @k10d call_helper_with_fixed_args_10443c6a @ 0x10443c6a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xdc, param_2, and 0x59.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the constants 0xdc and 0x59. No other
 *   operations or side effects are visible in the pseudocode. The role of the callee is
 *   unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_fixed_args_10443c6a(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xdc,param_2,0x59);
  return;
}

/* @k10d call_helper_with_two_constants @ 0x10443c78
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xdd, param_2, and 0x5a.
 * summary:
 *   The function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register along with the fixed constants 0xdd and 0x5a. No other
 *   operations, side effects, or state changes are visible in the pseudocode. The role of
 *   the callee is unknown, so the camera subsystem cannot be determined.
 * @end */

void call_helper_with_two_constants(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xdd,param_2,0x5a);
  return;
}

/* @k10d call_helper_with_fixed_args_10443c86 @ 0x10443c86
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a single helper passing param_1, 0xde, param_2, and 0x5b.
 * summary:
 *   This function is a thin wrapper that forwards its two arguments to
 *   write_byte_to_device_register, inserting the constant values 0xde and 0x5b as the
 *   second and fourth parameters. No other operations or side effects are visible in the
 *   pseudocode. The role of the callee is unknown, so the specific subsystem cannot be
 *   determined.
 * @end */

void call_helper_with_fixed_args_10443c86(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xde,param_2,0x5b);
  return;
}

/* @k10d call_helper_with_fixed_args_10443c94 @ 0x10443c94
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with the first argument, a fixed 0xdf value, the second
 *   argument, and a fixed 0x5c value.
 * summary:
 *   This function is a thin wrapper that forwards its two parameters to
 *   write_byte_to_device_register, inserting the constant 0xdf as the second argument and
 *   0x5c as the fourth argument. It performs no other operations or side effects. The
 *   specific role of the underlying helper is unknown.
 * @end */

void call_helper_with_fixed_args_10443c94(void *param_1,uint32_t param_2)

{
  write_byte_to_device_register(param_1,0xdf,param_2,0x5c);
  return;
}

/* @k10d call_five_methods_on_object_field @ 0x10443ca2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes five helper functions in sequence on the object pointer stored at offset 0x18
 *   of param_1.
 * summary:
 *   The function dereferences param_1 + 0x18 to obtain a sub-object pointer and passes it
 *   as the first argument to five callees (write_three_words_to_param,
 *   invoke_callback_at_offset_0x10, call_helper_on_field_0x18_104407ea,
 *   update_status_word_bits_10440498, set_bit_2_in_word_at_offset_0x20). The second
 *   parameter param_2 is forwarded only to update_status_word_bits_10440498. The sequence
 *   suggests a multi-step state transition or initialization routine on a specific
 *   component of the parent object.
 * @end */

void call_five_methods_on_object_field(void *param_1,int param_2)

{
  spi_port_driver_reset_regs(*(SpiPortDriver **)((int)param_1 + 0x18));
  spi_port_driver_pin0_set_periph_mode(*(SpiPortDriver **)((int)param_1 + 0x18));
  call_helper_on_field_0x18_104407ea(*(void **)((int)param_1 + 0x18));
  spi_port_driver_configure_mode(*(SpiPortDriver **)((int)param_1 + 0x18),param_2);
  spi_port_driver_set_ctrl_bit2(*(SpiPortDriver **)((int)param_1 + 0x18));
  return;
}

/* @k10d call_seven_helpers_on_subobject @ 0x10443cee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes seven helper functions in sequence, each receiving the pointer stored at offset
 *   0x18 of the input object.
 * summary:
 *   The function dereferences param_1 + 0x18 to obtain a sub-object pointer and passes it
 *   to seven callees (write_three_words_to_param,
 *   invoke_object_method_at_offset_0x10_104406b8,
 *   invoke_object_method_at_offset_0x10_10440712, call_subroutine_on_field_0x10,
 *   invoke_object_method_at_offset_0x18_10440820,
 *   invoke_object_method_at_offset_0x18_1044087a, call_subroutine_on_field_0x18_104407d8)
 *   in a fixed order. No return values are used and no other state is modified. The
 *   specific roles of the callees are unknown, so the camera subsystem cannot be
 *   determined.
 * @end */

void call_seven_helpers_on_subobject(void *param_1)

{
  spi_port_driver_reset_regs(*(SpiPortDriver **)((int)param_1 + 0x18));
  spi_port_driver_pin0_set_data(*(SpiPortDriver **)((int)param_1 + 0x18));
  invoke_object_method_at_offset_0x10_10440712(*(void **)((int)param_1 + 0x18));
  spi_port_driver_pin0_set_gpio_mode(*(SpiPortDriver **)((int)param_1 + 0x18));
  invoke_object_method_at_offset_0x18_10440820(*(void **)((int)param_1 + 0x18));
  invoke_object_method_at_offset_0x18_1044087a(*(void **)((int)param_1 + 0x18));
  call_subroutine_on_field_0x18_104407d8(*(void **)((int)param_1 + 0x18));
  return;
}

/* @k10d write_byte_to_device_register @ 0x10443d4e
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a byte to a device register at a specified offset using a transaction sequence
 *   with polling.
 * summary:
 *   The function initializes a transaction, writes the target offset and data byte to a
 *   sub-object at offset 0x18, and polls for completion. It updates a status byte at
 *   param_1+0x24+param_4 and sets a flag at 0x84 based on the data value if the offset is
 *   zero. The specific communication protocol is not identifiable from the code.
 * @end */

void write_byte_to_device_register(void *param_1,uint8_t param_2,byte param_3,int param_4)

{
  int iVar1;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)((int)param_1 + 0x10)));
  *(byte *)((int)param_1 + param_4 + 0x24) = param_3;
  call_five_methods_on_object_field(param_1,0x400b);
  call_helper_on_field_2c_10443e4e(param_1);
  spi_write_byte(*(SpiPortDriver **)((int)param_1 + 0x18),param_2);
  spi_start_xfer(*(SpiPortDriver **)((int)param_1 + 0x18));
  iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)((int)param_1 + 0x18));
  while (iVar1 == 0) {
    iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)((int)param_1 + 0x18));
  }
  spi_port_driver_clear_rx_flag(*(SpiPortDriver **)((int)param_1 + 0x18));
  spi_write_byte(*(SpiPortDriver **)((int)param_1 + 0x18),param_3);
  spi_start_xfer(*(SpiPortDriver **)((int)param_1 + 0x18));
  iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)((int)param_1 + 0x18));
  while (iVar1 == 0) {
    iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)((int)param_1 + 0x18));
  }
  spi_port_driver_clear_rx_flag(*(SpiPortDriver **)((int)param_1 + 0x18));
  call_helper_on_field_2c_10443e3c(param_1);
  call_seven_helpers_on_subobject(param_1);
  if (param_4 == 0) {
    if ((param_3 & 3) == 1) {
      *(uint8_t *)((int)param_1 + 0x84) = 1;
    }
    else {
      *(uint8_t *)((int)param_1 + 0x84) = 0;
    }
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)((int)param_1 + 0x10)));
  return;
}

/* @k10d call_helper_on_field_2c_10443e3c @ 0x10443e3c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer at offset 0x1c of the object and passes it to a single helper
 *   function.
 * summary:
 *   The function takes an object pointer, dereferences the member at offset 0x1c, and calls
 *   set_flag_with_notify with that value. It is a thin wrapper that forwards a specific
 *   object field to a callee. No other side effects or state modifications are visible in
 *   the pseudocode.
 * @end */

void call_helper_on_field_2c_10443e3c(cls_105a0f08 *obj)

{
  /* Forward the object's field_0x1c (a 32-bit pointer) to the notify helper. */
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((void *)obj->field_0x1c));
  return;
}

/* @k10d call_helper_on_field_2c_10443e4e @ 0x10443e4e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x1c of param_1 to clear_flag_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x1c and passes that value as the sole argument to
 *   clear_flag_with_notify. It performs no other operations and returns void. The role of
 *   clear_flag_with_notify is unknown, so the specific subsystem behavior cannot be
 *   determined.
 * @end */

void call_helper_on_field_2c_10443e4e(void *param_1)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x1c)));
  return;
}

/* @k10d release_object_at_offset_0x1c_10443e60 @ 0x10443e60
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x1c of param_1 to clear_flag2_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x1c and passes that value as the sole argument to
 *   clear_flag2_with_notify. No other operations or side effects are visible in the
 *   pseudocode. The role of clear_flag2_with_notify is unknown, so the specific subsystem
 *   cannot be determined.
 * @end */

void release_object_at_offset_0x1c_10443e60(int param_1)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x1c)));
  return;
}

/* @k10d call_helper_on_object_field_10443e72 @ 0x10443e72
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x1c of the given object to a helper function.
 * summary:
 *   The function dereferences param_1, reads the pointer at offset 0x1c, and passes it as
 *   the sole argument to set_flag2_with_notify. It is called as virtual method slot 3 of
 *   class cls_105a0f08. No other side effects or state modifications are visible in the
 *   pseudocode.
 * @end */

void call_helper_on_object_field_10443e72(void *param_1)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x1c)));
  return;
}

/* @k10d call_helper_on_field_0x20_10443e84 @ 0x10443e84
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x20 of the object in param_1 to
 *   set_flag_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x20 and passes that value as the sole argument to
 *   set_flag_with_notify. It performs no other operations and returns void. The role of
 *   set_flag_with_notify and the object layout are unknown, so the specific subsystem
 *   cannot be determined.
 * @end */

void call_helper_on_field_0x20_10443e84(int param_1)

{
  gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x20)));
  return;
}

/* @k10d call_helper_on_field_0x20_10443e96 @ 0x10443e96
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the pointer at offset 0x20 of param_1 and passes it to clear_flag_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x20 to obtain a pointer and forwards it as the
 *   sole argument to clear_flag_with_notify. It is invoked as virtual method slot 3 of
 *   class cls_105a0f08 and by three other nearby functions. No other side effects or
 *   globals are touched in this function.
 * @end */

void call_helper_on_field_0x20_10443e96(cls_105a0f08 *obj)

{
  gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((void *)obj->field_0x20));
  return;
}

/* @k10d call_helper_on_field_0x20_10443ea8 @ 0x10443ea8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Passes the pointer stored at offset 0x20 of param_1 to clear_flag2_with_notify.
 * summary:
 *   The function dereferences param_1 + 0x20 and forwards that value as the sole argument
 *   to clear_flag2_with_notify. No other operations, side effects, or state changes are
 *   visible in the pseudocode. The role of clear_flag2_with_notify is unknown, so the
 *   camera subsystem cannot be determined.
 * @end */

void call_helper_on_field_0x20_10443ea8(int param_1)

{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(*(void **)(param_1 + 0x20)));
  return;
}

/* @k10d call_subobject_method_at_offset_0x20 @ 0x10443eba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on the object pointer stored at offset 0x20 of the given structure.
 * summary:
 *   The function dereferences param_1, reads the pointer at offset 0x20, and passes it as
 *   the sole argument to set_flag2_with_notify. It acts as a thin wrapper or virtual-method
 *   trampoline for a sub-object field. No other side effects or globals are touched.
 * @end */

void call_subobject_method_at_offset_0x20(void *param_1)

{
  gpio_pin_driver_set_output((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x20)));
  return;
}

/* @k10d write_byte_pairs_to_stream @ 0x10443ecc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes pairs of bytes from two source buffers to a stream object in a loop.
 * summary:
 *   The function initializes a stream object (param_1) via
 *   call_five_methods_on_object_field and call_kernel_with_short_id. It then iterates
 *   param_4-1 times, writing a byte from param_2 and a byte from param_3 to the stream
 *   handle at param_1+0x18 using spi_write_byte, with intermediate state updates via
 *   spi_start_xfer, check_status_bit_0x800, and clear_bit_10_of_word_at_offset_0x20. It
 *   finalizes the stream with call_seven_helpers_on_subobject and sets a flag at
 *   param_1+0x84 based on the low bits of the first byte in param_3.
 * @end */

void write_byte_pairs_to_stream(int param_1,void *param_2,byte *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x10)));
  iVar2 = 1;
  call_five_methods_on_object_field((void *)param_1,0x400b);
  if (1 < param_4) {
    do {
      call_helper_on_field_2c_10443e4e((void *)param_1);
      spi_write_byte(*(SpiPortDriver **)(param_1 + 0x18),*(uint8_t *)((int)param_2 + iVar2));
      spi_start_xfer(*(SpiPortDriver **)(param_1 + 0x18));
      iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)(param_1 + 0x18));
      while (iVar1 == 0) {
        iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)(param_1 + 0x18));
      }
      spi_port_driver_clear_rx_flag(*(SpiPortDriver **)(param_1 + 0x18));
      spi_write_byte(*(SpiPortDriver **)(param_1 + 0x18),param_3[iVar2]);
      spi_start_xfer(*(SpiPortDriver **)(param_1 + 0x18));
      iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)(param_1 + 0x18));
      while (iVar1 == 0) {
        iVar1 = spi_port_driver_is_rx_ready(*(SpiPortDriver **)(param_1 + 0x18));
      }
      spi_port_driver_clear_rx_flag(*(SpiPortDriver **)(param_1 + 0x18));
      call_helper_on_field_2c_10443e3c((void *)param_1);
      iVar2 = iVar2 + 1;
    } while (iVar2 < param_4);
  }
  call_seven_helpers_on_subobject((void *)param_1);
  if ((*param_3 & 3) == 1) {
    *(uint8_t *)(param_1 + 0x84) = 1;
  }
  else {
    *(uint8_t *)(param_1 + 0x84) = 0;
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x10)));
  return;
}

/* @k10d return_constant_one_10444112 @ 0x10444112
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_10444112(void)

{
  return 1;
}

/* @k10d return_true_stub_10444116 @ 0x10444116
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_105a13c8, which derives from cls_1059e2e0. No callees are present and no
 *   memory accesses occur.
 * @end */

uint32_t return_true_stub_10444116(void)

{
  return 1;
}

/* @k10d empty_stub_1044411a @ 0x1044411a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_true_stub_10444116 0x10444116)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1044411a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
