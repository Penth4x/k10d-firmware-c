#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_pipe_pair_base.h"
#include "usb_pipe_pair.h"

/* @k10d cls_105b8160_new @ 0x104b3c00
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b8160; returns param_1)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b8160 (vtable 0x105b8160, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b8160; returns param_1
 * @end */
UsbPipePair *usb_pipe_pair_new(UsbPipePair *self)
{
  if ((self != (UsbPipePair *)0x0) ||
     (self = (UsbPipePair *)heap_alloc((void *)0xc), self != (UsbPipePair *)0x0)) {
    usb_pipe_pair_base_new((UsbPipePairBase *)self);
    self->vtable = 0x105b8160/*ROM*/;
    self->rx_ep = (void *)0x0;
    self->tx_ep = (void *)0x0;
  }
  return self;
}

/* @k10d cls_105b8160_delete @ 0x104b3c3e
 * name: verified (structural evidence: stores vtable 0x105b8160 to *this; heap_free(this) under (param_2 & 1))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b8160 (vtable 0x105b8160): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b8160 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_pipe_pair_delete(UsbPipePair *self, uint param_2)
{
  if (self != (UsbPipePair *)0x0) {
    self->vtable = 0x105b8160/*ROM*/;
    self->tx_ep = (void *)0x0;
    self->rx_ep = (void *)0x0;
    usb_pipe_pair_base_delete((UsbPipePairBase *)self, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d return_1_stub_104b3c7e @ 0x104b3c7e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 215_settings_context_manager (address-natural: after cls_105b8160_delete 0x104b3c3e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_pipe_pair_stub_one(void)

{
  return 1;
}

/* @k10d empty_stub_104b3c82 @ 0x104b3c82
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 215_settings_context_manager (address-natural: after cls_105b8160_delete 0x104b3c3e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_pipe_pair_noop_1(UsbPipePair *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)(uintptr_t)self;
}

/* @k10d check_two_virtual_slots @ 0x104b3c84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
uint32_t usb_pipe_pair_reset(UsbPipePair *self)
{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;

  piVar1 = (int *)self->tx_ep;
  uVar3 = 1;
  if ((piVar1 != (int *)0x0) &&
     (iVar2 = (((vtbl_entry*)(*piVar1))[5].fn)((int)((vtbl_entry*)(*piVar1))[5].adj + (int)piVar1),
     iVar2 == 0)) {
    uVar3 = 0;
  }
  piVar1 = (int *)self->rx_ep;
  if ((piVar1 != (int *)0x0) &&
     (iVar2 = (((vtbl_entry*)(*piVar1))[5].fn)((int)((vtbl_entry*)(*piVar1))[5].adj + (int)piVar1),
     iVar2 == 0)) {
    uVar3 = 0;
  }
  return uVar3;
}

/* @k10d invoke_virtual_slot_13_104b3cd4 @ 0x104b3cd4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_pipe_pair_rx_start(UsbPipePair *self)
{
  int iVar1;

  iVar1 = *(int *)self->rx_ep;
  (((vtbl_entry*)(iVar1))[6].fn)((int)self->rx_ep + (int)((vtbl_entry*)(iVar1))[6].adj);
  return;
}

/* @k10d invoke_virtual_slot_seven_104b3cee @ 0x104b3cee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_pipe_pair_rx_poll(UsbPipePair *self)
{
  int iVar1;

  iVar1 = *(int *)self->rx_ep;
  (((vtbl_entry*)(iVar1))[7].fn)((int)self->rx_ep + (int)((vtbl_entry*)(iVar1))[7].adj);
  return;
}

/* @k10d invoke_virtual_slot_13_104b3d08 @ 0x104b3d08
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_pipe_pair_tx_start(UsbPipePair *self)
{
  int iVar1;

  iVar1 = *(int *)self->tx_ep;
  (((vtbl_entry*)(iVar1))[6].fn)((int)self->tx_ep + (int)((vtbl_entry*)(iVar1))[6].adj);
  return;
}

/* @k10d invoke_virtual_slot_seven_104b3d24 @ 0x104b3d24
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_pipe_pair_tx_poll(UsbPipePair *self)
{
  int iVar1;

  iVar1 = *(int *)self->tx_ep;
  (((vtbl_entry*)(iVar1))[7].fn)((int)self->tx_ep + (int)((vtbl_entry*)(iVar1))[7].adj);
  return;
}

/* @k10d empty_stub_104b3d40 @ 0x104b3d40
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 215_settings_context_manager (address-natural: after invoke_virtual_slot_seven_104b3d24 0x104b3d24)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_pipe_pair_noop_2(UsbPipePair *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)(uintptr_t)self;
}
