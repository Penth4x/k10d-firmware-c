#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_block_dev.h"

/* @k10d alloc_and_init_small_struct_104af372 @ 0x104af372
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t * usb_msc_block_dev_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x18), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    *(uint8_t *)(param_1 + 5) = 1;
    *(uint8_t *)((int)param_1 + 0x15) = 0;
    *(uint8_t *)((int)param_1 + 0x16) = 0;
  }
  return param_1;
}

/* @k10d free_heap_if_flag_set_104af3ae @ 0x104af3ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_msc_block_dev_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d store_object_and_call_virtual_slot @ 0x104af3c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_msc_block_dev_attach(int *param_1,int param_2)

{
  int iVar1;
  
  *param_1 = param_2;
  iVar1 = (((vtbl_entry*)(*(int *)(param_2 + 4)))[13].fn)
                    (((vtbl_entry*)(*(int *)(param_2 + 4)))[13].adj + param_2,param_2);
  param_1[2] = iVar1;
  param_1[4] = 3;
  return;
}

/* @k10d check_object_state_flag_104af3f0 @ 0x104af3f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_msc_block_dev_is_ready(int *param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (param_1[4] == 0) {
    uVar1 = 4;
  }
  else {
    iVar2 = *(int *)(*param_1 + 4);
    iVar2 = (((vtbl_entry*)(iVar2))[9].fn)(*param_1 + (int)((vtbl_entry*)(iVar2))[9].adj);
    if ((iVar2 == 0) || (param_1[4] == 1)) {
      uVar1 = 3;
    }
  }
  return uVar1;
}

/* @k10d set_object_state_flags @ 0x104af42e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_msc_block_dev_set_prevent(int *param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(*param_1 + 4);
  iVar2 = (((vtbl_entry*)(iVar2))[9].fn)(*param_1 + (int)((vtbl_entry*)(iVar2))[9].adj,param_2,param_3);
  if (iVar2 == 0) {
    uVar1 = 3;
  }
  else {
    *(char *)((int)param_1 + 0x15) = (char)param_2;
    *(bool *)((int)param_1 + 0x16) = param_3 != 0 || param_2 != 0;
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d check_byte_at_offset_0x16 @ 0x104af46c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if the byte at offset 0x16 of the object is null, initializing fields at 0xc and
 *   0x10 if so, and returns 0 or 2.
 * summary:
 *   The function inspects the byte at offset 0x16 of the structure pointed to by param_1.
 *   If the byte is zero, it sets the 32-bit field at offset 0x10 to 1 and the field at
 *   offset 0xc to 0, then returns 0. If the byte is non-zero, it returns 2. No callees are
 *   invoked.
 * @end */
uint32_t usb_msc_block_dev_eject(int param_1)

{
  uint32_t uVar1;
  
  if (*(char *)(param_1 + 0x16) == '\0') {
    *(uint32_t *)(param_1 + 0x10) = 1;
    *(uint32_t *)(param_1 + 0xc) = 0;
    uVar1 = 0;
  }
  else {
    uVar1 = 2;
  }
  return uVar1;
}

/* @k10d start_async_operation @ 0x104af488
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initiates an asynchronous operation by setting a state flag and calling a helper
 *   function.
 * summary:
 *   The function checks if param_1[4] is non-zero. If so, it sets param_1[4] to 1 and
 *   param_1[3] to 0, then calls invoke_virtual_method_and_store_result. Based on the return
 *   value of invoke_virtual_method_and_store_result and a subsequent virtual call, it
 *   updates param_1[4] to either 2 or 3 and sets a boolean flag at param_1[5]. Returns 0 on
 *   success or 4 if the initial condition was not met.
 * @end */
uint32_t usb_msc_block_dev_load_media(int *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 4;
  if (param_1[4] != 0) {
    param_1[4] = 1;
    param_1[3] = 0;
    iVar1 = usb_msc_block_dev_set_power(param_1,4);
    uVar2 = 0;
    if (iVar1 == 0) {
      iVar1 = *(int *)(*param_1 + 4);
      iVar1 = (((vtbl_entry*)(iVar1))[10].fn)(*param_1 + (int)((vtbl_entry*)(iVar1))[10].adj);
      if (iVar1 == 0) {
        param_1[4] = 3;
        *(uint8_t *)(param_1 + 5) = 0;
      }
      else {
        param_1[4] = 2;
        *(uint8_t *)(param_1 + 5) = 1;
      }
    }
  }
  return uVar2;
}

/* @k10d get_or_init_vtable_slot2 @ 0x104af4fc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
int usb_msc_block_dev_get_sector_count(int *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(*param_1 + 0x14);
  if (iVar1 == 0) {
    usb_msc_block_dev_eject((int)param_1);
  }
  return iVar1;
}

/* @k10d dispatch_virtual_method_with_lock @ 0x104af516
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object after acquiring a lock, returning a specific error
 *   code on failure.
 * summary:
 *   The function first calls dispatch_state_based_on_flag_104af61a with the first three
 *   parameters. If that returns 0, it acquires a lock via
 *   call_subroutine_on_field_16_104ea70a, invokes a virtual method (slot 7) on the object
 *   pointed to by *param_1, and then releases the lock via
 *   invoke_object_method_at_offset_0x10_104ea71c. If the virtual call returns 0, the
 *   function returns 10; otherwise, it returns the result of the initial check.
 * @end */
int usb_msc_block_dev_read_sectors(int *param_1,void *param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = usb_msc_block_dev_check_read(param_1,param_3,param_4);
  if (iVar1 == 0) {
    call_subroutine_on_field_16_104ea70a((void *)param_1[1]);
    iVar2 = *(int *)(*param_1 + 4);
    iVar2 = (((vtbl_entry*)(iVar2))[7].fn)
                      (*param_1 + (int)((vtbl_entry*)(iVar2))[7].adj,param_3,param_4,param_2);
    if (iVar2 == 0) {
      iVar1 = 10;
    }
    invoke_object_method_at_offset_0x10_104ea71c((void *)param_1[1]);
  }
  return iVar1;
}

/* @k10d call_virtual_method_on_object_104af572 @ 0x104af572
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Acquires a lock, invokes a virtual method on an object, and releases the lock.
 * summary:
 *   The function first calls check_status_or_field_condition, likely to acquire a mutex or
 *   lock associated with param_1. If successful, it calls
 *   call_subroutine_on_field_16_104ea70a (likely lock acquire) on param_1[1], then performs
 *   a virtual function call on the object pointed to by *param_1 using the vtable entry at
 *   offset 0x34. The result of the virtual call is checked; if zero, the return value is
 *   set to 0xb. Finally, invoke_object_method_at_offset_0x10_104ea71c (likely lock release)
 *   is called on param_1[1].
 * @end */
int usb_msc_block_dev_write_sectors(int *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  int iVar1;
  int iVar2;
  
  iVar1 = usb_msc_block_dev_check_write((int)param_1,param_2,param_3);
  if (iVar1 == 0) {
    call_subroutine_on_field_16_104ea70a((void *)param_1[1]);
    iVar2 = *(int *)(*param_1 + 4);
    iVar2 = (((vtbl_entry*)(iVar2))[6].fn)
                      (*param_1 + (int)((vtbl_entry*)(iVar2))[6].adj,param_2,param_3,param_4);
    if (iVar2 == 0) {
      iVar1 = 0xb;
    }
    invoke_object_method_at_offset_0x10_104ea71c((void *)param_1[1]);
  }
  return iVar1;
}

/* @k10d dispatch_virtual_slot_8_104af5ca @ 0x104af5ca
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 8 of an object if a status check passes, wrapping the call with
 *   lock/unlock helpers.
 * summary:
 *   Checks a status via dispatch_state_based_on_flag_104af61a. If zero, acquires a lock
 *   (call_subroutine_on_field_16_104ea70a), invokes virtual slot 8 (offset 0x44) on the
 *   object pointed to by param_1[0] with a this-adjustment, and releases the lock
 *   (invoke_object_method_at_offset_0x10_104ea71c). Returns 9 if the virtual call returns
 *   0, otherwise returns the status code.
 * @end */
int usb_msc_block_dev_verify_sectors(int *param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = usb_msc_block_dev_check_read((int *)(uint32_t)param_1,(uint32_t)param_2,(uint32_t)param_3);
  if (iVar1 == 0) {
    call_subroutine_on_field_16_104ea70a((void *)param_1[1]);
    iVar2 = *(int *)(*param_1 + 4);
    iVar2 = (((vtbl_entry*)(iVar2))[8].fn)(*param_1 + (int)((vtbl_entry*)(iVar2))[8].adj,param_2,param_3);
    if (iVar2 == 0) {
      iVar1 = 9;
    }
    invoke_object_method_at_offset_0x10_104ea71c((void *)param_1[1]);
  }
  return iVar1;
}

/* @k10d dispatch_state_based_on_flag_104af61a @ 0x104af61a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a state flag in the object and dispatches to a virtual method or helper based on
 *   the flag value.
 * summary:
 *   The function reads param_1[4] as a state flag. If it is 0, it returns 4. Otherwise, it
 *   performs a virtual call (slot 9) on the object pointed to by *param_1. If the result is
 *   0 or the flag is 1, it sets the flag to 1 and returns 3. If the flag is 4, it calls
 *   check_range_overlap with the original parameters and returns its result; otherwise, it
 *   returns 1.
 * @end */
uint32_t usb_msc_block_dev_check_read(int *param_1,uint param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  if (param_1[4] == 0) {
    uVar1 = 4;
  }
  else {
    iVar2 = *(int *)(*param_1 + 4);
    iVar2 = (((vtbl_entry*)(iVar2))[9].fn)(*param_1 + (int)((vtbl_entry*)(iVar2))[9].adj,param_2,param_3);
    if ((iVar2 == 0) || (param_1[4] == 1)) {
      param_1[4] = 1;
      uVar1 = 3;
    }
    else {
      uVar1 = 1;
      if (param_1[3] == 4) {
        uVar1 = usb_msc_block_dev_check_lba_range(param_1,param_2,param_3);
      }
    }
  }
  return uVar1;
}

/* @k10d check_status_or_field_condition @ 0x104af672
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a status code from a helper, or 5 if the helper returns 0 and a struct field
 *   check fails.
 * summary:
 *   Calls dispatch_state_based_on_flag_104af61a to get a base status. If that status is 0,
 *   it inspects param_1 at offsets 0x10 and 0x14. If the int at 0x10 is not 3 or the byte
 *   at 0x14 is not 0, it overrides the return value to 5. Otherwise, it returns the
 *   original status from the helper.
 * @end */
int usb_msc_block_dev_check_write(int param_1, uint32_t param_2, uint32_t param_3)

{
  int iVar1;
  
  iVar1 = usb_msc_block_dev_check_read((int *)(param_1),param_2,param_3);
  if ((iVar1 == 0) && ((*(int *)(param_1 + 0x10) != 3 || (*(char *)(param_1 + 0x14) != '\0')))) {
    iVar1 = 5;
  }
  return iVar1;
}

/* @k10d check_range_overlap @ 0x104af696
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_msc_block_dev_check_lba_range(void *param_1,uint param_2,int param_3)

{
  uint32_t uVar1;
  uint uVar2;
  
  uVar2 = usb_msc_block_dev_get_sector_count((int *)(uint32_t)param_1);
  uVar1 = 0;
  if ((uVar2 < param_2) || (uVar2 < param_3 + param_2)) {
    uVar1 = 8;
  }
  return uVar1;
}

/* @k10d invoke_virtual_method_and_store_result @ 0x104af6ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_msc_block_dev_set_power(int *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(*param_1 + 4);
  iVar2 = (((vtbl_entry*)(iVar2))[9].fn)(*param_1 + (int)((vtbl_entry*)(iVar2))[9].adj,param_2);
  if (iVar2 == 0) {
    uVar1 = 3;
  }
  else {
    param_1[3] = param_2;
    uVar1 = 0;
  }
  return uVar1;
}
