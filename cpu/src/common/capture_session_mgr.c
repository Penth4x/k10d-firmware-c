#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_config_mgr.h"
#include "ae_settings_calc_driver.h"
#include "capture_session_mgr.h"
#include "aligned_pool_buf.h"
#include "rtos_event_flag.h"
#include "playback_image_catalog.h"
#include "async_listener_slot.h"
#include "config_mgr_ops.h"
#include "cluster_map.h"
#include "cluster_map2.h"

/* @k10d init_buffer_with_size_0x10000 @ 0x104bf57e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 226_settings_manager (unit names are model-proposed)
 * @end */

bool init_buffer_with_size_0x10000(int param_1)

{
  int iVar1;
  
  *(uint32_t *)(param_1 + 0x8c8) = 0x10000;
  iVar1 = aligned_pool_buf_alloc((AlignedPoolBuf *)(uintptr_t)((int *)(param_1 + 0x8ac)),(int)(0x10000));
  *(int *)(param_1 + 0x8c4) = iVar1;
  return iVar1 != 0;
}

/* @k10d invoke_virtual_slot_two_104bf5b6 @ 0x104bf5b6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual method slot 2 on an object located at offset 0x8ac from the given base
 *   pointer.
 * summary:
 *   The function takes a base pointer, adds the offset 0x8ac, and passes the result to
 *   aligned_pool_buf_release. aligned_pool_buf_release is
 *   verified to be a virtual method slot 2 call for class cls_105b934c. No other side
 *   effects or data manipulations are visible in the pseudocode.
 * @end */

void invoke_virtual_slot_two_104bf5b6(int param_1)

{
  aligned_pool_buf_release((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)(param_1 + 0x8ac)));
  return;
}

/* @k10d invoke_virtual_method_and_check_flag @ 0x104bf5cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 226_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_virtual_method_and_check_flag(int param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x10);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[16].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[16].adj,param_1,param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x10, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x10);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_virtual_method_on_object_104bf634 @ 0x104bf634
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Locks an object field, calls a virtual method on a sub-object, unlocks, and returns a
 *   status flag.
 * summary:
 *   The function calls eventflag_clr_flg on the field at offset 0x20 (likely a mutex lock),
 *   then performs a virtual call on the object pointer stored at offset 0x480 using slot 17
 *   (offset 0x8c). It then calls eventflag_wai_flg (likely a mutex unlock or similar
 *   cleanup) and eventflag_clr_flg again. Finally, it returns true if the integer at offset
 *   0x28 is equal to 1. The specific camera subsystem is not identifiable from the provided
 *   pseudocode and unknown callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_virtual_method_on_object_104bf634(int param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x20);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[17].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[17].adj,param_1,param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x20, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x20);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d call_if_condition_met @ 0x104bf69c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a handler with two arguments only if a status check function returns non-zero.
 * summary:
 *   Invokes invoke_virtual_method_on_object_104bf634 to test a condition. If the result is
 *   non-zero, it calls invoke_virtual_method_and_check_flag passing the original two
 *   parameters. The function acts as a guarded wrapper or conditional dispatcher.
 * @end */

void call_if_condition_met(uint32_t param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = invoke_virtual_method_on_object_104bf634((uint32_t)param_1, (uint32_t)param_2);
  if (iVar1 != 0) {
    invoke_virtual_method_and_check_flag(param_1,param_2);
  }
  return;
}

/* @k10d invoke_object_method_and_check_flag_104bf6b6 @ 0x104bf6b6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object referenced by param_1 and returns whether a
 *   specific flag is set.
 * summary:
 *   The function performs a virtual call on an object pointer stored at offset 0x480 of
 *   param_1, passing param_1 and param_2 as arguments. It wraps this call with two calls to
 *   eventflag_clr_flg and one to eventflag_wai_flg, which likely manage synchronization or
 *   state. Finally, it returns true if the integer at offset 0x28 of param_1 equals 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_object_method_and_check_flag_104bf6b6(int param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[5].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[5].adj,param_1,param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 1, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 1);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_object_method_and_check_flag_104bf71e @ 0x104bf71e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object pointer stored in the struct and returns whether a
 *   status field equals 1.
 * summary:
 *   The function performs a virtual call through a vtable pointer located at offset 0x480
 *   of the input structure, passing the structure and a second parameter. It wraps this
 *   call with two calls to eventflag_clr_flg and one to eventflag_wai_flg, which likely
 *   handle synchronization or state management for the object at offset 0x20. Finally, it
 *   returns a boolean indicating if the integer at offset 0x28 of the structure is equal to
 *   1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_object_method_and_check_flag_104bf71e(int param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 2);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[6].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[6].adj,param_1,param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 2, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 2);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_virtual_method_on_object_104bf786 @ 0x104bf786
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object pointer stored at offset 0x480 of the input
 *   structure.
 * summary:
 *   The function performs a Cfront-style virtual call using the vtable pointer at param_1 +
 *   0x480. It invokes slot 7 (offset 0x3c) with a this-adjustment from offset 0x38, passing
 *   the original object and param_2. It also calls two helper functions (eventflag_clr_flg
 *   and eventflag_wai_flg) on a sub-object at offset 0x20 before and after the virtual
 *   call, and finally returns a boolean based on whether the field at offset 0x28 equals 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_virtual_method_on_object_104bf786(int param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 4);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[7].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[7].adj,param_1,param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 4, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 4);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_virtual_method_on_object_104bf7ee @ 0x104bf7ee
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Performs a virtual method call on an object pointer stored at offset 0x480 of the input
 *   structure.
 * summary:
 *   The function retrieves a vtable pointer from the input structure at offset 0x480 and
 *   invokes the method at offset 0x44 (slot 8) with the object and a second parameter. It
 *   calls helper functions eventflag_clr_flg and eventflag_wai_flg on a sub-structure at
 *   offset 0x20 before and after the virtual call. Finally, it returns a boolean indicating
 *   whether the integer at offset 0x28 of the input structure equals 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_virtual_method_on_object_104bf7ee(int param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 8);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[8].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[8].adj,param_1,param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 8, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 8);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_object_callback_and_release @ 0x104bf856
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, invokes a virtual method on an object, releases the lock, and returns
 *   a status flag.
 * summary:
 *   The function calls eventflag_clr_flg to acquire a resource (likely a mutex) associated
 *   with param_1+0x20. It then dereferences a pointer at param_1+0x480 to get an object,
 *   reads a vtable pointer and offset, and calls a virtual method with arguments derived
 *   from the object and param_1. After the call, it releases the resource via
 *   eventflag_wai_flg and re-acquires it via eventflag_clr_flg. Finally, it returns true if
 *   the integer at param_1+0x28 is 1. The specific camera subsystem is not identifiable
 *   from the provided pseudocode and unknown callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_object_callback_and_release(int param_1)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  uint32_t *puVar5;
  int iVar6;
  code *pcVar7;
  int *piVar8;
  uint8_t local_10 [4];
  
  piVar8 = (int *)local_10;
  puVar5 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 0x40);
  piVar2 = *(int **)(param_1 + 0x480);
  iVar6 = *piVar2;
  sVar1 = *(short *)(iVar6 + 0x48);
  uVar3 = *(uint32_t *)(param_1 + 0x34);
  uVar4 = *(uint32_t *)(param_1 + 0x38);
  pcVar7 = *(code **)(iVar6 + 0x4c);
  *piVar8 = param_1 + 0x44;
  (*pcVar7)((int)piVar2 + (int)sVar1,param_1,uVar3,uVar4,*piVar8);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar5), 0x40, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar5), 0x40);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_callback_and_check_flag @ 0x104bf8cc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a function pointer from a linked object and returns whether a status field
 *   equals 1.
 * summary:
 *   The function calls eventflag_clr_flg on a sub-structure at offset 0x20, then
 *   dereferences a pointer at offset 0x480 to access an object. It retrieves a function
 *   pointer from offset 0x54 of that object and calls it with arguments derived from the
 *   object and the input parameters. It then calls eventflag_wai_flg and eventflag_clr_flg
 *   again before returning the result of comparing the integer at offset 0x28 of the input
 *   structure to 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_callback_and_check_flag(int param_1,uint32_t param_2)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  uint32_t *puVar4;
  int iVar5;
  code *pcVar6;
  uint32_t *puVar7;
  uint8_t local_14 [4];
  
  puVar7 = (uint32_t *)local_14;
  puVar4 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 0x80);
  piVar2 = *(int **)(param_1 + 0x480);
  iVar5 = *piVar2;
  sVar1 = *(short *)(iVar5 + 0x50);
  uVar3 = *(uint32_t *)(param_1 + 0x34);
  pcVar6 = *(code **)(iVar5 + 0x54);
  *puVar7 = param_2;
  (*pcVar6)((int)piVar2 + (int)sVar1,param_1,uVar3,param_1 + 0x44,*puVar7);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar4), 0x80, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 0x80);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_virtual_method_on_object_104bf940 @ 0x104bf940
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object pointer stored in a struct, passing struct fields
 *   as arguments.
 * summary:
 *   The function retrieves a virtual function pointer from an object at offset 0x5c and
 *   calls it with a this-adjusted pointer, the main struct, and other fields. It performs
 *   memory operations on a buffer at param_1+0x20 before and after the call. Returns a
 *   boolean based on the value at param_1+0x28.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_virtual_method_on_object_104bf940(int param_1,uint32_t param_2)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  uint32_t *puVar4;
  int iVar5;
  code *pcVar6;
  uint32_t *puVar7;
  uint32_t auStack_18[2];
  
  puVar7 = (uint32_t *)auStack_18;
  puVar4 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 0x100);
  piVar2 = *(int **)(param_1 + 0x480);
  iVar5 = *piVar2;
  uVar3 = *(uint32_t *)(param_1 + 0x34);
  sVar1 = *(short *)(iVar5 + 0x58);
  pcVar6 = *(code **)(iVar5 + 0x5c);
  *puVar7 = *(uint32_t *)(param_1 + 0x3c);
  puVar7[1] = param_2;
  (*pcVar6)((int)piVar2 + (int)sVar1,param_1,uVar3,param_1 + 0x44,*puVar7,puVar7[1]);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar4), 0x100, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 0x100);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_object_method_and_check_flag_104bf9c0 @ 0x104bf9c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 226_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_object_method_and_check_flag_104bf9c0(int param_1,void *param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  *(uint8_t *)(param_1 + 0x1c) = 0;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x200);
  iVar2 = **(int **)(param_1 + 0x488);
  (((vtbl_entry*)(iVar2))[7].fn)
            ((int)*(int **)(param_1 + 0x488) + (int)((vtbl_entry*)(iVar2))[7].adj,param_1,param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x200, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x200);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_virtual_method_on_object_104bfa34 @ 0x104bfa34
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0x1c and invokes a virtual method on an object pointer stored at
 *   offset 0x488.
 * summary:
 *   The function writes the value 1 to the byte at param_1 + 0x1c. It then dereferences the
 *   pointer at param_1 + 0x488 to get an object pointer, and performs a virtual call using
 *   the vtable entry at offset 0x3c of that object. The this pointer for the call is
 *   adjusted by the short value at offset 0x38 of the object. No specific camera subsystem
 *   behavior is evident from the code alone.
 * @end */

uint32_t invoke_virtual_method_on_object_104bfa34(int param_1, uint32_t param_x1, uint32_t param_x2)

{
  int iVar1;
  
  *(uint8_t *)(param_1 + 0x1c) = 1;
  iVar1 = **(int **)(param_1 + 0x488);
  (((vtbl_entry*)(iVar1))[7].fn)((int)*(int **)(param_1 + 0x488) + (int)((vtbl_entry*)(iVar1))[7].adj,param_x1,param_x2);
  return 1;
}

/* @k10d invoke_virtual_method_on_object_104bfa5a @ 0x104bfa5a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object pointer stored at offset 0x480 of the input
 *   structure.
 * summary:
 *   The function performs memory operations on a pointer at offset 0x20 of the input
 *   structure via two calls to eventflag_clr_flg and one to eventflag_wai_flg. It then
 *   executes a virtual call using the object pointer at offset 0x480, specifically invoking
 *   the method at vtable offset 0x9c. The function returns a boolean indicating whether the
 *   integer at offset 0x28 of the input structure equals 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_virtual_method_on_object_104bfa5a(int param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x400);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[19].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[19].adj,param_1,
             *(uint32_t *)(param_1 + 0x34),param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x400, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x400);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_object_method_and_reset_flag @ 0x104bfacc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resets a byte flag, calls a virtual method on an object pointer, and returns a status
 *   check.
 * summary:
 *   The function clears the byte at offset 0x1c of param_1. It then performs a virtual call
 *   on the object pointer stored at param_1 + 0x480, using the vtable entry at offset 0x74.
 *   It calls two unnamed helper functions (eventflag_clr_flg and eventflag_wai_flg) with a
 *   pointer derived from param_1 + 0x20 and the constant 0x800. Finally, it returns true if
 *   the integer at param_1 + 0x28 equals 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_object_method_and_reset_flag(int param_1,void *param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  *(uint8_t *)(param_1 + 0x1c) = 0;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x800);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[14].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[14].adj,param_1,
             *(uint32_t *)(param_1 + 0x34),param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x800, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x800);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_virtual_method_on_object_104bfb44 @ 0x104bfb44
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0x1c and invokes a virtual method on an object pointer stored at
 *   offset 0x480.
 * summary:
 *   The function writes the value 1 to the byte at offset 0x1c of the object pointed to by
 *   param_1. It then retrieves a pointer from offset 0x480 and performs a virtual function
 *   call using the vtable entry at offset 0x74. The call passes the adjusted object
 *   pointer, param_2, the value at offset 0x34, and param_3 as arguments. It returns 1 upon
 *   completion.
 * @end */

uint32_t invoke_virtual_method_on_object_104bfb44(int param_1,uint32_t param_2,void *param_3)

{
  int iVar1;
  
  *(uint8_t *)(param_1 + 0x1c) = 1;
  iVar1 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar1))[14].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar1))[14].adj,param_2,
             *(uint32_t *)(param_1 + 0x34),param_3);
  return 1;
}

/* @k10d invoke_virtual_method_on_object_104bfb72 @ 0x104bfb72
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resets a flag, calls a virtual method on an object pointer, and returns a status check.
 * summary:
 *   The function clears the byte at offset 0x1c of the object in param_1. It then performs
 *   a virtual call through the vtable pointer at offset 0x480, specifically invoking the
 *   method at vtable offset 0x6c (slot 10) with the object, a value from offset 0x34, and
 *   param_2. It calls two unknown helper functions (eventflag_clr_flg and
 *   eventflag_wai_flg) with a pointer at offset 0x20 and size 0x1000. Finally, it returns
 *   true if the integer at offset 0x28 is 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_virtual_method_on_object_104bfb72(int param_1,void *param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  *(uint8_t *)(param_1 + 0x1c) = 0;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x1000);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[13].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[13].adj,param_1,
             *(uint32_t *)(param_1 + 0x34),param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x1000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x1000);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_virtual_method_on_object_104bfbea @ 0x104bfbea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0x1c and invokes a virtual method on an object pointer stored at
 *   offset 0x480.
 * summary:
 *   The function writes the value 1 to the byte at offset 0x1c of the object pointed to by
 *   param_1. It then retrieves a vtable pointer from offset 0x480 and calls the virtual
 *   method at slot 10 (offset 0x6c) with the object (adjusted by the this-pointer at offset
 *   0x68), param_2, the value at offset 0x34, and param_3. It returns 1. The specific role
 *   of the object or the virtual method is not determinable from the provided pseudocode
 *   and lack of named callees.
 * @end */

uint32_t invoke_virtual_method_on_object_104bfbea(int param_1,uint32_t param_2,void *param_3)

{
  int iVar1;
  
  *(uint8_t *)(param_1 + 0x1c) = 1;
  iVar1 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar1))[13].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar1))[13].adj,param_2,
             *(uint32_t *)(param_1 + 0x34),param_3);
  return 1;
}

/* @k10d invoke_object_method_with_lock @ 0x104bfc18
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, calls a virtual method on an object, releases the lock, and returns a
 *   status flag.
 * summary:
 *   The function calls eventflag_clr_flg on a pointer at param_1+0x20 with argument 0x2000,
 *   likely acquiring a mutex or semaphore. It then dereferences a pointer at param_1+0x480
 *   to get an object, reads a short offset (0xa8) and a function pointer (0xac) from that
 *   object, and invokes the function with adjusted arguments. It calls eventflag_wai_flg
 *   (likely a release/notify operation) and eventflag_clr_flg again, then returns whether
 *   the integer at param_1+0x28 equals 1. The specific camera subsystem is not identifiable
 *   from the pseudocode or callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_object_method_with_lock(int param_1,uint32_t param_2,uint32_t param_3)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  uint32_t *puVar4;
  int iVar5;
  code *pcVar6;
  uint32_t *puVar7;
  uint8_t local_18 [4];
  
  puVar7 = (uint32_t *)local_18;
  puVar4 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 0x2000);
  piVar2 = *(int **)(param_1 + 0x480);
  iVar5 = *piVar2;
  sVar1 = *(short *)(iVar5 + 0xa8);
  uVar3 = *(uint32_t *)(param_1 + 0x34);
  pcVar6 = *(code **)(iVar5 + 0xac);
  *puVar7 = param_3;
  (*pcVar6)((int)piVar2 + (int)sVar1,param_1,uVar3,param_2,*puVar7);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar4), 0x2000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 0x2000);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_virtual_method_on_object_104bfc92 @ 0x104bfc92
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object via a vtable pointer stored at offset 0x480.
 * summary:
 *   The function retrieves a vtable pointer from param_1 + 0x480 and calls the virtual
 *   method at offset 0xb4 (slot 22) with a this-adjustment from offset 0xb0. It passes
 *   param_1, a value from param_1 + 0x34, and param_2 as arguments. It also calls two
 *   helper functions (eventflag_clr_flg and eventflag_wai_flg) with a pointer at param_1 +
 *   0x20 and size 0x4000, and returns a boolean based on whether the value at param_1 +
 *   0x28 equals 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_virtual_method_on_object_104bfc92(int param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x4000);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[22].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[22].adj,param_1,
             *(uint32_t *)(param_1 + 0x34),param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x4000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x4000);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_object_callback_with_lock @ 0x104bfd04
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, invokes a virtual method on an object, releases the lock, and returns
 *   a status flag.
 * summary:
 *   The function calls eventflag_clr_flg with a flag 0x8000, likely acquiring a mutex or
 *   semaphore. It dereferences a pointer at param_1 + 0x480 to get an object, reads a
 *   vtable pointer and offset, and calls a virtual method (slot 12) with arguments derived
 *   from the object and parameters. It then calls eventflag_wai_flg, likely releasing the
 *   lock, and finally calls eventflag_clr_flg again. The return value is a boolean check of
 *   the value at param_1 + 0x28.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_object_callback_with_lock(int param_1,uint32_t param_2,uint32_t param_3)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  uint32_t *puVar4;
  int iVar5;
  code *pcVar6;
  uint32_t *puVar7;
  uint8_t local_18 [4];
  
  puVar7 = (uint32_t *)local_18;
  puVar4 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 0x8000);
  piVar2 = *(int **)(param_1 + 0x480);
  iVar5 = *piVar2;
  sVar1 = *(short *)(iVar5 + 0x60);
  uVar3 = *(uint32_t *)(param_1 + 0x34);
  pcVar6 = *(code **)(iVar5 + 100);
  *puVar7 = param_3;
  (*pcVar6)((int)piVar2 + (int)sVar1,param_1,uVar3,param_2,*puVar7);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar4), 0x8000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 0x8000);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_virtual_method_on_subobject_104bfd7e @ 0x104bfd7e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on a subobject found via a pointer chain, passing the parent
 *   object and a stored value.
 * summary:
 *   The function retrieves a pointer from param_1 + 0x480 and uses it to access a subobject
 *   at an offset determined by a short value at +0xb8. It then calls a virtual function
 *   pointer located at +0xbc of that subobject, passing the adjusted subobject pointer, the
 *   parent object, a value from param_1 + 0x34, and a pointer to param_1 + 0x44. It also
 *   calls two other functions (eventflag_clr_flg and eventflag_wai_flg) with a pointer to
 *   param_1 + 0x20 and the constant 0x10000. Finally, it returns true if the value at
 *   param_1 + 0x28 is 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_virtual_method_on_subobject_104bfd7e(int param_1,uint32_t param_2)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  uint32_t *puVar4;
  int iVar5;
  code *pcVar6;
  uint32_t *puVar7;
  uint8_t local_14 [4];
  
  puVar7 = (uint32_t *)local_14;
  puVar4 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 0x10000);
  piVar2 = *(int **)(param_1 + 0x480);
  iVar5 = *piVar2;
  sVar1 = *(short *)(iVar5 + 0xb8);
  uVar3 = *(uint32_t *)(param_1 + 0x34);
  pcVar6 = *(code **)(iVar5 + 0xbc);
  *puVar7 = param_2;
  (*pcVar6)((int)piVar2 + (int)sVar1,param_1,uVar3,param_1 + 0x44,*puVar7);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar4), 0x10000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar4), 0x10000);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d reset_and_dispatch_object_state @ 0x104bfdf8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resets a flag, calls two helper functions on a sub-object, performs a virtual method
 *   call, and returns a status check.
 * summary:
 *   The function clears the byte at offset 0x1c of the object pointed to by param_1. It
 *   then calls eventflag_clr_flg and eventflag_wai_flg with the pointer at offset 0x20 and
 *   a size of 0x20000. It performs a virtual call via the vtable at offset 0x480, passing
 *   the object and other fields. Finally, it returns true if the integer at offset 0x28 is
 *   1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool reset_and_dispatch_object_state(int param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  *(uint8_t *)(param_1 + 0x1c) = 0;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x20000);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[24].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[24].adj,param_1,
             *(uint32_t *)(param_1 + 0x34),param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x20000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x20000);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_virtual_method_on_object_104bfe70 @ 0x104bfe70
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a flag at offset 0x1c and invokes a virtual method on an object pointer stored at
 *   offset 0x480.
 * summary:
 *   The function writes the value 1 to the byte at offset 0x1c of the object pointed to by
 *   param_1. It then retrieves a vtable pointer from offset 0x480 and calls the virtual
 *   method at slot 0xc4 (slot 24) with the object (adjusted by the this-adjustment at
 *   0xc0), param_2, the value at offset 0x34, and param_3. It returns 1. No specific camera
 *   subsystem behavior is evident from the pseudocode alone.
 * @end */

uint32_t invoke_virtual_method_on_object_104bfe70(int param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  *(uint8_t *)(param_1 + 0x1c) = 1;
  iVar1 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar1))[24].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar1))[24].adj,param_2,
             *(uint32_t *)(param_1 + 0x34),param_3);
  return 1;
}

/* @k10d invoke_virtual_callback_on_object_104bfe9e @ 0x104bfe9e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Performs setup, invokes a virtual method on an object, performs teardown, and returns a
 *   status flag.
 * summary:
 *   The function calls eventflag_clr_flg on a sub-object at offset 0x20 with size 0x40000.
 *   It then dereferences a pointer at offset 0x488 to perform a virtual function call (slot
 *   0x44) with the object and param_2 as arguments. It calls eventflag_wai_flg and
 *   eventflag_clr_flg again, and finally returns whether the integer at offset 0x28 is
 *   equal to 1. The specific subsystem (e.g., image pipeline or sensor) is not identifiable
 *   from the provided callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_virtual_callback_on_object_104bfe9e(int param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x40000);
  iVar2 = **(int **)(param_1 + 0x488);
  (((vtbl_entry*)(iVar2))[8].fn)
            ((int)*(int **)(param_1 + 0x488) + (int)((vtbl_entry*)(iVar2))[8].adj,param_1,param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x40000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x40000);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_virtual_callback_on_object_104bff0c @ 0x104bff0c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object pointer stored at offset 0x480 of the input
 *   structure.
 * summary:
 *   The function performs memory operations on a pointer derived from param_1 + 0x20 using
 *   two unknown helper functions (eventflag_clr_flg and eventflag_wai_flg). It then
 *   executes a virtual call via the vtable at offset 0xd4 of the object found at param_1 +
 *   0x480, passing the object, a value from param_1 + 0x34, and param_2. Finally, it
 *   returns a boolean indicating if the integer at param_1 + 0x28 equals 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_virtual_callback_on_object_104bff0c(int param_1,void *param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x80000);
  iVar2 = **(int **)(param_1 + 0x480);
  (((vtbl_entry*)(iVar2))[26].fn)
            ((int)*(int **)(param_1 + 0x480) + (int)((vtbl_entry*)(iVar2))[26].adj,param_1,
             *(uint32_t *)(param_1 + 0x34),param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x80000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x80000);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d invoke_object_callback_and_check_flag @ 0x104bff7e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object stored in the struct and returns whether a status
 *   field equals 1.
 * summary:
 *   The function performs a virtual call on the object pointer at offset 0x488 of param_1,
 *   passing param_1 and param_2 as arguments. It calls two unknown helper functions
 *   (eventflag_clr_flg and eventflag_wai_flg) with a pointer at offset 0x20 and a size of
 *   0x40000. Finally, it returns true if the integer at offset 0x28 of param_1 is 1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool invoke_object_callback_and_check_flag(int param_1,uint32_t param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  puVar1 = (uint32_t *)(param_1 + 0x20);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x40000);
  iVar2 = **(int **)(param_1 + 0x488);
  (((vtbl_entry*)(iVar2))[8].fn)
            ((int)*(int **)(param_1 + 0x488) + (int)((vtbl_entry*)(iVar2))[8].adj,param_1,param_2);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar1), 0x40000, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar1), 0x40000);
  return *(int *)(param_1 + 0x28) == 1;
}

/* @k10d update_active_object_state @ 0x104bffec
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates and updates the active object descriptor within a manager structure,
 *   triggering initialization or state transitions based on parameter changes.
 * summary:
 *   The function checks a flag at param_3+0xc and compares fields in the object pointed to
 *   by param_1+0xfd94 against param_3. If the object is new or changed, it copies fields
 *   from param_3 to the active object, calls copy_struct_fields_to_offset_104c22d4 and
 *   invoke_object_method_and_check_flag_104bf71e, and updates internal state pointers. It
 *   then propagates param_4 and param_5 to the object and manager, and calls
 *   invoke_object_method_and_check_flag_104bf9c0 or
 *   invoke_virtual_method_on_object_104bfa34 depending on param_2. Finally, it calls
 *   release_and_finalize_object and returns a status flag.
 * @end */

uint32_t update_active_object_state(int param_1,int param_2,uint32_t *param_3,int param_4,uint32_t param_5)

{
  char *pcVar1;
  uint32_t uVar2;
  int iVar3;
  char cVar5;
  void *pvVar4;
  bool bVar6;
  uint uVar7;
  
  if (*(char *)(param_3 + 0xc) == '\0') {
    iVar3 = init_buffer_with_size_0x10000(param_1);
    if (iVar3 == 0) {
      *(uint8_t *)(param_1 + 0x30) = 1;
      return 0;
    }
    *(uint8_t *)(param_1 + 0x30) = 0;
    cVar5 = cm_read_byte_at_offset_104c2842(param_3,param_4);
    if (cVar5 == '\0') {
      invoke_virtual_slot_two_104bf5b6(param_1);
      return 0;
    }
    pcVar1 = *(char **)(param_1 + 0xfd94);
    if ((((*pcVar1 == '\0') || (*(short *)(pcVar1 + 8) != *(short *)(param_3 + 1))) ||
        (*(short *)(pcVar1 + 10) != *(short *)((int)param_3 + 6))) ||
       (*(int *)(pcVar1 + 0xc) != (int)param_3[2])) {
      playback_catalog_clear_cached_entries((PlaybackImageCatalog *)(uintptr_t)(param_1));
      *(uint32_t *)(*(int *)(param_1 + 0xfd94) + 4) = *param_3;
      *(uint16_t *)(*(int *)(param_1 + 0xfd94) + 8) = *(uint16_t *)(param_3 + 1);
      *(uint16_t *)(*(int *)(param_1 + 0xfd94) + 10) = *(uint16_t *)((int)param_3 + 6);
      *(uint32_t *)(*(int *)(param_1 + 0xfd94) + 0xc) = param_3[2];
      iVar3 = copy_struct_fields_to_offset_104c22d4(*(void **)(param_1 + 0xfd94));
      iVar3 = invoke_object_method_and_check_flag_104bf71e(param_1,iVar3);
      bVar6 = false;
      if (iVar3 != 0) {
        **(uint8_t **)(param_1 + 0xfd94) = 1;
        iVar3 = *(int *)(param_1 + 0xfd94);
        uVar2 = *(uint32_t *)(param_1 + 0x8c8);
        *(uint32_t *)(iVar3 + 0x2f0) = *(uint32_t *)(param_1 + 0x8c4);
        *(uint32_t *)(iVar3 + 0x2f4) = uVar2;
        *(uint32_t *)(param_1 + 0x40) = 0xffffffff;
        *(uint32_t *)(*(int *)(param_1 + 0xfd94) + 0x10) = 0xffffffff;
        pvVar4 = (void *)copy_struct_fields_to_offset_104c2310(*(uint32_t *)(param_1 + 0xfd94));
        *(uint32_t *)((int)pvVar4 + 0x1b0) = 0;
        bVar6 = invoke_object_method_and_check_flag_104bf9c0(param_1,pvVar4);
        if (bVar6) goto LAB_104c016e;
        iVar3 = copy_struct_fields_to_offset_104c22d4(*(void **)(param_1 + 0xfd94));
        invoke_virtual_method_on_object_104bf7ee(param_1,iVar3);
        **(uint8_t **)(param_1 + 0xfd94) = 0;
        bVar6 = false;
      }
    }
    else {
      bVar6 = true;
    }
    if (bVar6) {
LAB_104c016e:
      iVar3 = *(int *)(param_1 + 0xfd94);
      uVar2 = *(uint32_t *)(param_1 + 0x8c8);
      *(uint32_t *)(iVar3 + 0x2f0) = *(uint32_t *)(param_1 + 0x8c4);
      *(uint32_t *)(iVar3 + 0x2f4) = uVar2;
      *(int *)(param_1 + 0x40) = param_4;
      *(int *)(*(int *)(param_1 + 0xfd94) + 0x10) = param_4;
      *(uint32_t *)(param_1 + 0x22c) = param_5;
      *(uint32_t *)(*(int *)(param_1 + 0xfd94) + 0x2f8) = param_5;
      if (param_2 == 0) {
        iVar3 = (uintptr_t)(copy_struct_fields_to_offset_104c2310(*(uint32_t *)(param_1 + 0xfd94)));
        *(uint32_t *)(iVar3 + 0x1b0) = 0;
        pvVar4 = (void *)copy_struct_fields_to_offset_104c2310(*(uint32_t *)(param_1 + 0xfd94));
        bVar6 = invoke_object_method_and_check_flag_104bf9c0(param_1,pvVar4);
        uVar7 = (uint)bVar6;
      }
      else {
        async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 4),(void *)param_2);
        iVar3 = (uintptr_t)(copy_struct_fields_to_offset_104c2310(*(uint32_t *)(param_1 + 0xfd94)));
        *(uint32_t *)(iVar3 + 0x1b0) = 0;
        uVar2 = (uintptr_t)(copy_struct_fields_to_offset_104c2310(*(uint32_t *)(param_1 + 0xfd94)));
        iVar3 = invoke_virtual_method_on_object_104bfa34(param_1,param_1,uVar2);
        uVar7 = 0;
        if (iVar3 != 0) {
          return 1;
        }
      }
      release_and_finalize_object(param_1);
      return uVar7;
    }
    invoke_virtual_slot_two_104bf5b6(param_1);
  }
  else {
    *(uint8_t *)(param_1 + 0x30) = 1;
  }
  return 0;
}

/* @k10d configure_and_start_capture_session @ 0x104c0234
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a capture context object with parameters from a descriptor and triggers the
 *   start sequence via helper calls.
 * summary:
 *   The function checks a flag at offset 0xc in param_3; if clear, it calls
 *   init_buffer_with_size_0x10000 to obtain a handle. It then populates fields in the
 *   object at param_1 (offsets 0x30, 0x230-0x23c, 0x3c, 0x234) using values from param_3
 *   and param_4. It calls invoke_object_method_and_check_flag_104bf71e and
 *   invoke_object_method_and_check_flag_104bf9c0 to initiate the process, with a branch for
 *   param_2 == 0 vs non-zero that calls set_pointer_and_clear_flag or
 *   invoke_virtual_method_on_object_104bfa34 respectively. Finally, it calls
 *   init_object_with_two_helpers_104c0426 and returns a status code.
 * @end */

uint32_t configure_and_start_capture_session(int param_1,int param_2,uint32_t *param_3,int param_4,uint32_t param_5)

{
  int iVar1;
  char cVar3;
  int iVar2;
  bool bVar4;
  int *piVar5;
  uint uVar6;
  uint32_t uVar7;
  
  if (*(char *)(param_3 + 0xc) == '\0') {
    iVar1 = init_buffer_with_size_0x10000(param_1);
    if (iVar1 == 0) {
      *(uint8_t *)(param_1 + 0x30) = 1;
    }
    else {
      *(uint8_t *)(param_1 + 0x30) = 0;
      cVar3 = cm_read_byte_at_offset_104c2842(param_3,param_4);
      if (cVar3 == '\0') {
        invoke_virtual_slot_two_104bf5b6((uint32_t)param_1);
      }
      else {
        store_value_at_two_offsets(param_1,*param_3);
        iVar1 = param_1 + 0x230;
        *(uint32_t *)(param_1 + 0x23c) = *(uint32_t *)(param_1 + 0x34);
        write_two_words_to_struct_104c1ff4(param_1,*(uint16_t *)(param_3 + 1),*(uint16_t *)((int)param_3 + 6));
        if ((uint16_t *)(param_1 + 0x238) != (uint16_t *)(param_1 + 0x44)) {
          *(uint16_t *)(param_1 + 0x238) = *(uint16_t *)(param_1 + 0x44);
          *(uint16_t *)(param_1 + 0x23a) = *(uint16_t *)(param_1 + 0x46);
        }
        uVar7 = param_3[2];
        *(uint32_t *)(param_1 + 0x3c) = uVar7;
        *(uint32_t *)(param_1 + 0x234) = uVar7;
        iVar2 = invoke_object_method_and_check_flag_104bf71e(param_1,iVar1);
        if (iVar2 != 0) {
          *(uint32_t *)(param_1 + 0x40) = 0xffffffff;
          piVar5 = (int *)(param_1 + 0x74);
          *piVar5 = iVar1;
          *(uint32_t *)(param_1 + 0x78) = *(uint32_t *)(param_1 + 0x40);
          *(uint32_t *)(param_1 + 0x80) = *(uint32_t *)(param_1 + 0x8c4);
          *(uint32_t *)(param_1 + 0x84) = *(uint32_t *)(param_1 + 0x8c8);
          *(uint32_t *)(param_1 + 0x224) = 0;
          bVar4 = invoke_object_method_and_check_flag_104bf9c0(param_1,piVar5);
          uVar6 = 0;
          if (bVar4) {
            *(int *)(param_1 + 0x40) = param_4;
            *(uint32_t *)(param_1 + 0x22c) = param_5;
            if (param_2 == 0) {
              *piVar5 = iVar1;
              *(uint32_t *)(param_1 + 0x78) = *(uint32_t *)(param_1 + 0x40);
              *(uint32_t *)(param_1 + 0x7c) = *(uint32_t *)(param_1 + 0x22c);
              *(uint32_t *)(param_1 + 0x80) = *(uint32_t *)(param_1 + 0x8c4);
              *(uint32_t *)(param_1 + 0x84) = *(uint32_t *)(param_1 + 0x8c8);
              *(uint32_t *)(param_1 + 0x224) = 0;
              bVar4 = invoke_object_method_and_check_flag_104bf9c0(param_1,piVar5);
              uVar6 = (uint)bVar4;
            }
            else {
              async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 4),(void *)param_2);
              *piVar5 = iVar1;
              *(uint32_t *)(param_1 + 0x78) = *(uint32_t *)(param_1 + 0x40);
              *(uint32_t *)(param_1 + 0x7c) = *(uint32_t *)(param_1 + 0x22c);
              *(uint32_t *)(param_1 + 0x80) = *(uint32_t *)(param_1 + 0x8c4);
              *(uint32_t *)(param_1 + 0x84) = *(uint32_t *)(param_1 + 0x8c8);
              *(uint32_t *)(param_1 + 0x224) = 0;
              iVar1 = invoke_virtual_method_on_object_104bfa34((int)(param_1),(uint32_t)(param_1),(uint32_t)(piVar5));
              uVar6 = 0;
              if (iVar1 != 0) {
                return 1;
              }
            }
          }
          init_object_with_two_helpers_104c0426(param_1);
          return uVar6;
        }
        invoke_virtual_slot_two_104bf5b6((uint32_t)param_1);
      }
    }
  }
  else {
    *(uint8_t *)(param_1 + 0x30) = 1;
  }
  return 0;
}

/* @k10d release_and_finalize_object @ 0x104c03e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 226_settings_manager (unit names are model-proposed)
 * @end */

void release_and_finalize_object(int param_1)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0xfd99) == '\0') {
    iVar1 = copy_struct_fields_to_offset_104c22d4(*(void **)(param_1 + 0xfd94));
    invoke_virtual_method_on_object_104bf7ee(param_1,iVar1);
    **(uint8_t **)(param_1 + 0xfd94) = 0;
  }
  invoke_virtual_slot_two_104bf5b6(param_1);
  return;
}

/* @k10d init_object_with_two_helpers_104c0426 @ 0x104c0426
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a structure by calling two helper functions with the object pointer and an
 *   offset.
 * summary:
 *   The function takes a single pointer argument and passes it to
 *   invoke_virtual_method_on_object_104bf7ee along with a pointer offset by 0x230. It then
 *   calls invoke_virtual_slot_two_104bf5b6 with the original pointer. The specific roles of
 *   the callees are unknown, but the pattern suggests a two-step initialization or setup
 *   routine for a data structure.
 * @end */

void init_object_with_two_helpers_104c0426(int param_1)

{
  invoke_virtual_method_on_object_104bf7ee(param_1,param_1 + 0x230);
  invoke_virtual_slot_two_104bf5b6(param_1);
  return;
}

/* @k10d configure_mode_state_and_dispatch @ 0x104c044a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 226_settings_manager (unit names are model-proposed)
 * @end */

uint32_t configure_mode_state_and_dispatch(int param_1,void *param_2,int param_3,int param_4)

{
  uint8_t uVar2;
  uint32_t uVar1;
  bool bVar3;
  int iVar4;
  uint16_t *puVar5;
  
  playback_catalog_clear_cached_entries((PlaybackImageCatalog *)(uintptr_t)(param_1));
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  *(char *)(param_1 + 0xeba1) = (char)param_3;
  *(uint8_t *)(param_1 + 0xeba2) = 0;
  if (param_3 == 0) {
    if (param_4 == -1) {
      iVar4 = param_1 + 0x2118;
      puVar5 = (uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar4);
      write_two_words_to_struct_104c1ff4(param_1,*puVar5,puVar5[1]);
      *(uint32_t *)(param_1 + 0x38) = 1;
      uVar2 = invoke_object_callback_and_release(param_1);
      *(uint8_t *)(param_1 + 0xeba2) = uVar2;
      *(uint16_t *)(param_1 + 0xeba4) = *(uint16_t *)(param_1 + 0x44);
      *(uint16_t *)(param_1 + 0xeba6) = *(uint16_t *)(param_1 + 0x46);
      *(uint32_t *)(param_1 + 0x48c) = 1;
      *(uint32_t *)(param_1 + 0x490) = 1;
      *(uint16_t *)(param_1 + 0x494) = *(uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar4);
      *(uint16_t *)(param_1 + 0x496) =
           *(uint16_t *)(iVar4 + *(int *)(param_1 + 0x8d0) * 0xb34 + 2);
    }
    else {
      *(uint8_t *)(param_1 + 0xeba2) = 1;
      iVar4 = param_1 + 0x2118;
      puVar5 = (uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar4);
      *(uint16_t *)(param_1 + 0xeba4) = *puVar5;
      *(uint16_t *)(param_1 + 0xeba6) = puVar5[1];
      *(uint32_t *)(param_1 + 0x48c) = 1;
      *(uint32_t *)(param_1 + 0x490) = 0;
      *(int *)(param_1 + 0x498) = param_4;
      *(uint16_t *)(param_1 + 0x494) = *(uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar4);
      *(uint16_t *)(param_1 + 0x496) =
           *(uint16_t *)(iVar4 + *(int *)(param_1 + 0x8d0) * 0xb34 + 2);
    }
  }
  else {
    *(uint32_t *)(param_1 + 0x48c) = 1;
    *(uint32_t *)(param_1 + 0x490) = 3;
  }
  if (param_2 == 0) {
    bVar3 = invoke_object_method_and_reset_flag(param_1,(char *)(param_1 + 0x48c));
    uVar1 = 0;
    if (bVar3) {
      uVar1 = process_entry_pair_and_dispatch(param_1);
    }
  }
  else {
    async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 4),param_2);
    uVar1 = invoke_virtual_method_on_object_104bfb44(param_1,param_1,(char *)(param_1 + 0x48c));
  }
  return uVar1;
}

/* @k10d process_entry_pair_and_dispatch @ 0x104c05cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 226_settings_manager (unit names are model-proposed)
 * @end */

uint32_t process_entry_pair_and_dispatch(int param_1)

{
  int iVar1;
  short *psVar2;
  short *psVar3;
  uint32_t uVar4;
  
  uVar4 = 1;
  if (*(char *)(param_1 + 0xeba1) == '\0') {
    iVar1 = *(int *)(param_1 + 0x8d0) * 0xb34;
    psVar3 = (short *)(param_1 + 0x15e4 + iVar1);
    psVar2 = (short *)(param_1 + 0x2118 + iVar1);
    if ((*psVar3 == *psVar2) && (psVar3[1] == psVar2[1])) {
      initialize_three_block_struct(psVar3);
      playback_catalog_scan_media_entries((PlaybackImageCatalog *)(uintptr_t)(param_1),0,0xffffffff);
      uVar4 = 1;
    }
    else {
      initialize_three_block_struct(psVar3);
      playback_catalog_scan_media_entries((PlaybackImageCatalog *)(uintptr_t)(param_1),0,0xffffffff);
      if (*(char *)(param_1 + 0xeba2) != '\0') {
        uVar4 = playback_catalog_bind_slot((PlaybackImageCatalog *)(uintptr_t)(param_1),*(uint16_t *)(param_1 + 0xeba4),
                             *(uint16_t *)(param_1 + 0xeba6));
      }
    }
  }
  else {
    initialize_three_block_struct((uint16_t *)(param_1 + 0x15e4 + *(int *)(param_1 + 0x8d0) * 0xb34));
    playback_catalog_scan_media_entries((PlaybackImageCatalog *)(uintptr_t)(param_1),0,0xffffffff);
    uVar4 = 1;
  }
  return uVar4;
}

/* @k10d configure_state_block_and_dispatch @ 0x104c0690
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 226_settings_manager (unit names are model-proposed)
 * @end */

uint32_t configure_state_block_and_dispatch(int param_1,void *param_2,int param_3,int param_4)

{
  uint32_t uVar1;
  bool bVar2;
  
  playback_catalog_clear_cached_entries((PlaybackImageCatalog *)(uintptr_t)(param_1));
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  if (param_4 == 0) {
    *(uint32_t *)(param_1 + 0x48c) = 2;
    *(uint32_t *)(param_1 + 0x490) = 1;
    *(uint16_t *)(param_1 + 0x494) =
         *(uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118);
    *(uint16_t *)(param_1 + 0x496) =
         *(uint16_t *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34 + 2);
    if (param_3 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  else {
    *(uint32_t *)(param_1 + 0x48c) = 2;
    *(uint32_t *)(param_1 + 0x490) = 3;
    if (param_3 == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  *(uint32_t *)(param_1 + 0x498) = uVar1;
  if (param_2 == 0) {
    bVar2 = invoke_virtual_method_on_object_104bfb72(param_1,(char *)(param_1 + 0x48c));
    uVar1 = 0;
    if (bVar2) {
      uVar1 = update_array_flags_via_virtual_call(param_1);
    }
  }
  else {
    async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 4),param_2);
    uVar1 = invoke_virtual_method_on_object_104bfbea(param_1,param_1,(char *)(param_1 + 0x48c));
  }
  return uVar1;
}

/* @k10d update_array_flags_via_virtual_call @ 0x104c075c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a fixed-size array of entries, checking flags and updating a byte field
 *   via a virtual method call.
 * summary:
 *   The function calculates a base pointer into an array of 0xb34-byte structures using an
 *   index stored at param_1+0x8d0. It calls write_two_words_to_struct_104c1ff4 with the
 *   first two words of the current entry. If invoke_callback_and_check_flag returns non-
 *   zero, it loops three times, checking for the presence of entries at indices 0, 1, and 2
 *   (or 5, 4, 3 if a flag at param_1+0x1e is set) using read_byte_at_offset_1051ed64. For
 *   each existing entry, it retrieves the pointer via find_first_active_entry, invokes
 *   virtual slot 2 on the object at param_1+0x48, and stores the result in byte offset 0x28
 *   of the entry. The return value is the result of invoke_callback_and_check_flag.
 * @end */

/* WARNING: Instruction at (ram,0x104c07a2) overlaps instruction at (ram,0x104c07a0)
    */

int update_array_flags_via_virtual_call(int param_1)

{
  uint16_t *puVar1;
  int iVar2;
  int iVar3;
  char cVar5;
  int iVar4;
  uint8_t uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iStack_10;
  
  puVar1 = (uint16_t *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34);
  write_two_words_to_struct_104c1ff4(param_1,*puVar1,puVar1[1]);
  iVar3 = invoke_callback_and_check_flag(param_1,param_1 + 0x48);
  if (iVar3 != 0) {
    iVar8 = 0;
    iStack_10 = 1;
    iVar7 = 5;
    do {
      iVar4 = iVar7;
      if (*(char *)(param_1 + 0x1e) != '\0') {
        iVar4 = iVar8;
      }
      iVar2 = param_1 + 0x2118;
      cVar5 = read_byte_at_offset_1051ed64((char *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar2),iVar4);
      if (cVar5 != '\0') {
        iVar4 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar2,iVar4);
        iVar9 = **(int **)(param_1 + 0x48);
        uVar6 = (((vtbl_entry*)(iVar9))[2].fn)
                          ((int)*(int **)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar9))[2].adj);
        *(uint8_t *)(iVar4 + 0x28) = uVar6;
      }
      iVar4 = iVar8 + 1;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar4 = iVar7 + -1;
      }
      cVar5 = read_byte_at_offset_1051ed64((char *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar2),iVar4);
      if (cVar5 != '\0') {
        iVar4 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar2,iVar4);
        iVar9 = **(int **)(param_1 + 0x48);
        uVar6 = (((vtbl_entry*)(iVar9))[2].fn)
                          ((int)*(int **)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar9))[2].adj);
        *(uint8_t *)(iVar4 + 0x28) = uVar6;
      }
      iVar4 = iVar8 + 2;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar4 = iVar7 + -2;
      }
      cVar5 = read_byte_at_offset_1051ed64((char *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar2),iVar4);
      if (cVar5 != '\0') {
        iVar4 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar2,iVar4);
        iVar2 = **(int **)(param_1 + 0x48);
        uVar6 = (((vtbl_entry*)(iVar2))[2].fn)
                          ((int)*(int **)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar2))[2].adj);
        *(uint8_t *)(iVar4 + 0x28) = uVar6;
      }
      iVar8 = iVar8 + 3;
      iVar7 = iVar7 + -3;
      iStack_10 = iStack_10 + -1;
    } while (-1 < iStack_10);
  }
  return iVar3;
}

/* @k10d init_event_handler_context @ 0x104c0904
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a handler object by scanning a list for a specific ID and setting up state
 *   fields and dispatch logic.
 * summary:
 *   The function calls initialization helpers on the object (param_1), then iterates
 *   through a list (param_4) using cluster_map_find_first/96/2bc to find an
 *   entry where the type is 1, storing its ID in a local variable. It updates several
 *   fields in the object (offsets 0x38, 0xeba2-0xeba6, 0x48c-0x49c) based on param_3 and
 *   the found ID. Finally, it branches on param_2 to either call
 *   invoke_object_method_and_reset_flag/playback_catalog_reset_and_check or
 *   set_pointer_and_clear_flag/invoke_virtual_method_on_object_104bfb44, suggesting a setup
 *   for event handling or state machine initialization.
 * @end */

uint32_t init_event_handler_context(int param_1,int param_2,uint param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  uint32_t *puVar4;
  uint uVar5;
  
  playback_catalog_clear_cached_entries((PlaybackImageCatalog *)(uintptr_t)(param_1));
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  uVar1 = cluster_map_find_first((ClusterMap *)(uintptr_t)(param_4));
  uVar5 = 0;
  for (; 0 < (int)uVar1; uVar1 = cluster_map_find_next((ClusterMap *)(uintptr_t)(param_4), uVar1)) {
    iVar2 = cluster_map2_get_a((ClusterMap2 *)(uintptr_t)(param_4), uVar1);
    if (iVar2 == 1) {
      uVar5 = uVar1 & 0xffff;
    }
    if (0x270e < (int)uVar1) break;
  }
  write_two_words_to_struct_104c1ff4(param_1,param_3,uVar5);
  *(uint32_t *)(param_1 + 0x38) = 1;
  iVar2 = invoke_object_callback_and_release(param_1);
  *(char *)(param_1 + 0xeba2) = (char)iVar2;
  *(uint16_t *)(param_1 + 0xeba4) = *(uint16_t *)(param_1 + 0x44);
  *(uint16_t *)(param_1 + 0xeba6) = *(uint16_t *)(param_1 + 0x46);
  if (iVar2 != 0) {
    if ((int)(uint)*(ushort *)(param_1 + 0xeba4) < (int)param_3) {
      *(uint8_t *)(param_1 + 0xeba2) = 0;
    }
    if ((*(ushort *)(param_1 + 0xeba4) == param_3) && (*(ushort *)(param_1 + 0xeba6) < uVar5)) {
      *(uint8_t *)(param_1 + 0xeba2) = 0;
    }
  }
  puVar4 = (uint32_t *)(param_1 + 0x48c);
  *puVar4 = 1;
  *(uint32_t *)(param_1 + 0x490) = 2;
  *(short *)(param_1 + 0x494) = (short)param_3;
  *(int **)(param_1 + 0x49c) = param_4;
  if (param_2 == 0) {
    bVar3 = invoke_object_method_and_reset_flag(param_1,puVar4);
    if (bVar3) {
      return playback_catalog_reset_and_check((PlaybackImageCatalog *)(uintptr_t)(param_1));
    }
    return 0;
  }
  else {
    async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 4),(void *)param_2);
    return invoke_virtual_method_on_object_104bfb44(param_1,param_1,puVar4);
  }
}

/* @k10d init_object_with_params_104c0a34 @ 0x104c0a34
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object structure by setting fields and dispatching based on a pointer
 *   parameter.
 * summary:
 *   Calls two initialization helpers on the object, then writes specific values (2, 2,
 *   param_3, param_4) to offsets 0x48c-0x49c. If param_2 is NULL, it calls a check function
 *   and potentially another helper; otherwise, it calls two other functions passing the
 *   object and param_2. The specific subsystem is not identifiable from the available
 *   information.
 * @end */

void init_object_with_params_104c0a34(int param_1,void *param_2,uint16_t param_3,uint32_t param_4)

{
  bool bVar1;
  uint32_t *puVar2;
  
  playback_catalog_clear_cached_entries((PlaybackImageCatalog *)(uintptr_t)(param_1));
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  puVar2 = (uint32_t *)(param_1 + 0x48c);
  *puVar2 = 2;
  *(uint32_t *)(param_1 + 0x490) = 2;
  *(uint16_t *)(param_1 + 0x494) = param_3;
  *(uint32_t *)(param_1 + 0x49c) = param_4;
  if (param_2 == 0) {
    bVar1 = invoke_virtual_method_on_object_104bfb72(param_1,puVar2);
    if (bVar1) {
      playback_catalog_init_entry_array((PlaybackImageCatalog *)(uintptr_t)(param_1));
    }
  }
  else {
    async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 4),param_2);
    invoke_virtual_method_on_object_104bfbea(param_1,param_1,puVar2);
  }
  return;
}

/* @k10d init_object_with_params_and_dispatch @ 0x104c0aae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 226_settings_manager (unit names are model-proposed)
 * @end */

uint32_t
init_object_with_params_and_dispatch(int param_1,int param_2,uint16_t param_3,uint8_t param_4,uint8_t param_5,
            char param_6)

{
  int iVar1;
  uint32_t uVar2;
  
  playback_catalog_clear_cached_entries((PlaybackImageCatalog *)(uintptr_t)(param_1));
  store_value_at_two_offsets(param_1,*(uint32_t *)(param_1 + 0x8d0));
  *(uint16_t *)(param_1 + 0x4a8) = param_3;
  *(uint8_t *)(param_1 + 0x4ab) = param_4;
  *(uint8_t *)(param_1 + 0x4aa) = param_5;
  if (param_6 == '\0') {
    *(uint32_t *)(param_1 + 0x48c) = 3;
    *(uint32_t *)(param_1 + 0x490) = 1;
    *(uint16_t *)(param_1 + 0x494) =
         *(uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118);
    iVar1 = param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34;
  }
  else {
    *(uint32_t *)(param_1 + 0x48c) = 3;
    *(uint32_t *)(param_1 + 0x490) = 3;
    *(uint16_t *)(param_1 + 0x494) =
         *(uint16_t *)(*(int *)(param_1 + 0x8d0) * 0xb34 + param_1 + 0x2118);
    iVar1 = param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34;
  }
  *(uint16_t *)(param_1 + 0x496) = *(uint16_t *)(iVar1 + 2);
  *(uint16_t **)(param_1 + 0x498) = (uint16_t *)(param_1 + 0x4a8);
  if (param_2 == 0) {
    iVar1 = reset_and_dispatch_object_state(param_1,param_1 + 0x48c);
    if (iVar1 == 0) {
      copy_three_byte_state_to_array(param_1);
      uVar2 = 0;
    }
    else {
      uVar2 = copy_three_byte_state_to_array(param_1);
    }
  }
  else {
    async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)(param_1 + 4),(void *)param_2);
    uVar2 = invoke_virtual_method_on_object_104bfe70(param_1,param_1,param_1 + 0x48c);
  }
  return uVar2;
}

/* @k10d copy_three_byte_state_to_array @ 0x104c0ba8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 226_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 3-byte state from param_1+0x4a8 into up to 9 entries of a dynamically sized
 *   array.
 * summary:
 *   The function calculates a base pointer for an array using a stride of 0xb34 and an
 *   index from param_1+0x8d0. It calls invoke_virtual_method_on_subobject_104bfd7e to
 *   determine a count (max 3 iterations). In each iteration, it checks three specific
 *   indices (0, 1, 2 or 5, 4, 3 depending on a flag at param_1+0x1e) using
 *   read_byte_at_offset_1051ed64. If an index is valid, it retrieves a pointer via
 *   find_first_active_entry and writes the 3-byte value from param_1+0x4a8 to offset 0x1d4
 *   of that entry.
 * @end */

/* WARNING: Instruction at (ram,0x104c0bf0) overlaps instruction at (ram,0x104c0bee)
    */

int copy_three_byte_state_to_array(int param_1)

{
  uint16_t *puVar1;
  int iVar2;
  char cVar5;
  int iVar3;
  int iVar4;
  int iVar6;
  int iStack_24;
  int iStack_20;
  int iStack_10;
  
  puVar1 = (uint16_t *)(param_1 + 0x2118 + *(int *)(param_1 + 0x8d0) * 0xb34);
  write_two_words_to_struct_104c1ff4(param_1,*puVar1,puVar1[1]);
  iVar2 = invoke_virtual_method_on_subobject_104bfd7e(param_1,param_1 + 0x4a8);
  if (iVar2 != 0) {
    iStack_20 = 0;
    iStack_10 = 1;
    iStack_24 = 5;
    do {
      iVar4 = iStack_20;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar4 = iStack_24;
      }
      iVar6 = param_1 + 0x2118;
      cVar5 = read_byte_at_offset_1051ed64((char *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6),iVar4);
      if (cVar5 != '\0') {
        iVar3 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6,iVar4);
        *(uint16_t *)(iVar3 + 0x1d4) = *(uint16_t *)(param_1 + 0x4a8);
        iVar3 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6,iVar4);
        *(uint8_t *)(iVar3 + 0x1d6) = *(uint8_t *)(param_1 + 0x4ab);
        iVar4 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6,iVar4);
        *(uint8_t *)(iVar4 + 0x1d7) = *(uint8_t *)(param_1 + 0x4aa);
      }
      iVar4 = iStack_20 + 1;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar4 = iStack_24 + -1;
      }
      cVar5 = read_byte_at_offset_1051ed64((char *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6),iVar4);
      if (cVar5 != '\0') {
        iVar3 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6,iVar4);
        *(uint16_t *)(iVar3 + 0x1d4) = *(uint16_t *)(param_1 + 0x4a8);
        iVar3 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6,iVar4);
        *(uint8_t *)(iVar3 + 0x1d6) = *(uint8_t *)(param_1 + 0x4ab);
        iVar4 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6,iVar4);
        *(uint8_t *)(iVar4 + 0x1d7) = *(uint8_t *)(param_1 + 0x4aa);
      }
      iVar4 = iStack_20 + 2;
      if (*(char *)(param_1 + 0x1e) == '\0') {
        iVar4 = iStack_24 + -2;
      }
      cVar5 = read_byte_at_offset_1051ed64((char *)(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6),iVar4);
      if (cVar5 != '\0') {
        iVar3 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6,iVar4);
        *(uint16_t *)(iVar3 + 0x1d4) = *(uint16_t *)(param_1 + 0x4a8);
        iVar3 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6,iVar4);
        *(uint8_t *)(iVar3 + 0x1d6) = *(uint8_t *)(param_1 + 0x4ab);
        iVar4 = find_first_active_entry(*(int *)(param_1 + 0x8d0) * 0xb34 + iVar6,iVar4);
        *(uint8_t *)(iVar4 + 0x1d7) = *(uint8_t *)(param_1 + 0x4aa);
      }
      iStack_20 = iStack_20 + 3;
      iStack_24 = iStack_24 + -3;
      iStack_10 = iStack_10 + -1;
    } while (-1 < iStack_10);
  }
  return iVar2;
}
