/*
 * CameraModeOpsA (63 camera mode/shooting helpers from 255_, VA 0x104e9fae..0x104ea164)
 * Consolidated from 255_debug_menu_settings (63 functions).
 * VA range: 0x104e9fae..0x104ea164.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_mode_ops_a.h"
#include "shooting_mode_ctrl.h"
#include "irq_driver_base.h"

/* @k10d call_helper_with_offset_0x38_104e9fae @ 0x104e9fae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x38 of param_1 and passes it to release_mode_entry_objects
 *   with param_2 and 1.
 * summary:
 *   This function is a thin wrapper that dereferences the field at offset 0x38 of the
 *   structure pointed to by param_1. It passes this dereferenced value, along with param_2
 *   and the constant 1, to the callee release_mode_entry_objects. The return value of
 *   release_mode_entry_objects is returned directly to the caller. The specific role of the
 *   field at 0x38 and the callee is unknown.
 * @end */

uint32_t call_helper_with_offset_0x38_104e9fae(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = smc_release_mode_entries(*(uint32_t *)(param_1 + 0x38),param_2,1);
  return uVar1;
}

/* @k10d alloc_and_zero_twelve_bytes_104e9fc2 @ 0x104e9fc2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Allocates 12 bytes from the heap if param_1 is NULL, then zeroes the first 12 bytes of
 *   the buffer.
 * summary:
 *   Takes a pointer in param_1; if it is NULL, calls heap_alloc(0xc) to obtain a 12-byte
 *   buffer. Regardless of whether the pointer was provided or newly allocated, it writes
 *   zero to the first two 32-bit words and the third byte of the buffer. The function
 *   returns void, so any newly allocated pointer is not returned to the caller.
 * @end */

void alloc_and_zero_twelve_bytes_104e9fc2(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint8_t *)(param_1 + 2) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104e9fe8 @ 0x104e9fe8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_104e9fe8(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105c16e0_delete @ 0x104ea000
 * name: verified (structural evidence: stores vtable 0x105c16e0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c16e0 (vtable 0x105c16e0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c16e0 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105c16e0_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x105c16e0/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105c1850/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d free_object_if_flag_set_104ea042 @ 0x104ea042
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Nulls a pointer field at offset 8 and frees the object if the low bit of param_2 is
 *   set.
 * summary:
 *   Takes an object pointer in param_1 and a flags word in param_2. If param_1 is non-NULL,
 *   it writes the constant 0x105c1878 into the field at offset 8 (likely a vtable or back-
 *   pointer). If bit 0 of param_2 is set, it calls heap_free on param_1. This matches the
 *   C++ operator delete pattern where the flag indicates whether to actually free the
 *   block.
 * @end */

void free_object_if_flag_set_104ea042(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 8) = 0x105c1878/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d free_object_if_flag_set_104ea064 @ 0x104ea064
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer to the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   Checks that param_1 is non-NULL, stores the constant 0x105c1888 (likely a vtable
 *   pointer) into the first word of the object, and then calls heap_free on the object if
 *   bit 0 of param_2 is set. This matches the C++ operator delete idiom where the vtable is
 *   restored before freeing the heap block.
 * @end */

__attribute__((noinline, noipa)) void free_object_if_flag_set_104ea064(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105c1888/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_0_stub_104ea084 @ 0x104ea084
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea084(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea088 @ 0x104ea088
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea088(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea08c @ 0x104ea08c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea08c(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea090 @ 0x104ea090
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea090(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea094 @ 0x104ea094
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea094(void)

{
  return 0;
}

/* @k10d return_1_stub_104ea098 @ 0x104ea098
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea098(void)

{
  return 1;
}

/* @k10d return_1_stub_104ea09c @ 0x104ea09c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea09c(void)

{
  return 1;
}

/* @k10d return_1_stub_104ea0a0 @ 0x104ea0a0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea0a0(void)

{
  return 1;
}

/* @k10d return_1_stub_104ea0a4 @ 0x104ea0a4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea0a4(void)

{
  return 1;
}

/* @k10d return_2_stub_104ea0a8 @ 0x104ea0a8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_2_stub_104ea0a8(void)

{
  return 2;
}

/* @k10d return_0_stub_104ea0ac @ 0x104ea0ac
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0ac(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0b0 @ 0x104ea0b0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0b0(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0b4 @ 0x104ea0b4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0b4(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0b8 @ 0x104ea0b8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0b8(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0bc @ 0x104ea0bc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0bc(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0c0 @ 0x104ea0c0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0c0(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0c4 @ 0x104ea0c4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0c4(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0c8 @ 0x104ea0c8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0c8(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0cc @ 0x104ea0cc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0cc(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0d0 @ 0x104ea0d0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0d0(void)

{
  return 0;
}

/* @k10d return_1_stub_104ea0d4 @ 0x104ea0d4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea0d4(void)

{
  return 1;
}

/* @k10d return_0_stub_104ea0d8 @ 0x104ea0d8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0d8(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0dc @ 0x104ea0dc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0dc(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0e0 @ 0x104ea0e0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0e0(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0e4 @ 0x104ea0e4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0e4(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0e8 @ 0x104ea0e8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0e8(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0ec @ 0x104ea0ec
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0ec(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0f0 @ 0x104ea0f0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0f0(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0f4 @ 0x104ea0f4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0f4(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0f8 @ 0x104ea0f8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0f8(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea0fc @ 0x104ea0fc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea0fc(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea100 @ 0x104ea100
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea100(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea104 @ 0x104ea104
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea104(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea108 @ 0x104ea108
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea108(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea10c @ 0x104ea10c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea10c(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea110 @ 0x104ea110
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea110(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea114 @ 0x104ea114
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea114(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea118 @ 0x104ea118
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea118(void)

{
  return 0;
}

/* @k10d return_1_stub_104ea11c @ 0x104ea11c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea11c(void)

{
  return 1;
}

/* @k10d return_0_stub_104ea120 @ 0x104ea120
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea120(void)

{
  return 0;
}

/* @k10d return_1_stub_104ea124 @ 0x104ea124
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea124(void)

{
  return 1;
}

/* @k10d return_0_stub_104ea128 @ 0x104ea128
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea128(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea12c @ 0x104ea12c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea12c(void)

{
  return 0;
}

/* @k10d return_1_stub_104ea130 @ 0x104ea130
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104ea130(void)

{
  return 1;
}

/* @k10d return_0_stub_104ea134 @ 0x104ea134
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea134(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea138 @ 0x104ea138
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea138(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea13c @ 0x104ea13c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea13c(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea140 @ 0x104ea140
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea140(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea144 @ 0x104ea144
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea144(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea148 @ 0x104ea148
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea148(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea14c @ 0x104ea14c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea14c(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea150 @ 0x104ea150
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea150(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea154 @ 0x104ea154
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea154(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea158 @ 0x104ea158
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea158(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea15c @ 0x104ea15c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea15c(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea160 @ 0x104ea160
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea160(void)

{
  return 0;
}

/* @k10d return_0_stub_104ea164 @ 0x104ea164
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 255_debug_menu_settings (address-natural: after free_object_if_flag_set_104ea064 0x104ea064)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104ea164(void)

{
  return 0;
}

