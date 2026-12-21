#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_block_dev.h"
#include "usb_msc_bot_fsm.h"
#include "scsi_cmd_mgr.h"
#include "usb_msc_session.h"

/* @k10d get_or_init_sram_buffer_104af136 @ 0x104af136
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a fixed SDRAM buffer, initializing it once on first call.
 * summary:
 *   Checks the flag at 0x800491f8; if zero, sets it to 1 and calls two unnamed initializers
 *   (alloc_and_zero_small_struct_104af32c and prepend_to_singly_linked_list) with SDRAM
 *   addresses. Always returns the constant pointer 0x800491e4. The callees' roles are
 *   unknown, so the specific subsystem (e.g., image pipeline, event queue) cannot be
 *   determined from the pseudocode alone.
 * @end */
uint32_t usb_msc_session_get_instance(void)

{
  if (iRam800491f8 == 0) {
    iRam800491f8 = 1;
    usb_msc_session_new((void *)0x800491e4/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8001069c/*SDRAM*/);
  }
  return 0x800491e4/*SDRAM*/;
}

/* @k10d init_object_with_heap_buffer_104af168 @ 0x104af168
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_msc_session_init(int *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = (uint32_t)(uintptr_t)scsi_cmd_mgr_get_instance();
  scsi_cmd_mgr_init((ScsiCmdMgr *)(uintptr_t)(uVar1),param_2);
  iVar2 = heap_alloc_2(0x10000);
  param_1[2] = iVar2;
  iVar2 = (uintptr_t)(init_system_parameter_block(0));
  param_1[1] = iVar2;
  scsi_cmd_mgr_bind_dispatcher((ScsiCmdMgr *)(uintptr_t)(uVar1), iVar2);
  FUN_10536214((uint32_t *)(param_1[1]),param_1[2],0x10000);
  iVar2 = usb_msc_bot_fsm_new((cls_105b7838 *)0x0);
  *(int *)(iVar2 + 0xc) = param_1[1];
  *param_1 = iVar2;
  return;
}

/* @k10d call_three_init_routines_104af1dc @ 0x104af1dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three sequential initialization routines, passing the first argument to the
 *   last one.
 * summary:
 *   The function acts as a simple wrapper that calls get_or_init_sram_buffer_104ae40c with
 *   no arguments, then calls the function pointer at 0x104ae780, and finally calls
 *   initialize_object_and_call_virtual_slot_2 with the value from param_1. It serves as a
 *   sequence of setup or initialization steps, likely for a specific subsystem or module,
 *   given the caller context.
 * @end */
void usb_msc_session_start(uint32_t *param_1)

{
  scsi_cmd_mgr_get_instance();
  scsi_cmd_mgr_start_noop((ScsiCmdMgr *)(uintptr_t)((uint32_t)(0)));
  initialize_object_and_call_virtual_slot_2((uint32_t *)(*param_1));
  return;
}

/* @k10d release_three_object_handles @ 0x104af202
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Releases three object handles stored in a struct, calling a virtual method on the first
 *   if non-null.
 * summary:
 *   Reads the first pointer from param_1; if non-null, invokes virtual slot 1 (offset 0xc)
 *   with argument 3, then nulls it. Calls destroy_system_parameter_entry with the second
 *   handle and 3, then nulls it. Calls heap_free_2 with the third handle, then nulls it.
 *   Finally calls two unnamed functions get_or_init_sram_buffer_104ae40c and
 *   destroy_object_and_free_members.
 * @end */
void usb_msc_session_teardown(int *param_1)

{
  int iVar1;
  
  iVar1 = *param_1;
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 8)))[1].fn)(*(short *)(*(int *)(iVar1 + 8) + 8) + iVar1,3);
  }
  *param_1 = 0;
  destroy_system_parameter_entry(param_1[1],3);
  param_1[1] = 0;
  heap_free_2((cls_105c0074 *)(param_1[2]));
  param_1[2] = 0;
  scsi_cmd_mgr_teardown((ScsiCmdMgr *)(uintptr_t)((uint32_t)scsi_cmd_mgr_get_instance()));
  return;
}

/* @k10d store_value_in_struct_field @ 0x104af25e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_msc_session_set_transport(void *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)scsi_cmd_mgr_get_instance();
  scsi_cmd_mgr_set_transport((ScsiCmdMgr *)(uintptr_t)((int)(uVar1)), (void *)(uintptr_t)(param_2));
  *(uint32_t *)(*(int *)((int)param_1 + 4) + 0xc) = param_2;
  return;
}

/* @k10d build_pointer_array_from_sources @ 0x104af286
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates an array of param_4 pointers, initializes each via
 *   alloc_and_init_small_struct_104af372, copies data from param_2, and stores param_3
 *   values at offset +4.
 * summary:
 *   The function allocates a heap block of param_4*4 bytes and stores the pointer at
 *   param_1+0xc. It iterates param_4 times, calling alloc_and_init_small_struct_104af372 to
 *   initialize each slot, store_object_and_call_virtual_slot to copy data from param_2, and
 *   writes the corresponding value from param_3 at offset +4 of each slot. Finally, it
 *   calls an unknown function at 0x1053620a with param_1+4, the new array pointer, and
 *   param_4. The specific camera subsystem role is not determinable from the provided
 *   callees.
 * @end */
void usb_msc_session_init_luns(int param_1,int param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  uVar1 = heap_alloc_2(param_4 << 2);
  *(uint32_t *)(param_1 + 0xc) = uVar1;
  uVar3 = 0;
  if (0 < param_4) {
    do {
      iVar4 = *(int *)(param_1 + 0xc);
      iVar2 = uVar3 * 4;
      uVar1 = (uintptr_t)(usb_msc_block_dev_new((uint32_t *)0x0));
      *(uint32_t *)(iVar4 + iVar2) = uVar1;
      usb_msc_block_dev_attach((int *)(*(uint32_t *)(iVar2 + *(int *)(param_1 + 0xc))),(int)(*(uint32_t *)(iVar2 + param_2)));
      *(uint32_t *)(*(int *)(iVar2 + *(int *)(param_1 + 0xc)) + 4) =
           *(uint32_t *)(iVar2 + param_3);
      uVar3 = uVar3 + 1 & 0xff;
    } while ((int)uVar3 < param_4);
  }
  FUN_1053620a((int)(*(uint32_t *)(param_1 + 4)), (uint32_t)(*(uint32_t *)(param_1 + 0xc)), (uint8_t)(param_4));
  return;
}

/* @k10d call_handler_with_fetched_arg_104af30e @ 0x104af30e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Fetches a value from an unknown function and passes it with a second argument to a
 *   function pointer.
 * summary:
 *   The function calls get_or_init_sram_buffer_104ae40c to obtain a value, then invokes the
 *   code pointer at 0x104ae880 with that value and the second input parameter. It acts as a
 *   simple trampoline or dispatcher. The roles of the callee and the target function
 *   pointer are unknown.
 * @end */
void usb_msc_session_set_ext_arg(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)scsi_cmd_mgr_get_instance();
  scsi_cmd_mgr_set_ext_arg((ScsiCmdMgr *)(uintptr_t)((int)(uVar1)), (uint32_t)(param_2));
  return;
}

/* @k10d alloc_and_zero_small_struct_104af32c @ 0x104af32c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_msc_session_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x14), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    *(uint8_t *)(param_1 + 4) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104af35a @ 0x104af35a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_msc_session_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}
