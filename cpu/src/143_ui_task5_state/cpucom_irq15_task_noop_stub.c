/* @k10d empty_stub_1046720e @ 0x1046720e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 143_ui_task5_state (address-natural: after invoke_virtual_slot_3_on_nested_object_104671e6 0x104671e6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t cpucom_irq15_task_noop_stub(uint32_t raw_self)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)raw_self;
}
