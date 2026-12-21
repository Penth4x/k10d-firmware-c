/* ---------------------------------------------------------------------------
 * dcf_file_info_base.c — DcfFileInfoBase (vtable 0x105aae34 @+0x11c, 0x120 bytes: base of DcfFileInfo and FatDevCtx), 3 functions (Unit 169)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_file_info_base.h"

/* @k10d dcf_file_info_base_new @ 0x1047df4e
 * name: verified (structural evidence: heap_alloc(0x120) when NULL; stores vtable 0x105aae34; returns param_1)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aae34 (vtable 0x105aae34, 0x120 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x120) when NULL; stores vtable 0x105aae34; returns param_1
 * @end */
void dcf_file_info_base_new(DcfFileInfoBase *self)

{
  if ((self != (DcfFileInfoBase *)0x0) ||
     (self = (DcfFileInfoBase *)heap_alloc((void *)sizeof(DcfFileInfoBase)), self != (DcfFileInfoBase *)0x0)) {
    self->vtable = 0x105aae34/*ROM*/;
    self->field_0x0 = 0;
    self->field_0x4 = 0xffffffff;
    self->field_0x8 = 0;
    self->field_0xa = 0;
    self->field_0xc = 0xffffffff;
    self->field_0x10 = 0;
    self->field_0x14 = 0;
    self->field_0x18 = 0;
    self->field_0x19 = 0;
  }
  return;
}

/* @k10d dcf_file_info_base_delete @ 0x1047dfa4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105aae34: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   Sets the vtable pointer at offset 0x11c to 0x105aae34 (the class's own vtable) to mark
 *   the object as destroyed. If param_2 has bit 0 set, calls heap_free to release the
 *   object memory. This is virtual slot 1 of cls_105aae34, consistent with a C++ deleting
 *   destructor pattern.
 * @end */
void dcf_file_info_base_delete(DcfFileInfoBase *self, uint flags)

{
  if ((self != (DcfFileInfoBase *)0x0) &&
     (self->vtable = 0x105aae34/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d dcf_file_info_base_reset @ 0x1047dfc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 169_settings_manager (address-natural: after dcf_file_info_base_delete 0x1047dfa4)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void dcf_file_info_base_reset(DcfFileInfoBase *self)

{
  self->field_0x0 = 0;
  self->field_0x4 = 0xffffffff;
  self->field_0xc = 0xffffffff;
  self->field_0x10 = 0;
  self->field_0x14 = 0;
  self->field_0x18 = 0;
  self->field_0x19 = 0;
  self->field_0x8 = 0;
  self->field_0xa = 0;
  return;
}
