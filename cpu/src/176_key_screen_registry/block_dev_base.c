/* ---------------------------------------------------------------------------
 * block_dev_base.c — BlockDevBase (vtable 0x105ab600, 0x1c bytes: abstract 512-byte block device interface), 15 functions (Unit 176)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "block_dev_base.h"

/* @k10d block_dev_base_new @ 0x1048218e
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105ab600; returns param_1)
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab600 (vtable 0x105ab600, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105ab600; returns param_1
 * @end */
/* WARNING: Instruction at (ram,0x104821aa) overlaps instruction at (ram,0x104821a8)
    */

int block_dev_base_new(cls_105ab600 *param_1,uint32_t param_2)

{
  if ((param_1 != (cls_105ab600 *)0x0) ||
     (param_1 = (cls_105ab600 *)heap_alloc((void *)0x1c), (cls_105a1798 *)param_1 != (cls_105a1798 *)0x0)) {
    cls_105a1798_new((cls_105a1798 *)param_1,param_2);
    ((cls_105a1798 *)param_1)->field_0x4 = 0x105ab600/*ROM*/;
    ((uint32_t *)&((((cls_105a1798 *)param_1)->field_0x8)))[0] = 0x105ab678/*ROM*/;
  }
  return (int)param_1;
}

/* @k10d block_dev_base_delete @ 0x104821d2
 * name: verified (structural evidence: stores vtable 0x105ab600 to *this; heap_free(this) under (param_2 & 1))
 * unit: 176_key_screen_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab600 (vtable 0x105ab600): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab600 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void block_dev_base_delete(cls_105ab600 *param_1,uint param_2)

{
  if (param_1 != (cls_105ab600 *)0x0) {
    param_1->field_0x4 = 0x105ab600/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105ab678/*ROM*/;
    cls_105a1798_delete((cls_105a1798 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d block_dev_base_slot_2 @ 0x10482214
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_delete 0x104821d2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_slot_2(void)

{
  return 0;
}

/* @k10d block_dev_base_slot_3 @ 0x10482218
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_delete 0x104821d2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_slot_3(void)

{
  return 0;
}

/* @k10d block_dev_base_slot_4 @ 0x1048221c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_delete 0x104821d2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_slot_4(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d block_dev_base_slot_5 @ 0x1048221e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_delete 0x104821d2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_slot_5(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d block_dev_base_slot_6 @ 0x10482220
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_delete 0x104821d2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_slot_6(void)

{
  return 0;
}

/* @k10d block_dev_base_slot_7 @ 0x10482224
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_delete 0x104821d2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_slot_7(void)

{
  return 0;
}

/* @k10d block_dev_base_slot_8 @ 0x10482228
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_delete 0x104821d2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_slot_8(void)

{
  return 0;
}

/* @k10d block_dev_base_slot_9 @ 0x1048222c
 * unit: 176_key_screen_registry (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
uint32_t block_dev_base_slot_9(void)

{
  return 0;
}

/* @k10d block_dev_base_slot_10 @ 0x10482230
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_slot_9 0x1048222c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_slot_10(void)

{
  return 0;
}

/* @k10d block_dev_base_slot_11 @ 0x10482234
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_slot_9 0x1048222c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_slot_11(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d block_dev_base_get_capacity @ 0x10482236
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_slot_9 0x1048222c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_get_capacity(void)

{
  return 0xffffffff;
}

/* @k10d block_dev_base_get_sector_size @ 0x1048223c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_slot_9 0x1048222c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_get_sector_size(void)

{
  return 0x200;
}

/* @k10d block_dev_base_is_write_protected @ 0x10482242
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 176_key_screen_registry (address-natural: after block_dev_base_slot_9 0x1048222c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t block_dev_base_is_write_protected(void)

{
  return 0;
}
