/* ---------------------------------------------------------------------------
 * fat_dev_iface.c — FatDevIface (vtable 0x105aae4c, 0x04 bytes), 2 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fat_dev_iface.h"

/* @k10d fat_dev_iface_new @ 0x1047dffa
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105aae4c; returns param_1)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aae4c (vtable 0x105aae4c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105aae4c; returns param_1
 * @end */
void fat_dev_iface_new(cls_105aae4c *param_1)

{
  if ((param_1 != (cls_105aae4c *)0x0) ||
     (param_1 = (cls_105aae4c *)heap_alloc((void *)4), param_1 != (cls_105aae4c *)0x0)) {
    param_1->field_0x0 = 0x105aae4c/*ROM*/;
  }
  return;
}

/* @k10d fat_dev_iface_delete @ 0x1047e01a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores the class vtable pointer into the object and frees it if the low bit of param_2
 *   is set.
 * summary:
 *   This is virtual slot 1 (the deleting destructor) of class cls_105aae4c. It writes the
 *   vtable address 0x105aae4c into the first word of the object, then calls heap_free on
 *   the object pointer when param_2 & 1 is nonzero. The caller
 *   construct_cls_105aa4c0_object is the constructor/destructor body of a related class,
 *   consistent with C++ front-end deleting-destructor semantics.
 * @end */
void fat_dev_iface_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105aae4c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}
