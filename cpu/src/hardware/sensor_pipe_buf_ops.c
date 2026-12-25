/*
 * #216 SensorPipeBufOps (52 AE/sensor pipeline buffer helpers from 232_/234_): clean Phase-A consolidation
 * Consolidated from 232_menu_setting_manager, 234_settings_menu_init (52 functions).
 * VA range: 0x104c438a..0x104c9332.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_pipe_buf_ops.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "gui_size.h"
#include "rtos_task.h"
#include "async_listener_slot.h"
#include "rtos_semaphore.h"
#include "playback_image_catalog.h"
#include "ae_settings_calc_driver.h"
#include "sensor_pipeline_ops.h"
#include "state_struct_utils_229.h"
#include "config_mgr_ops.h"
#include "aligned_pool_buf.h"
#include "playback_viewport.h"
#include "runtime_lib_ops.h"
#include "param_event_handler_101.h"
#include "lib911_fcmp.h"
#include "sensor_pipe_cmd_ops.h"
#include "imaging_ctx_ops.h"
#include "viewport_crop_ops.h"

/* @k10d cls_105b9574_delete @ 0x104c438a
 * name: verified (structural evidence: stores vtable 0x105b9574 to *this; heap_free(this) under (param_2 & 1))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9574 (vtable 0x105b9574): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9574 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9574_delete(cls_105b9574 *param_1,uint param_2)

{
  if (param_1 != (cls_105b9574 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b9574/*ROM*/);
    param_1->field_0x14 = 0x105b95ac/*ROM*/;
    param_1->field_0x18 = 0x105b95c4/*ROM*/;
    gui_size_delete((GuiSize *)(void *)&param_1->field_0x1e8, 2);
    gui_size_delete((GuiSize *)(void *)&param_1->field_0xc4, 2);
    gui_size_delete((GuiSize *)(void *)&param_1->field_0x54, 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x34), 2);
    async_listener_slot_delete((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x1c,2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    rtos_task_delete((RtosTask *)(&param_1->field_0x4),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_subfields_104c4438 @ 0x104c4438
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Initializes three sub-structures within an object by calling helper functions on
 *   specific offsets.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls three initialization
 *   helpers on different offsets: forward_three_args_to_helper_10459edc at offset 0x20 with
 *   arguments (1,1), wait_flg_obj at offset 0x34 with argument 0, and
 *   rtos_task_alloc_and_create at offset 4 with arguments (0x10, 0x2000, 4). It returns 1.
 *   The specific roles of the callees are unknown, but the pattern suggests setting up
 *   internal state or sub-objects.
 * @end */

uint32_t init_object_subfields_104c4438(cls_105b9574 *param_1)

{
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)(&((uint32_t *)&(param_1->field_0x1c))[1]), 1, 1);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x34), 0);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2c1c),0x10,0x2000,4);
  return 1;
}

/* @k10d FUN_104c447a @ 0x104c447a
 * unit: 232_menu_setting_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */

__attribute__((noinline, noipa)) uint32_t FUN_104c447a(void)

{
  return 1;
}

/* @k10d empty_stub_104c447e @ 0x104c447e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 232_menu_setting_manager (address-natural: after FUN_104c447a 0x104c447a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104c447e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d store_exposure_value_from_params @ 0x104c4480
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

uint32_t store_exposure_value_from_params(cls_105b9574 *param_1,int param_2,int *param_3)

{
  int iVar1;
  uint32_t bit;
  
  if (param_2 != 0x10009) {
    if (param_2 < 0x1000a) {
      if (param_2 != 0x10008) {
        return 0;
      }
    }
    else if ((param_2 != 0x1000d) && (param_2 != 0x41000)) {
      return 0;
    }
  }
  iVar1 = *param_3;
  if (iVar1 == 3) {
    param_1->field_0x3c = (param_3[2] * 100) / param_3[3];
    bit = 0x1000000;
  }
  else if (iVar1 == 0) {
    param_1->field_0x40 = 1;
    bit = 0x2000000;
  }
  else if (iVar1 == 1) {
    param_1->field_0x44 = param_3[1];
    param_1->field_0x40 = 0;
    bit = 0x4000000;
  }
  else {
    if (iVar1 != 2) {
      return 0;
    }
    param_1->field_0x40 = 1;
    bit = 0x8000000;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x34), bit);
  return 0;
}

/* @k10d call_subroutine_on_field_0x48 @ 0x104c457c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 32-bit value at offset 0x48 of the object pointed to by param_1 and passes it
 *   as the sole argument to playback_catalog_init.
 * summary:
 *   This is a one-line wrapper that extracts a pointer or handle stored at offset 0x48 of a
 *   struct and forwards it to the callee playback_catalog_init. No other side
 *   effects, loops, or state modifications are visible in the pseudocode. The specific role
 *   of the field or the callee is not determinable from the provided information.
 * @end */

void call_subroutine_on_field_0x48(int param_1, uint32_t param_x1)
{
  playback_catalog_init((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)), (uint32_t)param_x1);
  return;
}

/* @k10d call_helper_on_field_0x48 @ 0x104c458e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 32-bit value at offset 0x48 of the object in param_1 and passes it to
 *   playback_catalog_reset.
 * summary:
 *   A one-line wrapper that dereferences param_1 + 0x48 and forwards that value as the sole
 *   argument to playback_catalog_reset. No other side effects or state
 *   changes are visible in this function. The role of playback_catalog_reset
 *   and the meaning of the 0x48 field are unknown from the provided information.
 * @end */

void call_helper_on_field_0x48(int param_1)

{
  playback_catalog_reset((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
  return;
}

/* @k10d init_object_with_params_104c45a0 @ 0x104c45a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_params_104c45a0(int param_1,void *param_2,uint32_t param_3,int param_4,uint32_t param_5,
                 uint32_t param_6,uint32_t param_7,uint32_t param_8,uint32_t param_9,
                 uint8_t param_10)

{
  int iVar1;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0x50) = param_3;
  iVar1 = 8;
  do {
    iVar1 = iVar1 + -4;
    *(uint32_t *)(iVar1 + param_1 + 0x54) = *(uint32_t *)(iVar1 + param_4);
  } while (iVar1 != 0);
  *(uint32_t *)(param_1 + 0x5c) = param_5;
  *(uint32_t *)(param_1 + 0x60) = param_6;
  *(uint32_t *)(param_1 + 100) = param_7;
  *(uint32_t *)(param_1 + 0x7c) = param_8;
  *(uint32_t *)(param_1 + 0x68) = param_9;
  *(uint8_t *)(param_1 + 0x6c) = param_10;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x1);
  return;
}

/* @k10d init_object_with_three_fields_104c4608 @ 0x104c4608
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting fields at offsets 0x1c, 0x84, and 0x34.
 * summary:
 *   The function takes an object pointer (param_1) and two values. It calls
 *   set_pointer_and_clear_flag to initialize a sub-object at offset 0x1c with param_2,
 *   calls clear_flag_and_call_subroutine_104c4c74 on the main object, stores param_3 at
 *   offset 0x84, and calls set_flg_obj on a flag object at offset 0x34. The specific
 *   subsystem is not identifiable from the provided information.
 * @end */

void init_object_with_three_fields_104c4608(int param_1,int param_2,uint32_t param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0x84) = param_3;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x2);
  return;
}

/* @k10d init_object_with_three_params_104c4638 @ 0x104c4638
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting fields at offsets 0x1c, 0x84, and 0x34 using the
 *   provided parameters.
 * summary:
 *   The function takes an object pointer (param_1) and two data parameters. It calls
 *   set_pointer_and_clear_flag to initialize the field at offset 0x1c with param_2, calls
 *   clear_flag_and_call_subroutine_104c4c74 on the object itself, stores param_3 at offset
 *   0x84, and calls set_flg_obj on the field at offset 0x34. The specific subsystem is not
 *   identifiable from the available information.
 * @end */

void init_object_with_three_params_104c4638(int param_1,int param_2,uint32_t param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0x84) = param_3;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x4);
  return;
}

/* @k10d init_object_with_two_ids_104c4668 @ 0x104c4668
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_two_ids_104c4668(int param_1,void *param_2,uint16_t param_3,uint16_t param_4)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint16_t *)(param_1 + 0x6e) = param_3;
  *(uint16_t *)(param_1 + 0x70) = param_4;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x8);
  return;
}

/* @k10d init_object_with_three_fields_104c469e @ 0x104c469e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_three_fields_104c469e(int param_1,void *param_2,uint32_t param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0x74) = param_3;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x10);
  return;
}

/* @k10d init_object_with_two_ids_104c46ce @ 0x104c46ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_two_ids_104c46ce(int param_1,void *param_2)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x20);
  return;
}

/* @k10d init_object_with_three_params_104c46f8 @ 0x104c46f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_three_params_104c46f8(int param_1,int param_2,uint32_t param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0x84) = param_3;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x40);
  return;
}

/* @k10d init_object_with_two_ids_104c4728 @ 0x104c4728
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_two_ids_104c4728(int param_1,int param_2,void *param_3,uint32_t param_4)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(void **)(param_1 + 0x78) = param_3;
  *(uint32_t *)(param_1 + 0x7c) = param_4;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x80);
  return;
}

/* @k10d init_object_with_three_fields_104c475e @ 0x104c475e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_three_fields_104c475e(int param_1,int param_2)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x100);
  return;
}

/* @k10d init_object_with_two_ids_104c478a @ 0x104c478a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_two_ids_104c478a(int param_1,int param_2,uint16_t param_3,void *param_4)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint16_t *)(param_1 + 0x9e) = param_3;
  *(void **)(param_1 + 0x98) = param_4;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x200);
  return;
}

/* @k10d init_object_with_two_pointers_104c47c2 @ 0x104c47c2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_two_pointers_104c47c2(int param_1,int param_2,uint32_t param_3,void *param_4)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0x88) = param_3;
  *(void **)(param_1 + 0x8c) = param_4;
  *(uint32_t *)(param_1 + 0x80) = 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x400);
  return;
}

/* @k10d call_helper_with_struct_field_104c4800 @ 0x104c4800
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 4-byte field from a struct and passes it with a computed value to a helper
 *   function.
 * summary:
 *   The function extracts a 32-bit value from offset 0x48 of the object pointed to by
 *   param_1. It calls read_byte_at_offset_five_1051e50e with param_2 to obtain a value,
 *   then passes both the extracted field and the result to
 *   playback_catalog_copy_slot_to_active. The specific roles of the struct field and the
 *   helper functions are not determinable from the provided pseudocode and unknown callees.
 * @end */

void call_helper_with_struct_field_104c4800(int param_1,int param_2)

{
  uint8_t uVar1;
  uint32_t uVar2;
  
  uVar2 = *(uint32_t *)(param_1 + 0x48);
  uVar1 = read_byte_at_offset_five_1051e50e(param_2);
  playback_catalog_copy_slot_to_active((PlaybackImageCatalog *)(uintptr_t)(uVar2),uVar1);
  return;
}

/* @k10d update_object_field_and_notify_104c4824 @ 0x104c4824
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Reads a value from param_2, writes it to an object field at offset 0x48, and passes the
 *   result to a third function.
 * summary:
 *   The function calls read_byte_at_offset_five_1051e50e with param_2 to obtain a value. It
 *   then writes this value to the memory location at param_1 + 0x48 via playback_catalog_copy_active_to_slot.
 *   It subsequently reads the value back (or computes a related value) using
 *   playback_catalog_get_cache_slot and passes both the original param_2 and the new value to
 *   write_array_element_1051e4e2. The specific subsystem is not identifiable from the
 *   provided pseudocode and unknown callees.
 * @end */

void update_object_field_and_notify_104c4824(int param_1,int param_2)

{
  uint8_t uVar2;
  uint32_t uVar1;
  
  uVar2 = read_byte_at_offset_five_1051e50e(param_2);
  playback_catalog_copy_active_to_slot((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),uVar2);
  uVar1 = playback_catalog_get_cache_slot((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),uVar2);
  write_array_element_1051e4e2(param_2,uVar2,uVar1);
  return;
}

/* @k10d init_object_with_two_pointers_104c4868 @ 0x104c4868
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_two_pointers_104c4868(int param_1,int param_2,uint32_t param_3,void *param_4)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0x90) = param_3;
  *(void **)(param_1 + 0x94) = param_4;
  *(uint32_t *)(param_1 + 0x80) = 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x800);
  return;
}

/* @k10d init_object_with_three_params_104c48a6 @ 0x104c48a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_three_params_104c48a6(int param_1,void *param_2,uint32_t param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint8_t *)(param_1 + 0x9c) = 0;
  *(uint32_t *)(param_1 + 0x7c) = param_3;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x1000);
  return;
}

/* @k10d init_object_with_flag_and_callback @ 0x104c48de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_flag_and_callback(int param_1,void *param_2)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint8_t *)(param_1 + 0x9c) = 1;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x1000);
  return;
}

/* @k10d init_object_with_flag_and_byte_104c4910 @ 0x104c4910
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_flag_and_byte_104c4910(int param_1,void *param_2,uint8_t param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint8_t *)(param_1 + 0xa0) = param_3;
  *(uint8_t *)(param_1 + 0x9c) = 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x2000);
  return;
}

/* @k10d init_object_with_flag_and_byte_104c4948 @ 0x104c4948
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_flag_and_byte_104c4948(int param_1,void *param_2,uint8_t param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint8_t *)(param_1 + 0xa0) = param_3;
  *(uint8_t *)(param_1 + 0x9c) = 1;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x2000);
  return;
}

/* @k10d init_object_with_two_ids_104c4980 @ 0x104c4980
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_two_ids_104c4980(int param_1,void *param_2,uint16_t param_3,uint32_t param_4)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint16_t *)(param_1 + 0x9e) = param_3;
  *(uint32_t *)(param_1 + 0x98) = param_4;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x4000);
  return;
}

/* @k10d init_object_with_params_104c49b8 @ 0x104c49b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_params_104c49b8(int param_1,int param_2,uint16_t param_3,uint8_t param_4,uint8_t param_5)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint16_t *)(param_1 + 0xa2) = param_3;
  *(uint8_t *)(param_1 + 0xa4) = param_4;
  *(uint8_t *)(param_1 + 0xa5) = param_5;
  *(uint8_t *)(param_1 + 0x9c) = 0;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x8000);
  return;
}

/* @k10d init_object_with_params_104c4a00 @ 0x104c4a00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_params_104c4a00(int param_1,int param_2,uint16_t param_3,uint8_t param_4,uint8_t param_5)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint16_t *)(param_1 + 0xa2) = param_3;
  *(uint8_t *)(param_1 + 0xa4) = param_4;
  *(uint8_t *)(param_1 + 0xa5) = param_5;
  *(uint8_t *)(param_1 + 0x9c) = 1;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x8000);
  return;
}

/* @k10d init_object_with_three_fields_104c4a48 @ 0x104c4a48
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_three_fields_104c4a48(int param_1,void *param_2,uint32_t param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0xa8) = param_3;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x10000);
  return;
}

/* @k10d init_object_with_four_params @ 0x104c4a7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_four_params(int param_1,void *param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
                 ,uint32_t param_6)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0xac) = param_3;
  *(uint32_t *)(param_1 + 0xb0) = param_4;
  *(uint32_t *)(param_1 + 0xb4) = param_5;
  *(uint32_t *)(param_1 + 0xb8) = param_6;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x20000);
  return;
}

/* @k10d init_object_with_param_block @ 0x104c4ac2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object struct by copying a parameter block and setting individual
 *   fields.
 * summary:
 *   The function writes param_2 into the object at offset 0x1c via
 *   set_pointer_and_clear_flag, calls clear_flag_and_call_subroutine_104c4c74 on the
 *   object, and then populates fields from 0xbc to 0xe0 with the remaining parameters. It
 *   copies an 8-byte block from param_5 into offsets 0xc4-0xcb, sets five 32-bit fields and
 *   one byte field, and finally calls set_flg_obj on a flag at offset 0x34. The caller is
 *   pack_and_forward_event_params.
 * @end */

void init_object_with_param_block(int param_1,int param_2,uint32_t param_3,void *param_4,int param_5,
                 uint32_t param_6,uint32_t param_7,uint32_t param_8,uint32_t param_9,
                 uint32_t param_10,uint8_t param_11)

{
  int iVar1;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0xbc) = param_3;
  *(void **)(param_1 + 0xc0) = param_4;
  iVar1 = 8;
  do {
    iVar1 = iVar1 + -4;
    *(uint32_t *)(iVar1 + param_1 + 0xc4) = *(uint32_t *)(iVar1 + param_5);
  } while (iVar1 != 0);
  *(uint32_t *)(param_1 + 0xcc) = param_6;
  *(uint32_t *)(param_1 + 0xd0) = param_7;
  *(uint32_t *)(param_1 + 0xd4) = param_8;
  *(uint32_t *)(param_1 + 0xd8) = param_9;
  *(uint32_t *)(param_1 + 0xdc) = param_10;
  *(uint8_t *)(param_1 + 0xe0) = param_11;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x40000);
  return;
}

/* @k10d init_object_with_seven_params @ 0x104c4b32
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by storing seven parameters at fixed offsets and setting a flag.
 * summary:
 *   The function writes param_3 through param_8 into the object at offsets 0xe4, 0xcc,
 *   0xd0, 0xd4, 0xd8, and 0xe0 respectively. It calls set_pointer_and_clear_flag with a
 *   pointer to offset 0x1c and param_2, and calls clear_flag_and_call_subroutine_104c4c74
 *   with the object pointer. Finally, it calls set_flg_obj on the field at offset 0x34.
 * @end */

void init_object_with_seven_params(int param_1,int param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5,
                 uint32_t param_6,uint32_t param_7,uint8_t param_8)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),(void *)param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0xe4) = param_3;
  *(uint32_t *)(param_1 + 0xcc) = param_4;
  *(uint32_t *)(param_1 + 0xd0) = param_5;
  *(uint32_t *)(param_1 + 0xd4) = param_6;
  *(uint32_t *)(param_1 + 0xd8) = param_7;
  *(uint8_t *)(param_1 + 0xe0) = param_8;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x80000);
  return;
}

/* @k10d init_struct_with_fields_and_flags @ 0x104c4b86
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a struct by copying fields from a source and setting a flag.
 * summary:
 *   The function calls set_pointer_and_clear_flag and
 *   clear_flag_and_call_subroutine_104c4c74 on the object. It stores parameters at offsets
 *   0x1e0, 0x1e4, 0x1f0, and 0x1f4 (byte). It copies 8 bytes from param_4 to offset 0x1e8.
 *   Finally, it calls set_flg_obj on the flag field at offset 0x34.
 * @end */

void init_struct_with_fields_and_flags(int param_1,void *param_2,uint32_t param_3,int param_4,uint32_t param_5,
                 uint32_t param_6,uint8_t param_7)

{
  int iVar1;
  
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0x1e0) = param_3;
  *(uint32_t *)(param_1 + 0x1e4) = param_5;
  iVar1 = 8;
  do {
    iVar1 = iVar1 + -4;
    *(uint32_t *)(iVar1 + param_1 + 0x1e8) = *(uint32_t *)(iVar1 + param_4);
  } while (iVar1 != 0);
  *(uint32_t *)(param_1 + 0x1f0) = param_6;
  *(uint8_t *)(param_1 + 500) = param_7;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x100000);
  return;
}

/* @k10d init_object_with_three_fields_104c4be6 @ 0x104c4be6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_three_fields_104c4be6(int param_1,void *param_2,uint32_t param_3)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0x1e0) = param_3;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x200000);
  return;
}

/* @k10d init_object_with_six_params @ 0x104c4c1c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void init_object_with_six_params(int param_1,void *param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5
                 ,uint32_t param_6,uint32_t param_7,uint32_t param_8)

{
  async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 0x1c),param_2);
  clear_flag_and_call_subroutine_104c4c74(param_1);
  *(uint32_t *)(param_1 + 0x1f8) = param_3;
  *(uint32_t *)(param_1 + 0x1fc) = param_4;
  *(uint32_t *)(param_1 + 0x200) = param_5;
  *(uint32_t *)(param_1 + 0x204) = param_6;
  *(uint32_t *)(param_1 + 0x208) = param_7;
  *(uint32_t *)(param_1 + 0x20c) = param_8;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0x400000);
  return;
}

/* @k10d clear_flag_and_call_subroutine_104c4c74 @ 0x104c4c74
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Clears a byte at offset 0x218 in the object and calls a helper with the value at offset
 *   0x48.
 * summary:
 *   The function writes zero to the byte at param_1 + 0x218, then invokes
 *   playback_catalog_clear_busy_flag passing the 32-bit value stored at param_1 + 0x48. It is
 *   called from eight nearby functions, suggesting it is a common cleanup or state-reset
 *   step. The role of the callee and the specific object fields is not determinable from
 *   the provided information.
 * @end */

__attribute__((noinline, noipa)) void clear_flag_and_call_subroutine_104c4c74(int param_1)

{
  *(uint8_t *)(param_1 + 0x218) = 0;
  playback_catalog_clear_busy_flag((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
  return;
}

/* @k10d set_flag_and_call_callback @ 0x104c4c8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

void set_flag_and_call_callback(int param_1)

{
  *(uint8_t *)(param_1 + 0x218) = 1;
  playback_catalog_set_busy_flag((PlaybackImageCatalog *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x48))));
  return;
}

/* @k10d dispatch_pending_event_flags_104c4ca8 @ 0x104c4ca8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_pending_event_flags_104c4ca8(cls_105b9574 *param_1)

{
  uint32_t *puVar1;
  uint uStack_c;
  
  do {
    uStack_c = 0;
    puVar1 = &param_1->field_0x34;
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0xffffffff, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
    if ((uStack_c & 1) != 0) {
      sp_process_sensor_readout_buffer_104cb0b2((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
    }
    if ((uStack_c & 2) != 0) {
      sp_check_and_set_flag_0x214_104cb468((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 2);
    }
    if ((uStack_c & 4) != 0) {
      sp_check_and_set_flag_0x214_104cb49e((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 4);
    }
    if ((uStack_c & 8) != 0) {
      sp_store_query_result_and_flag((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 8);
    }
    if ((uStack_c & 0x10) != 0) {
      sp_set_object_flags_and_call_helper((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x10);
    }
    if ((uStack_c & 0x20) != 0) {
      sp_store_value_and_constant_in_struct((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x20);
    }
    if ((uStack_c & 0x40) != 0) {
      sp_check_and_set_flag_0x214_104cb55e((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x40);
    }
    if ((uStack_c & 0x80) != 0) {
      sp_update_object_state_flags_104cb594((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x80);
    }
    if ((uStack_c & 0x100) != 0) {
      sp_store_value_at_offset_0x214((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x100);
    }
    if ((uStack_c & 0x200) != 0) {
      sp_check_flag_and_call_helper_104cb608((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x200);
    }
    if ((uStack_c & 0x400) != 0) {
      sp_dispatch_state_machine_on_param((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x400);
    }
    if ((uStack_c & 0x800) != 0) {
      sp_dispatch_mode_transition_handler_104cbb46((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x800);
    }
    if ((uStack_c & 0x1000) != 0) {
      sp_poll_status_and_dispatch_event_104cbf40((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x1000);
    }
    if ((uStack_c & 0x2000) != 0) {
      sp_poll_status_and_set_error_code_104cc064((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x2000);
    }
    if ((uStack_c & 0x4000) != 0) {
      sp_poll_status_and_dispatch_event_104cc18c((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x4000);
    }
    if ((uStack_c & 0x8000) != 0) {
      sp_poll_status_and_set_error_code_104cc298((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x8000);
    }
    if ((uStack_c & 0x10000) != 0) {
      sp_set_status_code_and_flag((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x10000);
    }
    if ((uStack_c & 0x20000) != 0) {
      sp_process_buffer_state_transition_104cc440((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x20000);
    }
    if ((uStack_c & 0x40000) != 0) {
      sp_process_sensor_readout_request_104cc5aa((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x40000);
    }
    if ((uStack_c & 0x80000) != 0) {
      sp_init_object_with_seven_allocs((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x80000);
    }
    if ((uStack_c & 0x100000) != 0) {
      imaging_ctx_process_sensor_readout_event_a((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x100000);
    }
    if ((uStack_c & 0x200000) != 0) {
      imaging_ctx_process_sensor_readout_event_b((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x200000);
    }
    if ((uStack_c & 0x400000) != 0) {
      process_sensor_readout_buffers((int)(param_1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->field_0x34), 0x400000);
    }
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)(AsyncListenerSlot *)(int *)&param_1->field_0x1c,*(uint32_t *)((int)param_1 + 0x210),*(uint32_t *)((int)param_1 + 0x214));
  } while( true );
}

/* @k10d propagate_state_to_three_objects @ 0x104c501e
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Computes a state value from a source object and writes it to three destination objects.
 * summary:
 *   The function calls playback_catalog_select_entry with two fields from param_1 to obtain a
 *   pointer. It then determines a value (uVar4) based on the field at param_1+0x50,
 *   optionally calling cm_read_byte_at_offset_104c2842 if that field is 1. Finally, it calls
 *   copy_large_struct to copy the pointer to offset 0x34 of param_2, param_3, and param_4,
 *   sets the value at offset 0x18, and clears the byte at offset 0x210 for each of the
 *   three destinations. The specific subsystem (e.g., display, metering) is not
 *   determinable from the provided context.
 * @end */

uint32_t propagate_state_to_three_objects(int param_1,void *param_2,void *param_3,int param_4)

{
  int iVar1;
  uint32_t *puVar2;
  char cVar3;
  uint32_t uVar4;
  uint32_t uStack_c;
  
  puVar2 = (uint32_t *)
           playback_catalog_select_entry((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)),*(uint32_t *)(param_1 + 0x7c));
  uStack_c = 1;
  iVar1 = *(int *)(param_1 + 0x50);
  uVar4 = 2;
  if (iVar1 == 1) {
    cVar3 = cm_read_byte_at_offset_104c2842(puVar2,1);
    if (cVar3 == '\0') {
      uVar4 = 0;
    }
    else {
      uVar4 = 1;
    }
  }
  else if (iVar1 == 0) {
    uVar4 = 2;
  }
  else if (iVar1 == 2) {
    uVar4 = 0;
  }
  else if (iVar1 == 3) {
    uVar4 = 1;
  }
  else {
    uStack_c = 0;
  }
  copy_large_struct((uint32_t *)((int)param_2 + 0x34),puVar2);
  *(uint32_t *)((int)param_2 + 0x18) = uVar4;
  *(uint8_t *)((int)param_2 + 0x210) = 0;
  copy_large_struct((uint32_t *)((int)param_3 + 0x34),puVar2);
  *(uint32_t *)((int)param_3 + 0x18) = uVar4;
  *(uint8_t *)((int)param_3 + 0x210) = 0;
  copy_large_struct((uint32_t *)(param_4 + 0x34),puVar2);
  *(uint32_t *)(param_4 + 0x18) = uVar4;
  *(uint8_t *)(param_4 + 0x210) = 0;
  return uStack_c;
}

/* @k10d process_sensor_readout_request_104c50e4 @ 0x104c50e4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Validates and dispatches a sensor readout command, handling initialization or data
 *   transfer based on state.
 * summary:
 *   The function checks a status flag via cm_read_byte_at_offset_104c2842. If valid, it
 *   processes the request using aligned_pool_buf_alloc. Depending on the state at
 *   param_1+0x50, it either initializes a buffer (calling
 *   playback_catalog_queue_op_param and looping with eventflag_wai_flg) or performs a
 *   data transfer (calling playback_catalog_queue_op_0). It sets a flag at param_1+0x219 and
 *   returns a status code.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int process_sensor_readout_request_104c50e4(int param_1,void *param_2)

{
  char cVar4;
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  int extraout_r4;
  int iVar5;
  uint32_t uVar6;
  uint32_t *puVar7;
  /* stock frame offsets 0x3c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_3c[2];
    uint8_t pad_0_[40];
    uint uStack_c;
  } frame_;
  puVar7 = (uint32_t *)frame_.auStack_3c;
  iVar5 = *(int *)((int)param_2 + 0x18);
  *(uint8_t *)(param_1 + 0x219) = 0;
  cVar4 = cm_read_byte_at_offset_104c2842((char *)((int)param_2 + 0x34),iVar5);
  if (cVar4 == '\0') {
    *(uint8_t *)((int)param_2 + 0x210) = 0;
    iVar5 = 0;
  }
  else {
    uVar1 = cm_FUN_104c287e((int)((void *)((int)param_2 + 0x34)), (int)(iVar5));
    iVar2 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)(param_2),uVar1);
    if (iVar2 == 0) {
      if (*(int *)((int)param_2 + 0x10) == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
      *(uint8_t *)((int)param_2 + 0x210) = 0;
      iVar5 = 0;
    }
    else {
      if (*(int *)(param_1 + 0x50) == 0) {
        rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), (uint)(0xffffffff));
        iVar2 = *(int *)(param_1 + 0x48);
        uVar3 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)param_2));
        uVar1 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(param_2)));
        uVar6 = *(uint32_t *)((int)param_2 + 0x3c);
        *puVar7 = uVar1;
        puVar7[1] = uVar6;
        extraout_r4 = playback_catalog_queue_op_param((PlaybackImageCatalog *)(uintptr_t)(iVar2),param_1 + 0x18,iVar5,uVar3,*puVar7,puVar7[1]);
        iVar5 = 0;
        if (extraout_r4 != 0) {
          frame_.uStack_c = 0;
          do {
            rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0xf000000, (uint32_t *)(void *)(&frame_.uStack_c), _DAT_105a2af0/*ROM*/);
            rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), frame_.uStack_c);
          } while ((frame_.uStack_c & 0xe000000) == 0);
          playback_catalog_finish_op((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
          if (*(int *)(param_1 + 0x40) == 0) {
            iVar5 = 0;
          }
          else {
            iVar5 = 1;
          }
        }
      }
      else {
        iVar2 = *(int *)(param_1 + 0x48);
        uVar3 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)param_2));
        uVar1 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(param_2)));
        *puVar7 = *(uint32_t *)((int)param_2 + 0x3c);
        iVar5 = playback_catalog_queue_op_0((PlaybackImageCatalog *)(uintptr_t)(iVar2),iVar5,uVar3,uVar1,*puVar7);
      }
      if (((iVar5 == 0) && (iVar2 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48))), iVar2 == 0)) &&
         (iVar2 = playback_catalog_get_ready_flag((PlaybackImageCatalog *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x48)))), iVar2 != 0)) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
      *(char *)((int)param_2 + 0x210) = (char)iVar5;
    }
  }
  return iVar5;
}

/* @k10d dispatch_param_based_on_flag @ 0x104c528e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Copies struct fields and dispatches to one of two handlers based on a flag at offset
 *   0x1c.
 * summary:
 *   The function copies a 4-byte value from param_2+0x18 to param_3+0x18 and calls
 *   copy_large_struct to copy data at offset 0x34. It then calls a function pointer at
 *   0x104c284c to obtain a pointer iVar1. Based on the value at iVar1+0x1c, it calls either
 *   process_event_with_fallback (if flag is 1) or
 *   allocate_and_configure_three_buffers_104c5420 (if flag is 0 and additional conditions
 *   are met), otherwise returns 0. The result is stored at param_3+0x210 and returned.
 * @end */

uint dispatch_param_based_on_flag(int param_1,void *param_2,void *param_3)

{
  int iVar1;
  bool bVar2;
  uint uVar3;
  
  copy_large_struct((uint32_t *)((int)param_3 + 0x34),(uint32_t *)((int)param_2 + 0x34));
  uVar3 = 0;
  *(uint32_t *)((int)param_3 + 0x18) = *(uint32_t *)((int)param_2 + 0x18);
  iVar1 = cm_FUN_104c284c((int)((int)param_2 + 0x34), (int)(*(uint32_t *)((int)param_2 + 0x18)));
  if (*(int *)(iVar1 + 0x1c) == 1) {
    bVar2 = process_event_with_fallback(param_1,(int)param_2,param_3);
    uVar3 = (uint)bVar2;
  }
  else if (*(int *)(iVar1 + 0x1c) == 0) {
    if (((*(int *)(iVar1 + 0x20) == 0) || (*(int *)(iVar1 + 0x28) == 1)) ||
       (*(short *)(iVar1 + 0x24) == 8)) {
      uVar3 = allocate_and_configure_three_buffers_104c5420(param_1,(int)param_2,param_3);
    }
  }
  else {
    uVar3 = 0;
  }
  *(char *)((int)param_3 + 0x210) = (char)uVar3;
  return uVar3;
}

/* @k10d process_event_with_fallback @ 0x104c530e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Attempts to process an event via a primary handler, falling back to a secondary handler
 *   with extended parameters if the first fails.
 * summary:
 *   The function initializes a local structure and calls init_struct_and_call_two_helpers
 *   with parameters derived from param_1 and param_2. If this call succeeds, it invokes
 *   write_two_words_to_struct_104c3ec4 and compute_buffer_size_and_init; if
 *   compute_buffer_size_and_init returns 0 and a specific field in param_3 is 2, it sets a
 *   flag at param_1+0x219. If the initial call fails or the secondary path fails, it
 *   constructs a larger parameter array from fields in param_3 and calls
 *   build_and_send_command_packet_104c2df6. It cleans up the local structure via
 *   free_heap_if_flagged_1045c402 before returning the success status.
 * @end */

__attribute__((noinline, noipa)) bool process_event_with_fallback(int param_1,int param_2,void *param_3)

{
  uint uVar1;
  uint32_t uVar2;
  bool bVar4;
  int iVar3;
  uint32_t uVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  int *piVar8;
  /* stock frame offsets 0x48..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_48[5];
    uint8_t pad_0_[32];
    uint32_t auStack_14[2];
    uint32_t uStack_c;
  } frame_;
  piVar8 = (int *)frame_.auStack_48;
  gui_size_new_default((GuiSize *)(void *)frame_.auStack_14);
  frame_.uStack_c = 2;
  *(uint8_t *)(param_1 + 0x219) = 0;
  uVar5 = *(uint32_t *)(param_1 + 0x4c);
  uVar1 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)(param_2));
  uVar2 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(param_2)));
  *piVar8 = (int)&frame_.uStack_c;
  bVar4 = init_struct_and_call_two_helpers(uVar5,uVar1,uVar2,frame_.auStack_14,(uint32_t *)*piVar8);
  if (bVar4) {
    write_two_words_to_struct_104c3ec4(param_2,frame_.auStack_14);
    iVar3 = compute_buffer_size_and_init(param_3,frame_.auStack_14,2);
    if (iVar3 == 0) {
      if (*(int *)((int)param_3 + 0x10) == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
      gui_size_delete((GuiSize *)(void *)frame_.auStack_14, 2);
      bVar4 = false;
    }
    else {
      uVar6 = *(uint32_t *)(param_1 + 0x4c);
      uVar1 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)(param_2));
      uVar5 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(param_2)));
      uVar2 = *(uint32_t *)((int)param_3 + 0x24);
      uVar7 = *(uint32_t *)((int)param_3 + 0x28);
      *piVar8 = *(uint32_t *)((int)param_3 + 0x20);
      piVar8[2] = uVar7;
      piVar8[3] = frame_.uStack_c;
      piVar8[1] = uVar2;
      piVar8[4] = 2;
      bVar4 = build_and_send_command_packet_104c2df6(uVar6,uVar1,uVar5,frame_.auStack_14,*piVar8,piVar8[1],piVar8[2],piVar8[3],
                           piVar8[4]);
      gui_size_delete((GuiSize *)(void *)frame_.auStack_14, 2);
    }
  }
  else {
    gui_size_delete((GuiSize *)(void *)frame_.auStack_14, 2);
    bVar4 = false;
  }
  return bVar4;
}

/* @k10d allocate_and_configure_three_buffers_104c5420 @ 0x104c5420
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) int allocate_and_configure_three_buffers_104c5420(int param_1,int param_2,void *param_3)

{
  struct {
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_24;
  uint32_t uVar1;
  cls_105b934c *pcVar2;
  cls_105b9458 *pcVar3;
  ushort uVar12;
  ushort uVar13;
  int iVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  uint32_t uVar14;
  uint32_t *puVar15;
  uint32_t uVar16;
  uint *puVar17;
  uint32_t auStack_308[8];
  int iStack_2c0;
  uint8_t auStack_2a4 [48];
  struct {   /* stock frame layout: SP-0x274 .. SP-0x48 (cls_105b9458 starts at +0x18 = SP-0x25c) */
    uint8_t auStack_274 [40];  /* +0x00 .. +0x27 */
    int iStack_24c;            /* +0x28 .. +0x2b (SP-0x24c) */
    uint8_t _pad_248[8];       /* +0x2c .. +0x33 (SP-0x248..SP-0x241) */
    uint8_t uStack_240;        /* +0x34 (SP-0x240) */
    uint8_t uStack_23f;        /* +0x35 (SP-0x23f) */
    uint8_t uStack_23e;        /* +0x36 (SP-0x23e) */
    uint8_t uStack_23d;        /* +0x37 (SP-0x23d) */
    uint16_t auStack_23c[2];   /* +0x38 .. +0x3b (SP-0x23c) */
    uint32_t uStack_238;       /* +0x3c .. +0x3f (SP-0x238) */
    uint32_t uStack_234;       /* +0x40 .. +0x43 (SP-0x234) */
    uint32_t auStack_230 [122];/* +0x44 .. +0x22b (SP-0x230) */
  
  uint8_t tail_[8];
} _cfg_274;
  uint32_t auStack_48 [2];
  struct {   /* stock frame layout: the callee reads past auStack_40 */
    uint32_t auStack_40[4];
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
  
  uint8_t tail_[2];
} _cfg_40;
  puVar17 = (uint *)auStack_308;
  uVar12 = cm_FUN_104c285c((int)(param_2 + 0x34), (int)(*(uint32_t *)(param_2 + 0x18)));
  uVar13 = cm_FUN_104c286c((int)(param_2 + 0x34), (int)(*(uint32_t *)(param_2 + 0x18)));
  *(uint8_t *)(param_1 + 0x219) = 0;
  aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)auStack_2a4));
  pcVar2 = (cls_105b934c *)(auStack_2a4 + 0x18);
  aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)(pcVar2));
  aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)_cfg_274.auStack_274));
  iVar11 = (uint)uVar12 * (uint)uVar13;
  iVar4 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((void*)((cls_105b934c *)auStack_2a4)),iVar11);
  iVar5 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((void*)(pcVar2)),iVar11);
  iVar6 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((void*)((cls_105b934c *)_cfg_274.auStack_274)),iVar11);
  if (((iVar4 == 0) || (iVar5 == 0)) || (iVar6 == 0)) {
    if (iVar11 != 0) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
    *(uint8_t *)((int)param_3 + 0x210) = 0;
  }
  else {
    uVar16 = *(uint32_t *)(param_1 + 0x4c);
    uVar7 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)(param_2));
    uVar8 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)auStack_2a4));
    uVar9 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)pcVar2));
    uVar10 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)_cfg_274.auStack_274));
    *puVar17 = uVar10;
    *(ushort *)((int)puVar17 + 6) = uVar12;
    *(ushort *)((int)puVar17 + 10) = uVar13;
    iStack_2c0 = send_three_config_words(uVar16,uVar7,uVar8,uVar9,*puVar17,*(short *)((int)puVar17 + 6),
                              *(uint16_t *)((int)puVar17 + 10));
    pcVar3 = (cls_105b9458 *)(_cfg_274.auStack_274 + 0x18);
    cls_105b9458_new(pcVar3);
    gui_size_new((GuiSize *)(void *)auStack_48, (uint)uVar12, (uint)uVar13);
    iVar11 = compute_buffer_size_and_init(pcVar3,auStack_48,1);
    if (iVar11 == 0) {
      if (_cfg_274.iStack_24c == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
    }
    else {
      if (iStack_2c0 != 0) {
        uVar14 = *(uint32_t *)(param_1 + 0x4c);
        uVar7 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)auStack_2a4));
        uVar8 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)pcVar2));
        uVar9 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)_cfg_274.auStack_274));
        uVar1 = _cfg_274.uStack_234;
        uVar16 = _cfg_274.uStack_238;
        *puVar17 = *(uint32_t *)&_cfg_274.auStack_23c[0];
        puVar17[1] = uVar16;
        puVar17[2] = uVar1;
        *(ushort *)((int)puVar17 + 0xe) = uVar12;
        *(ushort *)((int)puVar17 + 0x12) = uVar13;
        puVar17[5] = 0;
        puVar17[6] = 0;
        puVar17[7] = 0;
        iStack_2c0 = build_and_send_config_packet(uVar14,uVar7,uVar8,uVar9,*puVar17,puVar17[1],puVar17[2],
                                  *(ushort *)((int)puVar17 + 0xe),
                                  *(uint16_t *)((int)puVar17 + 0x12),puVar17[5],puVar17[6],
                                  puVar17[7]);
      }
      iVar11 = compute_buffer_size_and_init(param_3,auStack_48,2);
      if (iVar11 != 0) {
        _cfg_40.uStack_30 = 0;
        _cfg_40.uStack_2e = 0;
        _cfg_40.uStack_2c = 0;
        _cfg_40.uStack_2a = 0;
        _cfg_40.uStack_28 = 0;
        *(uint16_t*)((char*)&(_cfg_40.auStack_40[1])+0) = _cfg_274.auStack_23c[0];
        *(uint16_t*)((char*)&(_cfg_40.auStack_40[1])+2) = _cfg_274.auStack_23c[1];
        _cfg_40.auStack_40[2] = _cfg_274.uStack_238;
        _cfg_40.auStack_40[3] = _cfg_274.uStack_234;
        *(uint8_t*)((char*)&(_cfg_40.auStack_40[0])+0) = _cfg_274.uStack_240;
        *(uint8_t*)((char*)&(_cfg_40.auStack_40[0])+1) = _cfg_274.uStack_23f;
        *(uint8_t*)((char*)&(_cfg_40.auStack_40[0])+2) = _cfg_274.uStack_23e;
        *(uint8_t*)((char*)&(_cfg_40.auStack_40[0])+3) = _cfg_274.uStack_23d;
        uVar16 = gui_size_get_width((const GuiSize *)(const void *)_cfg_274.auStack_230);
        _cfg_40.uStack_2c = (short)uVar16;
        uVar16 = gui_size_get_width((const GuiSize *)(const void *)_cfg_274.auStack_230);
        _cfg_40.uStack_30 = (short)uVar16;
        uVar16 = gui_size_get_height((const GuiSize *)(const void *)_cfg_274.auStack_230);
        _cfg_40.uStack_2a = 0;
        _cfg_40.uStack_28 = 0;
        _cfg_24.uStack_14 = 0;
        _cfg_24.uStack_12 = 0;
        _cfg_24.uStack_10 = 0;
        _cfg_24.uStack_e = 0;
        _cfg_24.uStack_c = 0;
        _cfg_24.uStack_20 = *(uint32_t *)((int)param_3 + 0x20);
        _cfg_24.uStack_1c = *(uint32_t *)((int)param_3 + 0x24);
        _cfg_24.uStack_18 = *(uint32_t *)((int)param_3 + 0x28);
        _cfg_24.uStack_24 = *(uint32_t *)((int)param_3 + 0x1c);
        puVar15 = (uint32_t *)((int)param_3 + 0x2c);
        _cfg_40.uStack_2e = (short)uVar16;
        uVar16 = gui_size_get_width((const GuiSize *)(const void *)puVar15);
        _cfg_24.uStack_10 = (short)uVar16;
        uVar16 = gui_size_get_width((const GuiSize *)(const void *)puVar15);
        _cfg_24.uStack_14 = (short)uVar16;
        uVar16 = gui_size_get_height((const GuiSize *)(const void *)puVar15);
        _cfg_24.uStack_e = 0;
        _cfg_24.uStack_c = 0;
        _cfg_24.uStack_12 = (short)uVar16;
        if (iStack_2c0 != 0) {
          iStack_2c0 = build_and_send_two_param_blocks_104c319c(*(uint32_t *)(param_1 + 0x4c),_cfg_40.auStack_40,&_cfg_24.uStack_24);
        }
        gui_size_delete((GuiSize *)(void *)auStack_48, 2);
        cls_105b9458_delete(pcVar3,2);
        aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)_cfg_274.auStack_274),2);
        aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)(pcVar2),2);
        aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)auStack_2a4),2);
        return iStack_2c0;
      }
      if (*(int *)((int)param_3 + 0x10) == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
    }
    *(uint8_t *)((int)param_3 + 0x210) = 0;
    gui_size_delete((GuiSize *)(void *)auStack_48, 2);
    cls_105b9458_delete(pcVar3,2);
  }
  aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)_cfg_274.auStack_274),2);
  aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)(pcVar2),2);
  aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)auStack_2a4),2);
  return 0;
}

/* @k10d compare_and_update_state_blocks @ 0x104c595e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Copies fields from param_3 to param_4, calls a validation routine, and on failure
 *   builds a comparison structure from both blocks.
 * summary:
 *   The function initializes a flag at param_1+0x219 and copies data from param_3 to
 *   param_4 via copy_large_struct and direct assignment. It calls
 *   compute_buffer_size_and_init with param_4, param_2, and 2; if this returns 0, it sets
 *   the flag based on param_4+0x10 and clears param_4+0x210. If non-zero, it extracts short
 *   values from param_3 and param_4 using return_first_word_1045c514 and
 *   read_struct_field_at_offset_4, packs them into a stack structure, and calls
 *   register_two_pointers_with_flags, setting param_4+0x210 based on the result.
 * @end */

int compare_and_update_state_blocks(int param_1,uint32_t *param_2,int param_3,int param_4)

{
  struct {
    uint32_t uStack_40;
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_40;
  uint32_t *puVar1;
  int iVar2;
  uint32_t uVar3;
  *(uint8_t *)(param_1 + 0x219) = 0;
  copy_large_struct((uint32_t *)(param_4 + 0x34),(uint32_t *)(param_3 + 0x34));
  *(uint32_t *)(param_4 + 0x18) = *(uint32_t *)(param_3 + 0x18);
  iVar2 = compute_buffer_size_and_init((void *)param_4,param_2,2);
  if (iVar2 == 0) {
    if (*(int *)(param_4 + 0x10) == 2) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
    *(uint8_t *)(param_4 + 0x210) = 0;
    iVar2 = 0;
  }
  else {
    _cfg_40.uStack_30 = 0;
    _cfg_40.uStack_2e = 0;
    _cfg_40.uStack_2c = 0;
    _cfg_40.uStack_2a = 0;
    _cfg_40.uStack_28 = 0;
    _cfg_40.uStack_3c = *(uint32_t *)(param_3 + 0x20);
    _cfg_40.uStack_38 = *(uint32_t *)(param_3 + 0x24);
    _cfg_40.uStack_34 = *(uint32_t *)(param_3 + 0x28);
    _cfg_40.uStack_40 = *(uint32_t *)(param_3 + 0x1c);
    puVar1 = (uint32_t *)(param_3 + 0x2c);
    uVar3 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_2c = (short)uVar3;
    uVar3 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_30 = (short)uVar3;
    uVar3 = gui_size_get_height((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_2a = 0;
    _cfg_40.uStack_28 = 0;
    _cfg_40.uStack_14 = 0;
    _cfg_40.uStack_12 = 0;
    _cfg_40.uStack_10 = 0;
    _cfg_40.uStack_e = 0;
    _cfg_40.uStack_c = 0;
    _cfg_40.uStack_20 = *(uint32_t *)(param_4 + 0x20);
    _cfg_40.uStack_1c = *(uint32_t *)(param_4 + 0x24);
    _cfg_40.uStack_18 = *(uint32_t *)(param_4 + 0x28);
    _cfg_40.uStack_24 = *(uint32_t *)(param_4 + 0x1c);
    puVar1 = (uint32_t *)(param_4 + 0x2c);
    _cfg_40.uStack_2e = (short)uVar3;
    uVar3 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_10 = (short)uVar3;
    uVar3 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_14 = (short)uVar3;
    uVar3 = gui_size_get_height((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_e = 0;
    _cfg_40.uStack_c = 0;
    _cfg_40.uStack_12 = (short)uVar3;
    iVar2 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_40.uStack_40,&_cfg_40.uStack_24);
    if (iVar2 == 0) {
      *(uint8_t *)(param_4 + 0x210) = 0;
    }
    else {
      *(uint8_t *)(param_4 + 0x210) = 1;
    }
  }
  return iVar2;
}

/* @k10d compare_two_structs_by_mode @ 0x104c5abc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Compares two data structures based on a mode parameter and updates a status flag in the
 *   destination object.
 * summary:
 *   The function initializes a local context, copies specific fields from param_3 to
 *   param_4, and then branches on param_2 (0-3) to perform different comparison or
 *   extraction operations using helpers like return_first_word_1045c514 and
 *   read_struct_field_at_offset_4. It calls compute_buffer_size_and_init to process the
 *   data, and if that fails, it constructs a detailed comparison structure on the stack and
 *   calls either register_two_pointers_with_flags or set_mode_flag_and_notify depending on
 *   the mode. The result determines the value written to offset 0x210 in param_4 and offset
 *   0x219 in param_1.
 * @end */

int compare_two_structs_by_mode(int param_1,int param_2,void *param_3,void *param_4)

{
  struct {
    uint32_t uStack_58;
    uint32_t uStack_54;
    uint32_t uStack_50;
    uint32_t uStack_4c;
    uint16_t uStack_48;
    uint16_t uStack_46;
    uint16_t uStack_44;
    uint16_t uStack_42;
    uint16_t uStack_40;
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint8_t _pad_36[2];  /* +0x36 */
    uint32_t auStack_20[4];  /* +0x38 */
    uint32_t auStack_10[2];  /* +0x48 */
  } _cfg_58;
  int iVar1;
  uint32_t uVar2;
  uint16_t extraout_r4;
  uint32_t *puVar3;
  bool bVar4;
  uint32_t auStack_60 [2];
  
  *(uint8_t *)(param_1 + 0x219) = 0;
  copy_large_struct((uint32_t *)((int)param_4 + 0x34),(uint32_t *)((int)param_3 + 0x34));
  *(uint32_t *)((int)param_4 + 0x18) = *(uint32_t *)((int)param_3 + 0x18);
  gui_size_new_default((GuiSize *)(void *)auStack_60);
  if ((param_2 == 0) || (param_2 == 2)) {
    copy_two_words_from_param2((int)_cfg_58.auStack_20,(int)param_3);
    puVar3 = _cfg_58.auStack_20;
    uVar2 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
    gui_size_set_width((GuiSize *)(void *)auStack_60, uVar2);
    gui_size_delete((GuiSize *)(void *)puVar3, 2);
    copy_two_words_from_param2((int)_cfg_58.auStack_20,(int)param_3);
    uVar2 = gui_size_get_height((const GuiSize *)(const void *)puVar3);
LAB_104c5bbe:
    gui_size_set_height((GuiSize *)(void *)auStack_60, uVar2);
    gui_size_delete((GuiSize *)(void *)puVar3, 2);
  }
  else if ((param_2 == 1) || (param_2 == 3)) {
    copy_two_words_from_param2((int)_cfg_58.auStack_10,(int)param_3);
    puVar3 = _cfg_58.auStack_10;
    uVar2 = gui_size_get_height((const GuiSize *)(const void *)puVar3);
    gui_size_set_width((GuiSize *)(void *)auStack_60, uVar2);
    gui_size_delete((GuiSize *)(void *)puVar3, 2);
    copy_two_words_from_param2((int)_cfg_58.auStack_10,(int)param_3);
    uVar2 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
    goto LAB_104c5bbe;
  }
  iVar1 = compute_buffer_size_and_init(param_4,auStack_60,2);
  if (iVar1 == 0) {
    if (*(int *)((int)param_4 + 0x10) == 2) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
    *(uint8_t *)((int)param_4 + 0x210) = 0;
    gui_size_delete((GuiSize *)(void *)auStack_60, 2);
    return 0;
  }
  iVar1 = 0;
  _cfg_58.uStack_48 = 0;
  _cfg_58.uStack_46 = 0;
  _cfg_58.uStack_44 = 0;
  _cfg_58.uStack_42 = 0;
  _cfg_58.uStack_40 = 0;
  _cfg_58.uStack_54 = *(uint32_t *)((int)param_3 + 0x20);
  _cfg_58.uStack_50 = *(uint32_t *)((int)param_3 + 0x24);
  _cfg_58.uStack_4c = *(uint32_t *)((int)param_3 + 0x28);
  _cfg_58.uStack_58 = *(uint32_t *)((int)param_3 + 0x1c);
  puVar3 = (uint32_t *)((int)param_3 + 0x2c);
  uVar2 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
  _cfg_58.uStack_44 = (short)uVar2;
  uVar2 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
  _cfg_58.uStack_48 = (short)uVar2;
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)puVar3);
  _cfg_58.uStack_42 = 0;
  _cfg_58.uStack_40 = 0;
  _cfg_58.uStack_2c = 0;
  _cfg_58.uStack_2a = 0;
  _cfg_58.uStack_28 = 0;
  _cfg_58.uStack_26 = 0;
  _cfg_58.uStack_24 = 0;
  _cfg_58.uStack_38 = *(uint32_t *)((int)param_4 + 0x20);
  _cfg_58.uStack_34 = *(uint32_t *)((int)param_4 + 0x24);
  _cfg_58.uStack_30 = *(uint32_t *)((int)param_4 + 0x28);
  _cfg_58.uStack_3c = *(uint32_t *)((int)param_4 + 0x1c);
  puVar3 = (uint32_t *)((int)param_4 + 0x2c);
  _cfg_58.uStack_46 = (short)uVar2;
  uVar2 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
  _cfg_58.uStack_28 = (short)uVar2;
  uVar2 = gui_size_get_width((const GuiSize *)(const void *)puVar3);
  _cfg_58.uStack_2c = (short)uVar2;
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)puVar3);
  extraout_r4 = (uint16_t)uVar2;
  _cfg_58.uStack_24 = 0;
  _cfg_58.uStack_26 = 0;
  _cfg_58.uStack_2a = extraout_r4;
  if (param_2 == 0) {
    iVar1 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_58.uStack_58,&_cfg_58.uStack_3c);
  }
  else {
    if (param_2 == 1) {
      iVar1 = 1;
    }
    else if (param_2 == 2) {
      iVar1 = 2;
    }
    else {
      if (param_2 != 3) {
        bVar4 = true;
        goto LAB_104c5d38;
      }
      iVar1 = 0;
    }
    iVar1 = set_mode_flag_and_notify(*(uint32_t *)(param_1 + 0x4c),&_cfg_58.uStack_58,&_cfg_58.uStack_3c,iVar1);
  }
  bVar4 = iVar1 == 0;
LAB_104c5d38:
  *(bool *)((int)param_4 + 0x210) = !bVar4;
  gui_size_delete((GuiSize *)(void *)auStack_60, 2);
  return iVar1;
}

/* @k10d dispatch_exposure_mode_handler @ 0x104c5d5c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Selects and calls one of several exposure-mode handlers based on a mode code and
 *   validation results.
 * summary:
 *   The function copies state from param_3 to param_4, validates two 16-bit values from
 *   param_2, and computes two derived values via compare_version_fields. It then branches
 *   on a mode code (uVar3) at offsets 0x32 of param_2 (values 100, <200, >=200) and a
 *   boolean result from check_dimension_fit to call one of five distinct handler functions
 *   (process_sensor_readout_request_104c6e54, search_and_apply_zoom_factor,
 *   configure_viewport_transform_params, process_two_buffer_pairs). The result is stored in
 *   a boolean field at param_4 + 0x210. The structure of the dispatch suggests handling
 *   different APEX exposure modes (P, Tv, Av, M, etc.).
 * @end */

int dispatch_exposure_mode_handler(int param_1,void *param_2,int param_3,int param_4,int param_5)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  uint uVar4;
  int iVar5;
  uint32_t uVar6;
  int iVar7;
  int iVar8;
  int *piVar9;
  /* stock frame offsets 0x5c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_5c[2];
    uint8_t pad_0_[48];
    uint32_t auStack_24[3];
    uint8_t auStack_18[8];
    uint32_t auStack_10[2];
  } frame_;
  piVar9 = (int *)frame_.auStack_5c;
  copy_large_struct((uint32_t *)(param_4 + 0x34),(uint32_t *)(param_3 + 0x34));
  iVar7 = 0;
  *(uint32_t *)(param_4 + 0x18) = *(uint32_t *)(param_3 + 0x18);
  copy_two_words_from_param2((int)frame_.auStack_18,param_3);
  iVar5 = 8;
  do {
    iVar8 = iVar5 + -4;
    *(uint32_t *)((int)frame_.auStack_24 + iVar5) = *(uint32_t *)((int)frame_.auStack_24 + iVar5 + 8);
    iVar5 = iVar8;
  } while (iVar8 != 0);
  uVar4 = gui_size_get_width((const GuiSize *)(const void *)(uintptr_t)(frame_.auStack_24 + 1));
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(frame_.auStack_24 + 1), 2);
  if (uVar4 + (uVar4 >> 5) * -0x20 != 0) goto code_r0x104c5f1e;
  uVar1 = *(ushort *)((int)param_2 + 0x50);
  uVar2 = *(ushort *)((int)param_2 + 0x52);
  if ((uVar1 == 0) || (uVar2 == 0)) goto code_r0x104c5f1e;
  playback_viewport_get_origin((void *)(uintptr_t)(frame_.auStack_10),(PlaybackViewport *)(uintptr_t)(param_2));
  uVar3 = *(ushort *)((int)param_2 + 0x32);
  iVar5 = check_dimension_fit(param_1,param_3);
  uVar4 = rt_negate_signed_integer((uint)uVar1);
  frame_.auStack_24[0] = compare_version_fields(0x43800000,uVar4);
  uVar4 = rt_negate_signed_integer((uint)uVar2);
  uVar6 = compare_version_fields(0x43800000,uVar4);
  iVar7 = test_two_mmio_writes(param_1,frame_.auStack_24[0]);
  iVar8 = test_two_mmio_writes(param_1,uVar6);
  if ((iVar7 == 0) || (iVar8 == 0)) {
    *piVar9 = param_4;
    if (uVar3 == 100) {
      piVar9[1] = param_5;
      iVar7 = process_sensor_readout_request(param_1,frame_.auStack_10,(int)param_2,param_3,*piVar9,piVar9[1]);
    }
    else {
      piVar9[1] = param_5;
      iVar7 = search_and_apply_zoom_factor(param_1,frame_.auStack_10,(int)param_2,param_3,*piVar9,piVar9[1]);
    }
  }
  else if (uVar3 == 100) {
    *piVar9 = param_4;
    if (iVar5 == 0) {
      piVar9[1] = param_5;
      iVar7 = configure_viewport_transform_params(param_1,frame_.auStack_10,(int)param_2,(uint8_t *)param_3,*piVar9,piVar9[1]);
    }
    else {
      piVar9[1] = param_5;
      iVar7 = process_two_buffer_pairs(param_1,frame_.auStack_10,param_2,param_3,*piVar9,piVar9[1]);
    }
  }
  else {
    if (uVar3 < 200) {
      *piVar9 = param_4;
      if (iVar5 != 0) {
        piVar9[1] = param_5;
        iVar7 = search_and_apply_zoom_factor(param_1,frame_.auStack_10,(int)param_2,param_3,*piVar9,piVar9[1]);
        goto LAB_104c5f10;
      }
    }
    else {
      *piVar9 = param_4;
    }
    piVar9[1] = param_5;
    iVar7 = configure_viewport_transform_params(param_1,frame_.auStack_10,(int)param_2,(uint8_t *)param_3,*piVar9,piVar9[1]);
  }
LAB_104c5f10:
  gui_size_delete((GuiSize *)(void *)frame_.auStack_10, 2);
code_r0x104c5f1e:
  *(bool *)(param_4 + 0x210) = iVar7 != 0;
  return iVar7;
}

/* @k10d check_dimension_fit @ 0x104c5f38
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Returns 1 if two stored 16-bit dimensions fit within two queried 16-bit limits, gated
 *   on a mode field equal to 2.
 * summary:
 *   Reads a mode word at param_2+0x18 and proceeds only if it equals 2. It heap-allocates a
 *   1-byte object, calls select_two_parameter_values_by_index three times with indices
 *   0,1,2 to populate three 16-bit values on the stack, then frees the allocation. It calls
 *   return_first_word_1045c514 and read_struct_field_at_offset_4 on param_2+0x2c to obtain
 *   two 16-bit limits and compares the third pair of extracted values against them,
 *   returning 1 if both are <= the limits, else 0.
 * @end */

__attribute__((noinline, noipa)) uint32_t check_dimension_fit(uint32_t param_1,int param_2)

{
  struct {
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    ushort uStack_c;
    ushort uStack_a;
  } _cfg_14;
  void *pvVar1;
  uint uVar2;
  uint uVar3;
  uint32_t uVar4;
  uVar4 = 0;
  if (*(int *)(param_2 + 0x18) == 2) {
    pvVar1 = (void *)heap_alloc((void *)1);
    _cfg_14.uStack_14 = 0;
    _cfg_14.uStack_12 = 0;
    _cfg_14.uStack_10 = 0;
    _cfg_14.uStack_e = 0;
    _cfg_14.uStack_c = 0;
    _cfg_14.uStack_a = 0;
    select_two_parameter_values_by_index(pvVar1,0,&_cfg_14.uStack_14,&_cfg_14.uStack_12);
    select_two_parameter_values_by_index(pvVar1,1,&_cfg_14.uStack_10,&_cfg_14.uStack_e);
    select_two_parameter_values_by_index(pvVar1,2,&_cfg_14.uStack_c,&_cfg_14.uStack_a);
    if (pvVar1 != 0) {
      heap_free((void *)pvVar1);
    }
    uVar2 = gui_size_get_width((const GuiSize *)(const void *)(param_2 + 0x2c));
    uVar3 = gui_size_get_height((const GuiSize *)(const void *)(param_2 + 0x2c));
    if (((uint)_cfg_14.uStack_c <= (uVar2 & 0xffff)) && ((uint)_cfg_14.uStack_a <= (uVar3 & 0xffff))) {
      uVar4 = 1;
    }
  }
  return uVar4;
}

/* @k10d test_two_mmio_writes @ 0x104c5fe6
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * purpose:
 *   Writes two constants to MMIO addresses and returns 1 if the carry flag is set after
 *   both writes.
 * summary:
 *   Calls pack_lens_fw_update_word with (0x3d800000, param_2), then conditionally calls it
 *   again with (param_2, 0x43800000) if the carry flag is set. Returns 1 if the carry flag
 *   remains set after the second call, otherwise 0. The callee pack_lens_fw_update_word is
 *   not yet named, so the specific MMIO operation is unknown.
 * @end */

__attribute__((noinline, noipa)) uint32_t test_two_mmio_writes(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (lib911_fcmp(0x3d800000,param_2) < 0 && lib911_fcmp(param_2,0x43800000) < 0) {   /* stock: bnc, bnc */
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d compute_and_store_two_word_result @ 0x104c6026
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 314 bytes)
 * unit: 232_menu_setting_manager (address-natural: after test_two_mmio_writes 0x104c5fe6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void compute_and_store_two_word_result(int param_1,uint32_t param_2,uint32_t *param_3,uint32_t *param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint32_t uVar6;
  uint32_t uVar7;
  int iVar8;
  uint32_t auStack_20 [5];
  
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)param_3);
  uVar1 = uVar1 & 0xffff;
  uVar2 = gui_size_get_height((const GuiSize *)(const void *)param_3);
  uVar3 = rt_negate_signed_integer(uVar1);
  uVar2 = rt_negate_signed_integer(uVar2 & 0xffff);
  auStack_20[0] = compare_version_fields(uVar2,uVar3);
  do {
    do {
      uVar1 = ((int)uVar1 >> 6) << 5;
      uVar2 = rt_negate_signed_integer(uVar1);
      uVar3 = compute_float_division(uVar2,auStack_20[0]);
      uVar3 = count_leading_zeros(uVar3);
      uVar4 = gui_size_get_width((const GuiSize *)(const void *)param_4);
      iVar5 = compute_log2_index(uVar4);
      uVar6 = compare_version_fields(iVar5,uVar2);
      uVar2 = gui_size_get_height((const GuiSize *)(const void *)param_4);
      iVar5 = compute_log2_index(uVar2);
      uVar2 = rt_negate_signed_integer(uVar3 & 0xfffe);
      uVar7 = compare_version_fields(iVar5,uVar2);
      iVar5 = test_two_mmio_writes(param_2,uVar6);
      iVar8 = test_two_mmio_writes(param_2,uVar7);
    } while (iVar5 == 0);
  } while (iVar8 == 0);
  gui_size_new((GuiSize *)(void *)(uintptr_t)(auStack_20 + 3), uVar1, uVar3 & 0xfffe);
  iVar5 = 8;
  do {
    iVar8 = iVar5 + -4;
    *(uint32_t *)((int)auStack_20 + iVar5) = *(uint32_t *)((int)auStack_20 + iVar5 + 8);
    iVar5 = iVar8;
  } while (iVar8 != 0);
  gui_size_delete((GuiSize *)(void *)(uintptr_t)(auStack_20 + 3), 2);
  iVar5 = 8;
  do {
    iVar8 = iVar5 + -4;
    *(uint32_t *)(iVar8 + param_1) = *(uint32_t *)((int)auStack_20 + iVar5);
    iVar5 = iVar8;
  } while (iVar8 != 0);
  return;
}

/* @k10d process_sensor_readout_request_104c8f5e @ 0x104c8f5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 234_settings_menu_init (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool process_sensor_readout_request_104c8f5e(int param_1)

{
  char cVar4;
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  int extraout_r4;
  bool bVar5;
  bool bVar6;
  uint32_t uVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  int *piVar10;
  uint32_t auStack_260[5];
  struct {   /* stock frame layout: SP-0x22c .. SP-0x8 (0x224 bytes) */
    cls_105b9458 cStack_22c;  /* +0x00 */
    uint32_t auStack_18[2];  /* +0x214 */
    uint32_t auStack_10[2];  /* +0x21c */
  } _cfg_22c;
  
  piVar10 = (int *)auStack_260;
  cls_105b9458_new(&_cfg_22c.cStack_22c);
  copy_large_struct((uint32_t *)(*(int *)(param_1 + 0xbc) + 0x34),*(uint32_t **)(param_1 + 0xd8));
  *(uint32_t *)(*(int *)(param_1 + 0xbc) + 0x18) = 2;
  *(uint8_t *)(*(int *)(param_1 + 0xbc) + 0x210) = 0;
  cVar4 = cm_read_byte_at_offset_104c2842(*(void **)(param_1 + 0xd8),2);
  if (cVar4 == '\0') {
    *(uint32_t *)(param_1 + 0x214) = 0;
LAB_104c91d8:
    cls_105b9458_delete(&_cfg_22c.cStack_22c,2);
    return false;
  }
  uVar1 = cm_FUN_104c287e((int)(*(uint32_t *)(param_1 + 0xd8)), (int)(2));
  iVar2 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((int *)&_cfg_22c.cStack_22c), uVar1);
  if (iVar2 == 0) {
    uVar1 = 3;
    if (_cfg_22c.cStack_22c.field_0x10 != 2) {
      uVar1 = 0;
    }
    *(uint32_t *)(param_1 + 0x214) = uVar1;
    goto LAB_104c91d8;
  }
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), (uint)(0xffffffff));
  iVar2 = *(int *)(param_1 + 0x48);
  uVar3 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)&_cfg_22c.cStack_22c));
  uVar1 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(&_cfg_22c.cStack_22c)));
  uVar8 = *(uint32_t *)(*(int *)(param_1 + 0xd8) + 8);
  *piVar10 = uVar1;
  piVar10[1] = uVar8;
  extraout_r4 = playback_catalog_queue_op_param((PlaybackImageCatalog *)(uintptr_t)(iVar2),param_1 + 0x18,2,uVar3,*piVar10,piVar10[1]);
  bVar6 = false;
  if (extraout_r4 != 0) {
    _cfg_22c.auStack_10[1] = 0;
    do {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), 0xf000000, (uint32_t *)(void *)(&_cfg_22c.auStack_10[1]), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x34)), _cfg_22c.auStack_10[1]);
    } while ((_cfg_22c.auStack_10[1] & 0xe000000) == 0);
    playback_catalog_finish_op((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
    bVar6 = true;
    if (*(int *)(param_1 + 0x40) == 0) {
      bVar6 = false;
    }
  }
  if (!bVar6) {
    *(uint32_t *)(param_1 + 0x214) = 0;
    iVar2 = playback_catalog_get_status_word((PlaybackImageCatalog *)(uintptr_t)(*(uint32_t *)(param_1 + 0x48)));
    if ((iVar2 == 0) && (iVar2 = playback_catalog_get_ready_flag((PlaybackImageCatalog *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x48)))), iVar2 != 0)
       ) {
      *(uint32_t *)(param_1 + 0x214) = 3;
    }
    goto LAB_104c91d8;
  }
  if (*(char *)(param_1 + 0x218) != '\0') {
    *(uint32_t *)(param_1 + 0x214) = 2;
    goto LAB_104c91d8;
  }
  gui_size_new_default((GuiSize *)(void *)_cfg_22c.auStack_18);
  (*(int *)&_cfg_22c.auStack_10[0]) = 1;
  uVar8 = *(uint32_t *)(param_1 + 0x4c);
  uVar3 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)&_cfg_22c.cStack_22c));
  uVar1 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(&_cfg_22c.cStack_22c)));
  *piVar10 = (int)(int *)&_cfg_22c.auStack_10[0];
  bVar5 = init_struct_and_call_two_helpers(uVar8,uVar3,uVar1,_cfg_22c.auStack_18,(uint32_t *)*piVar10);
  bVar6 = false;
  if (bVar5) {
    iVar2 = compute_buffer_size_and_init(*(void **)(param_1 + 0xbc),_cfg_22c.auStack_18,(*(int *)&_cfg_22c.auStack_10[0]));
    if (iVar2 == 0) {
      if (*(int *)(*(int *)(param_1 + 0xbc) + 0x10) == 2) {
        *(uint8_t *)(param_1 + 0x219) = 1;
      }
      else {
        *(uint32_t *)(param_1 + 0x214) = 0;
      }
      gui_size_delete((GuiSize *)(void *)_cfg_22c.auStack_18, 2);
      goto LAB_104c91d8;
    }
    uVar7 = *(uint32_t *)(param_1 + 0x4c);
    uVar3 = aligned_pool_buf_get_ptr((AlignedPoolBuf *)(uintptr_t)((int)&_cfg_22c.cStack_22c));
    uVar8 = aligned_pool_buf_get_size((AlignedPoolBuf *)(uintptr_t)((int *)(&_cfg_22c.cStack_22c)));
    iVar2 = *(int *)(param_1 + 0xbc);
    uVar1 = *(uint32_t *)(iVar2 + 0x24);
    uVar9 = *(uint32_t *)(iVar2 + 0x28);
    *piVar10 = *(uint32_t *)(iVar2 + 0x20);
    piVar10[2] = uVar9;
    iVar2 = (*(int *)&_cfg_22c.auStack_10[0]);
    piVar10[1] = uVar1;
    piVar10[3] = iVar2;
    piVar10[4] = iVar2;
    bVar6 = build_and_send_command_packet_104c2df6(uVar7,uVar3,uVar8,_cfg_22c.auStack_18,*piVar10,piVar10[1],piVar10[2],piVar10[3],
                         piVar10[4]);
    if (bVar6) {
      if (*(char *)(param_1 + 0x218) != '\0') {
        *(uint32_t *)(param_1 + 0x214) = 2;
        bVar6 = false;
      }
      goto LAB_104c9268;
    }
  }
  *(uint32_t *)(param_1 + 0x214) = 0;
LAB_104c9268:
  *(bool *)(*(int *)(param_1 + 0xbc) + 0x210) = bVar6;
  gui_size_delete((GuiSize *)(void *)_cfg_22c.auStack_18, 2);
  cls_105b9458_delete(&_cfg_22c.cStack_22c,2);
  return bVar6;
}

/* @k10d compute_shifted_bitfield @ 0x104c929c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 234_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Extracts a 10-bit field from a helper result and left-shifts it by 5.
 * summary:
 *   The function calls two accessors on param_2 and passes their results to
 *   compute_lens_fw_crc32. It then performs a series of calls to functions in the
 *   0x10544xxx range, passing constants like 0x3fa00000 and 0x3fe00000. Finally, it calls
 *   normalize_fixed_point_value_105448ac, masks the result with 0x7ff (10 bits), and
 *   returns the value shifted left by 5. The specific subsystem is not identifiable from
 *   the available callee names.
 * @end */

int compute_shifted_bitfield(uint32_t param_1,uint32_t *param_2,uint32_t param_3)

{
  uint uVar1;
  uint64_t d1, d2, d3, d4, d5;
  uint64_t uVar2;
  
  uVar1 = gui_size_get_width((const GuiSize *)(const void *)param_2);
  d1 = compute_lens_fw_crc32(uVar1);
  uVar1 = gui_size_get_height((const GuiSize *)(const void *)param_2);
  d2 = compute_lens_fw_crc32(uVar1);
  uVar2 = rt_itod(param_3);
  d3 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar2 >> 0x20),(uint)uVar2,0x3fa00000,0);
  uVar2 = multiply_fixed_point_values_105445a2((uint)(d2 >> 32),(uint)d2,(uint)(d1 >> 32),(uint)d1);
  d4 = (uint64_t)multiply_two_floats((uint)((ulonglong)uVar2 >> 0x20),(uint)uVar2,(uint)(d3 >> 32),(uint)d3);
  d5 = add_two_64_bit_integers((uint)(d4 >> 32),(uint)d4,0x3fe00000,0);
  uVar1 = normalize_fixed_point_value_105448ac((uint)(d5 >> 32),(uint)d5);
  return (uVar1 & 0x7ff) << 5;
}

/* @k10d process_event_with_state_update @ 0x104c9332
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 234_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Processes an event by copying state, checking a condition, and dispatching to a handler
 *   if necessary.
 * summary:
 *   The function copies specific fields from param_3 to param_4 and initializes a flag in
 *   param_1. It calls compute_buffer_size_and_init to check a condition; if the check
 *   fails, it constructs a stack-based structure using values from param_3 and param_4 (via
 *   return_first_word_1045c514/1e) and calls register_two_pointers_with_flags and
 *   encode_mode_parameter_and_send to process the event. It updates a status byte in
 *   param_4 based on the result.
 * @end */

int process_event_with_state_update(int param_1,void *param_2,int param_3,int param_4,int param_5,uint param_6,
                uint32_t param_7)

{
  struct {
    uint32_t uStack_40;
    uint32_t uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    uint16_t uStack_30;
    uint16_t uStack_2e;
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
  
  uint8_t tail_[2];
} _cfg_40;
  uint32_t *puVar1;
  int iVar2;
  uint32_t uVar3;
  int *piVar4;
  uint8_t local_78 [4];
  piVar4 = (int *)local_78;
  copy_large_struct((uint32_t *)(param_4 + 0x34),(uint32_t *)(param_3 + 0x34));
  *(uint32_t *)(param_4 + 0x18) = *(uint32_t *)(param_3 + 0x18);
  *(uint8_t *)(param_1 + 0x219) = 0;
  iVar2 = compute_buffer_size_and_init((void *)param_4,param_2,1);
  if (iVar2 == 0) {
    if (*(int *)(param_4 + 0x10) == 2) {
      *(uint8_t *)(param_1 + 0x219) = 1;
    }
    *(uint8_t *)(param_4 + 0x210) = 0;
  }
  else {
    _cfg_40.uStack_30 = 0;
    _cfg_40.uStack_2e = 0;
    _cfg_40.uStack_2c = 0;
    _cfg_40.uStack_2a = 0;
    _cfg_40.uStack_28 = 0;
    _cfg_40.uStack_3c = *(uint32_t *)(param_3 + 0x20);
    _cfg_40.uStack_38 = *(uint32_t *)(param_3 + 0x24);
    _cfg_40.uStack_34 = *(uint32_t *)(param_3 + 0x28);
    _cfg_40.uStack_40 = *(uint32_t *)(param_3 + 0x1c);
    puVar1 = (uint32_t *)(param_3 + 0x2c);
    uVar3 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_2c = (short)uVar3;
    uVar3 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_30 = (short)uVar3;
    uVar3 = gui_size_get_height((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_2a = 0;
    _cfg_40.uStack_28 = 0;
    _cfg_40.uStack_24 = 1;
    _cfg_40.uStack_14 = 0;
    _cfg_40.uStack_12 = 0;
    _cfg_40.uStack_10 = 0;
    _cfg_40.uStack_e = 0;
    _cfg_40.uStack_c = 0;
    _cfg_40.uStack_20 = *(uint32_t *)(param_4 + 0x20);
    _cfg_40.uStack_1c = *(uint32_t *)(param_4 + 0x24);
    _cfg_40.uStack_18 = *(uint32_t *)(param_4 + 0x28);
    puVar1 = (uint32_t *)(param_4 + 0x2c);
    _cfg_40.uStack_2e = (short)uVar3;
    uVar3 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_10 = (short)uVar3;
    uVar3 = gui_size_get_width((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_14 = (short)uVar3;
    uVar3 = gui_size_get_height((const GuiSize *)(const void *)puVar1);
    _cfg_40.uStack_e = 0;
    _cfg_40.uStack_c = 0;
    _cfg_40.uStack_12 = (short)uVar3;
    iVar2 = register_two_pointers_with_flags(*(uint32_t *)(param_1 + 0x4c),&_cfg_40.uStack_40,&_cfg_40.uStack_24);
    if (iVar2 != 0) {
      if ((param_5 == 1) && (iVar2 = read_struct_field_at_index_104c2890((uint32_t *)(param_3 + 0x34),6), iVar2 == 2)) {
        param_6 = param_6 | 0x80000000/*SDRAM*/;
      }
      uVar3 = *(uint32_t *)(param_1 + 0x4c);
      *piVar4 = param_7;
      iVar2 = encode_mode_parameter_and_send(uVar3,&_cfg_40.uStack_24,param_5,param_6,*piVar4);
      if (iVar2 != 0) {
        *(uint8_t *)(param_4 + 0x210) = 1;
        return iVar2;
      }
    }
    *(uint8_t *)(param_4 + 0x210) = 0;
  }
  return 0;
}

