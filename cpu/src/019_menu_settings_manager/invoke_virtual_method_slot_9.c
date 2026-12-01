/* @k10d invoke_virtual_method_slot_9 @ 0x1036b6ea
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual method slot 9 on an object, conditionally invoking slots 11, 12, and 13
 *   first if a flag is set.
 * summary:
 *   The function dereferences the vtable pointer in param_1 and calls the method at offset
 *   0x4c (slot 9). If the byte at offset 4 is non-zero, it first calls methods at offsets
 *   0x5c, 0x64, and 0x6c (slots 11, 12, 13) and clears the flag. The return value of the
 *   slot 9 call is returned. No specific camera subsystem behavior is evident from the
 *   pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t invoke_virtual_method_slot_9(int *obj)

{
  uint32_t result;
  int vtbl;

  vtbl = *obj;
  if (*(char *)(obj + 4) != '\0') {
    ((vtbl_entry *)vtbl)[11].fn((int)((vtbl_entry *)vtbl)[11].adj + (int)obj);
    ((vtbl_entry *)*obj)[12].fn((int)((vtbl_entry *)*obj)[12].adj + (int)obj);
    ((vtbl_entry *)*obj)[13].fn((int)((vtbl_entry *)*obj)[13].adj + (int)obj);
    *(uint8_t *)(obj + 4) = 0;
    vtbl = *obj;
  }
  result = ((vtbl_entry *)vtbl)[9].fn((int)((vtbl_entry *)vtbl)[9].adj + (int)obj);
  return result;
}
