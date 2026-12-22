#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "media_drive_mgr.h"
#include "media_drive_client.h"
#include "mode_event_ops.h"

/* @k10d media_drive_mgr_new @ 0x104983ca
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b55d4; returns param_1)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b55d4 (vtable 0x105b55d4, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b55d4; returns param_1
 * @end */

MediaDriveMgr *media_drive_mgr_new(MediaDriveMgr *param_1,int param_2)

{
  if ((param_1 != (MediaDriveMgr *)0x0) ||
     (param_1 = (MediaDriveMgr *)heap_alloc((void *)0xc), param_1 != (MediaDriveMgr *)0x0)) {
    param_1->vtable = (uintptr_t)(&DAT_105b55d4/*ROM*/);
    param_1->slots[0] = 0;
    param_1->slots[1] = 0;
    if (param_2 == 0) {
      param_1->slots[0] = media_drive_client_new((MediaDriveClient *)0x0,1);
    }
    else if (param_2 == 1) {
      param_1->slots[1] = media_drive_client_new((MediaDriveClient *)0x0,0);
    }
    else if (param_2 == 2) {
      param_1->slots[0] = media_drive_client_new((MediaDriveClient *)0x0,1);
      param_1->slots[1] = media_drive_client_new((MediaDriveClient *)0x0,0);
    }
    else {
      param_1->slots[0] = 0;
      param_1->slots[1] = 0;
    }
  }
  return param_1;
}


/* @k10d media_drive_mgr_delete @ 0x1049843e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Sets the object's vtable pointer to the class vtable and frees the heap block if the
 *   second argument's low bit is set.
 * summary:
 *   This is virtual slot 1 of cls_105b55d4, acting as a C++ deleting destructor. It writes
 *   the vtable address 0x105b55d4 into the object header at offset 8, then calls heap_free
 *   on the object if param_2 & 1 is true. The heap_free callee is the standard operator
 *   delete used by Cfront deleting destructors.
 * @end */

void media_drive_mgr_delete(MediaDriveMgr *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_1->vtable = (uint32_t)&DAT_105b55d4/*ROM*/), (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}


/* @k10d media_drive_mgr_dispatch_cmd1 @ 0x10498460
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Selects a flag value (1 or 2) based on param_2 and passes it to a helper function.
 * summary:
 *   The function sets a local variable to 1, or 2 if param_2 is zero. It then calls
 *   media_drive_mgr_send_cmd with param_1, param_3, and this selected flag. The specific
 *   role of the flag and the helper is unknown.
 * @end */

void media_drive_mgr_dispatch_cmd1(MediaDriveMgr *param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = 1;
  if (param_2 == 0) {
    uVar1 = 2;
  }
  media_drive_mgr_send_cmd(param_1,param_3,uVar1);
  return;
}


/* @k10d media_drive_mgr_dispatch_cmd2 @ 0x10498474
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Selects a constant (5 or 6) based on whether param_2 is zero and passes it to a helper
 *   function.
 * summary:
 *   The function checks if the second argument is zero. If it is, it uses the value 6;
 *   otherwise, it uses 5. It then calls media_drive_mgr_send_cmd with the first argument,
 *   the third argument, and the selected constant. The specific role of the helper and the
 *   meaning of the constants are not determinable from the provided context.
 * @end */

void media_drive_mgr_dispatch_cmd2(MediaDriveMgr *param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = 5;
  if (param_2 == 0) {
    uVar1 = 6;
  }
  media_drive_mgr_send_cmd(param_1,param_3,uVar1);
  return;
}


/* @k10d media_drive_mgr_dispatch_cmd34 @ 0x10498488
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Selects a constant (3 or 4) based on param_2 and passes it to a helper function.
 * summary:
 *   The function checks if param_2 is zero. If it is, it sets a local variable to 4;
 *   otherwise, it sets it to 3. It then calls media_drive_mgr_send_cmd with param_1,
 *   param_3, and the selected constant as arguments. The specific role of the helper and
 *   the meaning of the constants are not determinable from this code alone.
 * @end */

void media_drive_mgr_dispatch_cmd34(MediaDriveMgr *param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = 3;
  if (param_2 == 0) {
    uVar1 = 4;
  }
  media_drive_mgr_send_cmd(param_1,param_3,uVar1);
  return;
}


/* @k10d media_drive_mgr_check_slots_ready @ 0x1049849c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Checks if one or more flags in an array are non-zero and a status function returns 1.
 * summary:
 *   The function takes a pointer to an array of integers and an index or mode. For indices
 *   0 or 1, it checks if the corresponding array element is non-zero and calls
 *   media_drive_client_wait_dispatch, returning 1 if both conditions are met. For index 2, it
 *   iterates through the first two elements (8 bytes total), requiring each non-zero
 *   element to be accompanied by a return value of 1 from media_drive_client_wait_dispatch. It
 *   returns 1 if all checks pass, otherwise 0. The role of media_drive_client_wait_dispatch is
 *   unknown, preventing a more specific camera-subsystem naming.
 * @end */

uint32_t media_drive_mgr_check_slots_ready(MediaDriveMgr *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  if ((param_2 == 0) || (param_2 == 1)) {
    if ((param_1->slots[param_2] != 0) && (iVar2 = media_drive_client_wait_dispatch(param_1->slots[param_2]), iVar2 == 1)) {
      uVar3 = 1;
    }
  }
  else if (param_2 == 2) {
    iVar2 = 0;
    do {
      if (param_1->slots[iVar2 >> 2] != 0) {
        iVar1 = media_drive_client_wait_dispatch(param_1->slots[iVar2 >> 2]);
        if (iVar1 != 1) {
          return 0;
        }
        uVar3 = 1;
      }
      iVar2 = iVar2 + 4;
    } while (iVar2 < 8);
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}


/* @k10d media_drive_mgr_check_all_ready @ 0x104984ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Checks up to four 32-bit slots in an array for non-zero values and calls a helper to
 *   test readiness.
 * summary:
 *   The function branches on param_2. If param_2 is 0 or 1, it checks the slot at param_1 +
 *   param_2*4; if non-zero, it calls media_drive_client_wait_dispatch and returns 1 if that call
 *   returns 0. If param_2 is 2, it loops through two slots (offsets 0 and 4) in param_1,
 *   returning 1 immediately if a non-zero slot is found and media_drive_client_wait_dispatch
 *   returns 0. Otherwise it returns 0. The role of media_drive_client_wait_dispatch is unknown,
 *   but it appears to be a status or readiness check.
 * @end */

uint32_t media_drive_mgr_check_all_ready(MediaDriveMgr *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  if ((param_2 == 0) || (param_2 == 1)) {
    if ((param_1->slots[param_2] != 0) && (iVar2 = media_drive_client_wait_dispatch(param_1->slots[param_2]), iVar2 == 0)) {
      uVar3 = 1;
    }
  }
  else if (param_2 == 2) {
    iVar2 = 0;
    do {
      if ((param_1->slots[iVar2 >> 2] != 0) && (iVar1 = media_drive_client_wait_dispatch(param_1->slots[iVar2 >> 2]), iVar1 == 0)) {
        return 1;
      }
      iVar2 = iVar2 + 4;
    } while (iVar2 < 8);
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}


/* @k10d media_drive_mgr_acquire_drive @ 0x1049853c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Checks if a resource slot is active and attempts to acquire it via a helper function.
 * summary:
 *   The function takes a pointer to an array of integers (param_1) and an index (param_2).
 *   If the index is 0 or 1, it checks if the corresponding slot is non-zero and calls
 *   media_drive_client_dispatch_event. If the index is 2, it iterates through the first two
 *   slots (0 and 4), checking if they are non-zero and calling
 *   media_drive_client_dispatch_event for each. It returns 1 if the helper function succeeds
 *   (returns non-zero) for the active slots, or 0 otherwise. The specific nature of the
 *   resource and the helper function is unknown.
 * @end */

uint32_t media_drive_mgr_acquire_drive(MediaDriveMgr *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  if ((param_2 == 0) || (param_2 == 1)) {
    if ((param_1->slots[param_2] != 0) && (iVar2 = media_drive_client_dispatch_event(param_1->slots[param_2]), iVar2 != 0)) {
      uVar3 = 1;
    }
  }
  else if (param_2 == 2) {
    iVar2 = 0;
    do {
      if (param_1->slots[iVar2 >> 2] != 0) {
        iVar1 = media_drive_client_dispatch_event(param_1->slots[iVar2 >> 2]);
        if (iVar1 == 0) {
          return 0;
        }
        uVar3 = 1;
      }
      iVar2 = iVar2 + 4;
    } while (iVar2 < 8);
  }
  else {
    uVar3 = 0;
  }
  return uVar3;
}


/* @k10d media_drive_mgr_query_slot @ 0x1049858e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from an array at an index and calls it with two arguments if non-null.
 * summary:
 *   The function indexes into an array of pointers using param_1 as the base and param_2 as
 *   the index. If the retrieved pointer is non-zero, it calls
 *   media_drive_client_call_locked with that pointer and the remaining two parameters. It
 *   returns the result of the call, or zero if the slot was empty. This is a standard
 *   indirect dispatch or callback invocation pattern.
 * @end */

uint32_t media_drive_mgr_query_slot(MediaDriveMgr *param_1,int param_2,uint32_t param_3,uint32_t param_4)

{
  MediaDriveClient *pSlot;
  uint32_t uVar2;
  
  pSlot = param_1->slots[param_2];
  if (pSlot == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = media_drive_client_call_locked(pSlot,param_3,param_4);
  }
  return uVar2;
}


/* @k10d media_drive_mgr_get_slot_info @ 0x104985aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from an array and either zeros three output pointers or passes the
 *   value to a helper.
 * summary:
 *   The function indexes an array at param_1 + param_2*4. If the fetched value is zero, it
 *   writes zero to the three output pointers param_3, param_4, and param_5 and returns 0.
 *   Otherwise, it calls media_drive_client_query_locked with the fetched value and the three
 *   output pointers, returning the helper's result. The caller is
 *   update_settings_status_flags.
 * @end */

uint32_t media_drive_mgr_get_slot_info(MediaDriveMgr *param_1,int param_2,uint32_t *param_3,uint32_t *param_4,uint32_t *param_5)

{
  MediaDriveClient *pSlot;
  uint32_t uVar2;
  
  pSlot = param_1->slots[param_2];
  if (pSlot == 0) {
    *param_3 = 0;
    *param_4 = 0;
    uVar2 = 0;
    *param_5 = 0;
  }
  else {
    uVar2 = media_drive_client_query_locked(pSlot,param_3,param_4,param_5);
  }
  return uVar2;
}


/* @k10d media_drive_mgr_send_cmd @ 0x104985d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Calls a handler function stored in an array at a given index with a parameter.
 * summary:
 *   The function takes an array of function pointers (param_1), an index (param_2), and a
 *   parameter (param_3). If the index is 0 or 1, it calls the function at that index if it
 *   is non-null. If the index is 2, it calls both the functions at index 0 and 1 if they
 *   are non-null. The callee media_drive_client_send_cmd is the handler being
 *   invoked.
 * @end */

void media_drive_mgr_send_cmd(MediaDriveMgr *param_1,int param_2,uint32_t param_3)

{
  if ((param_2 == 0) || (param_2 == 1)) {
    if (param_1->slots[param_2] != 0) {
      media_drive_client_send_cmd((MediaDriveClient *)param_1->slots[param_2],param_3);
    }
  }
  else if (param_2 == 2) {
    if (param_1->slots[0] != 0) {
      media_drive_client_send_cmd((MediaDriveClient *)param_1->slots[0],param_3);
    }
    if (param_1->slots[1] != 0) {
      media_drive_client_send_cmd((MediaDriveClient *)param_1->slots[1],param_3);
    }
  }
  return;
}

