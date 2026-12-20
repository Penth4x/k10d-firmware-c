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
void dcf_file_info_base_new(cls_105aae34 *param_1)

{
  if ((param_1 != (cls_105aae34 *)0x0) ||
     (param_1 = (cls_105aae34 *)heap_alloc((void *)0x120), param_1 != (cls_105aae34 *)0x0)) {
    param_1->field_0x11c = 0x105aae34/*ROM*/;
    param_1->field_0x0 = 0;
    param_1->field_0x4 = 0xffffffff;
    param_1->field_0x8 = 0;
    param_1->field_0xa = 0;
    param_1->field_0xc = 0xffffffff;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x19 = 0;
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
void dcf_file_info_base_delete(void *param_1,uint param_2)

{
  if ((param_1 != 0) &&
     (*(uint32_t *)((int)param_1 + 0x11c) = 0x105aae34/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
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
void dcf_file_info_base_reset(uint32_t *param_1)

{
  *param_1 = 0;
  param_1[1] = 0xffffffff;
  param_1[3] = 0xffffffff;
  param_1[4] = 0;
  param_1[5] = 0;
  *(uint8_t *)(param_1 + 6) = 0;
  *(uint8_t *)((int)param_1 + 0x19) = 0;
  *(uint16_t *)(param_1 + 2) = 0;
  *(uint16_t *)((int)param_1 + 10) = 0;
  return;
}
