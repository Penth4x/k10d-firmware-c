/* CpucomAeInfo (DAT_105a6abc, 0x14 B, 14 methods) — Companion CPUCOM Packet 'C' (AE INFO, 16-byte payload + 5 APEX getters: TVD/AVD/SVD/XVD/AEB_XVD). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_ae_info.h"

/* @k10d cpucom_ae_info_new @ 0x1045f20c
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a6abc; returns param_1)
 * unit: 131_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6abc (vtable 0x105a6abc, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a6abc; returns param_1
 * @end */
CpucomAeInfo *cpucom_ae_info_new(CpucomAeInfo *self)
{
  if ((self != NULL) ||
      (self = (CpucomAeInfo *)heap_alloc((void *)sizeof(CpucomAeInfo)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6abc/*ROM*/;
    for (i = 0; i < 16; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_ae_info_delete @ 0x1045f268
 * name: verified (structural evidence: stores vtable 0x105a6abc to *this; heap_free(this) under (param_2 & 1))
 * unit: 131_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6abc (vtable 0x105a6abc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6abc to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_ae_info_delete(CpucomAeInfo *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6abc/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_ae_info_get_field @ 0x1045f29e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * @end */
int cpucom_ae_info_get_field(CpucomAeInfo *self, int field_idx)
{
  int row = field_idx * 8;
  int byte_off = *(int *)(DAT_105a5f04/*ROM*/ + row);
  return (int)(uint)(self->data[byte_off] & DAT_105a5f08/*ROM*/[row]) >>
         (DAT_105a5f09/*ROM*/[row] & 0x1fu);
}

/* @k10d cpucom_ae_info_has_field @ 0x1045f2bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * @end */
bool cpucom_ae_info_has_field(CpucomAeInfo *self, int field_idx)
{
  int row = field_idx * 8;
  int byte_off = *(int *)(DAT_105a5f04/*ROM*/ + row);
  return (self->data[byte_off] & DAT_105a5f08/*ROM*/[row]) != 0;
}

/* @k10d cpucom_ae_info_copy_out @ 0x1045f2da
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 132_exposure_value_object (address-natural: after cpucom_ae_info_has_field 0x1045f2bc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_ae_info_copy_out(CpucomAeInfo *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 16;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_ae_info_data_ptr @ 0x1045f2e8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 132_exposure_value_object (address-natural: after cpucom_ae_info_copy_out 0x1045f2da)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_ae_info_data_ptr(CpucomAeInfo *self)
{
  return self->data;
}

/* @k10d cpucom_ae_info_mask_byte @ 0x1045f2ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * @end */
uint8_t cpucom_ae_info_mask_byte(CpucomAeInfo *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_ae_info_test_bits @ 0x1045f2f8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 132_exposure_value_object (address-natural: after cpucom_ae_info_mask_byte 0x1045f2ec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_ae_info_test_bits(CpucomAeInfo *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_ae_info_copy_in @ 0x1045f308
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 132_exposure_value_object (address-natural: after cpucom_ae_info_mask_byte 0x1045f2ec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_ae_info_copy_in(CpucomAeInfo *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 16;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}

/* @k10d cpucom_ae_get_tvd @ 0x1045f316
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_apex_tv_value)
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * purpose:
 *   Retrieves the APEX time value (shutter speed) property from an exposure object via a
 *   virtual call.
 * summary:
 *   The function performs a virtual method call on the object pointed to by param_1. It
 *   reads a virtual table offset from the object's vtable at offset 0x14, applies a this-
 *   adjustment from offset 0x10, and calls the resulting function with an argument of 0.
 *   This matches the pattern for accessing APEX exposure properties, specifically the time
 *   value (Tv) or shutter speed, in a Pentax DSLR firmware context.
 * @end */
uint8_t cpucom_ae_get_tvd(CpucomAeInfo *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint8_t)vt[2].fn((int)self + (int)vt[2].adj, 0);
}

/* @k10d cpucom_ae_get_avd @ 0x1045f334
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_virtual_slot_two)
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 of an object with argument 1 and returns the result.
 * summary:
 *   The function performs a Cfront-style virtual call on the object pointed to by param_1.
 *   It dereferences the vtable pointer at *param_1, adds offset 0x14 to select the function
 *   pointer for slot 2, and applies the this-adjustment stored at offset 0x10. The call
 *   passes the adjusted object pointer and the integer constant 1. No specific camera
 *   subsystem or hardware interaction is evident from the code alone.
 * @end */
uint8_t cpucom_ae_get_avd(CpucomAeInfo *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint8_t)vt[2].fn((int)self + (int)vt[2].adj, 1);
}

/* @k10d cpucom_ae_get_svd @ 0x1045f352
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_sensitivity_value)
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * purpose:
 *   Retrieves the sensitivity (ISO/Sv) value from an AE parameter object via a virtual
 *   call.
 * summary:
 *   The function performs a virtual call to slot 2 of the object pointed to by param_1,
 *   passing the value 2 as an argument. This pattern is consistent with accessing a
 *   specific property (likely index 2) of an AE or exposure state object. Given the camera
 *   context and prior notes, this likely corresponds to the sensitivity or ISO setting
 *   within the APEX exposure modes.
 * @end */
uint8_t cpucom_ae_get_svd(CpucomAeInfo *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint8_t)vt[2].fn((int)self + (int)vt[2].adj, 2);
}

/* @k10d cpucom_ae_get_xvd @ 0x1045f370
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_exposure_value_property)
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * purpose:
 *   Retrieves the exposure value (EV) property from an object via a virtual call.
 * summary:
 *   The function performs a virtual call to slot 2 of the object pointed to by param_1,
 *   passing the value 3 as an argument. This pattern is consistent with accessing a
 *   specific property or field of an object, likely related to exposure value (EV) given
 *   the context of the K10D firmware. The return value is passed back to the caller.
 * @end */
uint8_t cpucom_ae_get_xvd(CpucomAeInfo *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint8_t)vt[2].fn((int)self + (int)vt[2].adj, 3);
}

/* @k10d cpucom_ae_get_aeb_xvd @ 0x1045f38e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed call_virtual_slot_2_with_arg_8)
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 of the object pointed to by param_1, passing the integer 8 as
 *   the sole argument.
 * summary:
 *   The function performs a Cfront-style virtual method call on the object at *param_1. It
 *   reads the vtable pointer, selects slot 2 (offset 0x14), applies the this-adjustment
 *   from offset 0x10, and calls the method with argument 8. The return value is passed
 *   through unchanged. No specific camera subsystem or property role can be determined from
 *   the pseudocode alone.
 * @end */
uint8_t cpucom_ae_get_aeb_xvd(CpucomAeInfo *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint8_t)vt[2].fn((int)self + (int)vt[2].adj, 8);
}
