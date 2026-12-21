#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_ep_base.h"
#include "usb_rx_ep_base.h"

/* @k10d cls_105b7498_new @ 0x104ad138
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b7498; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7498 (vtable 0x105b7498, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b7498; returns param_1
 * @end */
UsbRxEpBase * usb_rx_ep_base_new(UsbRxEpBase *self,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  
  if ((self != (UsbRxEpBase *)0x0) ||
     (self = (UsbRxEpBase *)heap_alloc((void *)0x10), self != (UsbRxEpBase *)0x0)) {
    usb_ep_base_new((UsbEpBase *)self);
    self->vtable = 0x105b7498/*ROM*/;
    self->num_speeds = param_2;
    self->cur_speed = 1;
    uVar3 = heap_alloc_2(param_2 << 1);
    self->max_pkt_table = (uint16_t *)(uintptr_t)uVar3;
    if (0 < param_2) {
      iVar4 = param_2 + -3;
      iVar1 = 0;
      if (2 < iVar4) {
        do {
          *(uint16_t *)(iVar1 + (int)self->max_pkt_table) = *(uint16_t *)(iVar1 + param_3);
          iVar2 = iVar1 + 4;
          *(uint16_t *)(iVar1 + 2 + (int)self->max_pkt_table) = *(uint16_t *)(iVar1 + 2 + param_3);
          iVar1 = iVar1 + 6;
          iVar4 = iVar4 + -3;
          *(uint16_t *)(iVar2 + (int)self->max_pkt_table) = *(uint16_t *)(iVar2 + param_3);
        } while (-1 < iVar4);
      }
      for (iVar4 = iVar4 + 2; -1 < iVar4; iVar4 = iVar4 + -1) {
        *(uint16_t *)(iVar1 + (int)self->max_pkt_table) = *(uint16_t *)(iVar1 + param_3);
        iVar1 = iVar1 + 2;
      }
    }
  }
  return self;
}

/* @k10d cls_105b7498_delete @ 0x104ad1d6
 * name: verified (structural evidence: stores vtable 0x105b7498 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7498 (vtable 0x105b7498): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7498 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_rx_ep_base_delete(UsbRxEpBase *self,uint param_2)

{
  if (self != (UsbRxEpBase *)0x0) {
    self->vtable = 0x105b7498/*ROM*/;
    heap_free_2((void *)self->max_pkt_table);
    self->max_pkt_table = (uint16_t *)0x0;
    usb_ep_base_delete((UsbEpBase *)self, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d invoke_virtual_slot_5_104ad21e @ 0x104ad21e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_rx_ep_base_set_speed(UsbRxEpBase *self,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((0 < param_2) && (param_2 <= self->num_speeds)) {
    uVar1 = (((vtbl_entry*)(self->vtable))[5].fn)
                      ((int)self + (int)((vtbl_entry*)(self->vtable))[5].adj,param_2);
    self->cur_speed = param_2;
  }
  return uVar1;
}

/* @k10d FUN_104ad250 @ 0x104ad250
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 46 bytes)
 * unit: 213_settings_manager (address-natural: after invoke_virtual_slot_5_104ad21e 0x104ad21e)
 * purpose:
 *   Reached from the candidate only through 2 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t usb_rx_ep_base_get_max_pkt(UsbRxEpBase *self,int param_2)

{
  uint16_t uVar1;
  
  uVar1 = 0;
  if (param_2 == 0) {
    uVar1 = self->max_pkt_table[self->cur_speed + -1];
  }
  else if (param_2 <= self->num_speeds) {
    uVar1 = self->max_pkt_table[param_2 + -1];
  }
  return uVar1;
}
