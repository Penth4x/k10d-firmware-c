#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_write_subsystem.h"
#include "exif_file_mgr.h"
#include "exif_write_task.h"
#include "exif_file_task.h"
#include "exif_service_client.h"

/* @k10d cls_105b6938_new @ 0x104a77be
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b6938; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6938 (vtable 0x105b6938, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b6938; returns param_1
 * @end */
uint32_t * exif_service_client_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x10), param_1 != (uint32_t *)0x0)) {
    cls_1059e4e0_new(param_1);
    *param_1 = 0x105b6938/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
  }
  return param_1;
}

/* @k10d cls_105b6938_delete @ 0x104a7800
 * name: verified (structural evidence: stores vtable 0x105b6938 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6938 (vtable 0x105b6938): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6938 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_service_client_delete(cls_105b6938 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6938 *)0x0) {
    param_1->field_0x0 = (uint)0x105b6938/*ROM*/;
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_one_stub_104a7836 @ 0x104a7836
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_service_client_is_ready(void)

{
  return 1;
}

/* @k10d return_constant_one_104a783a @ 0x104a783a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_service_client_is_valid(void)

{
  return 1;
}

/* @k10d invoke_virtual_slot_4_on_three_objects_104a783e @ 0x104a783e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_service_client_shutdown(cls_105b6938 *param_1)

{
  int *piVar1;
  
  if (param_1->field_0x4 != 0) {
    piVar1 = (int *)exif_file_mgr_get_instance();
    (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  }
  if (param_1->field_0x8 != 0) {
    piVar1 = (int *)exif_write_subsystem_get_instance();
    (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  }
  if (param_1->field_0xc != 0) {
    piVar1 = (int *)get_or_create_singleton_104ceb32();
    (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  }
  return;
}

/* @k10d call_subroutine_with_offset_arg_104a78b0 @ 0x104a78b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper then forwards two parameters to another helper using a value at
 *   offset 8 of the first argument.
 * summary:
 *   The function first calls ensure_subobject_initialized with no arguments, then calls
 *   exif_write_task_post_capture passing the 4-byte value at param_1+8 as its
 *   first argument along with param_2 and param_3. It is virtual slot 5 of cls_105b6938. No
 *   camera-specific behavior is evident from the pseudocode or callee names.
 * @end */
void exif_service_client_post_write_capture(cls_105b6938 *param_1,uint32_t param_2,uint32_t param_3)

{
  exif_service_client_ensure_write_task((uint32_t)param_1);
  exif_write_task_post_capture((ExifWriteTask *)(uintptr_t)param_1->field_0x8, param_2, param_3);
  return;
}

/* @k10d call_two_helpers_with_offset_arg_104a78d2 @ 0x104a78d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, passing a value from the object at offset 8 to the
 *   second.
 * summary:
 *   This is virtual slot 6 of cls_105b6938. It first calls ensure_subobject_initialized
 *   with no arguments, then calls exif_write_task_get_hdr_size with the 4-byte value at
 *   (param_1 + 8) and param_2. The specific roles of the callees are unknown, so the
 *   function acts as a simple dispatcher or wrapper.
 * @end */
void exif_service_client_get_write_hdr_size(cls_105b6938 *param_1,uint32_t param_2)

{
  exif_service_client_ensure_write_task((int)(param_1)/* B-3: stock r4 = param_1 */);
  exif_write_task_get_hdr_size((ExifWriteTask *)(uintptr_t)param_1->field_0x8, (int)param_2);
  return;
}

/* @k10d call_helper_with_object_offset @ 0x104a78f0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper, then calls another helper with the value at param_1+4 and the
 *   remaining arguments.
 * summary:
 *   This is virtual slot 7 of cls_105b6938. It first invokes
 *   ensure_pointer_field_initialized with no arguments, then invokes
 *   exif_file_task_post_read passing the 4-byte value stored at offset 4 of
 *   the object (param_1+4) along with param_2 and param_3. No camera-specific behavior is
 *   evident from the pseudocode or the unnamed callees.
 * @end */
void exif_service_client_post_file_read(cls_105b6938 *param_1,uint32_t param_2,uint32_t param_3)

{
  exif_service_client_ensure_file_task((uint32_t)param_1);
  exif_file_task_post_read((ExifFileTask *)(uintptr_t)param_1->field_0x4,(void *)(uintptr_t)param_2,(void *)(uintptr_t)param_3);
  return;
}

/* @k10d call_helper_with_object_field_104a7912 @ 0x104a7912
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls an unnamed helper, then forwards an object field and two parameters to another
 *   helper.
 * summary:
 *   The function first calls init_object_with_lazy_alloc_104a7984 with no arguments. It
 *   then reads the 4-byte value at offset 0xc of the object pointed to by param_1 and
 *   passes it, along with param_2 and param_3, to allocate_and_init_event_struct_104ce86a.
 *   No camera-specific behavior is evident from the pseudocode or callee names.
 * @end */
void exif_service_client_post_edit_req(cls_105b6938 *param_1,uint32_t param_2,uint32_t param_3)

{
  exif_service_client_ensure_edit_task((uint32_t)param_1);
  allocate_and_init_event_struct_104ce86a(param_1->field_0xc,param_2,param_3);
  return;
}

/* @k10d ensure_subobject_initialized @ 0x104a7934
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_service_client_ensure_write_task(int param_1)

{
  uint32_t uVar1;
  
  if (*(int *)(param_1 + 8) == 0) {
    uVar1 = (uint32_t)(uintptr_t)exif_write_subsystem_ensure_ready(exif_write_subsystem_get_instance());
    *(uint32_t *)(param_1 + 8) = uVar1;
  }
  return;
}

/* @k10d ensure_pointer_field_initialized @ 0x104a795c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_service_client_ensure_file_task(int param_1)

{
  uint32_t uVar1;
  
  if (*(int *)(param_1 + 4) == 0) {
    uVar1 = (uint32_t)(uintptr_t)exif_file_mgr_get_task(exif_file_mgr_get_instance());
    *(uint32_t *)(param_1 + 4) = uVar1;
  }
  return;
}

/* @k10d init_object_with_lazy_alloc_104a7984 @ 0x104a7984
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two setup functions and lazily allocating a pointer at
 *   offset 0xc if null.
 * summary:
 *   Calls ensure_pointer_field_initialized and ensure_subobject_initialized with the object
 *   pointer. Checks if the field at offset 0xc is zero; if so, calls
 *   get_or_create_singleton_104ceb32 and invoke_object_virtual_methods, storing the result
 *   in that field. This pattern suggests a lazy initialization or resource acquisition step
 *   for a specific component of the object.
 * @end */
void exif_service_client_ensure_edit_task(int param_1)

{
  uint32_t uVar1;
  
  exif_service_client_ensure_file_task((uint32_t)param_1);
  exif_service_client_ensure_write_task(param_1);
  if (*(int *)(param_1 + 0xc) == 0) {
    uVar1 = invoke_object_virtual_methods((int *)(uint32_t)get_or_create_singleton_104ceb32());
    *(uint32_t *)(param_1 + 0xc) = uVar1;
  }
  return;
}
