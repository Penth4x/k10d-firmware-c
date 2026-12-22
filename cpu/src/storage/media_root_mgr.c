/* ---------------------------------------------------------------------------
 * media_root_mgr.c — MediaRootMgr (vtable 0x105ab7d8, 0x14 bytes, singleton 0x10482f6e: top-level storage/DCF/USB/EXIF subsystem coordinator), 7 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "exif_subsystem_facade.h"
#include "camera_settings_mgr.h"
#include "dcf_settings_proxy.h"
#include "storage_subsystem.h"
#include "dcf_subsystem.h"
#include "media_root_mgr.h"

/* @k10d media_root_mgr_get_instance @ 0x10482f6e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t media_root_mgr_get_instance(void)
{
  /* Singleton guard: if the camera object has not yet been created,
   * set the flag, construct it in place, and link it into the registry list. */
  if (_DAT_8004886c == 0) {
    _DAT_8004886c = 1;
    media_root_mgr_new((MediaRootMgr *)0x80048858);
    prepend_to_singly_linked_list((void *)0x80010054);
  }
  return 0x80048858;
}

/* @k10d media_root_mgr_init @ 0x10482fa0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 2 on four distinct objects and copies specific fields into the
 *   destination struct.
 * summary:
 *   The function retrieves four object pointers via helper functions and invokes their
 *   second virtual method (slot 2). The first call passes a value read from a structure
 *   returned by camera_settings_mgr_get_instance, while the others pass zero. It
 *   then copies fields at offsets 0x4, 0x8, 0xc, and 0x10 from these objects into the
 *   destination parameter at offsets 0x4, 0x8, 0xc, and 0x10 respectively. The return value
 *   is the result of the fourth virtual call.
 * @end */
uint32_t media_root_mgr_init(MediaRootMgr *self)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar1 = camera_settings_mgr_get_instance();
  uStack_c = *(uint32_t *)(iVar1 + 0x1c);
  piVar2 = (int *)dcf_settings_proxy_get_instance();
  (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,&uStack_c);
  piVar2 = (int *)storage_subsystem_get_instance();
  (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  piVar2 = (int *)exif_subsystem_facade_get_instance();
  (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  piVar2 = (int *)dcf_subsystem_get_instance();
  uVar3 = (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  iVar1 = storage_subsystem_get_instance();
  self->fs_locked = *(void **)(iVar1 + 0xc);
  iVar1 = (int)(uintptr_t)exif_subsystem_facade_get_instance();
  self->exif_mgr = *(void **)(iVar1 + 4);
  iVar1 = dcf_subsystem_get_instance();
  self->dcf_req_router = *(void **)(iVar1 + 4);
  iVar1 = dcf_subsystem_get_instance();
  self->dcf_media_mgr = *(void **)(iVar1 + 8);
  return uVar3;
}

/* @k10d media_root_mgr_start @ 0x10483070
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Retrieves three object pointers and invokes virtual slot 3 on each with argument 0.
 * summary:
 *   The function calls three unnamed getters (storage_subsystem_get_instance,
 *   get_or_create_sram_object_104a79b2, dcf_subsystem_get_instance) to obtain
 *   object pointers. For each pointer, it performs a virtual call to slot 3 (offset 0x1c in
 *   the vtable) with the object as 'this' and 0 as the first argument. The specific
 *   subsystem is not identifiable from the provided callees or code structure.
 * @end */
void media_root_mgr_start(void)

{
  int *piVar1;
  
  piVar1 = (int *)storage_subsystem_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)exif_subsystem_facade_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  piVar1 = (int *)dcf_subsystem_get_instance();
  (((vtbl_entry*)(*piVar1))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[3].adj,0);
  return;
}

/* @k10d media_root_mgr_stop @ 0x104830ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void media_root_mgr_stop(void)

{
  int *piVar1;
  
  piVar1 = (int *)dcf_subsystem_get_instance();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  piVar1 = (int *)exif_subsystem_facade_get_instance();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  piVar1 = (int *)storage_subsystem_get_instance();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  piVar1 = (int *)dcf_settings_proxy_get_instance();
  (((vtbl_entry*)(*piVar1))[4].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[4].adj);
  return;
}

/* @k10d media_root_mgr_diag_all @ 0x10483136
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * @end */
void media_root_mgr_diag_all(void)

{
  int *piVar1;
  
  piVar1 = (int *)storage_subsystem_get_instance();
  (((vtbl_entry*)(*piVar1))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[5].adj);
  piVar1 = (int *)exif_subsystem_facade_get_instance();
  (((vtbl_entry*)(*piVar1))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[5].adj);
  piVar1 = (int *)dcf_subsystem_get_instance();
  (((vtbl_entry*)(*piVar1))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[5].adj);
  return;
}

/* @k10d media_root_mgr_new @ 0x1048318a
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105ab7d8; returns param_1)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab7d8 (vtable 0x105ab7d8, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105ab7d8; returns param_1
 * @end */
MediaRootMgr *media_root_mgr_new(MediaRootMgr *self)

{
  if ((self != (MediaRootMgr *)0x0) ||
     (self = (MediaRootMgr *)heap_alloc((void *)sizeof(MediaRootMgr)), self != (MediaRootMgr *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)&DAT_105ab7d8/*ROM*/;
    self->dcf_req_router = (void *)0x0;
    self->exif_mgr = (void *)0x0;
    self->fs_locked = (void *)0x0;
    self->dcf_media_mgr = (void *)0x0;
  }
  return self;
}

/* @k10d media_root_mgr_delete @ 0x104831d0
 * name: verified (structural evidence: stores vtable 0x105ab7d8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab7d8 (vtable 0x105ab7d8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab7d8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void media_root_mgr_delete(MediaRootMgr *self, uint flags)

{
  if (self != (MediaRootMgr *)0x0) {
    self->vtable = (uint32_t)&DAT_105ab7d8/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)&self->vtable), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
