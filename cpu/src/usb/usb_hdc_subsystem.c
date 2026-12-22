#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "usb_hdc_mgr.h"
#include "usb_hdc_subsystem.h"

/* @k10d get_or_init_singleton_104ace60 @ 0x104ace60
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

UsbHdcSubsystem * usb_hdc_subsystem_get_instance(void)

{
  if (_DAT_800491bc/*SDRAM*/ == 0) {
    _DAT_800491bc/*SDRAM*/ = 1;
    usb_hdc_subsystem_new((UsbHdcSubsystem *)0x800491b4/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010650/*SDRAM*/);
  }
  return (UsbHdcSubsystem *)0x800491b4/*SDRAM*/;
}

/* @k10d store_and_init_pointer @ 0x104ace92
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores a pointer returned by a helper into the object at offset 4 and calls an
 *   initializer on it.
 * summary:
 *   The function calls get_or_init_ram_buffer_104aba0c to obtain a byte pointer, stores it
 *   in the first field of the object pointed to by param_1 (at offset 4), and then calls
 *   initialize_exposure_metering_state on that pointer. It returns 1. The specific roles of
 *   the callees are unknown, so the operation is described mechanically as storing and
 *   initializing a pointer member.
 * @end */
uint32_t usb_hdc_subsystem_init(UsbHdcSubsystem *self)

{
  UsbHdcMgr *mgr;
  
  mgr = usb_hdc_mgr_get_instance();
  self->mgr = mgr;
  usb_hdc_mgr_init(mgr);
  return 1;
}

/* @k10d invoke_virtual_slot_one_104aceb4 @ 0x104aceb4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls the virtual method at slot 1 of the object stored at offset 4 of the given
 *   pointer.
 * summary:
 *   This function is virtual slot 3 of cls_105b7418. It dereferences param_1+4 to obtain a
 *   pointer to another object and calls iterate_virtual_object_arrays on it. It then
 *   returns the constant 1. The specific role of iterate_virtual_object_arrays is unknown,
 *   so the higher-level camera subsystem role cannot be determined.
 * @end */
uint32_t usb_hdc_subsystem_start(UsbHdcSubsystem *self)

{
  usb_hdc_mgr_enable_all(self->mgr);
  return 1;
}

/* @k10d release_slot4_resource @ 0x104acec8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Releases the resource held in the object's second field by calling a helper and nulling
 *   the pointer.
 * summary:
 *   This is virtual slot 4 of cls_105b7418. It passes the 4-byte value at offset 4 of the
 *   object to release_object_slot_references, then sets that field to 0. The pattern is
 *   consistent with releasing or invalidating a handle/pointer stored in the object. The
 *   specific resource type is unknown because release_object_slot_references is not named.
 * @end */
void usb_hdc_subsystem_stop(UsbHdcSubsystem *self)

{
  usb_hdc_mgr_teardown(self->mgr);
  self->mgr = (UsbHdcMgr *)0x0;
  return;
}

/* @k10d cls_105b7418_new @ 0x104acee6
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b7418; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7418 (vtable 0x105b7418, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b7418; returns param_1
 * @end */
UsbHdcSubsystem * usb_hdc_subsystem_new(UsbHdcSubsystem *self)

{
  if ((self != (UsbHdcSubsystem *)0x0) ||
     (self = (UsbHdcSubsystem *)heap_alloc((void *)8), self != (UsbHdcSubsystem *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)&DAT_105b7418/*ROM*/;
    self->mgr = (UsbHdcMgr *)0x0;
  }
  return self;
}

/* @k10d cls_105b7418_delete @ 0x104acf20
 * name: verified (structural evidence: stores vtable 0x105b7418 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7418 (vtable 0x105b7418): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7418 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_hdc_subsystem_delete(UsbHdcSubsystem *self,uint param_2)

{
  if (self != (UsbHdcSubsystem *)0x0) {
    self->vtable = (uint32_t)&DAT_105b7418/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)self), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
