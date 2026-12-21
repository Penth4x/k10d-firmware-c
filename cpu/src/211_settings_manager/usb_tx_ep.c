#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_tx_ep_base.h"
#include "usb_xfer_buf.h"
#include "usb_reg_bitfield.h"
#include "usb_dma_channel.h"
#include "usb_ep_ctrl_reg.h"
#include "usb_tx_ep.h"

/* @k10d cls_105b7288_new @ 0x104abfea
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x105b7288; returns param_1)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7288 (vtable 0x105b7288, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x105b7288; returns param_1
 * @end */
/* WARNING: Instruction at (ram,0x104ac00c) overlaps instruction at (ram,0x104ac00a)
    */

UsbTxEp *
usb_tx_ep_new(UsbTxEp *self,int param_2,uint32_t param_3,uint32_t param_4,
                uint32_t param_5,int param_6,int param_7)

{
  int iVar1;
  
  if ((self != (UsbTxEp *)0x0) ||
     (self = (UsbTxEp *)heap_alloc((void *)0x38), self != (UsbTxEp *)0x0)) {
    usb_tx_ep_base_new((UsbTxEpBase *)(uintptr_t)(&self->base),param_6,param_7);
    self->base.field_0x0 = 0x105b7288/*ROM*/;
    iVar1 = param_2 * 4;
    self->fifo_reg = *(uint32_t *)(DAT_800491a0/*SDRAM*/ + iVar1);
    self->cmd_reg = (UsbEpCmdReg *)(uintptr_t)param_3;
    self->ctrl_reg = (UsbEpCtrlReg *)(uintptr_t)param_4;
    self->status_reg = (UsbEpStatusReg *)(uintptr_t)param_5;
    self->dma = (UsbDmaChannel *)0x0;
    self->xfer_buf = (int *)0x0;
    self->max_pkt_size = *(uint32_t *)(iVar1 + 0x105b7280/*ROM*/);
    self->fs_max_pkt = *(uint32_t *)(iVar1 + 0x105b7278/*ROM*/);
    self->hs_max_pkt = *(uint32_t *)(iVar1 + 0x105b7280/*ROM*/);
    self->xfer_status = 0;
  }
  return self;
}

/* @k10d cls_105b7288_delete @ 0x104ac07a
 * name: verified (structural evidence: stores vtable 0x105b7288 to *this; heap_free(this) under (param_2 & 1))
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7288 (vtable 0x105b7288): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7288 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_tx_ep_delete(UsbTxEp *self,uint param_2)

{
  if (self != (UsbTxEp *)0x0) {
    self->base.field_0x0 = 0x105b7288/*ROM*/;
    usb_tx_ep_base_delete((UsbTxEpBase *)(uintptr_t)(&self->base),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d reset_and_unlink_list_nodes @ 0x104ac0b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Clears a status field, frees a pointer at offset 0x20, and unlinks two doubly-linked
 *   list nodes at offsets 0x18 and 0x1c.
 * summary:
 *   The function zeroes the 4-byte field at param_1+0x24. If the pointer at param_1+0x20 is
 *   non-null, it calls init_struct_with_two_helpers on it, likely freeing or destroying
 *   that object. It then calls call_helper_with_param_and_field5 on the pointer at
 *   param_1+0x18, and manually updates the next/prev pointers of the nodes at param_1+0x18
 *   and param_1+0x1c to bypass them in a linked list. Finally, it zeroes the field at
 *   param_1+0x34 and returns 1.
 * @end */
uint32_t usb_tx_ep_reset(UsbTxEp *self)

{
  self->xfer_buf = (int *)0x0;
  if (self->dma != (UsbDmaChannel *)0x0) {
    usb_dma_channel_reset_all(self->dma);
  }
  usb_ep_ctrl_reg_apply_default(self->ctrl_reg);
  *(uint32_t *)self->ctrl_reg->base.field_0x0 = self->ctrl_reg->base.field_0x4;
  *(uint32_t *)self->status_reg->base.field_0x0 = self->status_reg->base.field_0x4;
  self->xfer_status = 0;
  return 1;
}

/* @k10d invoke_virtual_slot_5_and_copy_field_104ac0fe @ 0x104ac0fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 211_settings_manager (unit names are model-proposed)
 * @end */
void usb_tx_ep_on_speed_change(UsbTxEp *self,int param_2)

{
  (((vtbl_entry*)(self->base.field_0x0))[5].fn)
            ((int)self + (int)((vtbl_entry*)(self->base.field_0x0))[5].adj,param_2);
  self->max_pkt_size = self->hs_max_pkt;
  if (param_2 == 1) {
    self->max_pkt_size = self->fs_max_pkt;
  }
  return;
}

/* @k10d evaluate_state_transition_flags @ 0x104ac132
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks bit flags in linked objects and updates state fields based on conditional logic.
 * summary:
 *   The function reads pointers from offsets 0x14, 0x18, 0x1c, and 0x20 of the input
 *   object. It performs bitwise AND operations on values pointed to by these pointers
 *   against specific offsets within the linked structures. Depending on the results, it
 *   calls merge_masked_word_fields with various parameters and updates fields at offsets
 *   0x24 and 0x34 of the input object. It returns 1 if a specific state transition occurs,
 *   otherwise 0.
 * @end */
/* WARNING: Instruction at (ram,0x104ac1fc) overlaps instruction at (ram,0x104ac1fa)
    */

uint32_t usb_tx_ep_on_irq(UsbTxEp *self)

{
  uint32_t *puVar1;
  uint uVar2;
  int iVar3;
  uint *puVar4;
  uint32_t *puVar5;
  int iVar6;
  uint uVar7;
  uint32_t uVar8;
  int iVar9;
  
  puVar1 = (uint32_t *)self->status_reg;
  uVar8 = 0;
  puVar4 = (uint *)*puVar1;
  puVar5 = (uint32_t *)self->ctrl_reg;
  uVar7 = puVar5[0xe];
  if ((*puVar4 & puVar1[8]) == 0 || (*(uint *)*puVar5 & uVar7) != 0) {
    if ((self->dma != (UsbDmaChannel *)0x0) && ((*puVar4 & puVar1[0xb]) != 0)) {
      usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)(puVar1),0,puVar1[0xb]);
      puVar1 = (uint32_t *)self->ctrl_reg;
      if ((*(uint *)*puVar1 & puVar1[0x11]) == 0) {
        usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)(puVar1),puVar1[0xd],puVar1[0xb] | puVar1[0xd]);
        uVar7 = ((uint32_t *)self->ctrl_reg)[0x11];
        usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)self->ctrl_reg),uVar7,uVar7);
        usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)self->status_reg),0,((uint32_t *)self->status_reg)[0xb]);
        uVar8 = 1;
        usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)self->status_reg),0,((uint32_t *)self->status_reg)[7]);
        usb_dma_channel_reset_tx(self->dma);
        self->xfer_buf = (int *)0x0;
        self->xfer_status = 2;
      }
    }
  }
  else if ((*puVar4 & puVar1[6]) != 0) {
    puVar1 = (uint32_t *)self->cmd_reg;
    uVar2 = (*(uint *)*puVar1 & puVar1[5]) >> (puVar1[6] & 0x1f);
    usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)(puVar5),uVar7,uVar7);
    iVar6 = (int)self->xfer_buf;
    if (iVar6 == 0) {
      if (uVar2 == 0) {
        self->xfer_status = 2;
        uVar8 = 1;
      }
    }
    else if ((uVar2 == 0) || ((iVar9 = *(int *)(iVar6 + 4), iVar3 = *(int *)(iVar6 + 0xc), iVar6 = usb_xfer_buf_write_from_fifo((UsbXferBuf *)(uintptr_t)((int *)(iVar6)),(uint32_t *)(self->fifo_reg),(uint)(uVar2)), iVar9 - iVar3 != iVar6 && (self->max_pkt_size <= uVar2)))) {
      usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)self->ctrl_reg),0,((uint32_t *)self->ctrl_reg)[0xe]);
    }
    else {
      self->xfer_buf = (int *)0x0;
      self->xfer_status = 2;
      uVar8 = 1;
    }
    uVar7 = ((uint32_t *)self->status_reg)[6];
    usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)self->status_reg),uVar7,uVar7);
  }
  return uVar8;
}

/* @k10d set_state_flag_and_dispatch @ 0x104ac2da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a state flag at offset 0x34 of an object and calls a helper based on a boolean
 *   parameter.
 * summary:
 *   Checks if the integer at param_1 + 0x34 is zero. If so, it sets this field to 0 and
 *   calls call_seventh_vtable_slot if param_2 is 0, or sets it to 1 and calls
 *   store_and_dispatch_buffer_update with param_1 and param_3 if param_2 is non-zero.
 *   Returns 4, 1, or 5 depending on the path taken. The callees are unnamed, so the
 *   specific subsystem is unknown.
 * @end */
uint32_t usb_tx_ep_submit(UsbTxEp *self,int param_2,int *param_3)

{
  uint32_t uVar1;
  
  if (self->xfer_status == 0) {
    if (param_2 == 0) {
      self->xfer_status = 0;
      uVar1 = 4;
      usb_tx_ep_abort(self);
    }
    else {
      self->xfer_status = 1;
      usb_tx_ep_start_xfer(self,param_3);
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 5;
  }
  return uVar1;
}

/* @k10d FUN_104ac30e @ 0x104ac30e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 211_settings_manager (address-natural: after set_state_flag_and_dispatch 0x104ac2da)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_tx_ep_take_status(UsbTxEp *self)

{
  uint32_t uVar1;
  
  uVar1 = self->xfer_status;
  self->xfer_status = 0;
  return uVar1;
}

/* @k10d store_and_dispatch_buffer_update @ 0x104ac31a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 211_settings_manager (unit names are model-proposed)
 * @end */
void usb_tx_ep_start_xfer(UsbTxEp *self,int *param_2)

{
  uint uVar1;
  
  self->xfer_buf = param_2;
  if (((param_2 == (int *)0x0) || (self->dma == (UsbDmaChannel *)0x0)) ||
     (uVar1 = param_2[1] - param_2[3], uVar1 <= self->max_pkt_size)) {
    usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)self->ctrl_reg),0,((uint32_t *)self->ctrl_reg)[0xe]);
  }
  else {
    usb_xfer_buf_advance_write((UsbXferBuf *)(uintptr_t)(param_2),uVar1);
    usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)self->status_reg),0,((uint32_t *)self->status_reg)[0xb]);
    usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)self->ctrl_reg),0,((uint32_t *)self->ctrl_reg)[0x11]);
    usb_dma_channel_start_tx(self->dma,self->fifo_reg,(uint32_t)(*self->xfer_buf),(int)(uVar1));
  }
  return;
}

/* @k10d call_seventh_vtable_slot @ 0x104ac3a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads the 8th pointer from a vtable at param_1+0x18 and invokes it with the pointer and
 *   its own value as arguments.
 * summary:
 *   The function dereferences the pointer at offset 0x18 of param_1 to obtain a vtable,
 *   then loads the 8th entry (index 7). It calls the function at that address, passing the
 *   vtable pointer and the loaded value as the first two arguments. The callee
 *   merge_masked_word_fields is not named, so the specific subsystem role is not
 *   determinable from the provided information.
 * @end */
void usb_tx_ep_abort(UsbTxEp *self)

{
  uint uVar1;
  
  uVar1 = ((uint32_t *)self->ctrl_reg)[7];
  usb_reg_bitfield_write_masked((UsbRegBitfield *)(uintptr_t)((uint32_t *)self->ctrl_reg),uVar1,uVar1);
  return;
}

/* @k10d copy_two_words_to_sram @ 0x104ac3bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 211_settings_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t usb_tx_ep_init_table(uint32_t param_1)

{
  _DAT_800491a0/*SDRAM*/ = _DAT_105b8d14/*ROM*/;
  _DAT_800491a4/*SDRAM*/ = _DAT_105b8d18/*ROM*/;
  return param_1;
}
