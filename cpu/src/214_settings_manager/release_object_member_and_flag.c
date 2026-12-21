/* @k10d release_object_member_and_flag @ 0x104b2680
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Releases a virtual object stored at offset 0x14 and calls a helper with a flag.
 * summary:
 *   Reads a pointer from param_1+0x14. If non-null, it invokes virtual slot 2 (offset 0x14)
 *   on that object using the Cfront this-adjustment idiom, then nulls the pointer. It then
 *   calls clear_two_fields_and_reset with the value at param_1+8 and the constant 1.
 *   Returns 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"

uint32_t release_object_member_and_flag(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 0x14);
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1);
    *(uint32_t *)(param_1 + 0x14) = 0;
  }
  usb_xfer_buf_reset((UsbXferBuf *)(uintptr_t)((uint32_t *)(*(uint32_t *)(param_1 + 8))),(int)(1));
  return 1;
}
