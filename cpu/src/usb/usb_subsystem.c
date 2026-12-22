#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_275.h"
#include "camera_model_info.h"
#include "object_base.h"
#include "usb_device_facade.h"
#include "usb_task_mgr.h"
#include "rom_product_info.h"
#include "usb_subsystem.h"
#include "service_registry.h"

/* @k10d cls_105b8204_new @ 0x104b436c
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b8204; returns param_1)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b8204 (vtable 0x105b8204, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b8204; returns param_1
 * @end */
UsbSubsystem *usb_subsystem_new(UsbSubsystem *self)
{
  if ((self != (UsbSubsystem *)0x0) ||
     (self = (UsbSubsystem *)heap_alloc((void *)4), self != (UsbSubsystem *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)&DAT_105b8204/*ROM*/;
  }
  return self;
}

/* @k10d cls_105b8204_delete @ 0x104b43a0
 * name: verified (structural evidence: stores vtable 0x105b8204 to *this; heap_free(this) under (param_2 & 1))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b8204 (vtable 0x105b8204): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b8204 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_subsystem_delete(UsbSubsystem *self, uint param_2)
{
  if (self != (UsbSubsystem *)0x0) {
    self->vtable = (uint32_t)&DAT_105b8204/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)&self->vtable), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d get_or_create_singleton_object_104b43d6 @ 0x104b43d6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Lazily initializes and returns a pointer to a singleton object stored at 0x8004928c.
 * summary:
 *   Checks if the global flag at 0x80049290 is zero. If so, sets it to 1, calls
 *   cls_105b8204_new to construct an object at 0x8004928c, and calls
 *   prepend_to_singly_linked_list with 0x80010700. Returns the pointer 0x8004928c. The role
 *   of the specific object is not determinable from the provided pseudocode and callees.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

UsbSubsystem *usb_subsystem_get_instance(void)
{
  if (_DAT_80049290/*SDRAM*/ == 0) {
    _DAT_80049290/*SDRAM*/ = 1;
    usb_subsystem_new((UsbSubsystem *)0x8004928c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010700/*SDRAM*/);
  }
  return (UsbSubsystem *)0x8004928c/*SDRAM*/;
}

/* @k10d build_and_register_event_record @ 0x104b4408
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a record, populates it with four pointers and three 16-bit values from a
 *   local object, and registers it with two subsystems.
 * summary:
 *   The function initializes a local object (uStack_9) and allocates a heap record via
 *   alloc_and_zero_struct_1051c15c. It extracts four byte pointers and three 16-bit values
 *   from the local object using helper functions and stores them into the allocated record.
 *   Finally, it passes the record to two other subsystems
 *   (call_helper_with_param_two_104b3d84, init_object_with_two_ids_104b02ba), triggers a
 *   callback (destroy_object_and_free_heap_1051c1ba), and calls three additional functions
 *   with the original parameter before cleaning up the local object.
 * @end */
uint32_t usb_subsystem_init(UsbSubsystem *self)
{
  UsbDeviceFacade *dev;
  UsbTaskMgr *task;
  int iVar3;
  byte *pbVar4;
  uint16_t uVar5;
  uint8_t uStack_9;

  dev = usb_device_facade_get_instance();
  task = usb_task_mgr_get_instance();
  iVar3 = (uintptr_t)(alloc_and_zero_struct_1051c15c(0));
  camera_model_info_new((int)&uStack_9);
  pbVar4 = (byte *)camera_model_info_get_maker_corp((uint32_t)(&uStack_9));
  store_computed_value_in_array(iVar3, 0, pbVar4);
  pbVar4 = (byte *)camera_model_info_get_maker_short((uint32_t)(&uStack_9));
  store_computed_value_in_array(iVar3, 1, pbVar4);
  pbVar4 = (byte *)rom_info_get_model_name(&uStack_9);
  store_computed_value_in_array(iVar3, 2, pbVar4);
  pbVar4 = (byte *)rom_info_get_device_type(&uStack_9);
  store_computed_value_in_array(iVar3, 3, pbVar4);
  uVar5 = camera_model_info_get_fw_major();
  encode_two_byte_value((uint16_t *)(iVar3), (uint)(uVar5));
  uVar5 = rom_info_get_model_id(&uStack_9);
  *(uint16_t *)(iVar3 + 8) = uVar5;
  uVar5 = rom_info_get_hw_rev_a(&uStack_9);
  *(uint16_t *)(iVar3 + 10) = uVar5;
  uVar5 = rom_info_get_hw_rev_b(&uStack_9);
  *(uint16_t *)(iVar3 + 0xc) = uVar5;
  usb_device_facade_init(dev, (uint32_t)iVar3);
  usb_task_mgr_init(task, (uint32_t)iVar3);
  destroy_object_and_free_heap_1051c1ba((uint16_t *)(iVar3), (uint)(3));
  usb_subsystem_bind_dev_to_task(self, dev, task);
  usb_subsystem_bind_task_to_dev(self, task, dev);
  usb_subsystem_attach_luns(self, task, dev);
  camera_model_info_delete(&uStack_9, 2);
  return 1;
}

/* @k10d set_two_object_params @ 0x104b4530
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves two object pointers and sets a parameter on each, then returns 1.
 * summary:
 *   Calls get_or_init_sram_block_104b3d52 and get_sram_buffer_pointer to obtain object
 *   pointers, then calls call_helper_with_param_two_104b3da4 and
 *   invoke_virtual_slot_with_zero respectively with param_2 as the second argument. Returns
 *   1 unconditionally. The specific subsystem is not identifiable from the available
 *   information.
 * @end */
uint32_t usb_subsystem_start(UsbSubsystem *self, uint32_t param_2)
{
  UsbDeviceFacade *dev;
  UsbTaskMgr *task;

  (void)self;
  dev = usb_device_facade_get_instance();
  usb_device_facade_start(dev, param_2);
  task = usb_task_mgr_get_instance();
  usb_task_mgr_start(task, param_2);
  return 1;
}

/* @k10d call_two_getters_and_two_setters @ 0x104b4562
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Reads two values from helper functions and passes each to a corresponding setter
 *   function.
 * summary:
 *   The function calls get_sram_buffer_pointer and get_or_init_sram_block_104b3d52 to
 *   obtain two undefined4 values. It then passes the first value to
 *   invoke_virtual_slot_two_and_call_two_helpers and the second value to
 *   call_two_unnamed_helpers_104b3dc4. No local state is modified or returned.
 * @end */
void usb_subsystem_teardown(void)
{
  UsbTaskMgr *task;
  UsbDeviceFacade *dev;

  task = usb_task_mgr_get_instance();
  dev = usb_device_facade_get_instance();
  usb_task_mgr_teardown(task);
  usb_device_facade_teardown(dev);
  return;
}

/* @k10d call_four_unnamed_helpers @ 0x104b4594
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Invokes four sequential helper functions with no arguments.
 * summary:
 *   The function acts as a simple wrapper that calls get_or_init_sram_block_104b3d52,
 *   call_two_unnamed_helpers_104b3dda, get_sram_buffer_pointer, and
 *   call_single_helper_on_object_104b0406 in that order. It is virtual slot 5 of class
 *   cls_105b8204. No side effects or data manipulation are visible in this function itself.
 * @end */
void usb_subsystem_diag_stack(void)
{
  usb_device_facade_get_instance();
  usb_device_facade_diag_stack();
  usb_task_mgr_diag_stack((UsbTaskMgr *)(uintptr_t)((uint32_t *)usb_task_mgr_get_instance()));
  return;
}

/* @k10d call_two_helpers_and_return_104b45ba @ 0x104b45ba
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls two unnamed helper functions in sequence and returns the second helper's result.
 * summary:
 *   The function invokes get_or_init_sram_block_104b3d52 for its side effects, then calls
 *   call_two_helpers_and_return_104b3df8 and returns its value in r4. No arguments are
 *   passed to either callee. The specific subsystem or behavior is not determinable from
 *   the pseudocode alone since both callees are unnamed.
 * @end */
uint32_t usb_subsystem_get_hdc_iface(void)

{
  uint32_t uVar1;
  
  usb_device_facade_get_instance();
  uVar1 = usb_device_facade_get_hdc_iface();
  return uVar1;
}

/* @k10d call_two_helpers_and_return_104b45d0 @ 0x104b45d0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper, then calls a function pointer at 0x104b0426 and returns its
 *   result.
 * summary:
 *   The function first invokes get_sram_buffer_pointer, then dereferences the code pointer
 *   stored at 0x104b0426 and calls it with no arguments. The return value of the second
 *   call is returned to the caller. No other side effects or data manipulation are visible
 *   in the pseudocode.
 * @end */
uint32_t usb_subsystem_get_ep_iface(void)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)usb_task_mgr_get_ep_iface((UsbTaskMgr *)(uintptr_t)((int *)(usb_task_mgr_get_instance())));
  return uVar1;
}

/* @k10d call_two_helpers_and_return_104b45e6 @ 0x104b45e6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper then a function pointer at 0x104b0436, returning the latter's
 *   result.
 * summary:
 *   The function first invokes get_sram_buffer_pointer with no arguments, discarding its
 *   return value. It then calls the function pointer stored at 0x104b0436 and returns that
 *   value in r4. No other side effects or data manipulation are visible in the pseudocode.
 * @end */
uint32_t usb_subsystem_get_vendor_iface(void)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)usb_task_mgr_get_vendor_iface((UsbTaskMgr *)(uintptr_t)((int)(usb_task_mgr_get_instance())));
  return uVar1;
}

/* @k10d dispatch_two_param_to_two_objects @ 0x104b45fc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Retrieves two object pointers and calls a method on each with the second parameter.
 * summary:
 *   The function calls get_or_init_sram_block_104b3d52 to get an object pointer, then calls
 *   forward_param_to_helper_104b3e2c on it with param_2. It then calls
 *   get_sram_buffer_pointer to get a second object pointer and calls a function at
 *   0x104b041e on it with param_2. This pattern suggests a broadcast or update operation to
 *   two related components.
 * @end */
void usb_subsystem_on_vbus(UsbSubsystem *self, uint32_t param_2)
{
  UsbDeviceFacade *dev;
  UsbTaskMgr *task;

  (void)self;
  dev = usb_device_facade_get_instance();
  usb_device_facade_on_vbus(dev, param_2);
  task = usb_task_mgr_get_instance();
  usb_task_mgr_set_transport(task, (void *)(uintptr_t)param_2);
  return;
}

/* @k10d call_handler_with_fetched_arg_104b462c @ 0x104b462c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Fetches a value from call_two_helpers_and_return_104b3df8 and passes it with param_3 to
 *   a function at 0x104b0416.
 * summary:
 *   The function calls call_two_helpers_and_return_104b3df8 to obtain a value, then invokes
 *   the code pointer at 0x104b0416 with param_3 and the fetched value as arguments. It is
 *   called as virtual method slot 2 of class cls_105b8204. The specific roles of the callee
 *   functions and the target function are not determinable from the provided pseudocode and
 *   brief.
 * @end */
void usb_subsystem_bind_dev_to_task(UsbSubsystem *self, UsbDeviceFacade *dev, UsbTaskMgr *task)
{
  uint32_t uVar1;

  (void)self;
  (void)dev;
  uVar1 = usb_device_facade_get_hdc_iface();
  usb_task_mgr_set_callback(task, (void *)(uintptr_t)uVar1);
  return;
}

/* @k10d call_two_helpers_with_params_104b464e @ 0x104b464e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper at 0x104b0426 with param_2 and passes its result plus param_3 to
 *   FUN_104b3e0e.
 * summary:
 *   The function takes three arguments, calls an unknown function at 0x104b0426 using the
 *   second argument, and then calls FUN_104b3e0e with the third argument and the return
 *   value from the first call. It acts as a simple wrapper or dispatcher between these two
 *   operations. No specific camera subsystem behavior is evident from the limited
 *   pseudocode.
 * @end */
void usb_subsystem_bind_task_to_dev(UsbSubsystem *self, UsbTaskMgr *task, UsbDeviceFacade *dev)
{
  void *pVar1;

  (void)self;
  pVar1 = usb_task_mgr_get_ep_iface(task);
  usb_device_facade_set_ep_cb(dev, pVar1);
  return;
}

/* @k10d allocate_and_dispatch_two_values @ 0x104b4670
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_subsystem_attach_luns(UsbSubsystem *self, UsbTaskMgr *task, UsbDeviceFacade *dev)
{
  void *pvVar1;
  uint32_t *puVar2;
  uint32_t *puVar3;
  uint32_t uVar4;

  (void)self;
  pvVar1 = (void *)service_registry_get_instance();
  puVar2 = (uint32_t *)heap_alloc_2(4);
  puVar3 = (uint32_t *)heap_alloc_2(4);
  uVar4 = service_registry_lookup(pvVar1, (uint)bRam105b8200);
  *puVar2 = uVar4;
  uVar4 = service_registry_lookup(pvVar1, (uint)bRam105b8201);
  *puVar3 = uVar4;
  usb_task_mgr_init_luns(task, (void **)puVar2, (void **)puVar3, 1);
  usb_device_facade_set_max_lun(dev, 1);
  heap_free_2((void *)puVar3);
  heap_free_2((void *)puVar2);
  return;
}
