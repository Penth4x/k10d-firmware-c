/* Target #109 Phase A: ImgpEngineScheduler (cls_105d48e4) verbatim consolidation (24 -> 1).
 * 0x104fe10e..0x104ff2f1 (Milbeaut M-4 2D IMGP Engine A/B/C job scheduler)
 * consolidated from cpu/src/263_keypad_gpio_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_imgp_c_driver.h"
#include "prime_imgp_a_driver.h"
#include "prime_imgp_b_driver.h"
#include "ae_ev_offset_control_ops.h"
#include "object_base.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"
#include "rtos_semaphore.h"
#include "service_registry.h"

/* @k10d cls_105d48e4_new @ 0x104fe10e
 * name: verified (structural evidence: heap_alloc(0x90) when NULL; stores vtable 0x105d48e4; returns param_1)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d48e4 (vtable 0x105d48e4, 0x90 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x90) when NULL; stores vtable 0x105d48e4; returns param_1
 * @end */

uint32_t * cls_105d48e4_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x90), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    irq_source_slot_new((IrqSourceSlot *)(param_1 + 1));
    *param_1 = 0x105d48e4/*ROM*/;
    param_1[1] = 0x105d4914/*ROM*/;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 7));
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0xd));
    async_listener_slot_new((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x13));
    param_1[0x19] = 6;
    param_1[0x1a] = 0;
    param_1[0x1b] = 0;
    *(uint16_t *)(param_1 + 0x1c) = 0;
    *(uint16_t *)((int)param_1 + 0x72) = 0;
    *(uint16_t *)(param_1 + 0x1d) = 0;
    *(uint16_t *)((int)param_1 + 0x76) = 0;
    *(uint16_t *)(param_1 + 0x1e) = 0;
    *(uint16_t *)((int)param_1 + 0x7a) = 0;
    *(uint16_t *)(param_1 + 0x1f) = 0;
    *(uint16_t *)((int)param_1 + 0x7e) = 0;
    *(uint16_t *)(param_1 + 0x20) = 0;
    *(uint16_t *)((int)param_1 + 0x82) = 0x20;
    *(uint16_t *)(param_1 + 0x21) = 0x20;
    param_1[0x22] = 0xffffffff;
    param_1[0x23] = 0xffffffff;
  }
  return param_1;
}

/* @k10d cls_105d48e4_delete @ 0x104fe1da
 * name: verified (structural evidence: stores vtable 0x105d48e4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d48e4 (vtable 0x105d48e4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d48e4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Struct "cls_105d48e4": ignoring multiple overlapping fields */

void cls_105d48e4_delete(cls_105d48e4 *param_1,uint param_2)

{
  if (param_1 != (cls_105d48e4 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d48e4/*ROM*/);
    ((uint32_t *)&(param_1->field_0x4))[0] = (uint32_t)((void *)0x105d4914/*ROM*/);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x4c,2);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x34,2);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x1c,2);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x4,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d imgp_b_program_and_start_104fe252 @ 0x104fe252
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Programs image-processor engine B from a request block and initiates processing.
 * summary:
 *   This function is virtual slot 2 of the image-processor driver class. It reads
 *   configuration parameters (0xbd-0xbf) from a global context, stores them in the request
 *   structure, and invokes a virtual method on a sub-object to trigger the engine. It then
 *   initializes three sub-structures at offsets 0x20, 0x38, and 0x50, likely for status or
 *   data buffers, before returning success.
 * @end */

/* WARNING: Struct "cls_105d48e4": ignoring multiple overlapping fields */

uint32_t imgp_b_program_and_start_104fe252(cls_105d48e4 *param_1)

{
  void *pvVar1;
  void *puVar2;
  uint32_t uVar3;
  int iVar4;
  
  pvVar1 = (void *)service_registry_get_instance();
  puVar2 = (void *)service_registry_lookup(pvVar1,0xbd);
  ((uint32_t *)&(param_1->field_0x4))[2] = (uint32_t)(puVar2);
  puVar2 = (void *)service_registry_lookup(pvVar1,0xbe);
  ((uint32_t *)&(param_1->field_0x4))[3] = (uint32_t)(puVar2);
  uVar3 = service_registry_lookup(pvVar1,0xbf);
  param_1->field_0x14 = uVar3;
  iVar4 = *(int *)(param_1->field_0x18 + 4);
  (((vtbl_entry*)(iVar4))[3].fn)
            (param_1->field_0x18 + 4 + (int)((vtbl_entry*)(iVar4))[3].adj,&param_1->field_0x4, &SUB_80000002);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x1c))[1]), 1, 1);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x34))[1]), 1, 1);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x4c))[1]), 1, 1);
  return 1;
}

/* @k10d imgp_set_mode @ 0x104fe2f0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Sets the image processor operating mode to 7 via a base-class helper.
 * summary:
 *   Retrieves the base object pointer from get_or_init_singleton_object_1051d40e and calls
 *   update_camera_state_flags with arguments 7 and 0. As virtual slot 3 of the image
 *   processor driver class, it likely configures the engine mode or state. Returns 1 to
 *   indicate success.
 * @end */

uint32_t imgp_set_mode(void)

{
  void *pvVar1;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,7,0);
  return 1;
}

/* @k10d imgp_notify_completion @ 0x104fe30c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual callback on the image-processor object to signal completion or status
 *   update.
 * summary:
 *   Retrieves a sub-object pointer from offset 0x18 of the image-processor instance. Calls
 *   virtual slot 3 (offset 0x24) of that sub-object, passing a this-adjusted pointer and
 *   the parent object's offset 0x4. This is virtual method slot 4 of the image-processor
 *   driver class, likely used to propagate completion events or state changes to a client
 *   or event handler.
 * @end */

/* WARNING: Struct "cls_105d48e4": ignoring multiple overlapping fields */

void imgp_notify_completion(cls_105d48e4 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->field_0x18 + 4);
  (((vtbl_entry*)(iVar1))[4].fn)
            (param_1->field_0x18 + 4 + (int)((vtbl_entry*)(iVar1))[4].adj,&param_1->field_0x4);
  return;
}

/* @k10d imgp_done_to_events @ 0x104fe330
 * name: verified (structural evidence: d313: decompile; runtime 7 calls per boot with the model)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Turn image-processor event 0x80000002 bits into client events: 0x20 -> 0x400001, 0x04
 *   -> 0x400002, 0x08 -> 0x400003.
 * summary:
 *   VERIFIED: d313: decompile; runtime 7 calls per boot with the model
 * @end */

/* WARNING: Struct "cls_105d48e4": ignoring multiple overlapping fields */

uint32_t imgp_done_to_events(cls_105d48e4 *param_1,uint8_t *param_2,uint param_3)

{
  if (param_2 == (uint8_t *)&SUB_80000002) {
    if ((param_3 & 0x20) != 0) {
      async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)(void *)&param_1->field_0x1c,0x400001,0);
    }
    if ((param_3 & 4) != 0) {
      async_listener_slot_notify((AsyncListenerSlot *)(void *)&param_1->field_0x34,0x400002,0);
    }
    if ((param_3 & 8) != 0) {
      async_listener_slot_notify((AsyncListenerSlot *)(void *)&param_1->field_0x4c,0x400003,0);
    }
  }
  return 0;
}

/* @k10d imgp_a_program_and_start_104fe398 @ 0x104fe398
 * name: verified (structural evidence: d313: decompile; FRN_IMG_LOG shows the programmed values (640x480, 320x240 rectangles at boot))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Program engine A from a request block (mode, fields, strides, sizes, two rectangle
 *   addresses), enable completion bit 0x20 and start it.
 * summary:
 *   VERIFIED: d313: decompile; FRN_IMG_LOG shows the programmed values (640x480, 320x240
 *   rectangles at boot)
 * @end */

void imgp_a_program_and_start_104fe398(int param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  switch(*param_2) {
  case 0:
    uVar1 = 0;
    break;
  case 1:
    uVar1 = 0x100;
    break;
  case 2:
    uVar1 = 0x200;
    break;
  case 3:
    uVar1 = 0x300;
    break;
  case 4:
    uVar1 = 0x400;
    break;
  case 5:
    uVar1 = 0x500;
    break;
  case 6:
    uVar1 = 0x600;
    break;
  case 7:
    uVar1 = 0x700;
    break;
  default:
    goto switchD_104fe3b0_default;
  }
  prime_imgp_a_set_op_mode((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),uVar1);
switchD_104fe3b0_default:
  prime_imgp_a_set_ctrl_low((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint16_t *)(param_2 + 7));
  prime_imgp_a_set_f82_hi((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint16_t *)((int)param_2 + 0x1e));
  prime_imgp_a_set_f82_lo((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint16_t *)(param_2 + 8));
  prime_imgp_a_set_w84((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),param_2[9]);
  prime_imgp_a_set_w88((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),param_2[10]);
  prime_imgp_a_set_stride0((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint16_t *)(param_2 + 4));
  prime_imgp_a_set_stride1((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint16_t *)((int)param_2 + 0x12));
  prime_imgp_a_set_size0((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint16_t *)(param_2 + 3));
  prime_imgp_a_set_size1((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),*(uint16_t *)((int)param_2 + 0xe));
  prime_imgp_a_set_addr0((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),
                   (uint)*(ushort *)(param_2 + 4) * (uint)*(ushort *)((int)param_2 + 0x16) +
                   param_2[1] + (uint)*(ushort *)(param_2 + 5));
  prime_imgp_a_set_addr1((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),
                   (uint)*(ushort *)((int)param_2 + 0x12) * (uint)*(ushort *)((int)param_2 + 0x1a) +
                   param_2[2] + (uint)*(ushort *)(param_2 + 6));
  prime_imgp_a_set_opt((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0);
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffffe,0x20);
  prime_imgp_a_start((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),1);
  return;
}

/* @k10d get_field_at_offset_c_104fe502 @ 0x104fe502
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0xc of the object pointed to by param_1 and passes it
 *   to imgp_a_get_opt, returning that result.
 * summary:
 *   A one-line accessor that dereferences param_1 + 0xc and forwards the value to the
 *   single callee imgp_a_get_opt, returning the callee's return value unchanged. No side
 *   effects are visible in this function itself; the behavior of imgp_a_get_opt is unknown.
 *   The module context (image processor driver) is not independently confirmed by this code
 *   alone.
 * @end */

uint32_t get_field_at_offset_c_104fe502(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = prime_imgp_a_get_opt((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  return uVar1;
}

/* @k10d get_field_at_offset_c_104fe514 @ 0x104fe514
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Reads the 4-byte field at offset 0xc of the object pointed to by param_1 and passes it
 *   to return_gpio_base_address, returning the result.
 * summary:
 *   This is a one-line accessor that extracts a pointer or value stored at offset 0xc of a
 *   struct and forwards it to the helper return_gpio_base_address. The return value of that
 *   helper is returned directly to the caller. No other side effects or MMIO operations are
 *   visible in this function itself.
 * @end */

uint32_t get_field_at_offset_c_104fe514(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = prime_imgp_a_get_lut_base((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)));
  return uVar1;
}

/* @k10d imgp_a_program_and_start_104fe526 @ 0x104fe526
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Programs and starts image processor engine A from a request block.
 * summary:
 *   The function calls an unknown helper on a field at offset 0x1c of the first argument,
 *   then performs three operations on an object obtained from
 *   get_or_init_singleton_object_1051d40e using index 7. Finally, it calls the verified
 *   function imgp_a_program_and_start to configure and start engine A. The role is
 *   consistent with the verified callee's behavior.
 * @end */

void imgp_a_program_and_start_104fe526(int param_1,void *param_2,uint32_t *param_3)

{
  void *pvVar1;
  uint uVar2;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  uVar2 = read_bounded_array_element_1051d696(pvVar1,7);
  update_camera_state_flags(pvVar1,7,uVar2 | 1);
  imgp_a_program_and_start_104fe398(param_1,param_3);
  return;
}

/* @k10d imgp_a_stop_and_reset @ 0x104fe56c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Stops image processor engine A, clears its start flag, and resets associated state.
 * summary:
 *   The function calls set_irq_mask_by_channel with a negative value (-0x7ffffffe) and
 *   0x20, likely to stop or disable engine A (completion bit 0x20). It then calls
 *   imgp_a_start with 0 to clear the start state. It retrieves a pointer via
 *   get_or_init_singleton_object_1051d40e, reads a value with
 *   read_bounded_array_element_1051d696, and writes a masked value back via
 *   update_camera_state_flags, possibly clearing a status bit. Finally, it calls
 *   delete_signal_semaphore on a field at offset 0x1c of the input object.
 * @end */

void imgp_a_stop_and_reset(int param_1)

{
  void *pvVar1;
  uint uVar2;
  
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffffe,0x20);
  prime_imgp_a_start((PrimeImgpADriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),0);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  uVar2 = read_bounded_array_element_1051d696(pvVar1,7);
  update_camera_state_flags(pvVar1,7,uVar2 & 0xfffffffe);
  async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c));
  return;
}

/* @k10d imgp_c_program_and_start_104fe5ce @ 0x104fe5ce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Programs image-processor engine C from a request block and starts it.
 * summary:
 *   Copies a 16-byte parameter block from param_3 into the engine C request structure at
 *   param_1+0x68, sets the engine mode field at param_1+0x64 to 6, and initializes
 *   stride/size fields. Calls imgp_a_program_and_start (likely a shared helper or
 *   mislabeled) to trigger the engine start sequence. Part of the image_processor_driver
 *   module that controls the Milbeaut image-processor block.
 * @end */

void imgp_c_program_and_start_104fe5ce(int param_1,void *param_2,uint32_t *param_3)

{
  void *pvVar1;
  uint uVar2;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  uVar2 = read_bounded_array_element_1051d696(pvVar1,7);
  update_camera_state_flags(pvVar1,7,uVar2 | 1);
  *(uint32_t *)(param_1 + 100) = 6;
  *(uint32_t *)(param_1 + 0x68) = *param_3;
  *(uint32_t *)(param_1 + 0x6c) = param_3[1];
  *(uint16_t *)(param_1 + 0x70) = *(uint16_t *)(param_3 + 2);
  *(uint16_t *)(param_1 + 0x72) = *(uint16_t *)((int)param_3 + 10);
  *(uint16_t *)(param_1 + 0x74) = *(uint16_t *)(param_3 + 3);
  *(uint16_t *)(param_1 + 0x76) = *(uint16_t *)((int)param_3 + 0xe);
  *(uint16_t *)(param_1 + 0x78) = *(uint16_t *)(param_3 + 4);
  *(uint16_t *)(param_1 + 0x7a) = *(uint16_t *)((int)param_3 + 0x12);
  *(uint16_t *)(param_1 + 0x7c) = *(uint16_t *)(param_3 + 5);
  *(uint16_t *)(param_1 + 0x7e) = *(uint16_t *)((int)param_3 + 0x16);
  *(uint16_t *)(param_1 + 0x80) = 0;
  *(uint16_t *)(param_1 + 0x82) = 0x20;
  *(uint16_t *)(param_1 + 0x84) = 0x20;
  *(uint32_t *)(param_1 + 0x88) = 0xffffffff;
  *(uint32_t *)(param_1 + 0x8c) = 0xffffffff;
  imgp_a_program_and_start_104fe398(param_1,(uint32_t *)(param_1 + 100));
  return;
}

/* @k10d imgp_b_program_and_start_104fe680 @ 0x104fe680
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Programs image-processor engine B from a request block, sets completion bit 0x04, and
 *   starts the engine.
 * summary:
 *   Copies fields from param_3 into the request block at param_1, sets the engine ID to 7
 *   and clears the status field. It calls update_camera_state_flags to set bit 0x04
 *   (completion interrupt) in the engine control register. Finally, it calls
 *   imgp_a_program_and_start to trigger the start sequence for engine B.
 * @end */

void imgp_b_program_and_start_104fe680(int param_1,void *param_2,uint32_t *param_3)

{
  void *pvVar1;
  uint uVar2;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  uVar2 = read_bounded_array_element_1051d696(pvVar1,7);
  update_camera_state_flags(pvVar1,7,uVar2 | 1);
  *(uint32_t *)(param_1 + 100) = 7;
  *(uint32_t *)(param_1 + 0x68) = 0;
  *(uint32_t *)(param_1 + 0x6c) = *param_3;
  *(uint16_t *)(param_1 + 0x70) = *(uint16_t *)(param_3 + 1);
  *(uint16_t *)(param_1 + 0x72) = *(uint16_t *)((int)param_3 + 6);
  *(uint16_t *)(param_1 + 0x74) = 0;
  *(uint16_t *)(param_1 + 0x76) = *(uint16_t *)(param_3 + 2);
  *(uint16_t *)(param_1 + 0x78) = 0;
  *(uint16_t *)(param_1 + 0x7a) = 0;
  *(uint16_t *)(param_1 + 0x7c) = *(uint16_t *)((int)param_3 + 10);
  *(uint16_t *)(param_1 + 0x7e) = *(uint16_t *)(param_3 + 3);
  *(uint16_t *)(param_1 + 0x80) = *(uint16_t *)((int)param_3 + 0xe);
  *(uint16_t *)(param_1 + 0x82) = 0x20;
  *(uint16_t *)(param_1 + 0x84) = 0x20;
  *(uint32_t *)(param_1 + 0x88) = 0xffffffff;
  *(uint32_t *)(param_1 + 0x8c) = 0xffffffff;
  imgp_a_program_and_start_104fe398(param_1,(uint32_t *)(param_1 + 100));
  return;
}

/* @k10d imgp_b_program_and_start_104fe72c @ 0x104fe72c
 * name: verified (structural evidence: d313: decompile (enables 0x80000002 bit 4, then imgp_b_start))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Program engine B from a request block, enable completion bit 0x04 and start it.
 * summary:
 *   VERIFIED: d313: decompile (enables 0x80000002 bit 4, then imgp_b_start)
 * @end */

void imgp_b_program_and_start_104fe72c(int param_1,void *param_2,uint32_t *param_3)

{
  int iVar1;
  void *pvVar2;
  uint uVar3;
  uint32_t uVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x34),param_2);
  pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
  uVar3 = read_bounded_array_element_1051d696(pvVar2,7);
  update_camera_state_flags(pvVar2,7,uVar3 | 2);
  iVar6 = (uint)*(ushort *)(param_3 + 4) * (uint)*(ushort *)((int)param_3 + 0x16) + param_3[1] +
          (uint)*(ushort *)(param_3 + 5);
  iVar1 = *(ushort *)((int)param_3 + 0xe) - 1;
  iVar7 = (uint)*(ushort *)(param_3 + 4) * iVar1 + iVar6;
  uVar3 = (uint)*(ushort *)((int)param_3 + 0x12);
  iVar5 = uVar3 * *(ushort *)((int)param_3 + 0x1a) + param_3[2] + (uint)*(ushort *)(param_3 + 6);
  iVar8 = uVar3 * (*(ushort *)(param_3 + 3) - 1) + iVar5;
  switch(*param_3) {
  case 0:
    uVar4 = 0;
    break;
  case 1:
    uVar4 = 1;
    break;
  case 2:
    uVar4 = 2;
    break;
  case 3:
    uVar4 = 4;
    goto LAB_104fe7fc;
  case 4:
    uVar4 = 5;
    goto LAB_104fe7fc;
  case 5:
    uVar4 = 6;
LAB_104fe7fc:
    prime_imgp_b_set_mode((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),uVar4);
LAB_104fe7e6:
    prime_imgp_b_set_addr0((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),iVar7);
    goto LAB_104fe8a0;
  case 6:
    uVar4 = 8;
    goto LAB_104fe816;
  case 7:
    uVar4 = 9;
    goto LAB_104fe816;
  case 8:
    uVar4 = 10;
LAB_104fe816:
    prime_imgp_b_set_mode((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),uVar4);
    iVar7 = iVar6;
    goto LAB_104fe7e6;
  case 9:
    uVar4 = 0xc;
    goto LAB_104fe830;
  case 10:
    uVar4 = 0xd;
    goto LAB_104fe830;
  case 0xb:
    uVar4 = 0xe;
LAB_104fe830:
    prime_imgp_b_set_mode((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),uVar4);
    goto LAB_104fe7ca;
  case 0xc:
    iVar8 = uVar3 * iVar1 + iVar5;
    prime_imgp_b_set_mode((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),0x10);
    prime_imgp_b_set_addr0((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),iVar6);
    goto LAB_104fe8a0;
  case 0xd:
    uVar4 = 0x14;
    break;
  case 0xe:
    prime_imgp_b_set_mode((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),0x18);
    prime_imgp_b_set_addr0((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),iVar6);
    iVar8 = uVar3 * iVar1 + iVar5;
    goto LAB_104fe8a0;
  default:
    goto LAB_104fe8ac;
  }
  prime_imgp_b_set_mode((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),uVar4);
  iVar7 = iVar6;
LAB_104fe7ca:
  prime_imgp_b_set_addr0((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),iVar7);
  iVar8 = iVar5;
LAB_104fe8a0:
  prime_imgp_b_set_addr1((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),iVar8);
LAB_104fe8ac:
  prime_imgp_b_set_stride0((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),*(uint16_t *)(param_3 + 4));
  prime_imgp_b_set_stride1((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),*(uint16_t *)((int)param_3 + 0x12));
  prime_imgp_b_set_width((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),*(uint16_t *)(param_3 + 3));
  prime_imgp_b_set_height((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),*(uint16_t *)((int)param_3 + 0xe));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffffe,4);
  prime_imgp_b_start((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),1);
  return;
}

/* @k10d imgp_b_start_and_notify @ 0x104fe914
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Starts image processor engine B and signals completion via a message queue.
 * summary:
 *   The function initiates the image processor engine B using the request block at
 *   param_1+0x10. It then retrieves a message queue handle, calculates a message ID (7),
 *   and sends a modified value to the queue. Finally, it calls an unknown helper on
 *   param_1+0x34. The context of the module (image_processor_driver) and the specific call
 *   to imgp_b_start confirm the role.
 * @end */

void imgp_b_start_and_notify(int param_1)

{
  void *pvVar1;
  uint uVar2;
  
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffffe,4);
  prime_imgp_b_start((PrimeImgpBDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x10)),0);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  uVar2 = read_bounded_array_element_1051d696(pvVar1,7);
  update_camera_state_flags(pvVar1,7,uVar2 & 0xfffffffd);
  async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x34));
  return;
}

/* @k10d imgp_c_program_and_start_104fe976 @ 0x104fe976
 * name: verified (structural evidence: d313: decompile (enables 0x80000002 bit 8, then imgp_c_start))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Program engine C from a request block, enable completion bit 0x08 and start it.
 * summary:
 *   VERIFIED: d313: decompile (enables 0x80000002 bit 8, then imgp_c_start)
 * @end */

void imgp_c_program_and_start_104fe976(int param_1,void *param_2,int *param_3)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  int iVar4;
  void *pvVar5;
  uint uVar6;
  uint32_t uVar7;
  uint16_t *puVar8_h;
  uint32_t auStack_14[1];
  
  
  puVar8_h = (uint16_t *)auStack_14;
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x4c),param_2);
  pvVar5 = (void *)get_or_init_singleton_object_1051d40e();
  uVar6 = read_bounded_array_element_1051d696(pvVar5,7);
  update_camera_state_flags(pvVar5,7,uVar6 | 4);
  switch(*param_3) {
  case 0:
    uVar7 = 0;
    break;
  case 1:
    uVar7 = 1;
    break;
  case 2:
    uVar7 = 0x81;
    break;
  case 3:
    uVar7 = 2;
    break;
  case 4:
    uVar7 = 3;
    break;
  case 5:
    uVar7 = 0x83;
    break;
  case 6:
    uVar7 = 4;
    break;
  case 7:
    uVar7 = 0x84;
    break;
  case 8:
    uVar7 = 5;
    break;
  case 9:
    uVar7 = 6;
    break;
  default:
    goto switchD_104fe9c2_default;
  }
  prime_imgp_c_driver_set_mode_bits((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), uVar7);
switchD_104fe9c2_default:
  prime_imgp_c_driver_set_reg_c2((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)(param_3 + 1));
  prime_imgp_c_driver_set_reg_c4((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)((int)param_3 + 6));
  prime_imgp_c_driver_set_reg_c6((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)(param_3 + 2));
  prime_imgp_c_driver_set_reg_c8((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)((int)param_3 + 10));
  prime_imgp_c_driver_set_reg_ca((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)(param_3 + 3));
  prime_imgp_c_driver_set_addr_cc((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), param_3[4]);
  prime_imgp_c_driver_set_addr_d0((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), param_3[5]);
  prime_imgp_c_driver_set_addr_d4((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), param_3[6]);
  prime_imgp_c_driver_set_mode_d8((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), param_3[7]);
  iVar4 = *param_3;
  if ((iVar4 == 0) || (iVar4 == 1)) {
    uVar7 = *(uint32_t *)(param_1 + 0x14);
    uVar1 = *(ushort *)(param_3 + 9);
    uVar2 = *(ushort *)((int)param_3 + 0x26);
    uVar3 = *(ushort *)(param_3 + 10);
    puVar8_h[1] = *(uint16_t *)((int)param_3 + 0x2a);
    prime_imgp_c_driver_set_quad_da((PrimeImgpCDriver *)(uintptr_t)uVar7, uVar1, uVar2, uVar3, puVar8_h[1]);
    uVar7 = *(uint32_t *)(param_1 + 0x14);
    uVar1 = *(ushort *)(param_3 + 0xb);
    uVar2 = *(ushort *)((int)param_3 + 0x2e);
    uVar3 = *(ushort *)(param_3 + 0xc);
    puVar8_h[1] = *(uint16_t *)((int)param_3 + 0x32);
    prime_imgp_c_driver_set_quad_e2((PrimeImgpCDriver *)(uintptr_t)uVar7, uVar1, uVar2, uVar3, puVar8_h[1]);
  }
  else if (iVar4 == 2) {
    prime_imgp_c_driver_set_reg_da((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)(param_3 + 8));
    prime_imgp_c_driver_set_reg_e2((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)((int)param_3 + 0x22));
  }
  prime_imgp_c_driver_set_reg_ea((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)(param_3 + 0xd));
  prime_imgp_c_driver_set_reg_ec((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint16_t *)((int)param_3 + 0x36));
  prime_imgp_c_driver_set_flag_f0((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint8_t *)(param_3 + 0xe));
  prime_imgp_c_driver_set_flag_f2((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), *(uint8_t *)((int)param_3 + 0x39));
  prime_imgp_c_driver_set_coeffs_f8((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), (const uint16_t *)(param_3[0xf]));
  aeev_set_irq_enable_bit(*(int *)(param_1 + 0x18),-0x7ffffffe,8);
  prime_imgp_c_driver_set_run((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), 1);
  return;
}

/* @k10d imgp_c_start_and_ack @ 0x104feb70
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Starts image processor engine C and clears its completion status bit.
 * summary:
 *   The function calls imgp_c_start with the engine C handle from the request block (offset
 *   0x14) and a zero parameter. It then retrieves a status pointer via
 *   get_or_init_singleton_object_1051d40e, reads a status word for engine 7 (likely C)
 *   using read_bounded_array_element_1051d696, and writes back the value with bit 0 cleared
 *   (mask 0xfffffffb) via update_camera_state_flags. This sequence initiates the engine and
 *   acknowledges the completion interrupt/status bit.
 * @end */

void imgp_c_start_and_ack(int param_1)

{
  void *pvVar1;
  uint uVar2;
  
  aeev_set_irq_mask_by_channel(*(int *)(param_1 + 0x18),-0x7ffffffe,8);
  prime_imgp_c_driver_set_run((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)), 0);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  uVar2 = read_bounded_array_element_1051d696(pvVar1,7);
  update_camera_state_flags(pvVar1,7,uVar2 & 0xfffffffb);
  async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x4c));
  return;
}

/* @k10d call_handler_with_offset_arg @ 0x104febd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * @end */

void call_handler_with_offset_arg(int param_1)

{
  prime_imgp_c_driver_read_reg_f4((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)));
  return;
}

/* @k10d call_handler_with_offset_0x14 @ 0x104febe4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * @end */

void call_handler_with_offset_0x14(int param_1)

{
  prime_imgp_c_driver_read_flag_f6((PrimeImgpCDriver *)(uintptr_t)(*(uint32_t *)(param_1 + 0x14)));
  return;
}

/* @k10d alloc_one_byte_heap @ 0x104febf6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Allocates a single byte from the system heap when the argument is zero.
 * summary:
 *   Checks if param_1 is zero; if so, calls heap_alloc(1) to obtain a one-byte heap block.
 *   The returned pointer is discarded (function is void). No other side effects or MMIO
 *   accesses are visible.
 * @end */

void alloc_one_byte_heap(int param_1)

{
  if (param_1 == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_imgp_request_block @ 0x104fec0a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Frees an image-processor request block if the pointer is non-NULL and the flag bit is
 *   set.
 * summary:
 *   Checks that param_1 is non-NULL and that bit 0 of param_2 is set before calling
 *   heap_free on param_1. This is a guarded deallocation helper for a heap-allocated
 *   structure used by the image processor driver. The flag likely indicates ownership or a
 *   valid allocation state.
 * @end */

void free_imgp_request_block(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d compute_image_processor_gain @ 0x104fedc4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Calculates a gain or exposure value for the image processor based on input parameters
 *   and a lookup table.
 * summary:
 *   The function takes two parameters and a pointer for the result. It calls helper
 *   functions to retrieve values, then performs a binary search on a lookup table (indexed
 *   by values 1-100) to find a matching entry. The result is scaled by 100 and clamped
 *   between 100 and 10000. It also handles a specific case where a value exceeds 0xc1,
 *   returning 10000 directly. The logic suggests it is determining a sensor gain or
 *   exposure compensation value for the image pipeline.
 * @end */

/* Next JPEG quality (x100: 100..10000) for the fit-to-size loop, from the size the last encode produced
 * (param_3) against the target (param_2). Within +-10% of the target: unchanged. Far over: a fixed
 * 6th-order fit of quality to the size ratio; far under: binary search of the 101-entry table at
 * 0x80010ff4 (size ratio x1000 per quality step). Stock's double operations in stock's order. */
void compute_image_processor_gain(uint32_t param_1,uint param_2,uint param_3,uint *param_4)

{
  double x;
  double x2;
  double t;
  double w;
  double a;
  uint pct;
  uint y;
  uint lo;
  uint hi;
  uint mid;
  uint v;

  x = (double)param_2 / (double)param_3;
  pct = (uint)(int)(x * 100.0);
  if ((pct <= 0x6e) && (0x5a <= pct)) {
    return;
  }
  if (x > 2.0) {
    *param_4 = 10000;
    return;
  }
  if ((0x2e < pct) && ((param_2 >> 1) < param_3)) {
    if (0xc1 < pct) {
      *param_4 = 10000;
      return;
    }
    x2 = x * x;
    t = 630.06 * x - 49.384;
    w = 1238.6 * x * x2 - 1198.0 * x * x;
    a = (-27.893 * x + 220.75) * x * x2;
    a = (a - 719.19 * x * x) * x2;
    v = (uint)(int)(((a + w) + t) * 100.0);
    *param_4 = v;
    if ((100 < v) && (v < 10000)) {
      return;
    }
    *param_4 = (v < 10000) ? 100 : 10000;
    return;
  }
  y = (uint)(int)(x * 1000.0);
  lo = 0;
  hi = 100;
  do {
    mid = (uint)((int)(lo + hi) / 2);
    *param_4 = mid;
    if (mid == 0) {
      *param_4 = 1;
      break;
    }
    if (mid == 100) break;
    v = ((uint *)0x80010ff4)[mid];
    if (v < y) {
      lo = (mid + 1) & 0xff;
    }
    else {
      if (v <= y) break;
      hi = (mid - 1) & 0xff;
    }
  } while ((int)lo < (int)hi);
  *param_4 = *param_4 * 100;
}

/* @k10d binary_search_lookup_table @ 0x104ff07a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Performs a binary search on a 100-entry table to find the index where a value matches
 *   or exceeds a threshold.
 * summary:
 *   The function initializes state via four helper calls, then executes a binary search
 *   loop between indices 1 and 100. It compares table entries (located at a fixed offset)
 *   against a value derived from normalize_fixed_point_value_105448ac. The result is stored
 *   in param_4 multiplied by 100, suggesting a percentage or scaled value output.
 * @end */

/* Next JPEG quality (x100) for the fit-to-size loop when the encode came out far under target: binary
 * search of the 101-entry table at 0x80011188 for the size ratio (param_2 / param_3, x1000).
 * Stock's double operations in stock's order. */
void binary_search_lookup_table(uint32_t param_1,uint param_2,uint param_3,uint *param_4)

{
  uint y;
  uint lo;
  uint hi;
  uint mid;
  uint v;

  y = (uint)(int)(((double)param_2 / (double)param_3) * 1000.0);
  lo = 0;
  hi = 100;
  *param_4 = *param_4 / 100;
  do {
    mid = (uint)((int)(lo + hi) / 2);
    *param_4 = mid;
    if (mid == 0) {
      *param_4 = 1;
      break;
    }
    if (mid == 100) break;
    v = ((uint *)0x80011188)[mid];
    if (v < y) {
      lo = (mid + 1) & 0xff;
    }
    else {
      if (v <= y) break;
      hi = (mid - 1) & 0xff;
    }
  } while ((int)lo < (int)hi);
  *param_4 = *param_4 * 100;
}

/* @k10d adjust_iso_sensitivity_value @ 0x104ff166
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x104ff24e) overlaps instruction at (ram,0x104ff24c)
    */

#define QMIN_(v) (((v) < 100) ? 100u : (v))
#define QMAX_(v) (((v) > 10000) ? 10000u : (v))

/* Next JPEG quality (x100, 100..10000) for the fit-to-size loop by steps: pct = param_2 / param_3 x100.
 * Above 110 or below 90 a coarse step, 90..95 and 105..110 a fine step, 95..105 unchanged; the step
 * size shrinks as the quality *param_4 rises. Unsigned arithmetic as stock (stock 0x104ff166). */
void adjust_iso_sensitivity_value(uint32_t param_1,uint param_2,uint param_3,uint *param_4)

{
  uint pct;
  uint q;

  pct = (uint)(int)(((double)param_2 / (double)param_3) * 100.0);
  q = *param_4;
  if ((pct > 0x6e) || (pct < 0x5a)) {
    if (pct > 0x6e) {
      if (q >= 0x251c) {
        *param_4 = QMAX_(q + 50);
      }
      else {
        *param_4 = QMAX_(q + ((pct > 0x8c) ? 200u : 100u));
      }
    }
    else if (q < 0x1f40) {
      *param_4 = QMIN_(q - 200);
    }
    else if (q < 0x2328) {
      *param_4 = QMIN_(q - 50);
    }
    else if (q < 0x251c) {
      *param_4 = QMIN_(q - 30);
    }
    else {
      *param_4 = QMIN_(q - 100);
    }
  }
  else if ((pct > 0x69) || (pct < 0x5f)) {
    if (q < 0x1f40) {
      *param_4 = (pct > 0x69) ? QMIN_(q + 70) : QMAX_(q - 70);
    }
    else if (q < 0x2328) {
      *param_4 = (pct > 0x69) ? QMIN_(q + 50) : QMAX_(q - 50);
    }
    else {
      *param_4 = (pct > 0x69) ? QMIN_(q + 5) : QMAX_(q - 5);
    }
  }
  q = *param_4;
  if ((100 < q) && (q < 10000)) {
    return;
  }
  *param_4 = (q < 10000) ? 100 : 10000;
}

