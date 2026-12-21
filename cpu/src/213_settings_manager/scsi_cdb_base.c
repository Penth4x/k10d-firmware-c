#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_buf_util.h"
#include "scsi_cdb_base.h"

/* @k10d cls_105b7810_new @ 0x104aef62
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105b7810; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7810 (vtable 0x105b7810, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105b7810; returns param_1
 * @end */
cls_105b7810 * scsi_cdb_base_new(cls_105b7810 *param_1)

{
  byte bVar1;
  uint32_t *puVar2;
  
  if ((param_1 != (cls_105b7810 *)0x0) || (param_1 = (cls_105b7810 *)heap_alloc((void *)0x1c), param_1 != (cls_105b7810 *)0x0)) {
    param_1->field_0x18 = 0x105b7810/*ROM*/;
    param_1->field_0x0 = 0;
    puVar2 = (uint32_t *)heap_alloc_2(0x20);
    param_1->field_0x4 = (uintptr_t)(puVar2);
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    bVar1 = 0;
    param_1->field_0x14 = 0;
    puVar2 = (uint32_t *)((uintptr_t)(param_1->field_0x4));
    do {
      *puVar2 = 0;
      bVar1 = bVar1 + 1;
      puVar2 = puVar2 + 1;
    } while (bVar1 < 8);
  }
  return param_1;
}

/* @k10d cls_105b7810_delete @ 0x104aefc4
 * name: verified (structural evidence: stores vtable 0x105b7810 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7810 (vtable 0x105b7810): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7810 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_cdb_base_delete(cls_105b7810 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7810 *)0x0) {
    param_1->field_0x18 = 0x105b7810/*ROM*/;
    scsi_cdb_base_reset((int)param_1);
    heap_free_2((void *)param_1->field_0x4);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d clear_struct_fields_104af000 @ 0x104af000
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_cdb_base_reset(int param_1)

{
  *(uint32_t *)(param_1 + 4) = 0;
  *(uint32_t *)(param_1 + 8) = 0;
  *(uint32_t *)(param_1 + 0x10) = 0;
  *(uint8_t *)(param_1 + 0x14) = 0;
  return 1;
}

/* @k10d init_object_with_buffer_and_callback_104af018 @ 0x104af018
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
int scsi_cdb_base_dispatch(int param_1,uint8_t *param_2,int param_3,uint32_t param_4,uint32_t param_5,
                 uint32_t param_6)

{
  int ret = 0;
  *(uint32_t *)(param_1 + 8) = 0;
  *(uint32_t *)(param_1 + 0x10) = 0;
  *(uint8_t *)(param_1 + 0x14) = 0;
  if ((param_2 != (uint8_t *)0x0) && (param_3 != 0)) {
    usb_buf_copy_bytes((uint8_t *)(*(uint32_t *)(param_1 + 4)),(uint8_t *)(param_2),(uint)(param_3),(uint)(0));
    *(int *)(param_1 + 8) = param_3;
    ret = (int)(((vtbl_entry*)(*(int *)(param_1 + 0x18)))[2].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[2].adj + param_1,param_4,param_5,param_6);
  }
  return ret;
}

/* @k10d increment_field_and_invoke_virtual @ 0x104af072
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_cdb_base_on_data_done(int param_1,int param_2)

{
  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + param_2;
  return (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[3].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x18)))[3].adj + param_1,param_2);
}

/* @k10d dispatch_virtual_slot_two_104af096 @ 0x104af096
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards a virtual call to slot 2 of an object by delegating to read_big_endian_bytes
 *   with an adjusted this pointer.
 * summary:
 *   The function takes an object pointer (param_1), reads the vtable pointer at offset 4,
 *   adds param_2 to it, and calls read_big_endian_bytes with that adjusted pointer and
 *   param_3. It returns the result of that call directly. All callers are verified virtual
 *   method slot 2 implementations of various classes, indicating this is a common base-
 *   class or shared implementation for that virtual slot. The specific behavior depends
 *   entirely on read_big_endian_bytes, whose role is not provided.
 * @end */
uint32_t scsi_cdb_base_read_be(int param_1,int param_2,uint32_t param_3)

{
  uint32_t uVar1;
  
  uVar1 = usb_buf_read_be(*(int *)(param_1 + 4) + param_2,param_3);
  return uVar1;
}

/* @k10d invoke_virtual_slot_1 @ 0x104af0ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_cdb_base_recv_data(int *param_1,uint32_t param_2,int param_3,uint32_t param_4)

{
  uint32_t uVar1;
  int iVar2;
  
  param_1[3] = param_3;
  iVar2 = *(int *)*param_1;
  uVar1 = (((vtbl_entry*)(iVar2))[1].fn)(*param_1 + (int)*(short *)(iVar2 + 8),param_2,param_3,param_4);
  return uVar1;
}

/* @k10d invoke_virtual_slot_two_104af0c8 @ 0x104af0c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_cdb_base_send_data(int *param_1,void *param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  param_1[3] = param_3;
  iVar2 = *(int *)*param_1;
  uVar1 = (((vtbl_entry*)(iVar2))[2].fn)(*param_1 + (int)((vtbl_entry*)(iVar2))[2].adj,param_2,param_3);
  return uVar1;
}

/* @k10d invoke_virtual_slot_3_104af0e6 @ 0x104af0e6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears a field and invokes virtual slot 3 of the object pointed to by param_1.
 * summary:
 *   The function writes 0 to param_1[3]. It then performs a Cfront-style virtual call: it
 *   loads the vtable pointer from *param_1, reads the function pointer at offset 0x1c (slot
 *   3), and calls it with the this-pointer adjusted by the short at vtable offset 0x18. No
 *   other side effects are visible.
 * @end */
void scsi_cdb_base_send_status_ok(int *param_1)

{
  int iVar1;
  
  param_1[3] = 0;
  iVar1 = *(int *)*param_1;
  (((vtbl_entry*)(iVar1))[3].fn)(*param_1 + (int)((vtbl_entry*)(iVar1))[3].adj);
  return;
}

/* @k10d invoke_virtual_slot_4_104af106 @ 0x104af106
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_cdb_base_send_status_fail(int *param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  param_1[3] = 0;
  iVar2 = *(int *)*param_1;
  uVar1 = (((vtbl_entry*)(iVar2))[4].fn)(*param_1 + (int)((vtbl_entry*)(iVar2))[4].adj);
  return uVar1;
}
