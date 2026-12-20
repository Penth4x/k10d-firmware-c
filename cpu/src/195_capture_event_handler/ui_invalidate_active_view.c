/* @k10d ui_invalidate_active_view @ 0x1049273c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 195_capture_event_handler (unit names are model-proposed)
 * purpose:
 *   Checks a nested object pointer and invokes two virtual methods on it if a condition is
 *   met.
 * summary:
 *   Reads a pointer from offset 0x10 of the input parameter. If non-null, it performs a
 *   virtual call on the object at offset 0xc of that nested pointer. If the result is non-
 *   zero, it performs a second virtual call on the nested pointer and calls
 *   osd_surface_mgr_dispatch with the value at offset 0x14 of the input parameter and
 *   0. Returns 1 unconditionally.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "osd_surface_mgr.h"

uint32_t ui_invalidate_active_view(void *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)((int)param_1 + 0x10);
  if ((iVar1 != 0) &&
     (iVar1 = (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[9].fn)
                        (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[9].adj + iVar1), iVar1 != 0)) {
    iVar1 = *(int *)(*(int *)((int)param_1 + 0x10) + 0xc);
    (((vtbl_entry*)(iVar1))[10].fn)(*(int *)((int)param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[10].adj);
    osd_surface_mgr_dispatch((OsdSurfaceMgr *)(void *)(*(uint32_t *)((int)param_1 + 0x14)),0);
  }
  return 1;
}
