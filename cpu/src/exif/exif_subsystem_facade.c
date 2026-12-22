#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "ae_param_mgr.h"
#include "exif_gui_font_ops.h"
#include "object_base.h"
#include "exif_mn_tag_factory.h"
#include "exif_ifd_tag_factory.h"
#include "exif_service_client.h"
#include "exif_subsystem_facade.h"

/* @k10d get_or_create_sram_object_104a79b2 @ 0x104a79b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
ExifSubsystemFacade * exif_subsystem_facade_get_instance(void)

{
  if (iRam80049068 == 0) {
    iRam80049068 = 1;
    exif_subsystem_facade_new((ExifSubsystemFacade *)0x80049060/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800105c4/*SDRAM*/);
  }
  return (ExifSubsystemFacade *)0x80049060/*SDRAM*/;
}

/* @k10d init_object_with_new_child_104a79e4 @ 0x104a79e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_subsystem_facade_init(ExifSubsystemFacade *self)

{
  int *piVar1;
  
  exif_subsystem_facade_init_factories();
  piVar1 = (int *)exif_service_client_new((ExifServiceClient *)0x0);
  self->client = (ExifServiceClient *)piVar1;
  (((vtbl_entry*)(*piVar1))[2].fn)((void *)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[2].adj),0);
  return;
}

/* @k10d invoke_virtual_slot_3_on_member_104a7a12 @ 0x104a7a12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_subsystem_facade_start(ExifSubsystemFacade *self)

{
  int iVar1;
  
  iVar1 = *(int *)self->client;
  (((vtbl_entry*)(iVar1))[3].fn)
            ((void *)((int)(uintptr_t)self->client + (int)((vtbl_entry*)(iVar1))[3].adj));
  return;
}

/* @k10d invoke_two_virtual_methods_104a7a2c @ 0x104a7a2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_subsystem_facade_stop(ExifSubsystemFacade *self)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = *(int *)self->client;
  (((vtbl_entry*)(iVar2))[4].fn)
            ((void *)((int)(uintptr_t)self->client + (int)((vtbl_entry*)(iVar2))[4].adj));
  piVar1 = (int *)self->client;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
  }
  return;
}

/* @k10d empty_virtual_slot5_104a7a66 @ 0x104a7a66
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   An empty virtual method (slot 5) that performs no operation and returns immediately.
 * summary:
 *   The function body consists solely of a return statement, indicating it is a no-op
 *   virtual method. It is slot 5 of class cls_105b6980, which derives from cls_1059e380. No
 *   side effects, memory accesses, or calls are present.
 * @end */
uint32_t exif_subsystem_facade_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d initialize_object_hierarchy @ 0x104a7a68
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Resets a set of objects via virtual slot 2 and configures their relationships via
 *   virtual slot 5.
 * summary:
 *   The function retrieves pointers to eight distinct objects using helper functions
 *   (get_or_create_singleton_object_10516ff2, get_or_init_sram_object_104a7cf2, etc.). It
 *   first invokes virtual slot 2 (offset 0x14) on each object with an argument of 0, likely
 *   performing initialization or reset. It then invokes virtual slot 5 (offset 0x44) on
 *   several of these objects, passing specific integer constants (0x8769, 0x8825, 0x14a,
 *   0xa005) and pointers to other objects as arguments, suggesting the establishment of
 *   links or configuration of parameters between them. The return value is propagated from
 *   the last slot 2 call.
 * @end */
uint32_t exif_subsystem_facade_init_factories(void)

{
  short sVar1;
  int *piVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  int iVar5;
  
  piVar2 = (int *)exif_pef_factory_get_instance();
  (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  piVar2 = (int *)exif_ifd_tag_factory_get_instance();
  (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  piVar2 = (int *)exif_dng_tag_factory_get_instance();
  (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  piVar2 = (int *)exif_mn_tag_factory_get_instance();
  (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  piVar2 = (int *)(uint32_t)(uintptr_t)exif_root_factory_get_instance();
  (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  piVar2 = (int *)(uint32_t)(uintptr_t)exif_interop_factory_get_instance();
  (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  piVar2 = (int *)(void *)exif_dng_factory_get_instance();
  (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  piVar2 = (int *)(uint32_t)(uintptr_t)exif_std_factory_get_instance();
  uVar3 = (((vtbl_entry*)(*piVar2))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[2].adj,0);
  piVar2 = (int *)exif_pef_factory_get_instance();
  iVar5 = *piVar2;
  sVar1 = *(short *)(iVar5 + 0x40);
  uVar4 = (uint32_t)(uintptr_t)exif_ifd_tag_factory_get_instance();
  (((vtbl_entry*)(iVar5))[8].fn)((int)piVar2 + (int)sVar1,0x8769,uVar4);
  piVar2 = (int *)exif_pef_factory_get_instance();
  (((vtbl_entry*)(*piVar2))[8].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[8].adj,0x8825,0);
  piVar2 = (int *)exif_pef_factory_get_instance();
  iVar5 = *piVar2;
  sVar1 = *(short *)(iVar5 + 0x40);
  uVar4 = (uint32_t)(uintptr_t)exif_pef_factory_get_instance();
  (((vtbl_entry*)(iVar5))[8].fn)((int)piVar2 + (int)sVar1,0x14a,uVar4);
  piVar2 = (int *)exif_ifd_tag_factory_get_instance();
  iVar5 = *piVar2;
  sVar1 = *(short *)(iVar5 + 0x40);
  uVar4 = (uint32_t)(uintptr_t)exif_ifd_tag_factory_get_instance();
  (((vtbl_entry*)(iVar5))[8].fn)((int)piVar2 + (int)sVar1,0xa005,uVar4);
  piVar2 = (int *)(uint32_t)(uintptr_t)exif_root_factory_get_instance();
  iVar5 = *piVar2;
  sVar1 = *(short *)(iVar5 + 0x40);
  uVar4 = (uint32_t)(uintptr_t)exif_interop_factory_get_instance();
  (((vtbl_entry*)(iVar5))[8].fn)((int)piVar2 + (int)sVar1,0x8769,uVar4);
  piVar2 = (int *)(uint32_t)(uintptr_t)exif_root_factory_get_instance();
  (((vtbl_entry*)(*piVar2))[8].fn)((int)piVar2 + (int)((vtbl_entry*)(*piVar2))[8].adj,0x8825,0);
  piVar2 = (int *)(uint32_t)(uintptr_t)exif_root_factory_get_instance();
  iVar5 = *piVar2;
  sVar1 = *(short *)(iVar5 + 0x40);
  uVar4 = (uint32_t)(uintptr_t)exif_root_factory_get_instance();
  (((vtbl_entry*)(iVar5))[8].fn)((int)piVar2 + (int)sVar1,0x14a,uVar4);
  piVar2 = (int *)(uint32_t)(uintptr_t)exif_interop_factory_get_instance();
  iVar5 = *piVar2;
  sVar1 = *(short *)(iVar5 + 0x40);
  uVar4 = (uint32_t)(uintptr_t)exif_interop_factory_get_instance();
  (((vtbl_entry*)(iVar5))[8].fn)((int)piVar2 + (int)sVar1,0xa005,uVar4);
  return uVar3;
}

/* @k10d cls_105b6980_new @ 0x104a7c82
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b6980; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6980 (vtable 0x105b6980, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b6980; returns param_1
 * @end */
ExifSubsystemFacade * exif_subsystem_facade_new(ExifSubsystemFacade *self)

{
  if ((self != (ExifSubsystemFacade *)0x0) ||
     (self = (ExifSubsystemFacade *)heap_alloc((void *)8), self != (ExifSubsystemFacade *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = 0x105b6980/*ROM*/;
    self->client = (ExifServiceClient *)0x0;
  }
  return self;
}

/* @k10d cls_105b6980_delete @ 0x104a7cbc
 * name: verified (structural evidence: stores vtable 0x105b6980 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6980 (vtable 0x105b6980): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6980 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_subsystem_facade_delete(ExifSubsystemFacade *self,uint param_2)

{
  if (self != (ExifSubsystemFacade *)0x0) {
    self->vtable = 0x105b6980/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)self), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
