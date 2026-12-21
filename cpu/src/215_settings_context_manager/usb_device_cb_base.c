#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_device_cb_base.h"

/* @k10d cls_105b82fc_new @ 0x104b4796
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b82fc; returns param_1)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b82fc (vtable 0x105b82fc, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b82fc; returns param_1
 * @end */
void usb_device_cb_base_new(UsbDeviceCbBase *self)
{
  if ((self != (UsbDeviceCbBase *)0x0) ||
     (self = (UsbDeviceCbBase *)heap_alloc((void *)4), self != (UsbDeviceCbBase *)0x0)) {
    self->vtable = 0x105b82fc/*ROM*/;
  }
  return;
}

/* @k10d cls_105b82fc_delete @ 0x104b47b6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b82fc: resets the vtable and frees the object when
 *   the heap flag bit 0 is set.
 * summary:
 *   Sets the object's first word to its own vtable address 0x105b82fc, then calls heap_free
 *   on the object if param_2 bit 0 is set. This matches the standard C++ deleting-
 *   destructor idiom (store vtable, free if heap-allocated). It is virtual slot 10 of
 *   cls_105b82fc and is invoked by the deleting destructor of cls_105b7f68.
 * @end */
void usb_device_cb_base_delete(UsbDeviceCbBase *self, uint param_2)
{
  if ((self != (UsbDeviceCbBase *)0x0) && (self->vtable = 0x105b82fc/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d return_0_stub_104b47d6 @ 0x104b47d6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 215_settings_context_manager (address-natural: after cls_105b82fc_delete 0x104b47b6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_device_cb_base_default_zero(void)

{
  return 0;
}

/* @k10d empty_stub_104b47da @ 0x104b47da
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 215_settings_context_manager (address-natural: after cls_105b82fc_delete 0x104b47b6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_device_cb_base_noop_1(UsbDeviceCbBase *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)(uintptr_t)self;
}

/* @k10d empty_stub_104b47dc @ 0x104b47dc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 215_settings_context_manager (address-natural: after cls_105b82fc_delete 0x104b47b6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_device_cb_base_noop_2(UsbDeviceCbBase *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)(uintptr_t)self;
}

/* @k10d empty_stub_104b47de @ 0x104b47de
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 215_settings_context_manager (address-natural: after cls_105b82fc_delete 0x104b47b6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_device_cb_base_noop_3(UsbDeviceCbBase *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)(uintptr_t)self;
}

/* @k10d empty_stub_104b47e0 @ 0x104b47e0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 215_settings_context_manager (address-natural: after cls_105b82fc_delete 0x104b47b6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_device_cb_base_noop_4(UsbDeviceCbBase *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)(uintptr_t)self;
}

/* @k10d empty_stub_104b47e2 @ 0x104b47e2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 215_settings_context_manager (address-natural: after cls_105b82fc_delete 0x104b47b6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_device_cb_base_noop_5(UsbDeviceCbBase *self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)(uintptr_t)self;
}
