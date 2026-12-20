/* ---------------------------------------------------------------------------
 * dcf_subsystem.c — DcfSubsystem (vtable 0x105aadb0, 0x0c bytes, singleton 0x80048804: DCF/media subsystem manager), 7 functions (Unit 169)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_ext_registry.h"
#include "dcf_subsystem.h"

/* @k10d dcf_subsystem_get_instance @ 0x1047d890
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 169_settings_manager (unit names are model-proposed)
 * @end */
uint32_t dcf_subsystem_get_instance(void)

{
  if (iRam80048810 == 0) {
    iRam80048810 = 1;
    dcf_subsystem_new((cls_105aadb0 *)0x80048804/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000ffec/*SDRAM*/);
  }
  return 0x80048804/*SDRAM*/;
}

/* @k10d dcf_subsystem_init @ 0x1047d8c2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes object members by invoking virtual slot 2 on five singleton objects and
 *   setting up internal pointers.
 * summary:
 *   The function retrieves five objects via accessor functions
 *   (dcf_ext_registry_get_instance, get_or_create_sram_object_10478100,
 *   get_or_create_singleton_object_1047a73e, get_or_create_singleton_object_1047c910,
 *   get_or_create_singleton_object_1047d00a) and calls their virtual method at offset 0x14
 *   (slot 2) with argument 0. It then allocates a new object of class cls_105aac00, stores
 *   it at offset 4 of the this pointer, and copies data from the singletons returned by
 *   get_or_create_singleton_object_1047c910 and get_or_create_singleton_object_1047d00a
 *   into the new object's fields. The specific subsystem is not identifiable from the
 *   provided callees.
 * @end */
void dcf_subsystem_init(cls_105aadb0 *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)dcf_ext_registry_get_instance();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  piVar1 = (int *)get_or_create_sram_object_10478100();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  piVar1 = (int *)get_or_create_singleton_object_1047a73e();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  piVar1 = (int *)get_or_create_singleton_object_1047c910();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  piVar1 = (int *)get_or_create_singleton_object_1047d00a();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  iVar2 = get_or_create_singleton_object_1047d00a();
  param_1->field_0x8 = (uintptr_t)(*(void **)(iVar2 + 4));
  piVar1 = (int *)cls_105aac00_new((cls_105aac00 *)0x0);
  param_1->field_0x4 = (uintptr_t)((void *)piVar1);
  iVar2 = get_or_create_singleton_object_1047c910();
  piVar1[2] = *(int *)(iVar2 + 4);
  iVar2 = get_or_create_singleton_object_1047d00a();
  if (*(int *)(iVar2 + 4) == 0) {
    iVar2 = 0;
  }
  else {
    iVar2 = *(int *)(iVar2 + 4) + 4;
  }
  piVar1[3] = iVar2;
  (((vtbl_entry*)(*piVar1))[2].fn)((void *)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1),0);
  return;
}

/* @k10d dcf_subsystem_start @ 0x1047d9ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 169_settings_manager (unit names are model-proposed)
 * @end */
void dcf_subsystem_start(cls_105aadb0 *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)dcf_ext_registry_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0);
  dcf_ext_registry_register(piVar1,0,(char *)0x105aade0/*ROM*/);
  dcf_ext_registry_register(piVar1,2,(char *)0x105aade4/*ROM*/);
  dcf_ext_registry_register(piVar1,3,(char *)0x105aade8/*ROM*/);
  dcf_ext_registry_register(piVar1,4,(char *)0x105aadec/*ROM*/);
  dcf_ext_registry_register(piVar1,5,(char *)0x105aadf0/*ROM*/);
  piVar1 = (int *)get_or_create_sram_object_10478100();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)get_or_create_singleton_object_1047a73e();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)get_or_create_singleton_object_1047c910();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)get_or_create_singleton_object_1047d00a();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  iVar2 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar2))[3].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar2))[3].adj),0);
  return;
}

/* @k10d dcf_subsystem_stop @ 0x1047daae
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 4 on multiple objects and clears a pointer field in the input
 *   struct.
 * summary:
 *   The function retrieves pointers from five helper functions and the input parameter,
 *   invoking virtual method slot 4 (offset 0x24) on each. It also conditionally invokes
 *   virtual slot 1 (offset 0xc) on the object pointed to by param_1+4 before nulling that
 *   field. The specific subsystem is not identifiable from the provided callees or code
 *   structure.
 * @end */
void dcf_subsystem_stop(cls_105aadb0 *param_1)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)dcf_ext_registry_get_instance();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  iVar2 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  param_1->field_0x4 = (uintptr_t)((void *)0x0);
  piVar1 = (int *)get_or_create_singleton_object_1047d00a();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  piVar1 = (int *)get_or_create_singleton_object_1047c910();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  piVar1 = (int *)get_or_create_singleton_object_1047a73e();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  piVar1 = (int *)get_or_create_sram_object_10478100();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  piVar1 = (int *)dcf_ext_registry_get_instance();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  return;
}

/* @k10d dcf_subsystem_reset_all @ 0x1047db7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 169_settings_manager (unit names are model-proposed)
 * @end */
void dcf_subsystem_reset_all(void)

{
  int *piVar1;
  
  piVar1 = (int *)get_or_create_sram_object_10478100();
  (((vtbl_entry*)(*piVar1))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[5].adj);
  piVar1 = (int *)get_or_create_singleton_object_1047a73e();
  (((vtbl_entry*)(*piVar1))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[5].adj);
  piVar1 = (int *)get_or_create_singleton_object_1047c910();
  (((vtbl_entry*)(*piVar1))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[5].adj);
  piVar1 = (int *)get_or_create_singleton_object_1047d00a();
  (((vtbl_entry*)(*piVar1))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[5].adj);
  return;
}

/* @k10d dcf_subsystem_new @ 0x1047dbea
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105aadb0; returns param_1)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aadb0 (vtable 0x105aadb0, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105aadb0; returns param_1
 * @end */
cls_1059e380 * dcf_subsystem_new(cls_105aadb0 *param_1)

{
  if ((param_1 != (cls_105aadb0 *)0x0) ||
     (param_1 = (cls_105aadb0 *)heap_alloc((void *)0xc), (cls_1059e380 *)param_1 != (cls_1059e380 *)0x0)) {
    cls_1059e380_new((cls_1059e380 *)param_1);
    ((cls_1059e380 *)param_1)->field_0x0 = (uintptr_t)((void *)0x105aadb0/*ROM*/);
    ((cls_1059e380 *)param_1)->field1_0x4 = (uintptr_t)((void *)0x0);
    ((cls_1059e380 *)param_1)->field2_0x8 = (uintptr_t)((void *)0x0);
  }
  return (cls_1059e380 *)param_1;
}

/* @k10d dcf_subsystem_delete @ 0x1047dc28
 * name: verified (structural evidence: stores vtable 0x105aadb0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aadb0 (vtable 0x105aadb0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aadb0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void dcf_subsystem_delete(cls_105aadb0 *param_1,uint param_2)

{
  if (param_1 != (cls_105aadb0 *)0x0) {
    *(void **)&param_1->field_0x0 = (void *)0x105aadb0/*ROM*/;
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
