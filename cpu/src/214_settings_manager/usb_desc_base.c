#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"
#include "usb_buf_util.h"
#include "usb_desc_base.h"

/* @k10d cls_105b7e2c_new @ 0x104b08b4
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b7e2c; returns param_1)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7e2c (vtable 0x105b7e2c, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b7e2c; returns param_1
 * @end */
cls_105b7e2c * usb_desc_base_new(cls_105b7e2c *param_1,int param_2,uint8_t param_3)

{
  uint8_t *puVar1;
  
  if ((param_1 != (cls_105b7e2c *)0x0) ||
     (param_1 = (cls_105b7e2c *)heap_alloc((void *)0xc), param_1 != (cls_105b7e2c *)0x0)) {
    param_1->field_0x8 = 0x105b7e2c/*ROM*/;
    puVar1 = (uint8_t *)heap_alloc_2(param_2 + 3U & 0xfffffffc);
    param_1->field_0x0 = (uint32_t)puVar1;
    param_1->field_0x4 = (byte)param_2;
    param_1->field_0x5 = param_3;
    usb_desc_base_set_u8(param_1,param_2,0);
    usb_desc_base_set_u8(param_1,param_1->field_0x5,1);
  }
  return param_1;
}

/* @k10d cls_105b7e2c_delete @ 0x104b0914
 * name: verified (structural evidence: stores vtable 0x105b7e2c to *this; heap_free(this) under (param_2 & 1))
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7e2c (vtable 0x105b7e2c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7e2c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_desc_base_delete(cls_105b7e2c *param_1,uint param_2)

{
  if (param_1 != (cls_105b7e2c *)0x0) {
    param_1->field_0x8 = 0x105b7e2c/*ROM*/;
    heap_free_2((void *)param_1->field_0x0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_clamped_length_bytes @ 0x104b094a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies up to a clamped byte length from a source pointer to a destination buffer.
 * summary:
 *   Reads a length byte from the second word of param_1 and clamps it against param_3.
 *   Calls advance_stream_read_cursor with param_2 as destination, the first word of param_1
 *   as source, and the clamped length. The callee is unnamed, so the exact copy semantics
 *   are inferred from the argument pattern.
 * @end */
void usb_desc_base_write_to_buf(cls_105d6d30 *param_1,int *param_2,uint param_3)

{
  uint uVar1;
  
  uVar1 = (uint)param_1->field_0x4;
  if (param_3 <= param_1->field_0x4) {
    uVar1 = param_3;
  }
  usb_xfer_buf_write_bytes((UsbXferBuf *)(uintptr_t)((int *)(param_2)),(uint8_t *)(param_1->field_0x0),(uint32_t)(uVar1));
  return;
}

/* @k10d set_byte_in_buffer_if_in_range @ 0x104b096a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
bool usb_desc_base_set_u8(cls_105b7e2c *_self_p1,uint8_t param_2,uint param_3)

{
  int *param_1 = (int *)(void *)_self_p1;
  byte bVar1;
  
  bVar1 = *(byte *)(param_1 + 1);
  if (param_3 < bVar1) {
    *(uint8_t *)(*param_1 + param_3) = param_2;
  }
  return param_3 < bVar1;
}

/* @k10d insert_element_at_index @ 0x104b097e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Inserts a value into a dynamic array at an even index if within bounds, returning 1 on
 *   success.
 * summary:
 *   Checks if param_3 is less than the size stored at param_1+1 and is even. If param_4 is
 *   0, it calls a function at 0x104acb86 to insert param_2 at param_3 with a count of 2.
 *   Otherwise, it calls write_little_endian_bytes. Returns 1 if the insertion path was
 *   taken, 0 otherwise. The callers are constructors for small 12-byte classes, suggesting
 *   this initializes a small internal buffer or list.
 * @end */
uint32_t usb_desc_base_set_u16(cls_105b7e2c *_self_p1,uint32_t param_2,uint param_3,int param_4)

{
  int *param_1 = (int *)(void *)_self_p1;
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_3 < *(byte *)(param_1 + 1)) && ((param_3 & 1) == 0)) {
    if (param_4 == 0) {
      usb_buf_write_be(*param_1 + param_3,param_2,2);
      uVar1 = 1;
    }
    else {
      usb_buf_write_le(*param_1 + param_3,param_2,2);
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d validate_and_dispatch_aligned_request @ 0x104b09b6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a 4-byte-aligned index is within bounds and dispatches to a handler or
 *   fallback.
 * summary:
 *   The function validates that param_3 is less than the length stored at param_1+1 and is
 *   a multiple of 4. If valid, it calls a function pointer at 0x104acb86 with the offset
 *   and param_2 if param_4 is 0, otherwise it calls write_little_endian_bytes. It returns 1
 *   on success, 0 otherwise.
 * @end */
uint32_t usb_desc_base_set_u32(int *param_1,uint32_t param_2,uint param_3,int param_4)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_3 < *(byte *)(param_1 + 1)) && ((param_3 & 3) == 0)) {
    if (param_4 == 0) {
      usb_buf_write_be(*param_1 + param_3,param_2,4);
      uVar1 = 1;
    }
    else {
      usb_buf_write_le(*param_1 + param_3,(uint32_t)param_2,0x4);
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d check_and_copy_buffer_region @ 0x104b0a28
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Verifies a source offset and length fit within a buffer size, then copies the data if
 *   valid.
 * summary:
 *   The function checks if the sum of param_3 (length) and param_4 (offset) is less than or
 *   equal to the value stored at param_1[1] (interpreted as a byte, likely a size or
 *   capacity). If the check passes, it calls copy_bytes_aligned with the calculated
 *   destination address (*param_1 + param_4), the source pointer param_2, the length
 *   param_3, and a zero flag. It returns true if the bounds check passed, false otherwise.
 *   The callee copy_bytes_aligned is not named, but the pattern suggests a memory copy or
 *   buffer operation.
 * @end */
bool usb_desc_base_copy_bytes(int *param_1,uint8_t *param_2,int param_3,int param_4)

{
  bool bVar1;
  
  bVar1 = (uint)(param_4 + param_3) <= (uint)*(byte *)(param_1 + 1);
  if (bVar1) {
    usb_buf_copy_bytes((uint8_t *)(*param_1 + param_4),param_2,param_3,0);
  }
  return bVar1;
}
