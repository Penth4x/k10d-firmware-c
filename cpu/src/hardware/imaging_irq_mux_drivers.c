/* Target #136 Phase A: ImagingIrqMuxDrivers (cls_105a0774/07cc/0978) verbatim consolidation (19 -> 1).
 * 0x1043cfa0..0x1043e94e consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "irq_driver_base.h"

/* @k10d cls_105a0774_new @ 0x1043cfa0
 * name: verified (structural evidence: heap_alloc(0x10c) when NULL; stores vtable 0x105a0774; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0774 (vtable 0x105a0774, 0x10c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10c) when NULL; stores vtable 0x105a0774; returns param_1
 * @end */

cls_1059e330 * cls_105a0774_new(cls_105a0774 *param_1)

{
  if ((param_1 != (cls_105a0774 *)0x0) ||
     (param_1 = (cls_105a0774 *)heap_alloc((void *)0x10c), (cls_1059e330 *)param_1 != (cls_1059e330 *)0x0))
  {
    irq_mux_driver_base_new((IrqMuxDriverBase *)param_1);
    ((cls_1059e330 *)param_1)->field_0x4 = 0x105a0774/*ROM*/;
    ((uint32_t *)&((((cls_1059e330 *)param_1)->field_0x8)))[0] = 0x105a07a4/*ROM*/;
  }
  return (cls_1059e330 *)param_1;
}

/* @k10d cls_105a0774_delete @ 0x1043cfe2
 * name: verified (structural evidence: stores vtable 0x105a0774 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0774 (vtable 0x105a0774): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0774 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a0774_delete(cls_105a0774 *param_1,uint param_2)

{
  if (param_1 != (cls_105a0774 *)0x0) {
    param_1->field_0x4 = 0x105a0774/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a07a4/*ROM*/;
    irq_mux_driver_base_delete((IrqMuxDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_status_bit_handlers @ 0x1043d024
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Tests bits of a masked status word and calls a handler with a code for each matching
 *   condition.
 * summary:
 *   Gated on param_2 == 0x23, the function computes a masked status word from 0x6b000010
 *   and 0x6b000030, then tests five bit positions (0x1000000 through 0x10000000). For each
 *   set bit, it checks specific bit patterns in registers at 0x5c006007, 0x5c006017,
 *   0x5c005000, 0x5c009000, and 0x5c000002/0x5c000004, calling
 *   dispatch_event_to_matching_handlers_1043d1a0 with param_1 and a distinct code
 *   (0x45-0x49) when patterns match. Returns the last handler result or 0.
 * @end */

/* WARNING: Instruction at (ram,0x1043d038) overlaps instruction at (ram,0x1043d036)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_status_bit_handlers(cls_105a0774 *param_1,int param_2)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  uint32_t uVar4;
  uint uVar5;
  
  bVar3 = bRam5c006007;
  if (param_2 == 0x23) {
    uVar4 = 0;
    uVar5 = (_DAT_6b000010 ^ 0xffffffff) & uRam6b000030;
    if ((uVar5 & 0x1000000) != 0) {
      if ((bRam5c006007 & 0x50) == 0x50) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x45,0);
      }
      if ((bVar3 & 0x28) == 0x28) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x45,0);
      }
      if ((bVar3 & 0x24) == 0x24) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x45,0);
      }
    }
    bVar3 = bRam5c006017;
    if ((uVar5 & 0x2000000) != 0) {
      if ((bRam5c006017 & 0x50) == 0x50) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x46,0);
      }
      if ((bVar3 & 0x28) == 0x28) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x46,0);
      }
      if ((bVar3 & 0x24) == 0x24) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x46,0);
      }
    }
    bVar3 = bRam5c005000;
    if ((uVar5 & 0x4000000) != 0) {
      if ((bRam5c005000 & 3) == 3) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x47,0);
      }
      if ((bVar3 & 0xc0) == 0xc0) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x47,0);
      }
    }
    uVar1 = uRam5c009000;
    if ((uVar5 & 0x8000000) != 0) {
      if ((uRam5c009000 & 10) == 10) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x48,0);
      }
      if ((uVar1 & 5) == 5) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x48,0);
      }
    }
    uVar2 = uRam5c000004;
    uVar1 = uRam5c000002;
    if ((uVar5 & 0x10000000/*ROM*/) != 0) {
      if (((uRam5c000002 & 0x1000) != 0) && ((uRam5c000004 & 8) != 0)) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x49,0);
      }
      if (((uVar1 & 0x800) != 0) && ((uVar2 & 4) != 0)) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x49,0);
      }
      if (((uVar1 & 0x400) != 0) && ((uVar2 & 2) != 0)) {
        uVar4 = dispatch_event_to_matching_handlers_1043d1a0((int)param_1,0x49,0);
      }
    }
  }
  else {
    uVar4 = 0;
  }
  return uVar4;
}

/* @k10d dispatch_event_to_matching_handlers_1043d1a0 @ 0x1043d1a0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Iterates through a table of handler entries and invokes the virtual handler for any
 *   entry whose ID matches the given event ID.
 * summary:
 *   The function loops 7 times over a structure at param_1, checking four ID fields per
 *   iteration against param_2. For each match, it dereferences the corresponding object
 *   pointer and calls virtual slot 2 (offset 0x14) with the object, event ID, and param_3.
 *   It returns the result of the last matching handler call. No callees are identified, so
 *   the specific subsystem (e.g., AE, AF, or UI) cannot be determined from the code alone.
 * @end */

uint32_t dispatch_event_to_matching_handlers_1043d1a0(int param_1,int param_2,uint32_t param_3)

{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int uStack_10;
  
  uVar2 = 0;
  uStack_10 = 7;
  iVar3 = 0;
  iVar5 = param_1 + 0xc;
  do {
    iVar4 = param_1 + 0x8c;
    if ((*(int *)(iVar4 + iVar3) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    if ((*(int *)(iVar4 + iVar3 + 4) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3 + 4), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    if ((*(int *)(iVar4 + iVar3 + 8) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3 + 8), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    if ((*(int *)(iVar4 + iVar3 + 0xc) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3 + 0xc), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    uStack_10 = uStack_10 + -1;
    iVar3 = iVar3 + 0x10;
  } while (-1 < uStack_10);
  return uVar2;
}

/* @k10d cls_105a07cc_new @ 0x1043d272
 * name: verified (structural evidence: heap_alloc(0x10c) when NULL; stores vtable 0x105a07cc; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a07cc (vtable 0x105a07cc, 0x10c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10c) when NULL; stores vtable 0x105a07cc; returns param_1
 * @end */

cls_1059e330 * cls_105a07cc_new(cls_105a07cc *param_1)

{
  if ((param_1 != (cls_105a07cc *)0x0) ||
     (param_1 = (cls_105a07cc *)heap_alloc((void *)0x10c), (cls_1059e330 *)param_1 != (cls_1059e330 *)0x0))
  {
    irq_mux_driver_base_new((IrqMuxDriverBase *)param_1);
    ((cls_1059e330 *)param_1)->field_0x4 = 0x105a07cc/*ROM*/;
    ((uint32_t *)&((((cls_1059e330 *)param_1)->field_0x8)))[0] = 0x105a07fc/*ROM*/;
  }
  return (cls_1059e330 *)param_1;
}

/* @k10d cls_105a07cc_delete @ 0x1043d2b4
 * name: verified (structural evidence: stores vtable 0x105a07cc to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a07cc (vtable 0x105a07cc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a07cc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a07cc_delete(cls_105a07cc *param_1,uint param_2)

{
  if (param_1 != (cls_105a07cc *)0x0) {
    param_1->field_0x4 = 0x105a07cc/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a07fc/*ROM*/;
    irq_mux_driver_base_delete((IrqMuxDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_constant_one_1043d2f6 @ 0x1043d2f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_1043d2f6(void)

{
  return 1;
}

/* @k10d return_true_constant_1043d2fa @ 0x1043d2fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_true_constant_1043d2fa(void)

{
  return 1;
}

/* @k10d empty_stub_1043d2fe @ 0x1043d2fe
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_true_constant_1043d2fa 0x1043d2fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1043d2fe(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d imaging_isr_vec48 @ 0x1043d300
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_two_event_ids_on_flag_bits)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Checks two bits in a global flag word and calls a helper with event IDs 0x3e or 0x3f
 *   when param_2 is 0x20.
 * summary:
 *   Reads global uRam6b000024. If param_2 equals 0x20, it tests bit 24 (0x1000000) and bit
 *   25 (0x2000000). For each set bit, it calls dispatch_event_to_matching_handlers_1043d3fa
 *   with param_1, the corresponding event ID (0x3e or 0x3f), and param_3, storing the
 *   return value in uVar2. Returns the last helper result or 0. The role of the global flag
 *   word and the helper is not determinable from this code alone.
 * @end */

uint32_t imaging_isr_vec48(cls_105a07cc *param_1,int param_2,uint32_t param_3)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar1 = uRam6b000024;
  uVar2 = 0;
  if (param_2 == 0x20) {
    if ((uRam6b000024 & 0x1000000) != 0) {
      uVar2 = dispatch_event_to_matching_handlers_1043d3fa((int)param_1,0x3e,param_3);
    }
    if ((uVar1 & 0x2000000) != 0) {
      uVar2 = dispatch_event_to_matching_handlers_1043d3fa((int)param_1,0x3f,param_3);
    }
  }
  return uVar2;
}

/* @k10d clear_bit23_at_0x6b000004 @ 0x1043d39e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Clears bit 23 of the 32-bit value at memory address 0x6b000004.
 * summary:
 *   Performs a read-modify-write operation on the global variable _DAT_6b000004, masking
 *   out bit 23 (0x08000000) using the mask 0xfdffffff. The address 0x6b000004 is not listed
 *   in the verified memory regions of the project brief, so its specific hardware role is
 *   unknown. No other side effects or callees are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clear_bit23_at_0x6b000004(uint32_t param_x0)

{
  _DAT_6b000004 = _DAT_6b000004 & 0xfdffffff;
  return;
}

/* @k10d dispatch_event_to_matching_handlers_1043d3fa @ 0x1043d3fa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Iterates through a table of handler entries and invokes the virtual method at slot 2 of
 *   any handler whose ID matches param_2.
 * summary:
 *   The function loops 7 times over a structure starting at param_1, checking four ID
 *   fields per iteration against param_2. For each match, it dereferences the corresponding
 *   handler pointer and performs a virtual call using the Cfront idiom (slot 2, offset
 *   0x14). It returns the result of the last matching handler call. No specific camera
 *   subsystem is identifiable from the code alone.
 * @end */

uint32_t dispatch_event_to_matching_handlers_1043d3fa(int param_1,int param_2,uint32_t param_3)

{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int uStack_10;
  
  uVar2 = 0;
  uStack_10 = 7;
  iVar3 = 0;
  iVar5 = param_1 + 0xc;
  do {
    iVar4 = param_1 + 0x8c;
    if ((*(int *)(iVar4 + iVar3) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    if ((*(int *)(iVar4 + iVar3 + 4) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3 + 4), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    if ((*(int *)(iVar4 + iVar3 + 8) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3 + 8), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    if ((*(int *)(iVar4 + iVar3 + 0xc) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3 + 0xc), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    uStack_10 = uStack_10 + -1;
    iVar3 = iVar3 + 0x10;
  } while (-1 < uStack_10);
  return uVar2;
}

/* @k10d return_true_stub_1043e82a @ 0x1043e82a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 2
 *   of class cls_105a0978, which derives from cls_1059e330. No callees are present and no
 *   memory accesses occur.
 * @end */

uint32_t return_true_stub_1043e82a(void)

{
  return 1;
}

/* @k10d return_true_stub_1043e82e @ 0x1043e82e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a trivial stub that returns 1. It is virtual method slot 3 of class
 *   cls_105a0978. No other logic or side effects are present.
 * @end */

uint32_t return_true_stub_1043e82e(void)

{
  return 1;
}

/* @k10d empty_stub_1043e832 @ 0x1043e832
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_true_stub_1043e82e 0x1043e82e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1043e832(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_105a0978_new @ 0x1043e834
 * name: verified (structural evidence: heap_alloc(0x10c) when NULL; stores vtable 0x105a0978; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a0978 (vtable 0x105a0978, 0x10c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10c) when NULL; stores vtable 0x105a0978; returns param_1
 * @end */

cls_1059e330 * cls_105a0978_new(cls_105a0978 *param_1)

{
  if ((param_1 != (cls_105a0978 *)0x0) ||
     (param_1 = (cls_105a0978 *)heap_alloc((void *)0x10c), (cls_1059e330 *)param_1 != (cls_1059e330 *)0x0))
  {
    irq_mux_driver_base_new((IrqMuxDriverBase *)param_1);
    ((cls_1059e330 *)param_1)->field_0x4 = 0x105a0978/*ROM*/;
    ((uint32_t *)&((((cls_1059e330 *)param_1)->field_0x8)))[0] = 0x105a09a8/*ROM*/;
  }
  return (cls_1059e330 *)param_1;
}

/* @k10d cls_105a0978_delete @ 0x1043e876
 * name: verified (structural evidence: stores vtable 0x105a0978 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a0978 (vtable 0x105a0978): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a0978 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a0978_delete(cls_105a0978 *param_1,uint param_2)

{
  if (param_1 != (cls_105a0978 *)0x0) {
    param_1->field_0x4 = 0x105a0978/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a09a8/*ROM*/;
    irq_mux_driver_base_delete((IrqMuxDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d imaging_isr_vec50 @ 0x1043e8b8
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_three_mmio_status_flags)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Checks three MMIO status words and calls a helper with distinct IDs if specific bits
 *   are set.
 * summary:
 *   The function first checks if param_2 equals 0x22. It then computes a value from
 *   DAT_6b00000c and uRam6b00002c. It checks bits 24, 25, and 26 of this computed value.
 *   For each bit that is set, it verifies that the corresponding MMIO register at
 *   0x5c004000, 0x5c004020, or 0x5c004040 has bits 12 and 13 set (0x1800). If the condition
 *   is met, it calls dispatch_event_to_registered_handlers with param_1 and a unique ID
 *   (0x41, 0x42, or 0x43). The return value is the result of the last helper call or 0.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t imaging_isr_vec50(cls_105a0978 *param_1,int param_2)

{
  uint32_t uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if (param_2 == 0x22) {
    uVar2 = (_DAT_6b00000c ^ 0xffffffff) & uRam6b00002c;
    if (((uVar2 & 0x1000000) != 0) && ((uRam5c004000 & 0x1800) == 0x1800)) {
      uVar1 = dispatch_event_to_registered_handlers((int)param_1,0x41,0);
    }
    if (((uVar2 & 0x2000000) != 0) && ((uRam5c004020 & 0x1800) == 0x1800)) {
      uVar1 = dispatch_event_to_registered_handlers((int)param_1,0x42,0);
    }
    if (((uVar2 & 0x4000000) != 0) && ((uRam5c004040 & 0x1800) == 0x1800)) {
      uVar1 = dispatch_event_to_registered_handlers((int)param_1,0x43,0);
    }
  }
  return uVar1;
}

/* @k10d dispatch_event_to_registered_handlers @ 0x1043e94e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Iterates through a table of 7 handler slots and invokes the virtual handler for any
 *   slot whose event ID matches param_2.
 * summary:
 *   The function loops 7 times over a structure at param_1, checking if the event ID at
 *   offset 0x8c+i matches param_2. If a match is found and the handler pointer at offset
 *   0xc+i is non-null, it performs a virtual call to slot 2 (offset 0x14) of that handler
 *   object, passing the adjusted this pointer, param_2, and param_3. It returns the result
 *   of the last matching handler call.
 * @end */

uint32_t dispatch_event_to_registered_handlers(int param_1,int param_2,uint32_t param_3)

{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int uStack_10;
  
  uVar2 = 0;
  uStack_10 = 7;
  iVar3 = 0;
  iVar5 = param_1 + 0xc;
  do {
    iVar4 = param_1 + 0x8c;
    if ((*(int *)(iVar4 + iVar3) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    if ((*(int *)(iVar4 + iVar3 + 4) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3 + 4), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    if ((*(int *)(iVar4 + iVar3 + 8) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3 + 8), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    if ((*(int *)(iVar4 + iVar3 + 0xc) == param_2) &&
       (piVar1 = *(int **)(iVar5 + iVar3 + 0xc), piVar1 != (int *)0x0)) {
      uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)
                        ((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,param_2,param_3);
    }
    uStack_10 = uStack_10 + -1;
    iVar3 = iVar3 + 0x10;
  } while (-1 < uStack_10);
  return uVar2;
}
