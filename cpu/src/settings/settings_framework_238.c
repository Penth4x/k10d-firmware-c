#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "event_settings_mgr_242.h"
#include "settings_handle_mgr.h"
#include "settings_framework_238.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_msg_task.h"
#include "dcf_reply_buf.h"
#include "rtos_task.h"
#include "exif_photo_info.h"
#include "exif_file_task.h"
#include "exif_write_task.h"
#include "exif_write_subsystem.h"
#include "exif_file_mgr.h"
#include "imaging_ctx_ops.h"

/* @k10d cls_105b9664_new @ 0x104ce670
 * name: verified (structural evidence: heap_alloc(0x2c) when NULL; stores vtable 0x105b9664; returns param_1)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9664 (vtable 0x105b9664, 0x2c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x2c) when NULL; stores vtable 0x105b9664; returns param_1
 * @end */

void cls_105b9664_new(cls_105b9664 *param_1,uint32_t param_2)

{
  if ((param_1 != (cls_105b9664 *)0x0) ||
     (param_1 = (cls_105b9664 *)heap_alloc((void *)0x2c), param_1 != (cls_105b9664 *)0x0)) {
    param_1->field_0x28 = 0x105b9664/*ROM*/;
    param_1->field_0x0 = param_2;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    param_1->field_0x24 = 0;
    param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
  }
  return;
}

/* @k10d cls_105b9674_new @ 0x104ce6c4
 * name: verified (structural evidence: heap_alloc(0x68) when NULL; stores vtable 0x105b9674; returns param_1)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9674 (vtable 0x105b9674, 0x68 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x68) when NULL; stores vtable 0x105b9674; returns param_1
 * @end */

uint32_t * cls_105b9674_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x68), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 2)));
    *param_1 = 0x105b9674/*ROM*/;
    param_1[1] = 0x105b96ac/*ROM*/;
    param_1[6] = 0x105b96c4/*ROM*/;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 9))));
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    dcf_reply_buf_new((DcfReplyBuf *)(param_1 + 0xe));
    param_1[0x13] = 0;
    param_1[0x19] = 0;
    param_1[0x14] = 0;
    param_1[0x15] = 0;
    param_1[0x16] = 0;
    param_1[0x17] = 0;
    param_1[0x18] = 0;
  }
  return param_1;
}

/* @k10d cls_105b9674_delete @ 0x104ce768
 * name: verified (structural evidence: stores vtable 0x105b9674 to *this; heap_free(this) under (param_2 & 1))
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9674 (vtable 0x105b9674): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9674 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9674_delete(cls_105b9674 *param_1,uint param_2)

{
  if (param_1 != (cls_105b9674 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b9674/*ROM*/);
    param_1->field_0x4 = 0x105b96ac/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[4] = (uint32_t)((void *)0x105b96c4/*ROM*/);
    dcf_reply_buf_delete((DcfReplyBuf *)&param_1->field_0x38,2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x24), 2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_and_check_subobject @ 0x104ce7ea
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object at offset 8 and returns whether a check on offset 0x24 is
 *   positive.
 * summary:
 *   Calls rtos_task_alloc_and_create to initialize a 0x14-byte region at param_1+8 with
 *   parameters 0x1000 and 4. Then calls wait_flg_obj on param_1+0x24 with argument 0 and
 *   returns true if the result is greater than 0. The function acts as a virtual method
 *   (slot 2) of cls_105b9674, likely performing setup and a validity check on an object
 *   member.
 * @end */

bool init_and_check_subobject(cls_105b9674 *param_1)

{
  int iVar1;
  
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0x14,0x1000,4);
  iVar1 = rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x24), 0);
  return 0 < iVar1;
}

/* @k10d return_1_stub_104ce820 @ 0x104ce820
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 238_settings_framework (address-natural: after init_and_check_subobject 0x104ce7ea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ce820(void)

{
  return 1;
}

/* @k10d empty_stub_104ce824 @ 0x104ce824
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 238_settings_framework (address-natural: after init_and_check_subobject 0x104ce7ea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104ce824(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d map_code_to_bitmask_and_call @ 0x104ce826
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 238_settings_framework (unit names are model-proposed)
 * @end */

uint32_t map_code_to_bitmask_and_call(cls_105b9674 *param_1,int param_2,int *param_3)

{
  uint32_t uVar1;
  
  if (param_2 == 0x41000) {
    uVar1 = 1;
  }
  else if (param_2 == 0x41001) {
    uVar1 = 2;
  }
  else if (param_2 == 0x41002) {
    uVar1 = 4;
  }
  else {
    if (param_2 != 0x42001) {
      return 0;
    }
    uVar1 = 8;
  }
  uVar1 = set_flag_if_param2_zero_or_one((int)param_1,param_3,uVar1);
  return uVar1;
}

/* @k10d allocate_and_init_event_struct_104ce86a @ 0x104ce86a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Allocates a small struct, initializes its fields from parameters, and registers it with
 *   an object.
 * summary:
 *   Calls alloc_dynamic_array_header(0,1) to obtain a pointer to a newly allocated or
 *   pooled structure. Writes param_2 to offset 8, sets offset 4 to 0, and stores the
 *   address of param_3 at offset 0xc (derefencing the pointer at that offset). Finally,
 *   calls rtos_msg_task_send with param_1 + 8, likely registering the new structure or
 *   updating a list within the object pointed to by param_1. The caller is a virtual
 *   method, suggesting this is part of an object-oriented event or message handling system.
 * @end */

void allocate_and_init_event_struct_104ce86a(int param_1,uint32_t param_2,uint32_t param_3)

{
  int * iVar1;
  
  iVar1 = (int *)alloc_dynamic_array_header(0,1);
  *(uint32_t *)((int)iVar1 + 8) = param_2;
  *(uint32_t *)((int)iVar1 + 4) = 0;
  **(uint32_t **)((int)iVar1 + 0xc) = param_3;
  rtos_msg_task_send((RtosMsgTask *)(param_1 + 8), (void *)iVar1, 0x2);
  return;
}

/* @k10d release_object_reference @ 0x104ce8a6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Stores a pointer in a struct field, conditionally calls a helper, invokes a virtual
 *   method, and clears the field.
 * summary:
 *   The function writes param_2 to offset 0x64 of the object in param_1. If the value at
 *   param_2+4 is zero, it sets a local variable to 0x43000 and calls
 *   dispatch_virtual_method_on_allocated_object. It then dereferences a pointer chain from
 *   param_2+8 to perform a virtual call (slot 2) with arguments derived from the vtable and
 *   the object. Finally, it calls free_object_if_flag_set_1052107a with the pointer at
 *   param_1+0x64 and the integer 3, then nulls out param_1+0x64. The pattern suggests a
 *   resource release or reference count decrement operation.
 * @end */

void release_object_reference(cls_105b9674 *param_1,int param_2)

{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  
  param_1->field_0x64 = (uint32_t)((void *)param_2);
  uVar2 = 0;
  if (*(int *)(param_2 + 4) == 0) {
    uVar2 = 0x43000;
    dispatch_virtual_method_on_allocated_object((int)(param_1));
  }
  piVar1 = *(int **)((int)param_1->field_0x64 + 8);
  iVar3 = *piVar1;
  (((vtbl_entry*)(iVar3))[2].fn)
            ((int)piVar1 + (int)((vtbl_entry*)(iVar3))[2].adj,uVar2,&param_1->field_0x38);
  free_object_if_flag_set_1052107a((void *)(param_1->field_0x64),(uint)(3));
  param_1->field_0x64 = (uint32_t)((void *)0x0);
  return;
}

/* @k10d dispatch_virtual_method_on_allocated_object @ 0x104ce8fc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Allocates an object via a factory, invokes a virtual method on it, and sets a status
 *   flag based on the result.
 * summary:
 *   The function first copies a pointer from a nested structure into the object at offset
 *   0x34. It checks a condition via build_and_pass_three_word_struct; if true, it obtains a
 *   context from get_or_create_singleton_object_104cfcea, allocates an object using a
 *   function pointer at 0x104cfe98, and calls virtual slot 5 (offset 0x2c) on the new
 *   object. Depending on the return value, it calls dispatch_event_with_payload_104cea58
 *   and always calls call_two_helpers_on_object_104cea32. Finally, it sets a flag at offset
 *   0x38 to 1 or 0 and potentially sets a byte in a related structure to 1.
 * @end */

void dispatch_virtual_method_on_allocated_object(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  *(uint32_t *)(param_1 + 0x34) = **(uint32_t **)(*(int *)(param_1 + 100) + 0xc);
  iVar4 = 0;
  iVar1 = build_and_pass_three_word_struct((uint32_t)param_1);
  if (iVar1 != 0) {
    uVar2 = get_or_create_singleton_object_104cfcea();
    piVar3 = (int *)FUN_104cfe98((int)(uVar2), (int)(**(uint32_t **)(param_1 + 0x34)));
    iVar1 = (((vtbl_entry*)(*piVar3))[5].fn)
                      ((int)piVar3 + (int)((vtbl_entry*)(*piVar3))[5].adj,*(uint32_t *)(param_1 + 0x34)
                       ,*(uint32_t *)(param_1 + 0x4c));
    if (iVar1 != 0) {
      iVar4 = dispatch_event_with_payload_104cea58(param_1);
    }
    call_two_helpers_on_object_104cea32(param_1);
  }
  if (iVar4 == 0) {
    *(uint8_t *)(*(int *)(*(int *)(param_1 + 0x34) + 8) + 0x18) = 1;
    *(uint32_t *)(param_1 + 0x38) = 1;
  }
  else {
    *(uint32_t *)(param_1 + 0x38) = 0;
  }
  return;
}

/* @k10d query_flag_with_timeout @ 0x104ce980
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Queries a flag at offset 0x24 in a structure, using a helper that sets a high-bit
 *   timeout indicator.
 * summary:
 *   The function calls eventflag_wai_flg with the address of a field at offset 0x24 in
 *   param_1, a modified version of param_2 (with bit 31 set), a pointer to a local
 *   variable, and a global constant. It then calls eventflag_clr_flg with the same field
 *   address and the local variable. Finally, it returns true if bit 31 of the local
 *   variable is clear, suggesting the operation completed without timing out or failing.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool query_flag_with_timeout(int param_1,uint param_2)

{
  uint uStack_c;
  
  uStack_c = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x24)), param_2 | 0x80000000/*SDRAM*/, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x24)), uStack_c);
  return (uStack_c & 0x80000000/*SDRAM*/) == 0;
}

/* @k10d build_and_pass_three_word_struct @ 0x104ce9ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Copies three words from a sub-object into a temporary struct and passes it to a helper.
 * summary:
 *   The function allocates a temporary object via exif_image_rec_new, then copies three
 *   32-bit values from the object pointed to by *(param_1 + 0x34) (at offsets 4, 0xc, and
 *   0x10) into the temporary struct. It calls exif_file_task_post_open with
 *   four arguments: a pointer from *(param_1 + 0x2c), a pointer to param_1+4, the temporary
 *   struct, and a pointer to param_1+0x4c. Finally, it calls query_flag_with_timeout with
 *   param_1 and the constant 2, cleans up the temporary object with exif_image_rec_delete,
 *   and returns the result of query_flag_with_timeout.
 * @end */

uint32_t build_and_pass_three_word_struct(int param_1)

{
  uint32_t uVar1;
  cls_105b572c cStack_1c0;
  
  exif_image_rec_new((ExifImageRecord *)(uintptr_t)(&cStack_1c0));
  cStack_1c0.field_0x0 = *(uint32_t *)(*(int *)(param_1 + 0x34) + 4);
  cStack_1c0.field_0xc = *(uint32_t *)(*(int *)(param_1 + 0x34) + 0xc);
  cStack_1c0.field_0x10 = *(uint32_t *)(*(int *)(param_1 + 0x34) + 0x10);
  exif_file_task_post_open((ExifFileTask *)(uintptr_t)*(int *)(param_1 + 0x2c),(void *)(uintptr_t)(param_1 + 4),&cStack_1c0,(void *)(uintptr_t)(param_1 + 0x4c));
  uVar1 = query_flag_with_timeout(param_1,2);
  exif_image_rec_delete((ExifImageRecord *)(uintptr_t)(&cStack_1c0),2);
  return uVar1;
}

/* @k10d call_two_helpers_on_object_104cea32 @ 0x104cea32
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions using fields from the object pointed to by param_1.
 * summary:
 *   The function reads three fields from the object at param_1 (offsets 0x2c, 4, and 0x4c)
 *   and passes them to exif_file_task_post_close. It then calls
 *   query_flag_with_timeout with the object pointer and the constant 4. No other operations
 *   or side effects are visible in the pseudocode.
 * @end */

void call_two_helpers_on_object_104cea32(int param_1)

{
  exif_file_task_post_close((ExifFileTask *)(uintptr_t)*(uint32_t *)(param_1 + 0x2c),(void *)(uintptr_t)(param_1 + 4),(void *)(uintptr_t)*(uint32_t *)(param_1 + 0x4c));
  query_flag_with_timeout(param_1,4);
  return;
}

/* @k10d dispatch_event_with_payload_104cea58 @ 0x104cea58
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Checks a status flag and, if set, builds a payload from object fields and calls a
 *   dispatch routine.
 * summary:
 *   The function reads a pointer at offset 0x34 of the input object and calls an unknown
 *   function at 0x104ce65e to check a condition. If the condition is true, it initializes a
 *   local structure (via alloc_and_init_seven_word_struct), populates it with several
 *   fields from the object (offsets 0x04, 0x14, 0x18, 0x1c, 0x20) and the object's offset
 *   0x4c, then calls exif_write_task_post_reencode with the object's offset 0x30 and the local
 *   structure. It finally calls query_flag_with_timeout and cleans up the local structure
 *   via free_if_heap_flag_set_104df672. The specific camera subsystem is not identifiable
 *   from the available callees.
 * @end */

uint32_t dispatch_event_with_payload_104cea58(int param_1)

{
  struct {
    uint32_t uStack_24;
    int iStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_24;
  int iVar1;
  uint32_t uVar2;
  iVar1 = imaging_ctx_extract_low_byte((int)(*(uint32_t *)(param_1 + 0x34)));
  uVar2 = 1;
  if (iVar1 != 0) {
    alloc_and_init_seven_word_struct(&_cfg_24.uStack_24);
    _cfg_24.iStack_20 = *(int *)(*(int *)(param_1 + 0x34) + 8);
    if (_cfg_24.iStack_20 == 0) {
      _cfg_24.iStack_20 = *(int *)(*(int *)(param_1 + 0x34) + 4);
    }
    _cfg_24.uStack_24 = *(uint32_t *)(_cfg_24.iStack_20 + 4);
    _cfg_24.uStack_18 = *(uint32_t *)(*(int *)(param_1 + 0x34) + 0x14);
    _cfg_24.uStack_14 = *(uint32_t *)(*(int *)(param_1 + 0x34) + 0x18);
    _cfg_24.uStack_10 = *(uint32_t *)(*(int *)(param_1 + 0x34) + 0x1c);
    _cfg_24.uStack_c = *(uint32_t *)(*(int *)(param_1 + 0x34) + 0x20);
    _cfg_24.uStack_1c = *(uint32_t *)(param_1 + 0x4c);
    exif_write_task_post_reencode((ExifWriteTask *)(uintptr_t)(*(int *)(param_1 + 0x30)),param_1 + 4,&_cfg_24.uStack_24);
    uVar2 = query_flag_with_timeout(param_1,8);
    free_if_heap_flag_set_104df672(&_cfg_24.uStack_24,2);
  }
  return uVar2;
}

/* @k10d set_flag_if_param2_zero_or_one @ 0x104ceafe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 238_settings_framework (unit names are model-proposed)
 * @end */

uint32_t set_flag_if_param2_zero_or_one(int param_1, int *param_2, uint32_t param_x2)

{
  if (*param_2 == 0) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x24)), param_x2);
  }
  else if (*param_2 == 1) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x24)), 0x80000000);
  }
  return 0;
}

/* @k10d get_or_create_singleton_104ceb32 @ 0x104ceb32
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 238_settings_framework (unit names are model-proposed)
 * @end */

uint32_t get_or_create_singleton_104ceb32(void)

{
  if (iRam80059ca0 == 0) {
    iRam80059ca0 = 1;
    cls_105b96e4_new((cls_105b96e4 *)0x80059c98/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800107dc/*SDRAM*/);
  }
  return 0x80059c98/*SDRAM*/;
}

/* @k10d init_object_with_two_helpers_104ceb64 @ 0x104ceb64
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 238_settings_framework (unit names are model-proposed)
 * @end */

void init_object_with_two_helpers_104ceb64(cls_105b96e4 *param_1)

{
  int *piVar1;
  void *puVar2;
  uint32_t uVar3;
  int iVar4;
  
  piVar1 = (int *)get_or_create_singleton_object_104cfcea();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  puVar2 = (void *)cls_105b9674_new(0);
  param_1->field_0x4 = (uintptr_t)(puVar2);
  uVar3 = (uint32_t)(uintptr_t)exif_file_mgr_get_task(exif_file_mgr_get_instance());
  *(uint32_t *)((char*)puVar2 + 0x2c) = uVar3;
  puVar2 = (void *)((uintptr_t)(param_1->field_0x4));
  uVar3 = (uint32_t)(uintptr_t)exif_write_subsystem_ensure_ready(exif_write_subsystem_get_instance());
  *(uint32_t *)((char*)puVar2 + 0x30) = uVar3;
  iVar4 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar4))[2].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar4))[2].adj),0);
  return;
}

/* @k10d invoke_virtual_slot_two_on_two_objects_104cebdc @ 0x104cebdc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 238_settings_framework (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_two_on_two_objects_104cebdc(cls_105b96e4 *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)get_or_create_singleton_object_104cfcea();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  iVar2 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar2))[3].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar2))[3].adj),0);
  return;
}

/* @k10d invoke_virtual_slot_3_on_two_objects @ 0x104cec18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 238_settings_framework (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_3_on_two_objects(cls_105b96e4 *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)get_or_create_singleton_object_104cfcea();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  iVar2 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  return;
}

/* @k10d call_virtual_slot_4_and_helper @ 0x104cec6a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 4 on an object from get_or_create_singleton_object_104cfcea, then
 *   calls rtos_task_start with a derived pointer.
 * summary:
 *   The function retrieves an object pointer via get_or_create_singleton_object_104cfcea
 *   and performs a virtual call to slot 4 (offset 0x2c) using the Cfront idiom. It then
 *   calls rtos_task_start with an argument derived from param_1 (specifically
 *   *(param_1 + 4) + 8). The specific roles of the callees and the virtual method are not
 *   determinable from the provided information.
 * @end */

void call_virtual_slot_4_and_helper(cls_105b96e4 *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)get_or_create_singleton_object_104cfcea();
  (((vtbl_entry*)(*piVar1))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[5].adj);
  rtos_task_start((RtosTask *)((param_1->field_0x4 + 8)));
  return;
}

/* @k10d invoke_object_virtual_methods @ 0x104cec9e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Conditionally invokes three virtual methods on an object based on a flag in its second
 *   field.
 * summary:
 *   Checks if param_1[1] is zero. If so, it calls virtual slot 2 (offset 0x14), then slot 3
 *   (offset 0x1c) if the first returns 0, and finally slot 5 (offset 0x2c). It returns the
 *   value of param_1[1]. No specific camera subsystem behavior is evident from the
 *   pseudocode alone.
 * @end */

int invoke_object_virtual_methods(int *param_1)

{
  int iVar1;
  
  if (param_1[1] == 0) {
    iVar1 = (((vtbl_entry*)(*param_1))[2].fn)((int)((vtbl_entry*)(*param_1))[2].adj + (int)param_1,0);
    if ((iVar1 == 0) ||
       (iVar1 = (((vtbl_entry*)(*param_1))[3].fn)((int)((vtbl_entry*)(*param_1))[3].adj + (int)param_1,0),
       iVar1 == 0)) {
      return 0;
    }
    (((vtbl_entry*)(*param_1))[5].fn)((int)((vtbl_entry*)(*param_1))[5].adj + (int)param_1);
  }
  return param_1[1];
}

/* @k10d cls_105b96e4_new @ 0x104cecfc
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b96e4; returns param_1)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b96e4 (vtable 0x105b96e4, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b96e4; returns param_1
 * @end */

cls_1059e380 * cls_105b96e4_new(cls_105b96e4 *param_1)

{
  if ((param_1 != (cls_105b96e4 *)0x0) ||
     (param_1 = (cls_105b96e4 *)heap_alloc((void *)8), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)param_1));
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105b96e4/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d cls_105b96e4_delete @ 0x104ced36
 * name: verified (structural evidence: stores vtable 0x105b96e4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b96e4 (vtable 0x105b96e4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b96e4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b96e4_delete(cls_105b96e4 *param_1,uint param_2)

{
  if (param_1 != (cls_105b96e4 *)0x0) {
    *(void **)(&param_1->field_0x0) = (void *)0x105b96e4/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)&param_1->field_0x0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
