#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_hdc_ctrl_base.h"
#include "usb_hdc_ctrl.h"

/* @k10d cls_105b71d4_new @ 0x104ab320
 * name: verified (structural evidence: heap_alloc(0x54) when NULL; stores vtable 0x105b71d4; returns param_1)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b71d4 (vtable 0x105b71d4, 0x54 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x54) when NULL; stores vtable 0x105b71d4; returns param_1
 * @end */
UsbHdcCtrl * usb_hdc_ctrl_new(UsbHdcCtrl *self,uint8_t param_2,uint8_t param_3)

{
  if ((self != (UsbHdcCtrl *)0x0) ||
     (self = (UsbHdcCtrl *)heap_alloc((void *)0x54), self != (UsbHdcCtrl *)0x0)) {
    usb_hdc_ctrl_base_new((UsbHdcCtrlBase *)(uintptr_t)((cls_105b73a8 *)self));
    self->vtable = 0x105b71d4/*ROM*/;
    self->vtable_irq = 0x105b7224/*ROM*/;
    self->num_ctrl_eps = param_2;
    self->num_data_eps = param_3;
    self->bus_reset_seen = 0;
    self->connected = 0;
    self->speed = 0;
    self->ctrl_eps = (int **)0x0;
    self->data_eps = (int **)0x0;
    self->reg_conf = uRam105b8cac;
    self->reg_mode = uRam105b8cb0;
    self->reg_ints = uRam105b8cb4;
    self->reg_epinten = uRam105b8cb8;
    self->reg_epints = uRam105b8cbc;
    self->reg_f0 = uRam105b8ce4;
    self->ep_buf_regs[0] = uRam105b8d1c;
    self->ep_buf_regs[1] = uRam105b8d20;
    self->ep_buf_regs[2] = uRam105b8d24;
    self->ep_buf_regs[3] = uRam105b8d28;
    self->ep_buf_regs[4] = uRam105b8d2c;
    self->ep_buf_table = (uint32_t *)0x0;
  }
  return self;
}

/* @k10d cls_105b71d4_delete @ 0x104ab40c
 * name: verified (structural evidence: stores vtable 0x105b71d4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b71d4 (vtable 0x105b71d4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b71d4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_hdc_ctrl_delete(UsbHdcCtrl *self,uint param_2)

{
  if (self != (UsbHdcCtrl *)0x0) {
    self->vtable = 0x105b71d4/*ROM*/;
    self->vtable_irq = 0x105b7224/*ROM*/;
    usb_hdc_ctrl_base_delete((UsbHdcCtrlBase *)(uintptr_t)((cls_105b73a8 *)self),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d allocate_buffer_arrays @ 0x104ab44e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 210_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_hdc_ctrl_alloc_ep_arrays(UsbHdcCtrl *self)

{
  uint32_t uVar1;
  uint32_t *puVar2;
  
  uVar1 = 0;
  if ((self->num_ctrl_eps < 3) && (self->num_data_eps < 4)) {
    uVar1 = heap_alloc_2((uint)self->num_ctrl_eps << 2);
    self->ctrl_eps = (int **)(uintptr_t)uVar1;
    uVar1 = heap_alloc_2((uint)self->num_data_eps << 2);
    self->data_eps = (int **)(uintptr_t)uVar1;
    puVar2 = (uint32_t *)heap_alloc_2(0x14);
    self->ep_buf_table = puVar2;
    puVar2[0] = self->ep_buf_regs[0];
    self->ep_buf_table[1] = self->ep_buf_regs[1];
    self->ep_buf_table[2] = self->ep_buf_regs[2];
    self->ep_buf_table[3] = self->ep_buf_regs[3];
    self->ep_buf_table[4] = self->ep_buf_regs[4];
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d set_object_flag_bits_104ab4d4 @ 0x104ab4d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets specific bit fields in four 32-bit words at offsets 0x24-0x30 of a passed object.
 * summary:
 *   The function takes a pointer to an object and performs bitwise OR/AND operations on
 *   four consecutive 32-bit fields. It sets the upper byte (0xff000000) at offset 0x28,
 *   clears the upper byte at offset 0x2c, sets the lower nibble (0xf) at offset 0x30, and
 *   sets bit 2 (value 4) at offset 0x24. It returns 1. No callees are present, and the
 *   specific meaning of these flags is not determinable from the code alone.
 * @end */
uint32_t usb_hdc_ctrl_enable_irqs(UsbHdcCtrl *self)

{
  *(uint *)self->reg_mode = *(uint *)self->reg_mode | 0xff000000;
  *(uint *)self->reg_ints = *(uint *)self->reg_ints & 0xffffff;
  *(uint *)self->reg_epinten = *(uint *)self->reg_epinten | 0xf;
  *(uint *)self->reg_conf = *(uint *)self->reg_conf | 4;
  return 1;
}

/* @k10d zero_and_release_three_buffers @ 0x104ab510
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes the contents of up to three heap buffers pointed to by object fields and
 *   releases each via a common helper.
 * summary:
 *   The function checks three pointer fields in the object (offsets 0x50, 0x20, 0x1c). For
 *   each non-null pointer, it clears a number of 4-byte words (5 for the first, or the
 *   count stored in adjacent byte fields 0x15/0x14 for the others) and then calls
 *   heap_free_2 on the pointer, which appears to be a deallocation or release routine. This
 *   is a cleanup/destructor-like operation for a class holding multiple dynamic arrays.
 * @end */
void usb_hdc_ctrl_free_ep_arrays(UsbHdcCtrl *self)

{
  uint uVar1;
  
  if (self->ep_buf_table != (uint32_t *)0x0) {
    uVar1 = 0;
    do {
      self->ep_buf_table[uVar1] = 0;
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < 5);
    heap_free_2((void *)self->ep_buf_table);
  }
  if (self->data_eps != (int **)0x0) {
    uVar1 = 0;
    if (self->num_data_eps != 0) {
      do {
        self->data_eps[uVar1] = (int *)0x0;
        uVar1 = uVar1 + 1 & 0xff;
      } while (uVar1 < self->num_data_eps);
    }
    heap_free_2((void *)self->data_eps);
  }
  if (self->ctrl_eps != (int **)0x0) {
    uVar1 = 0;
    if (self->num_ctrl_eps != 0) {
      do {
        self->ctrl_eps[uVar1] = (int *)0x0;
        uVar1 = uVar1 + 1 & 0xff;
      } while (uVar1 < self->num_ctrl_eps);
    }
    heap_free_2((void *)self->ctrl_eps);
  }
  return;
}

/* @k10d check_and_handle_condition @ 0x104ab5b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a check function and invokes a handler if the check returns zero.
 * summary:
 *   The function takes a single object pointer, passes it to process_event_flags, and if
 *   the result is 0, calls dispatch_pending_event_flags_104ab7f0 with the same pointer. It
 *   is virtual slot 9 of cls_105b71d4. The specific roles of the callees are unknown, so
 *   the behavior is described mechanically as a conditional dispatch based on a status
 *   check.
 * @end */
void usb_hdc_ctrl_on_irq(UsbHdcCtrl *self)

{
  int iVar1;
  
  iVar1 = usb_hdc_ctrl_handle_bus_irq(self);
  if (iVar1 == 0) {
    usb_hdc_ctrl_handle_ep_irqs(self);
  }
  return;
}

/* @k10d dispatch_virtual_slot_5 @ 0x104ab5c8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 5 of an object and conditionally calls two helpers based on the
 *   result.
 * summary:
 *   The function performs a virtual call to slot 5 (offset 0x3c) of the object pointed to
 *   by param_1. If the result is zero, it modifies flags at offsets 0x24 and 0x28, then
 *   calls check_flag_match_in_array twice with different parameters. If the second call
 *   fails, it updates flags, calls another virtual method (slot 2), calls
 *   clear_object_flags, and sets a flag at offset 0x17. Returns the value at offset 0x17.
 * @end */
uint8_t usb_hdc_ctrl_connect(UsbHdcCtrl *self,int param_2)

{
  uint uVar1;
  int iVar2;
  uint *puVar3;
  uint *puVar4;
  uint32_t auStack_18[1];
  
  puVar4 = (uint *)auStack_18;
  iVar2 = (((vtbl_entry*)(self->vtable))[7].fn)
                    ((uint8_t *)self + ((vtbl_entry*)(self->vtable))[7].adj,param_2);
  if (iVar2 == 0) {
    self->bus_reset_seen = 0;
    *(uint *)self->reg_mode = *(uint *)self->reg_mode & 0xffffbfff;
    *(uint *)self->reg_conf = *(uint *)self->reg_conf | 8;
    puVar3 = (uint *)self->reg_conf;
    *puVar4 = 0xffffffff;
    iVar2 = usb_hdc_ctrl_poll_reg_bits(self,puVar3,0,8,*puVar4);
    if (iVar2 != 0) {
      *(uint *)self->reg_mode = *(uint *)self->reg_mode & 0xffffbfff;
      puVar3 = (uint *)self->reg_ints;
      *puVar4 = 0xffffffff;
      iVar2 = usb_hdc_ctrl_poll_reg_bits(self,puVar3,0,0x8000,*puVar4);
      if (iVar2 != 0) {
        uVar1 = *(uint *)self->reg_mode & 0xfffffffc;
        if (param_2 == 1) {
          uVar1 = uVar1 | 1;
        }
        *(uint *)self->reg_mode = uVar1;
        (((vtbl_entry*)(self->vtable))[3].fn)
                  ((uint8_t *)self + ((vtbl_entry*)(self->vtable))[3].adj,0);
        usb_hdc_ctrl_apply_speed_and_unmask(self,param_2);
        self->connected = 1;
        *(uint *)self->reg_mode = *(uint *)self->reg_mode & 0xffffffdf;
      }
    }
  }
  return self->connected;
}

/* @k10d set_object_flags_and_call_virtual @ 0x104ab68e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets two bits in a flag word at offset 0x28, invokes a virtual method, calls a helper,
 *   and clears fields at 0x16-0x18.
 * summary:
 *   The function ORs 0x20 and later 0x4000 into the uint at param_1+0x28. It performs a
 *   virtual call through the vtable pointer at param_1+4 (slot at offset 0x1c) with
 *   argument 0, then calls invoke_virtual_on_two_object_lists with param_1 and 0. Finally
 *   it zeroes the 4-byte field at 0x18 and the two bytes at 0x16 and 0x17, returning 1. The
 *   specific subsystem role is not determinable from the pseudocode and the single unnamed
 *   callee.
 * @end */
uint32_t usb_hdc_ctrl_disconnect(UsbHdcCtrl *self)

{
  *(uint *)self->reg_mode = *(uint *)self->reg_mode | 0x20;
  (((vtbl_entry*)(self->vtable))[3].fn)
            ((uint8_t *)self + ((vtbl_entry*)(self->vtable))[3].adj,0);
  usb_hdc_ctrl_notify_eps_speed(self,0);
  *(uint *)self->reg_mode = *(uint *)self->reg_mode | 0x4000;
  self->speed = 0;
  self->bus_reset_seen = 0;
  self->connected = 0;
  return 1;
}

/* @k10d read_byte_at_offset_0x17 @ 0x104ab6de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 210_settings_manager (unit names are model-proposed)
 * @end */
uint8_t usb_hdc_ctrl_is_connected(UsbHdcCtrl *self)

{
  return self->connected;
}

/* @k10d query_virtual_state_flag @ 0x104ab6e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 210_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_hdc_ctrl_get_speed(UsbHdcCtrl *self)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = (((vtbl_entry*)(self->vtable))[7].fn)
                    ((uint8_t *)self + ((vtbl_entry*)(self->vtable))[7].adj);
  if ((iVar1 != 0) && (uVar2 = 1, (*(uint *)self->reg_ints & 0x30000) != 0x10000)) {
    uVar2 = 2;
  }
  return uVar2;
}

/* @k10d check_flag_match_in_array @ 0x104ab722
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 210_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_hdc_ctrl_poll_reg_bits(UsbHdcCtrl *self,uint *param_2,uint param_3,uint param_4,uint param_5)

{
  uint uVar1;
  
  (void)self;
  uVar1 = 0;
  if (param_5 != 0) {
    do {
      if ((param_3 & param_4) == (*(const volatile uint *)param_2 & param_4)) {
        return 1;
      }
      uVar1 = uVar1 + 1;
    } while (uVar1 < param_5);
  }
  return 0;
}

/* @k10d process_event_flags @ 0x104ab748
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 210_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_hdc_ctrl_handle_bus_irq(UsbHdcCtrl *self)

{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  uint *puVar4;
  
  puVar4 = (uint *)self->reg_ints;
  uVar3 = *puVar4;
  uVar1 = 0;
  *puVar4 = *puVar4 & (uVar3 & 0x18000000 ^ 0xffffffff) & 0x18000000;
  if ((uVar3 & 0x10000000/*ROM*/) != 0) {
    iVar2 = (((vtbl_entry*)(self->vtable))[8].fn)
                      ((int)((vtbl_entry*)(self->vtable))[8].adj + (int)self);
    usb_hdc_ctrl_apply_speed_and_unmask(self,iVar2);
    if (self->bus_reset_seen == 0) {
      self->bus_reset_seen = 1;
      usb_hdc_ctrl_base_notify_slot5((UsbHdcCtrlBase *)(uintptr_t)(self),iVar2);
      uVar1 = 1;
    }
    else {
      usb_hdc_ctrl_base_notify_slot2((UsbHdcCtrlBase *)(uintptr_t)((uint32_t)self),iVar2);
      uVar1 = 1;
    }
  }
  if ((uVar3 & 0x8000000) != 0) {
    iVar2 = *self->ctrl_eps[0];
    iVar2 = (((vtbl_entry*)(iVar2))[3].fn)
                      ((int)self->ctrl_eps[0] + (int)((vtbl_entry*)(iVar2))[3].adj);
    if (iVar2 != 0) {
      usb_hdc_ctrl_base_notify_slot7((UsbHdcCtrlBase *)(uintptr_t)(self));
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d dispatch_pending_event_flags_104ab7f0 @ 0x104ab7f0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a 4-bit status mask and invokes specific handlers for each set bit if the
 *   associated object's virtual check returns non-zero.
 * summary:
 *   The function reads a status word from offset 0x34 of the input object. For each of the
 *   four low bits (0x1, 0x2, 0x4, 0x8), it performs a virtual call on an associated object
 *   (stored at offsets 0x1c or 0x20) to verify a condition. If the condition is met, it
 *   calls a corresponding handler function (invoke_virtual_slot_7_104acd80,
 *   invoke_virtual_slot_12_104ace0c, invoke_virtual_slot_11_104acdf0, or
 *   invoke_virtual_slot_15_104ace44). It returns 1 if any bit was set and the condition
 *   passed, otherwise 0. The specific camera subsystem (e.g., AF, AE, SR) is not
 *   identifiable from the generic virtual call structure and unknown callees.
 * @end */
uint32_t usb_hdc_ctrl_handle_ep_irqs(UsbHdcCtrl *self)

{
  int *piVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  
  uVar2 = 0;
  uVar3 = *(uint *)self->reg_epints;
  if ((uVar3 & 0xf) != 0) {
    uVar2 = 1;
    if ((uVar3 & 1) != 0) {
      iVar4 = *self->ctrl_eps[0];
      iVar4 = (((vtbl_entry*)(iVar4))[3].fn)
                        ((int)self->ctrl_eps[0] + (int)((vtbl_entry*)(iVar4))[3].adj);
      if (iVar4 == 0) {
        iVar4 = *self->data_eps[0];
        iVar4 = (((vtbl_entry*)(iVar4))[3].fn)
                          ((int)self->data_eps[0] + (int)((vtbl_entry*)(iVar4))[3].adj);
        if (iVar4 == 0) {
          uVar2 = 0;
        }
        else {
          usb_hdc_ctrl_base_notify_slot8((UsbHdcCtrlBase *)(uintptr_t)(self));
        }
      }
      else {
        usb_hdc_ctrl_base_notify_slot7((UsbHdcCtrlBase *)(uintptr_t)(self));
      }
    }
    if ((uVar3 & 2) != 0) {
      piVar1 = self->data_eps[1];
      iVar4 = *piVar1;
      iVar4 = (((vtbl_entry*)(iVar4))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(iVar4))[3].adj);
      if (iVar4 == 0) {
        uVar2 = 0;
      }
      else {
        usb_hdc_ctrl_base_notify_slot12((UsbHdcCtrlBase *)(uintptr_t)(self));
      }
    }
    if ((uVar3 & 4) != 0) {
      piVar1 = self->ctrl_eps[1];
      iVar4 = *piVar1;
      iVar4 = (((vtbl_entry*)(iVar4))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(iVar4))[3].adj);
      if (iVar4 == 0) {
        uVar2 = 0;
      }
      else {
        usb_hdc_ctrl_base_notify_slot11((UsbHdcCtrlBase *)(uintptr_t)(self));
      }
    }
    if ((uVar3 & 8) != 0) {
      piVar1 = self->data_eps[2];
      iVar4 = *piVar1;
      iVar4 = (((vtbl_entry*)(iVar4))[3].fn)((int)piVar1 + (int)((vtbl_entry*)(iVar4))[3].adj);
      if (iVar4 == 0) {
        uVar2 = 0;
      }
      else {
        usb_hdc_ctrl_base_notify_slot15((UsbHdcCtrlBase *)(uintptr_t)(self));
      }
    }
  }
  return uVar2;
}

/* @k10d clear_object_flags @ 0x104ab900
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper on the object then clears specific bits in two flag words at offsets
 *   0x28 and 0x30.
 * summary:
 *   The function first invokes update_state_and_copy_table with the object pointer and an
 *   integer parameter. It then performs bitwise AND operations on two 32-bit values located
 *   at offsets 0x28 and 0x30 within the object structure, clearing bit 23 (mask 0xe7ffffff)
 *   and the lower four bits (mask 0xfffffff0) respectively. It returns 1 to indicate
 *   success.
 * @end */
uint32_t usb_hdc_ctrl_apply_speed_and_unmask(UsbHdcCtrl *self,int param_2)

{
  usb_hdc_ctrl_set_speed(self,param_2);
  *(uint *)self->reg_mode = *(uint *)self->reg_mode & 0xe7ffffff;
  *(uint *)self->reg_epinten = *(uint *)self->reg_epinten & 0xfffffff0;
  return 1;
}

/* @k10d update_state_and_copy_table @ 0x104ab92e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 210_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_set_speed(UsbHdcCtrl *self,int param_2)

{
  byte bVar1;
  uint32_t *puVar2;
  uint32_t *puVar3;
  
  if (self->speed != param_2) {
    self->speed = param_2;
    if (param_2 != 0) {
      *(uint *)self->reg_conf = *(uint *)self->reg_conf | 0x10000;
      puVar2 = (uint32_t *)((uint)(param_2 != 1) * 0x14 + 0x105b71ac/*ROM*/);
      puVar3 = (uint32_t *)(uintptr_t)self->ep_buf_table[0];
      bVar1 = 0;
      do {
        *puVar3 = *puVar2;
        puVar3 = puVar3 + 1;
        bVar1 = bVar1 + 1;
        puVar2 = puVar2 + 1;
      } while (bVar1 < 5);
      *(uint *)self->reg_conf = *(uint *)self->reg_conf & 0xfffeffff;
    }
    usb_hdc_ctrl_notify_eps_speed(self,param_2);
  }
  return;
}

/* @k10d invoke_virtual_on_two_object_lists @ 0x104ab992
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 210_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_notify_eps_speed(UsbHdcCtrl *self,uint32_t param_2)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = 0;
  if (self->num_ctrl_eps != 0) {
    do {
      piVar1 = self->ctrl_eps[uVar2];
      iVar3 = *piVar1;
      (((vtbl_entry*)(iVar3))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(iVar3))[2].adj,param_2);
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < self->num_ctrl_eps);
  }
  uVar2 = 0;
  if (self->num_data_eps != 0) {
    do {
      piVar1 = self->data_eps[uVar2];
      iVar3 = *piVar1;
      (((vtbl_entry*)(iVar3))[2].fn)((int)piVar1 + (int)((vtbl_entry*)(iVar3))[2].adj,param_2);
      uVar2 = uVar2 + 1 & 0xff;
    } while (uVar2 < self->num_data_eps);
  }
  return;
}
