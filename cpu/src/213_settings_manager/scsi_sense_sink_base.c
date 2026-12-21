#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_sense_sink_base.h"

/* @k10d cls_105b7730_new @ 0x104ae1d4
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b7730; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7730 (vtable 0x105b7730, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b7730; returns param_1
 * @end */
void scsi_sense_sink_base_new(ScsiSenseSinkBase *self)
{
  if ((self != (ScsiSenseSinkBase *)0x0) ||
     (self = (ScsiSenseSinkBase *)heap_alloc((void *)sizeof(ScsiSenseSinkBase)), self != (ScsiSenseSinkBase *)0x0)) {
    self->vtable = 0x105b7730/*ROM*/;
  }
  return;
}

/* @k10d cls_105b7730_delete @ 0x104ae1f4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b7730: resets the vtable and frees the object when
 *   the heap flag bit0 is set.
 * summary:
 *   Sets the object's vtable pointer (first word) to 0x105b7730, then calls heap_free on
 *   the object if param_2 bit0 is set. This matches the Cfront deleting-destructor idiom
 *   (store vtable, free if flags&1). It is virtual slot 1 of cls_105b7730 and is invoked by
 *   the deleting destructor of cls_105b76e8, indicating it is a base-class deleting
 *   destructor.
 * @end */
void scsi_sense_sink_base_delete(ScsiSenseSinkBase *self, uint param_2)
{
  if ((self != (ScsiSenseSinkBase *)0x0) && (self->vtable = 0x105b7730/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
