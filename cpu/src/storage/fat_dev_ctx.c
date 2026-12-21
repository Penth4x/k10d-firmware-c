/* ---------------------------------------------------------------------------
 * fat_dev_ctx.c — FatDevCtx (vtable 0x105aae7c, 0x120 bytes, derives cls_105aae34), 2 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_file_info_base.h"
#include "fat_dev_ctx.h"

/* @k10d fat_dev_ctx_new @ 0x1047e03a
 * name: verified (structural evidence: heap_alloc(0x120) when NULL; stores vtable 0x105aae7c; returns param_1)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aae7c (vtable 0x105aae7c, 0x120 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x120) when NULL; stores vtable 0x105aae7c; returns param_1
 * @end */
FatDevCtx *fat_dev_ctx_new(FatDevCtx *self)

{
  if ((self != NULL) ||
     (self = (FatDevCtx *)heap_alloc((void *)sizeof(FatDevCtx)), self != NULL)) {
    dcf_file_info_base_new((DcfFileInfoBase *)self);
    self->vtable = 0x105aae7c/*ROM*/;
  }
  return self;
}

/* @k10d fat_dev_ctx_delete @ 0x1047e074
 * name: verified (structural evidence: stores vtable 0x105aae7c to *this; heap_free(this) under (param_2 & 1))
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aae7c (vtable 0x105aae7c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aae7c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void fat_dev_ctx_delete(FatDevCtx *self, uint flags)

{
  if (self != NULL) {
    self->vtable = 0x105aae7c/*ROM*/;
    dcf_file_info_base_delete((DcfFileInfoBase *)self,0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
