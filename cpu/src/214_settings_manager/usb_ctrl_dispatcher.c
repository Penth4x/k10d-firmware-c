#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_xfer_buf.h"
#include "usb_buf_util.h"
#include "usb_ctrl_dispatcher.h"

/* @k10d allocate_and_init_six_field_struct @ 0x104b24f8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x18-byte struct and initializes its six pointer/integer fields with sub-
 *   allocations and zeroed buffers.
 * summary:
 *   If param_1 is NULL, allocates 0x18 bytes via heap_alloc. Allocates a 0x40-byte buffer
 *   for field 0, a buffer sized by extract_bitfield_with_offset(8,4,1)<<2 for field 1, and
 *   an 8-byte buffer for field 4. Calls alloc_and_zero_small_object and
 *   clear_two_fields_and_reset to initialize field 2, and calls an unknown function at
 *   0x104ad2d4 with fields 2, 1, 8, and 0. Zeroes 48 bytes in the field 0 buffer and 8
 *   bytes in the field 4 buffer. Returns the struct pointer in r4.
 * @end */
int * usb_ctrl_dispatcher_new(int *param_1)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != (int *)0x0) || (param_1 = (int *)heap_alloc((void *)0x18), param_1 != (int *)0x0)) {
    iVar2 = heap_alloc_2(0x40);
    *param_1 = iVar2;
    iVar2 = usb_buf_div_pow2(8,4,1);
    iVar2 = heap_alloc_2(iVar2 << 2);
    param_1[1] = iVar2;
    iVar2 = (uintptr_t)(usb_xfer_buf_new((UsbXferBuf *)(uintptr_t)((uint32_t *)0x0)));
    param_1[2] = iVar2;
    param_1[3] = 0;
    iVar2 = heap_alloc_2(8);
    param_1[4] = iVar2;
    param_1[5] = 0;
    usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1[2])),param_1[1],8,0);
    usb_xfer_buf_reset((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1[2])),(int)(1));
    iVar1 = 3;
    iVar2 = 0;
    do {
      *(uint32_t *)(iVar2 + *param_1) = 0;
      *(uint32_t *)(iVar2 + 4 + *param_1) = 0;
      *(uint32_t *)(iVar2 + 8 + *param_1) = 0;
      *(uint32_t *)(*param_1 + iVar2 + 0xc) = 0;
      iVar1 = iVar1 + -1;
      iVar2 = iVar2 + 0x10;
    } while (-1 < iVar1);
    *(uint32_t *)param_1[4] = 0;
    *(uint32_t *)(param_1[4] + 4) = 0;
  }
  return param_1;
}

/* @k10d destroy_object_with_two_lists @ 0x104b25c2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Destroys an object by invoking virtual slot 1 on entries in two internal pointer
 *   arrays, then frees the arrays and optionally the object itself.
 * summary:
 *   The function nulls out param_1[5], then iterates over two pointer arrays stored at
 *   param_1[4] (2 entries) and *param_1 (16 entries). For each non-null pointer, it calls
 *   virtual slot 1 (offset 0xc) with a this-adjustment and argument 3, then nulls the slot.
 *   It calls heap_free_2 on the array pointers and zero_four_words_and_maybe_free on
 *   param_1[2]. Finally, if param_2 bit 0 is set, it frees the object via heap_free. This
 *   is a standard C++ destructor pattern for an object containing two fixed-size arrays of
 *   polymorphic elements.
 * @end */
void usb_ctrl_dispatcher_delete(int *param_1,uint param_2)

{
  int *piVar1;
  int iVar2;
  
  if (param_1 != (int *)0x0) {
    param_1[5] = 0;
    iVar2 = 2;
    do {
      iVar2 = iVar2 + -1;
      piVar1 = *(int **)(param_1[4] + iVar2 * 4);
      if (piVar1 != (int *)0x0) {
        (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
      }
      *(uint32_t *)(param_1[4] + iVar2 * 4) = 0;
    } while (iVar2 != 0);
    heap_free_2((cls_105c0074 *)param_1[4]);
    param_1[3] = 0;
    usb_xfer_buf_delete((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1[2])),(uint)(3));
    heap_free_2((cls_105c0074 *)param_1[1]);
    iVar2 = 0x10;
    do {
      iVar2 = iVar2 + -1;
      piVar1 = *(int **)(*param_1 + iVar2 * 4);
      if (piVar1 != (int *)0x0) {
        (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
      }
      *(uint32_t *)(*param_1 + iVar2 * 4) = 0;
    } while (iVar2 != 0);
    heap_free_2((cls_105c0074 *)*param_1);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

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
uint32_t usb_ctrl_dispatcher_reset(int param_1)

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

/* @k10d FUN_104b26bc @ 0x104b26bc
 * unit: 214_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
uint32_t usb_ctrl_dispatcher_register_req(int *param_1,uint32_t param_2,uint param_3)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (param_3 == *(byte *)(uVar1 + 0x105b7ecc/*ROM*/)) {
      *(uint32_t *)(*param_1 + uVar1 * 4) = param_2;
      return 1;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x10);
  return 0;
}

/* @k10d init_object_and_call_virtual_slot_104b26e4 @ 0x104b26e4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores a parameter into an object, calls two helpers on its fields, then invokes a
 *   virtual method via the vtable.
 * summary:
 *   The function writes param_2 to offset 0xc of the object pointed to by param_1. It then
 *   calls an unknown function at 0x104ad2d4 with fields at offsets 8 and 4, and calls
 *   clear_two_fields_and_reset with the field at offset 8 and the constant 1. Finally, it
 *   performs a virtual call through the pointer stored at offset 0xc, invoking the method
 *   at vtable offset 0x34 with a this-adjustment from offset 0x30, the constant 1, and the
 *   field at offset 8. The specific subsystem is not identifiable from the available
 *   information.
 * @end */
uint32_t usb_ctrl_dispatcher_bind_ep0(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  *(uint32_t *)(param_1 + 0xc) = param_2;
  usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(*(uint32_t *)(param_1 + 8))),*(uint32_t *)(param_1 + 4),8,0);
  usb_xfer_buf_reset((UsbXferBuf *)(uintptr_t)((uint32_t *)(*(uint32_t *)(param_1 + 8))),1);
  iVar2 = **(int **)(param_1 + 0xc);
  uVar1 = (((vtbl_entry*)(iVar2))[6].fn)
                    ((int)*(int **)(param_1 + 0xc) + (int)((vtbl_entry*)(iVar2))[6].adj,1,
                     *(uint32_t *)(param_1 + 8));
  return uVar1;
}

/* @k10d invoke_object_method_with_three_words @ 0x104b2732
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_ctrl_dispatcher_handle_setup(int *param_1)

{
  short sVar1;
  bool bVar7;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  uint32_t uVar6;
  byte *pbVar8;
  code *pcVar9;
  int *piVar10;
  uint32_t auStack_28[1];
  
  piVar10 = (int *)auStack_28;
  pbVar8 = *(byte **)param_1[2];
  bVar7 = usb_ctrl_dispatcher_is_dir_in(param_1,pbVar8);
  uVar2 = usb_buf_read_le(pbVar8 + 2,2);
  uVar3 = usb_buf_read_le(pbVar8 + 4,2);
  uVar4 = usb_buf_read_le(pbVar8 + 6,2);
  piVar5 = (int *)usb_ctrl_dispatcher_lookup_req(param_1,pbVar8[1],bVar7);
  param_1[5] = (int)piVar5;
  sVar1 = *(short *)(*piVar5 + 0x18);
  pcVar9 = *(code **)(*piVar5 + 0x1c);
  *piVar10 = param_1[3];
  uVar6 = (*pcVar9)((int)piVar5 + (int)sVar1,uVar2 & 0xffff,uVar3 & 0xffff,uVar4 & 0xffff,*piVar10);
  return uVar6;
}

/* @k10d invoke_virtual_slot_4_104b27c8 @ 0x104b27c8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 4 of an object referenced at offset 0x14 of param_1 and returns
 *   the result.
 * summary:
 *   The function performs a Cfront-style virtual call. It loads a pointer from param_1 +
 *   0x14, then uses the vtable entry at offset 0x24 (slot 4) of that object. The this-
 *   pointer is adjusted by the short value at offset 0x20. The return value of the called
 *   function is returned directly. No specific camera subsystem behavior is evident from
 *   the pseudocode alone.
 * @end */
uint32_t usb_ctrl_dispatcher_on_data_done(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x14);
  uVar1 = (((vtbl_entry*)(iVar2))[4].fn)
                    ((int)*(int **)(param_1 + 0x14) + (int)((vtbl_entry*)(iVar2))[4].adj);
  return uVar1;
}

/* @k10d lookup_value_by_byte_key @ 0x104b27e4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a 32-bit value from a table selected by a byte key, falling back to a default.
 * summary:
 *   Iterates over 16 entries (0x10) comparing param_2 to a byte table at 0x105b7ecc. On
 *   match, it dereferences a pointer array at *param_1 indexed by the loop counter and
 *   returns the found value, or the default if the slot is null. If no key matches, it
 *   returns the default value computed from param_1[4] and param_3. No callees are invoked.
 * @end */
int usb_ctrl_dispatcher_lookup_req(int *param_1,uint param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1[4] + param_3 * 4);
  uVar2 = 0;
  do {
    if (param_2 == *(byte *)(uVar2 + 0x105b7ecc/*ROM*/)) {
      iVar1 = *(int *)(*param_1 + uVar2 * 4);
      if (iVar1 == 0) {
        return iVar3;
      }
      return iVar1;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x10);
  return iVar3;
}

/* @k10d test_high_bit_of_byte @ 0x104b2818
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
bool usb_ctrl_dispatcher_is_dir_in(void *param_1,byte *param_2)

{
  return (*param_2 & 0x80) != 0;
}
