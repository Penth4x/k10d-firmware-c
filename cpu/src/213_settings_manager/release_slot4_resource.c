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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_hdc_mgr.h"

void release_slot4_resource(cls_105b7418 *param_1)

{
  usb_hdc_mgr_teardown((UsbHdcMgr *)(uintptr_t)(param_1->field_0x4));
  param_1->field_0x4 = 0;
  return;
}
