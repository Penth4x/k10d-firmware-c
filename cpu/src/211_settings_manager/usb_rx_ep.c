#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_dma_channel.h"
#include "usb_ep_ctrl_reg.h"
#include "usb_rx_ep.h"

/* @k10d cls_105b72e0_new @ 0x104ac3da
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x105b72e0; returns param_1)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b72e0 (vtable 0x105b72e0, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x105b72e0; returns param_1
 * @end */
/* WARNING: Instruction at (ram,0x104ac3fc) overlaps instruction at (ram,0x104ac3fa)
    */

cls_105b72e0 *
usb_rx_ep_new(cls_105b72e0 *param_1,int param_2,uint32_t param_3,uint32_t param_4,
                uint32_t param_5,int param_6,int param_7)

{
  int iVar1;
  
  if ((param_1 != (cls_105b72e0 *)0x0) ||
     (param_1 = (cls_105b72e0 *)heap_alloc((void *)0x38), param_1 != (cls_105b72e0 *)0x0)) {
    cls_105b7498_new((cls_105b7498 *)param_1,param_6,param_7);
    param_1->field_0x0 = 0x105b72e0/*ROM*/;
    iVar1 = param_2 * 4;
    param_1->field_0x10 = *(uint32_t *)(DAT_800491a8/*SDRAM*/ + iVar1);
    param_1->field_0x14 = param_3;
    param_1->field_0x18 = param_4;
    param_1->field_0x1c = param_5;
    param_1->field_0x20 = 0;
    param_1->field_0x24 = 0;
    param_1->field_0x28 = *(uint32_t *)(iVar1 + 0x105b72d4/*ROM*/);
    param_1->field_0x2c = *(uint32_t *)(iVar1 + 0x105b72c8/*ROM*/);
    param_1->field_0x30 = *(uint32_t *)(iVar1 + 0x105b72d4/*ROM*/);
    param_1->field_0x34 = 0;
  }
  return param_1;
}

/* @k10d cls_105b72e0_delete @ 0x104ac46a
 * name: verified (structural evidence: stores vtable 0x105b72e0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b72e0 (vtable 0x105b72e0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b72e0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_rx_ep_delete(cls_105b72e0 *param_1,uint param_2)

{
  if (param_1 != (cls_105b72e0 *)0x0) {
    param_1->field_0x0 = 0x105b72e0/*ROM*/;
    cls_105b7498_delete((cls_105b7498 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d reset_object_state_and_release_refs @ 0x104ac4a0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears specific fields in a struct and calls release functions on pointer members at
 *   offsets 0x18 and 0x20.
 * summary:
 *   The function takes a pointer to a structure and sets the field at offset 0x24 to 0. It
 *   calls call_helper_with_param_and_field5 with the pointer stored at offset 0x18, then
 *   updates the value pointed to by the pointer at offset 0x18 to the value of the next
 *   element in that linked list (or similar structure). It performs a similar update for
 *   the pointer at offset 0x1c. If the pointer at offset 0x20 is non-null, it calls
 *   init_struct_with_two_helpers with that pointer. Finally, it sets the field at offset
 *   0x34 to 0 and returns 1. The behavior suggests a cleanup or reset operation on an
 *   object with linked-list-like members.
 * @end */
uint32_t usb_rx_ep_reset(cls_105b72e0 *param_1)

{
  param_1->field_0x24 = 0;
  usb_ep_ctrl_reg_apply_default((UsbEpCtrlReg *)(uintptr_t)((uint32_t *)(param_1->field_0x18)));
  **(uint32_t **)param_1->field_0x18 = ((uint32_t *)param_1->field_0x18)[1];
  **(uint32_t **)param_1->field_0x1c = ((uint32_t *)param_1->field_0x1c)[1];
  if ((uint32_t *)param_1->field_0x20 != (uint32_t *)0x0) {
    usb_dma_channel_reset_all((UsbDmaChannel *)(uintptr_t)((uint32_t *)param_1->field_0x20));
  }
  param_1->field_0x34 = 0;
  return 1;
}

/* @k10d invoke_virtual_slot_5_and_copy_field_104ac4ee @ 0x104ac4ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 211_settings_manager (unit names are model-proposed)
 * @end */
void usb_rx_ep_on_speed_change(cls_105b72e0 *param_1,int param_2)

{
  (((vtbl_entry*)(param_1->field_0x0))[5].fn)
            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[5].adj,param_2);
  param_1->field_0x28 = param_1->field_0x30;
  if (param_2 == 1) {
    param_1->field_0x28 = param_1->field_0x2c;
  }
  return;
}

/* @k10d check_and_update_timer_state @ 0x104ac522
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Evaluates flag bits in two sub-objects and updates a state field based on a time delta
 *   comparison.
 * summary:
 *   The function reads pointers at offsets 0x18 and 0x1c of the object, treating them as
 *   arrays of flags. It checks specific bitmasks to determine if a condition is met. If the
 *   primary condition fails but a secondary one holds, it calls merge_masked_word_fields to
 *   clear/set flags and reset_and_flag_object_state. Otherwise, it calculates a difference
 *   from a structure at offset 0x24, compares it to a value at offset 0x28, and calls
 *   read_bytes_from_buffer with the result. It sets the field at offset 0x34 to 2 in
 *   several branches and returns a boolean indicating if the time delta was within the
 *   limit.
 * @end */
bool usb_rx_ep_on_irq(cls_105b72e0 *param_1)

{
  uint32_t *puVar1;
  uint32_t *puVar2;
  bool bVar3;
  uint uVar4;
  uint uVar5;
  uint uStack_10;
  
  puVar2 = (uint32_t *)param_1->field_0x1c;
  bVar3 = false;
  puVar1 = (uint32_t *)param_1->field_0x18;
  uVar4 = puVar1[0x11];
  if ((*(uint *)*puVar2 & puVar2[8]) == 0 || (*(uint *)*puVar1 & puVar1[0xe]) != 0) {
    if ((param_1->field_0x20 != 0) &&
       ((*(uint *)*puVar2 & puVar2[0xb]) != 0 && (*(uint *)*puVar1 & uVar4) == 0)) {
      merge_masked_word_fields(puVar1,uVar4,uVar4);
      merge_masked_word_fields((uint32_t *)param_1->field_0x1c,0,((uint32_t *)param_1->field_0x1c)[0xb]);
      usb_dma_channel_reset_rx((UsbDmaChannel *)(uintptr_t)((uint32_t *)(param_1->field_0x20)));
      bVar3 = true;
      param_1->field_0x34 = 2;
    }
  }
  else {
    merge_masked_word_fields(puVar2,0,puVar2[8]);
    uVar4 = *(int *)(param_1->field_0x24 + 0xc) - *(int *)(param_1->field_0x24 + 8);
    if (uVar4 == 0) {
      uVar4 = ((uint32_t *)param_1->field_0x18)[0xe];
      merge_masked_word_fields((uint32_t *)param_1->field_0x18,uVar4,uVar4);
      param_1->field_0x34 = 2;
    }
    else {
      uStack_10 = param_1->field_0x28;
      bVar3 = uVar4 <= uStack_10;
      if (bVar3) {
        uVar5 = ((uint32_t *)param_1->field_0x18)[0xe];
        merge_masked_word_fields((uint32_t *)param_1->field_0x18,uVar5,uVar5);
        param_1->field_0x34 = 2;
        uStack_10 = uVar4;
      }
      read_bytes_from_buffer((int *)(param_1->field_0x24),(uint32_t *)(param_1->field_0x10),(uint)(uStack_10));
      uVar4 = ((uint32_t *)param_1->field_0x1c)[6];
      merge_masked_word_fields((uint32_t *)param_1->field_0x1c,uVar4,uVar4);
    }
  }
  return bVar3;
}

/* @k10d dispatch_on_param_two @ 0x104ac66e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls one of two helpers based on whether param_2 is zero, then returns the value at
 *   offset 0x34 of param_1.
 * summary:
 *   The function branches on param_2: if it is 0 it calls wait_for_flag_clear_with_timeout
 *   with param_1, otherwise it calls update_object_state_and_dispatch_104ac69a with param_1
 *   and param_3. It then returns the 32-bit value stored at param_1 + 0x34. The callees are
 *   unnamed, so the specific subsystem role is not determinable from this code alone.
 * @end */
uint32_t usb_rx_ep_submit(cls_105b72e0 *param_1,int param_2,uint32_t param_3)

{
  if (param_2 == 0) {
    usb_rx_ep_abort_and_wait((uint32_t)param_1);
  }
  else {
    usb_rx_ep_start_xfer((uint32_t)param_1,param_3);
  }
  return param_1->field_0x34;
}

/* @k10d FUN_104ac68e @ 0x104ac68e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 211_settings_manager (address-natural: after dispatch_on_param_two 0x104ac66e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_rx_ep_take_status(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = *(uint32_t *)(param_1 + 0x34);
  *(uint32_t *)(param_1 + 0x34) = 0;
  return uVar1;
}

/* @k10d update_object_state_and_dispatch_104ac69a @ 0x104ac69a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 212_settings_parser (unit names are model-proposed)
 * purpose:
 *   Stores a pointer in an object, sets a state flag based on pointer validity and size,
 *   and calls helper functions to update related fields.
 * summary:
 *   The function writes param_2 to offset 0x24 of the object pointed to by param_1. It sets
 *   a state variable at offset 0x34 to either 1 or 2 depending on whether param_2 is null
 *   and if a calculated size difference is non-zero. It calls merge_masked_word_fields
 *   multiple times with values derived from pointers at offsets 0x18 and 0x1c, and
 *   conditionally calls advance_buffer_read_pointer_104ad348 or read_bytes_from_buffer with
 *   the stored pointer and a size value. A direct call to 0x104ab006 is made in one branch.
 * @end */
/* WARNING: Instruction at (ram,0x104ac6cc) overlaps instruction at (ram,0x104ac6ca)
    */

void usb_rx_ep_start_xfer(int param_1,int param_2)

{
  uint uVar1;
  uint uStack_c;
  
  *(int *)(param_1 + 0x24) = param_2;
  if (param_2 == 0) {
    *(uint32_t *)(param_1 + 0x34) = 2;
  }
  else {
    uStack_c = *(int *)(param_2 + 0xc) - *(int *)(param_2 + 8);
    if ((uStack_c != 0) && (*(int *)(param_1 + 0x20) != 0)) {
      *(uint32_t *)(param_1 + 0x34) = 1;
      advance_buffer_read_pointer_104ad348((int *)(*(uint32_t *)(param_1 + 0x24)),(uint)(uStack_c));
      merge_masked_word_fields(*(uint32_t **)(param_1 + 0x1c),0,(*(uint32_t **)(param_1 + 0x1c))[0xb]);
      merge_masked_word_fields(*(uint32_t **)(param_1 + 0x18),0,(*(uint32_t **)(param_1 + 0x18))[0x11]);
      usb_dma_channel_start_rx((UsbDmaChannel *)(uintptr_t)((uint32_t *)(*(uint32_t **)(param_1 + 0x20))), (uint32_t)(*(uint32_t *)(param_1 + 0x10)), (uint32_t)(**(uint32_t **)(param_1 + 0x24)), (uint)(uStack_c));
      return;
    }
    merge_masked_word_fields(*(uint32_t **)(param_1 + 0x1c),0,(*(uint32_t **)(param_1 + 0x1c))[8]);
    *(uint32_t *)(param_1 + 0x34) = 2;
    uVar1 = *(uint *)(param_1 + 0x28);
    if (uVar1 < uStack_c) {
      merge_masked_word_fields(*(uint32_t **)(param_1 + 0x18),0,(*(uint32_t **)(param_1 + 0x18))[0xe]);
      *(uint32_t *)(param_1 + 0x34) = 1;
      uStack_c = uVar1;
    }
    read_bytes_from_buffer((int *)(*(uint32_t *)(param_1 + 0x24)),(uint32_t *)(*(uint32_t *)(param_1 + 0x10)),(uint)(uStack_c));
  }
  uVar1 = (*(uint32_t **)(param_1 + 0x1c))[6];
  merge_masked_word_fields(*(uint32_t **)(param_1 + 0x1c),uVar1,uVar1);
  return;
}

/* @k10d wait_for_flag_clear_with_timeout @ 0x104ac788
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 212_settings_parser (unit names are model-proposed)
 * purpose:
 *   Sets a state field to 4, calls a helper on a sub-object, then polls a flag until it
 *   clears or 100 iterations pass.
 * summary:
 *   The function writes the constant 4 to offset 0x34 of the object passed in param_1. It
 *   retrieves a pointer from offset 0x18 and calls merge_masked_word_fields with that
 *   pointer and its 7th element as arguments. It then checks if the first word of the sub-
 *   object ANDed with the 7th element is non-zero. If so, it enters a loop calling
 *   check_kernel_call_success_10459fea(1) up to 101 times until the condition becomes false
 *   or the counter exceeds 100.
 * @end */
void usb_rx_ep_abort_and_wait(int param_1)

{
  uint uVar1;
  int iVar2;
  
  *(uint32_t *)(param_1 + 0x34) = 4;
  uVar1 = (*(uint32_t **)(param_1 + 0x18))[7];
  merge_masked_word_fields(*(uint32_t **)(param_1 + 0x18),uVar1,uVar1);
  if ((*(uint *)**(uint32_t **)(param_1 + 0x18) & (*(uint32_t **)(param_1 + 0x18))[7]) != 0) {
    iVar2 = 0;
    do {
      check_kernel_call_success_10459fea(0x1);
      if (100 < iVar2) {
        return;
      }
      iVar2 = iVar2 + 1;
    } while ((*(uint *)**(uint32_t **)(param_1 + 0x18) & (*(uint32_t **)(param_1 + 0x18))[7]) !=
             0);
  }
  return;
}

/* @k10d copy_three_words_from_rom @ 0x104ac7e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 212_settings_parser (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t usb_rx_ep_init_table(uint32_t param_1)

{
  _DAT_800491a8/*SDRAM*/ = _DAT_105b8d08/*ROM*/;
  _DAT_800491ac/*SDRAM*/ = _DAT_105b8d0c/*ROM*/;
  _DAT_800491b0/*SDRAM*/ = _DAT_105b8d10/*ROM*/;
  return param_1;
}
