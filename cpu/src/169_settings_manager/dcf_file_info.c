/* ---------------------------------------------------------------------------
 * dcf_file_info.c — DcfFileInfo (vtable 0x105aadf4 @+0x11c, 0x130 bytes, derives DcfFileInfoBase), 3 functions (Unit 169)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "dcf_file_info_base.h"
#include "dcf_file_info.h"

/* @k10d dcf_file_info_new @ 0x1047dc5e
 * name: verified (structural evidence: heap_alloc(0x130) when NULL; stores vtable 0x105aadf4; returns param_1)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aadf4 (vtable 0x105aadf4, 0x130 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x130) when NULL; stores vtable 0x105aadf4; returns param_1
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int dcf_file_info_new(cls_105aadf4 *param_1)

{
  uint8_t *puVar1;
  uint8_t *puVar2;
  uint8_t auStack_18 [16];
  
  puVar1 = auStack_18;
  puVar2 = auStack_18;
  if ((param_1 != (cls_105aadf4 *)0x0) ||
     (param_1 = (cls_105aadf4 *)heap_alloc((void *)0x130), puVar2 = puVar1, param_1 != (cls_105aadf4 *)0x0))
  {
    dcf_file_info_base_new((cls_105aae34 *)param_1);
    param_1->field_0x11c = 0x105aadf4/*ROM*/;
    param_1->field_0x120 = 0;
    puVar2[3] = 0;
    puVar2[7] = 0;
    puVar2[0xb] = 0;
    puVar2[0xf] = 0;
    alloc_and_init_small_struct_1045c524(&param_1->field_0x124,(uint)_DAT_105a5c18/*ROM*/,1,1,puVar2[3],puVar2[7],puVar2[0xb],
                 puVar2[0xf]);
    param_1->field_0x12c = 0;
    param_1->field_0x12e = 0;
  }
  return (int)param_1;
}

/* @k10d dcf_file_info_delete @ 0x1047dcd8
 * name: verified (structural evidence: stores vtable 0x105aadf4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aadf4 (vtable 0x105aadf4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aadf4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void dcf_file_info_delete(cls_105aadf4 *param_1,uint param_2)

{
  if (param_1 != (cls_105aadf4 *)0x0) {
    param_1->field_0x11c = 0x105aadf4/*ROM*/;
    free_heap_if_flag_set_1045c56c(&param_1->field_0x124,2);
    dcf_file_info_base_delete(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dcf_file_info_reset @ 0x1047dd22
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unknown function and zeroes three fields at offsets 0x120, 0x12c, and 0x12e of
 *   the object.
 * summary:
 *   The function invokes an external routine at 0x1047dfc8 with no arguments. It then
 *   writes zero to a 4-byte field at offset 0x120, a 2-byte field at offset 0x12c (decimal
 *   300), and a 2-byte field at offset 0x12e of the object passed in param_1. The object
 *   size is 0x130 bytes, so these are the last 8 bytes of the structure. No camera-specific
 *   subsystem behavior is evident from the code alone.
 * @end */
void dcf_file_info_reset(cls_105aadf4 *param_1)

{
  dcf_file_info_base_reset((uint32_t *)(param_1));
  param_1->field_0x120 = 0;
  param_1->field_0x12c = 0;
  param_1->field_0x12e = 0;
  return;
}
