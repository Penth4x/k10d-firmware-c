#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_buf_util.h"
#include "scsi_inquiry_cmd.h"

/* @k10d cls_105b7588_new @ 0x104ad778
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105b7588; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7588 (vtable 0x105b7588, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105b7588; returns param_1
 * @end */
cls_105b7748 * scsi_inquiry_cmd_new(cls_105b7588 *param_1)

{
  int iVar1;
  uint32_t *puVar2;
  
  if ((param_1 != (cls_105b7588 *)0x0) ||
     (param_1 = (cls_105b7588 *)heap_alloc((void *)0x24), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    cls_105b7748_new((cls_105b7748 *)param_1);
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b7588/*ROM*/;
    puVar2 = (uint32_t *)heap_alloc_2(0x24);
    *(uint32_t **)&((cls_105b7748 *)param_1)->field_0x20 = puVar2;
    iVar1 = 2;
    do {
      *puVar2 = 0;
      puVar2[1] = 0;
      puVar2[2] = 0;
      iVar1 = iVar1 + -1;
      puVar2 = puVar2 + 3;
    } while (-1 < iVar1);
  }
  return (cls_105b7748 *)param_1;
}

/* @k10d cls_105b7588_delete @ 0x104ad7d2
 * name: verified (structural evidence: stores vtable 0x105b7588 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7588 (vtable 0x105b7588): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7588 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_inquiry_cmd_delete(cls_105b7588 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7588 *)0x0) {
    param_1->field_0x18 = 0x105b7588/*ROM*/;
    heap_free_2((void *)param_1->field_0x20);
    param_1->field_0x20 = (uint32_t)0x0;
    cls_105b7748_delete((cls_105b7748 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d clamp_and_copy_buffer_field @ 0x104ad81c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a length from the object, clamps it to 0x24, and copies that many bytes from an
 *   internal pointer.
 * summary:
 *   Calls dispatch_virtual_slot_two_104af096 with arguments (param_1, 4, 1) to retrieve a
 *   value, likely a length or size field. If the returned value exceeds 0x24 (36), it is
 *   clamped to 0x24. Then it calls invoke_virtual_slot_two_104af0c8 with param_1, the
 *   pointer stored at param_1[8], and the clamped length, suggesting a copy or
 *   initialization operation on a buffer pointed to by the object's 8th field. The object
 *   size is 0x24 bytes, matching the clamp limit.
 * @end */
void scsi_inquiry_cmd_exec(cls_105b7588 *param_1)

{
  uint uVar1;
  
  uVar1 = dispatch_virtual_slot_two_104af096((int)param_1,4,1);
  if (0x24 < uVar1) {
    uVar1 = 0x24;
  }
  invoke_virtual_slot_two_104af0c8(&param_1->field_0x0,(void *)param_1->field_0x20,uVar1);
  return;
}

/* @k10d pack_and_write_byte @ 0x104ad84e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Packs two parameters into a single byte and writes it via a helper function.
 * summary:
 *   The function combines param_2 (shifted left by 5) and the lower 5 bits of param_3 into
 *   a local byte. It then calls copy_bytes_aligned, passing a pointer derived from param_1
 *   (offset 0x20), the address of the packed byte, a length of 1, and 0. The specific role
 *   of the helper and the data structure at param_1+0x20 is unknown.
 * @end */
void scsi_inquiry_cmd_set_dev_type(int param_1,char param_2,byte param_3)

{
  byte bStack_9;
  
  bStack_9 = param_2 << 5 | param_3 & 0x1f;
  usb_buf_copy_bytes((char *)(*(uint32_t *)(param_1 + 0x20)),&bStack_9,1,0);
  return;
}

/* @k10d write_byte_to_object_field_104ad87a @ 0x104ad87a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_inquiry_cmd_set_removable(int param_1)

{
  uint8_t uStack_9;
  
  uStack_9 = 0x80;
  usb_buf_copy_bytes((uint8_t *)(*(int *)(param_1 + 0x20) + 1),(uint8_t *)(&uStack_9),(uint)(1),(uint)(0));
  return;
}

/* @k10d clamp_and_call_helper @ 0x104ad89e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_inquiry_cmd_set_vendor(int param_1,uint32_t param_2,int param_3)

{
  if (8 < param_3) {
    param_3 = 8;
  }
  usb_buf_copy_bytes_raw((uint8_t *)(*(int *)(param_1 + 0x20) + 8),(uint8_t *)param_2,param_3,0);
  return;
}

/* @k10d clamp_and_call_subroutine @ 0x104ad8ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void scsi_inquiry_cmd_set_product(int param_1,uint32_t param_2,int param_3)

{
  if (0x10 < param_3) {
    param_3 = 0x10;
  }
  usb_buf_copy_bytes_raw((uint8_t *)(*(int *)(param_1 + 0x20) + 0x10),(uint8_t *)param_2,param_3,0);
  return;
}

/* @k10d format_version_string_104ad8da @ 0x104ad8da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Formats a 16-bit version value into a dotted decimal string and writes it to a buffer.
 * summary:
 *   Allocates a 4-byte heap buffer and converts the nibbles of param_2 into ASCII digits
 *   (adding 0x30). It inserts a dot (0x2e) between the second and third nibbles, producing
 *   a string like 'X.Y.Z' or 'X.Y.Z.W' depending on the high nibble. Finally, it calls an
 *   unknown function at 0x104aca1e, passing a pointer derived from param_1+0x20 and the
 *   formatted string, likely to store or display the version.
 * @end */
void scsi_inquiry_cmd_set_revision(int param_1,uint param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  
  pbVar2 = (byte *)heap_alloc_2(4);
  pbVar1 = pbVar2;
  if ((param_2 & 0xf000) != 0) {
    *pbVar2 = (byte)((int)param_2 >> 0xc) & 0xf | 0x30;
    pbVar1 = pbVar2 + 1;
  }
  *pbVar1 = (byte)(param_2 >> 8) & 0xf | 0x30;
  pbVar1[1] = 0x2e;
  pbVar1[2] = (byte)((int)param_2 >> 4) & 0xf | 0x30;
  if (pbVar1 + 3 < pbVar2 + 4) {
    pbVar1[3] = (byte)param_2 & 0xf | 0x30;
  }
  usb_buf_copy_bytes_raw((uint8_t *)(*(int *)(param_1 + 0x20) + 0x20),pbVar2,4,0);
  return;
}
