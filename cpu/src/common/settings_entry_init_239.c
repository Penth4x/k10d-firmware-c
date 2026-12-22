#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_entry_init_239.h"

/* @k10d cls_105b9714_delete @ 0x104ced94
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 239_settings_entry_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b9714: resets the vtable and frees the object when
 *   the flag bit is set.
 * summary:
 *   Takes a this pointer (param_1) and a flags word (param_2). If the object is non-NULL,
 *   it overwrites the vtable pointer at offset 4 with the class vtable address 0x105b9714,
 *   then calls heap_free on the object when bit 0 of param_2 is set. This matches the
 *   standard Cfront deleting-destructor idiom (store vtable, free if flags&1). It is
 *   virtual slot 1 of cls_105b9714 and is invoked by the deleting destructor of
 *   cls_105b9724.
 * @end */

void cls_105b9714_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(void **)(param_1 + 4) = &DAT_105b9714/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105b9714_new @ 0x104ced6c
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b9714; returns param_1)
 * unit: 239_settings_entry_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9714 (vtable 0x105b9714, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b9714; returns param_1
 * @end */

void cls_105b9714_new(cls_105b9714 *param_1)

{
  if ((param_1 != (cls_105b9714 *)0x0) ||
     (param_1 = (cls_105b9714 *)heap_alloc((void *)8), param_1 != (cls_105b9714 *)0x0)) {
    param_1->field_0x4 = (uint32_t)&DAT_105b9714/*ROM*/;
    param_1->field_0x0 = 0xffffffff;
  }
  return;
}

/* @k10d cls_105b9724_delete @ 0x104cee00
 * name: verified (structural evidence: stores vtable 0x105b9724 to *this; heap_free(this) under (param_2 & 1))
 * unit: 239_settings_entry_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9724 (vtable 0x105b9724): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9724 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9724_delete(cls_105b9724 *param_1,uint param_2)

{
  if (param_1 != (cls_105b9724 *)0x0) {
    param_1->field_0x4 = (uint)&DAT_105b9724/*ROM*/;
    cls_105b9714_delete((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105b9724_new @ 0x104cedb6
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105b9724; returns param_1)
 * unit: 239_settings_entry_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9724 (vtable 0x105b9724, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105b9724; returns param_1
 * @end */

int cls_105b9724_new(cls_105b9724 *param_1)

{
  if ((param_1 != (cls_105b9724 *)0x0) ||
     (param_1 = (cls_105b9724 *)heap_alloc((void *)0x18), param_1 != (cls_105b9724 *)0x0)) {
    cls_105b9714_new((cls_105b9714 *)param_1);
    param_1->field_0x4 = (uint32_t)&DAT_105b9724/*ROM*/;
    param_1->field_0x8 = 0;
    param_1->field_0xc = (uint32_t)(void *)0x0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = (uint32_t)(void *)0x0;
  }
  return (int)param_1;
}
