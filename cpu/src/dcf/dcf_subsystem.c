/* ---------------------------------------------------------------------------
 * dcf_subsystem.c — DcfSubsystem (vtable 0x105aadb0, 0x0c bytes, singleton 0x80048804: DCF/media subsystem manager), 7 functions (Unit 169)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "dcf_host_handler_mgr.h"
#include "dcf_media_mgr.h"
#include "dcf_req_router.h"
#include "dcf_ext_registry.h"
#include "dcf_subsystem.h"
#include "settings_core_ops_e.h"
#include "settings_core_ops_f.h"

/* @k10d dcf_subsystem_get_instance @ 0x1047d890
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 169_settings_manager (unit names are model-proposed)
 * @end */
uint32_t dcf_subsystem_get_instance(void)

{
  if (iRam80048810 == 0) {
    iRam80048810 = 1;
    dcf_subsystem_new((DcfSubsystem *)0x80048804/*SDRAM*/);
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
 *   get_or_create_singleton_object_1047a73e, dcf_media_mgr_get_instance,
 *   dcf_host_handler_mgr_get_instance) and calls their virtual method at offset 0x14
 *   (slot 2) with argument 0. It then allocates a new object of class cls_105aac00, stores
 *   it at offset 4 of the this pointer, and copies data from the singletons returned by
 *   dcf_media_mgr_get_instance and dcf_host_handler_mgr_get_instance
 *   into the new object's fields. The specific subsystem is not identifiable from the
 *   provided callees.
 * @end */
void dcf_subsystem_init(DcfSubsystem *self)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)dcf_ext_registry_get_instance();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  piVar1 = (int *)get_or_create_sram_object_10478100();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  piVar1 = (int *)get_or_create_singleton_object_1047a73e();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  piVar1 = (int *)dcf_media_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  piVar1 = (int *)dcf_host_handler_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj,0);
  iVar2 = dcf_host_handler_mgr_get_instance();
  self->media_mgr = *(void **)(iVar2 + 4);
  piVar1 = (int *)dcf_req_router_new((DcfReqRouter *)0x0);
  self->req_handler = (void *)piVar1;
  iVar2 = dcf_media_mgr_get_instance();
  piVar1[2] = *(int *)(iVar2 + 4);
  iVar2 = dcf_host_handler_mgr_get_instance();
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
void dcf_subsystem_start(DcfSubsystem *self)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)dcf_ext_registry_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0);
  dcf_ext_registry_register((DcfExtRegistry *)piVar1,0,(char *)0x105aade0/*ROM*/);
  dcf_ext_registry_register((DcfExtRegistry *)piVar1,2,(char *)0x105aade4/*ROM*/);
  dcf_ext_registry_register((DcfExtRegistry *)piVar1,3,(char *)0x105aade8/*ROM*/);
  dcf_ext_registry_register((DcfExtRegistry *)piVar1,4,(char *)0x105aadec/*ROM*/);
  dcf_ext_registry_register((DcfExtRegistry *)piVar1,5,(char *)0x105aadf0/*ROM*/);
  piVar1 = (int *)get_or_create_sram_object_10478100();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)get_or_create_singleton_object_1047a73e();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)dcf_media_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)dcf_host_handler_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  iVar2 = *(int *)self->req_handler;
  (((vtbl_entry*)(iVar2))[3].fn)
            ((void *)((int)self->req_handler + (int)((vtbl_entry*)(iVar2))[3].adj),0);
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
void dcf_subsystem_stop(DcfSubsystem *self)

{
  int *piVar1;
  int iVar2;
  
  piVar1 = (int *)dcf_ext_registry_get_instance();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  iVar2 = *(int *)self->req_handler;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)self->req_handler + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)self->req_handler;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  self->req_handler = (void *)0x0;
  piVar1 = (int *)dcf_host_handler_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  piVar1 = (int *)dcf_media_mgr_get_instance();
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
  piVar1 = (int *)dcf_media_mgr_get_instance();
  (((vtbl_entry*)(*piVar1))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[5].adj);
  piVar1 = (int *)dcf_host_handler_mgr_get_instance();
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
DcfSubsystem *dcf_subsystem_new(DcfSubsystem *self)

{
  if ((self != (DcfSubsystem *)0x0) ||
     (self = (DcfSubsystem *)heap_alloc((void *)sizeof(DcfSubsystem)), self != (DcfSubsystem *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = 0x105aadb0/*ROM*/;
    self->req_handler = (void *)0x0;
    self->media_mgr = (void *)0x0;
  }
  return self;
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
void dcf_subsystem_delete(DcfSubsystem *self, uint flags)

{
  if (self != (DcfSubsystem *)0x0) {
    self->vtable = 0x105aadb0/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
