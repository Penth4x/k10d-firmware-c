#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_device_mgr.h"
#include "usb_device_facade.h"

/* @k10d get_or_init_sram_block_104b3d52 @ 0x104b3d52
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
uint32_t usb_device_facade_get_instance(void)

{
  if (iRam80049288 == 0) {
    iRam80049288 = 1;
    usb_device_facade_new(0x80049284/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800106ec/*SDRAM*/);
  }
  return 0x80049284/*SDRAM*/;
}

/* @k10d call_helper_with_param_two_104b3d84 @ 0x104b3d84
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper to get a value, passes it and param_2 to another helper, then
 *   returns 1.
 * summary:
 *   The function calls get_or_init_ram_buffer_104b172a to obtain a value, then calls
 *   init_object_with_subobjects_104b1762 with that value and param_2. It ignores param_1
 *   entirely and always returns 1. The specific roles of the callees are unknown, so the
 *   operation is described mechanically.
 * @end */
uint32_t usb_device_facade_init(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)usb_device_mgr_get_instance();
  usb_device_mgr_init((UsbDeviceMgr *)(uintptr_t)((void *)uVar1),param_2);
  return 1;
}

/* @k10d call_helper_with_param_two_104b3da4 @ 0x104b3da4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls get_or_init_ram_buffer_104b172a, passes its result and param_2 to
 *   invoke_virtual_slot_3_on_object_array, and returns 1.
 * summary:
 *   The function invokes get_or_init_ram_buffer_104b172a with no arguments and stores the
 *   return value in a local. It then calls invoke_virtual_slot_3_on_object_array with that
 *   value and the second input parameter. It unconditionally returns the constant 1. No
 *   camera-specific behavior is evident from the pseudocode or the unnamed callees.
 * @end */
uint32_t usb_device_facade_start(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)usb_device_mgr_get_instance();
  usb_device_mgr_start((UsbDeviceMgr *)(uintptr_t)((void *)uVar1),param_2);
  return 1;
}

/* @k10d call_two_unnamed_helpers_104b3dc4 @ 0x104b3dc4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two unknown helper functions sequentially with no arguments.
 * summary:
 *   The function is a thin wrapper that calls get_or_init_ram_buffer_104b172a followed by
 *   release_object_member_refs. It is invoked as virtual method slot 4 of class
 *   cls_105b8204. No side effects or data manipulation are visible in this function itself.
 * @end */
void usb_device_facade_teardown(uint32_t param_x0)

{
  usb_device_mgr_teardown((UsbDeviceMgr *)(uintptr_t)((int *)usb_device_mgr_get_instance()));
  return;
}

/* @k10d call_two_unnamed_helpers_104b3dda @ 0x104b3dda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_device_facade_diag_stack(void)

{
  usb_device_mgr_diag_stack((UsbDeviceMgr *)(uintptr_t)(usb_device_mgr_get_instance()));
  return;
}

/* @k10d call_two_helpers_and_return_104b3df8 @ 0x104b3df8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls get_or_init_ram_buffer_104b172a then a function pointer at 0x104b1ec2, returning
 *   the latter's result.
 * summary:
 *   The function performs two sequential calls: first to get_or_init_ram_buffer_104b172a
 *   (purpose unknown), then to a function pointer stored at 0x104b1ec2. It returns the
 *   return value of the second call. No other operations or side effects are visible in the
 *   pseudocode.
 * @end */
uint32_t usb_device_facade_get_hdc_iface(void)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)usb_device_mgr_get_hdc_iface((UsbDeviceMgr *)(uintptr_t)((int)(usb_device_mgr_get_instance())));
  return uVar1;
}

/* @k10d FUN_104b3e0e @ 0x104b3e0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_device_facade_set_ep_cb(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)usb_device_mgr_get_instance();
  usb_device_mgr_set_ep_cb((UsbDeviceMgr *)(uintptr_t)(uVar1),(void *)(uintptr_t)param_2);
  return;
}

/* @k10d forward_param_to_helper_104b3e2c @ 0x104b3e2c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Calls get_or_init_ram_buffer_104b172a and passes its return value plus param_2 to
 *   invoke_virtual_method_on_nested_object_104b1ea6.
 * summary:
 *   The function is a thin wrapper that invokes get_or_init_ram_buffer_104b172a with no
 *   arguments, captures the returned value in r4, and then calls
 *   invoke_virtual_method_on_nested_object_104b1ea6 with that value and the second input
 *   parameter. No other operations, memory accesses, or state changes are visible in the
 *   pseudocode. The specific subsystem role cannot be determined because both callees are
 *   unnamed.
 * @end */
void usb_device_facade_on_vbus(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)usb_device_mgr_get_instance();
  usb_device_mgr_on_vbus((UsbDeviceMgr *)(uintptr_t)(uVar1),param_2);
  return;
}

/* @k10d call_handler_with_fetched_arg_104b3e4a @ 0x104b3e4a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Fetches a value from an unknown helper and passes it with a second argument to a
 *   function pointer at 0x104b1ed4.
 * summary:
 *   The function calls get_or_init_ram_buffer_104b172a to obtain a value, then invokes the
 *   code pointer located at 0x104b1ed4, passing the fetched value and the original second
 *   parameter. No camera-specific behavior or subsystem is evident from the limited
 *   pseudocode and unknown callees.
 * @end */
void usb_device_facade_set_max_lun(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)usb_device_mgr_get_instance();
  usb_device_mgr_set_max_lun((UsbDeviceMgr *)(uintptr_t)((int)(uVar1)), (char)(param_2));
  return;
}

/* @k10d alloc_one_byte_if_null_104b3e68 @ 0x104b3e68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_device_facade_new(int param_1)

{
  if (param_1 == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_heap_if_flag_set_104b3e7c @ 0x104b3e7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_device_facade_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}
