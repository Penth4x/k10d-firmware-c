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
cls_105b81b0 * usb_pipe_pair_new(cls_105b8160 *param_1)

{
  if ((param_1 != (cls_105b8160 *)0x0) ||
     (param_1 = (cls_105b8160 *)heap_alloc((void *)0xc), (cls_105b81b0 *)param_1 != (cls_105b81b0 *)0x0)) {
    usb_pipe_pair_base_new((cls_105b81b0 *)param_1);
    ((cls_105b81b0 *)param_1)->field_0x0 = 0x105b8160/*ROM*/;
    ((cls_105b81b0 *)param_1)->field1_0x4 = 0;
    ((cls_105b81b0 *)param_1)->field2_0x8 = 0;
  }
  return (cls_105b81b0 *)param_1;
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
void usb_pipe_pair_delete(cls_105b8160 *param_1,uint param_2)

{
  if (param_1 != (cls_105b8160 *)0x0) {
    param_1->field_0x0 = 0x105b8160/*ROM*/;
    param_1->field_0x8 = 0;
    param_1->field_0x4 = 0;
    usb_pipe_pair_base_delete(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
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
uint32_t usb_pipe_pair_noop_1(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d check_two_virtual_slots @ 0x104b3c84
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
uint32_t usb_pipe_pair_reset(cls_105b8160 *param_1)

{
  int *piVar1;
  int iVar2;
  uint32_t uVar3;
  
  piVar1 = (int *)param_1->field_0x8;
  uVar3 = 1;
  if ((piVar1 != (int *)0x0) &&
     (iVar2 = (((vtbl_entry*)(*piVar1))[5].fn)((int)((vtbl_entry*)(*piVar1))[5].adj + (int)piVar1),
     iVar2 == 0)) {
    uVar3 = 0;
  }
  piVar1 = (int *)param_1->field_0x4;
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
void usb_pipe_pair_rx_start(cls_105b8160 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[6].fn)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[6].adj);
  return;
}

/* @k10d invoke_virtual_slot_seven_104b3cee @ 0x104b3cee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_pipe_pair_rx_poll(cls_105b8160 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[7].fn)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[7].adj);
  return;
}

/* @k10d invoke_virtual_slot_13_104b3d08 @ 0x104b3d08
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_pipe_pair_tx_start(cls_105b8160 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x8;
  (((vtbl_entry*)(iVar1))[6].fn)((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[6].adj);
  return;
}

/* @k10d invoke_virtual_slot_seven_104b3d24 @ 0x104b3d24
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_pipe_pair_tx_poll(cls_105b8160 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x8;
  (((vtbl_entry*)(iVar1))[7].fn)((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[7].adj);
  return;
}

/* @k10d empty_stub_104b3d40 @ 0x104b3d40
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 215_settings_context_manager (address-natural: after invoke_virtual_slot_seven_104b3d24 0x104b3d24)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_pipe_pair_noop_2(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
