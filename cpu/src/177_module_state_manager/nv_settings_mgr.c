/* ---------------------------------------------------------------------------
 * nv_settings_mgr.c — NvSettingsMgr (vtable 0x105ab8ac, 0x88 bytes: manages block0/block1/30 NV module flash blocks), 30 functions (Unit 177)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_mgr.h"

/* @k10d nv_settings_mgr_init @ 0x104834a8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Calls a lookup helper with constant 0xa7 and stores the returned value at offset 4 of
 *   the object.
 * summary:
 *   This is virtual slot 2 of cls_105ab8ac. It obtains a pointer from
 *   get_or_init_sram_buffer_104277bc, passes it and the constant 0xa7 to
 *   read_table_entry_field, and writes the 32-bit result to *(param_1 + 4). It always
 *   returns 1. The specific subsystem role of the lookup is not determinable from the
 *   provided callees.
 * @end */
uint32_t nv_settings_mgr_init(void *param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  
  pvVar1 = (void *)get_or_init_sram_buffer_104277bc();
  uVar2 = read_table_entry_field(pvVar1,0xa7);
  *(uint32_t *)((int)param_1 + 4) = uVar2;
  return 1;
}

/* @k10d nv_settings_mgr_start @ 0x104834cc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with the object pointer and a no-arg function, then
 *   returns 1.
 * summary:
 *   This is virtual slot 3 of class cls_105ab8ac. It passes the object pointer (param_1) to
 *   nv_settings_mgr_validate_all, then calls copy_564_bytes_to_sram with no arguments,
 *   and finally returns the constant 1. The specific roles of the two callees are unknown,
 *   so the function's behavior is described mechanically as a sequence of two calls
 *   followed by a constant return.
 * @end */
uint32_t nv_settings_mgr_start(void *param_1)

{
  nv_settings_mgr_validate_all(param_1);
  copy_564_bytes_to_sram();
  return 1;
}

/* @k10d nv_settings_mgr_stop @ 0x104834de
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 177_module_state_manager (address-natural: after nv_settings_mgr_start 0x104834cc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t nv_settings_mgr_stop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d nv_settings_mgr_new @ 0x104834e0
 * name: verified (structural evidence: heap_alloc(0x88) when NULL; stores vtable 0x105ab8ac; returns param_1)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab8ac (vtable 0x105ab8ac, 0x88 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x88) when NULL; stores vtable 0x105ab8ac; returns param_1
 * @end */
uint32_t * nv_settings_mgr_new(uint32_t *param_1)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x88), param_1 != (uint32_t *)0x0)) {
    cls_1059e4e0_new(param_1);
    *param_1 = 0x105ab8ac/*ROM*/;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    iVar2 = 5;
    iVar1 = 0;
    do {
      *(uint32_t *)((int)param_1 + iVar1 + 0x10) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x14) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x18) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x1c) = 0;
      *(uint32_t *)((int)param_1 + iVar1 + 0x20) = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 0x14;
    } while (-1 < iVar2);
  }
  return param_1;
}

/* @k10d nv_settings_mgr_delete @ 0x10483550
 * name: verified (structural evidence: stores vtable 0x105ab8ac to *this; heap_free(this) under (param_2 & 1))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab8ac (vtable 0x105ab8ac): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab8ac to *this; heap_free(this) under (param_2 & 1)
 * @end */
void nv_settings_mgr_delete(cls_105ab8ac *param_1, uint param_2)

{
  if (param_1 != (cls_105ab8ac *)0x0) {
    param_1->field_0x0 = 0x105ab8ac/*ROM*/;
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d nv_settings_mgr_reset_all_defaults @ 0x10483586
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions in sequence, passing the input pointer to the last two.
 * summary:
 *   The function takes a void pointer argument and calls nv_settings_mgr_reset_block0
 *   with no arguments, then calls nv_settings_mgr_reset_block1 and
 *   nv_settings_mgr_reset_modules, both receiving the original pointer. The
 *   specific roles of the callees are unknown, so the operation is described mechanically
 *   as a sequence of three calls.
 * @end */
void nv_settings_mgr_reset_all_defaults(void *param_1)

{
  nv_settings_mgr_reset_block0((uint32_t)param_1);
  nv_settings_mgr_reset_block1(param_1);
  nv_settings_mgr_reset_modules(param_1);
  return;
}

/* @k10d nv_settings_mgr_load_all @ 0x1048359c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three helper functions in sequence, passing param_1 to the last two.
 * summary:
 *   The function takes a single pointer argument and calls nv_settings_mgr_load_block0
 *   with no arguments, then calls nv_settings_mgr_load_block1 and
 *   nv_settings_mgr_load_modules, both receiving param_1. The specific
 *   roles of the callees are unknown, so the overall purpose is a sequential initialization
 *   or setup routine.
 * @end */
void nv_settings_mgr_load_all(void *param_1)

{
  nv_settings_mgr_load_block0((uint32_t)param_1);
  nv_settings_mgr_load_block1(param_1);
  nv_settings_mgr_load_modules(param_1);
  return;
}

/* @k10d nv_settings_mgr_validate_all @ 0x104835b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three consecutive helper functions with the same object pointer argument.
 * summary:
 *   The function takes a single void pointer and passes it to three callees in sequence:
 *   nv_settings_mgr_validate_block0, nv_settings_mgr_validate_block1, and
 *   nv_settings_mgr_validate_modules. It is called as virtual method slot 3 of class
 *   cls_105ab8ac. No return value is produced and no other side effects are visible in the
 *   pseudocode.
 * @end */
void nv_settings_mgr_validate_all(void *param_1)

{
  nv_settings_mgr_validate_block0(param_1);
  nv_settings_mgr_validate_block1(param_1);
  nv_settings_mgr_validate_modules(param_1);
  return;
}

/* @k10d nv_settings_mgr_save_all @ 0x104835c8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Saves both settings blocks to flash and returns the maximum of the three save results.
 * summary:
 *   Calls nv_settings_mgr_save_block0 and nv_settings_mgr_save_block1 to write the master and secondary
 *   settings blocks to flash. Also calls nv_settings_mgr_save_modules, whose role
 *   is unknown. The function computes the maximum of the three return values and returns
 *   it, likely indicating the worst-case status or the largest number of bytes/units
 *   written.
 * @end */
int nv_settings_mgr_save_all(void *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = nv_settings_mgr_save_block0((int)param_1);
  iVar2 = nv_settings_mgr_save_modules(param_1);
  iVar3 = nv_settings_mgr_save_block1((int)param_1);
  if (iVar2 < iVar3) {
    iVar2 = iVar3;
  }
  if (iVar1 <= iVar2) {
    iVar1 = iVar2;
  }
  return iVar1;
}

/* @k10d nv_settings_mgr_reset_block0 @ 0x104835f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void nv_settings_mgr_reset_block0(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 8);
  (((vtbl_entry*)(iVar1))[6].fn)((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar1))[6].adj);
  return;
}

/* @k10d nv_settings_mgr_load_block0 @ 0x1048360c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void nv_settings_mgr_load_block0(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 8);
  (((vtbl_entry*)(iVar1))[7].fn)((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar1))[7].adj);
  return;
}

/* @k10d nv_settings_mgr_validate_block0 @ 0x10483628
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object and then calls a second virtual method based on
 *   the first result.
 * summary:
 *   The function retrieves an object pointer from param_1+8. It calls virtual slot 2
 *   (offset 0x14) on that object. Depending on whether the return value is zero, it calls
 *   virtual slot 6 (offset 0x34) or slot 7 (offset 0x3c) on the same object. No specific
 *   camera subsystem behavior is evident from the generic virtual dispatch pattern.
 * @end */
void nv_settings_mgr_validate_block0(void *param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = **(int **)((int)param_1 + 8);
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)((int)param_1 + 8) + (int)((vtbl_entry*)(iVar2))[2].adj);
  piVar1 = *(int **)((int)param_1 + 8);
  if (iVar2 == 0) {
    (((vtbl_entry*)(*piVar1))[6].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[6].adj);
  }
  else {
    (((vtbl_entry*)(*piVar1))[7].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[7].adj);
  }
  return;
}

/* @k10d nv_settings_mgr_save_block0 @ 0x10483678
 * name: verified (structural evidence: emulator call: flash_program_block(0x805507b4, 0x10004000, 0x8001dedc, 0x1a2))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes the master settings block (0x8001dedc, 0x1a2 halfwords) to flash at 0x10004000
 *   through the flash driver.
 * summary:
 *   VERIFIED: emulator call: flash_program_block(0x805507b4, 0x10004000, 0x8001dedc, 0x1a2)
 * @end */
uint32_t nv_settings_mgr_save_block0(int param_1)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  int iVar5;
  
  uVar4 = *(uint32_t *)(param_1 + 4);
  iVar5 = **(int **)(param_1 + 8);
  uVar1 = (((vtbl_entry*)(iVar5))[9].fn)((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar5))[9].adj);
  iVar5 = **(int **)(param_1 + 8);
  uVar2 = (((vtbl_entry*)(iVar5))[8].fn)((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar5))[8].adj);
  iVar5 = **(int **)(param_1 + 8);
  uVar3 = (((vtbl_entry*)(iVar5))[10].fn)((int)*(int **)(param_1 + 8) + (int)((vtbl_entry*)(iVar5))[10].adj);
  uVar1 = flash_program_block(uVar4,(void*)(uVar1),uVar2,uVar3);
  return uVar1;
}

/* @k10d nv_settings_mgr_get_block1 @ 0x104836de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 177_module_state_manager (address-natural: after nv_settings_mgr_save_block0 0x10483678)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t nv_settings_mgr_get_block1(int param_1)

{
  return *(uint32_t *)(param_1 + 0xc);
}

/* @k10d nv_settings_mgr_reset_block1 @ 0x104836e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void nv_settings_mgr_reset_block1(void *param_1)

{
  int iVar1;
  
  iVar1 = **(int **)((int)param_1 + 0xc);
  (((vtbl_entry*)(iVar1))[6].fn)((int)*(int **)((int)param_1 + 0xc) + (int)((vtbl_entry*)(iVar1))[6].adj);
  return;
}

/* @k10d nv_settings_mgr_load_block1 @ 0x10483700
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void nv_settings_mgr_load_block1(void *param_1)

{
  int iVar1;
  
  iVar1 = **(int **)((int)param_1 + 0xc);
  (((vtbl_entry*)(iVar1))[7].fn)((int)*(int **)((int)param_1 + 0xc) + (int)((vtbl_entry*)(iVar1))[7].adj);
  return;
}

/* @k10d nv_settings_mgr_validate_block1 @ 0x1048371c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object, then calls a second virtual method based on the
 *   result.
 * summary:
 *   The function retrieves an object pointer from param_1+0xc. It calls virtual slot 2
 *   (offset 0x14) on that object. Depending on whether the return value is zero, it calls
 *   either virtual slot 6 (offset 0x34) or virtual slot 7 (offset 0x3c) on the same object.
 *   No specific camera subsystem behavior is evident from the pseudocode alone.
 * @end */
void nv_settings_mgr_validate_block1(void *param_1)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = **(int **)((int)param_1 + 0xc);
  iVar2 = (((vtbl_entry*)(iVar2))[2].fn)
                    ((int)*(int **)((int)param_1 + 0xc) + (int)((vtbl_entry*)(iVar2))[2].adj);
  piVar1 = *(int **)((int)param_1 + 0xc);
  if (iVar2 == 0) {
    (((vtbl_entry*)(*piVar1))[6].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[6].adj);
  }
  else {
    (((vtbl_entry*)(*piVar1))[7].fn)((int)piVar1 + (int)((vtbl_entry*)(*piVar1))[7].adj);
  }
  return;
}

/* @k10d nv_settings_mgr_save_block1 @ 0x1048376c
 * name: verified (structural evidence: emulator call: flash_program_block(.., 0x10005000, 0x8005a2bc, 0x84))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes the second settings block (0x8005a2bc, 0x84 halfwords) to flash at 0x10005000.
 * summary:
 *   VERIFIED: emulator call: flash_program_block(.., 0x10005000, 0x8005a2bc, 0x84)
 * @end */
uint32_t nv_settings_mgr_save_block1(int param_1)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  int iVar5;
  
  uVar4 = *(uint32_t *)(param_1 + 4);
  iVar5 = **(int **)(param_1 + 0xc);
  uVar1 = (((vtbl_entry*)(iVar5))[9].fn)((int)*(int **)(param_1 + 0xc) + (int)((vtbl_entry*)(iVar5))[9].adj)
  ;
  iVar5 = **(int **)(param_1 + 0xc);
  uVar2 = (((vtbl_entry*)(iVar5))[8].fn)((int)*(int **)(param_1 + 0xc) + (int)((vtbl_entry*)(iVar5))[8].adj)
  ;
  iVar5 = **(int **)(param_1 + 0xc);
  uVar3 = (((vtbl_entry*)(iVar5))[10].fn)((int)*(int **)(param_1 + 0xc) + (int)((vtbl_entry*)(iVar5))[10].adj)
  ;
  uVar1 = flash_program_block(uVar4,(void*)(uVar1),uVar2,uVar3);
  return uVar1;
}

/* @k10d nv_settings_mgr_get_module @ 0x104837d2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed read_array_element_at_offset)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Returns a 32-bit value from an array at a clamped index, with a fixed 0x10 byte offset
 *   from the base pointer.
 * summary:
 *   The function takes a base pointer and an index, clamping the index to a maximum of 0x1e
 *   (30). It then calculates an offset of index * 4 + 0x10 and dereferences that address to
 *   return a 32-bit value. No callees are invoked, and no side effects are observed. The
 *   prior note suggesting a 'module array getter' for an SR-driver is not supported by the
 *   code alone, as the 0x10 offset and specific clamping value do not inherently indicate a
 *   camera subsystem role.
 * @end */
/* Module array getter: bounds idx<=0x1e, returns [base+idx*4]. Used with SR-driver array. */

uint32_t nv_settings_mgr_get_module(cls_105ab8ac *obj, int idx)
{
    if (0x1e < idx) {
        idx = 0x1e;
    }
    return ((uint32_t *)obj)[idx + 4];
}

/* @k10d nv_settings_mgr_reset_modules @ 0x104837e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void nv_settings_mgr_reset_modules(void *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 5;
  do {
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[6].fn)((int)((vtbl_entry*)(*piVar1))[6].adj + (int)piVar1);
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar2 + 1);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[6].fn)((int)((vtbl_entry*)(*piVar1))[6].adj + (int)piVar1);
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar2 + 2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[6].fn)((int)((vtbl_entry*)(*piVar1))[6].adj + (int)piVar1);
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar2 + 3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[6].fn)((int)((vtbl_entry*)(*piVar1))[6].adj + (int)piVar1);
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar2 + 4);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[6].fn)((int)((vtbl_entry*)(*piVar1))[6].adj + (int)piVar1);
    }
    iVar3 = iVar3 + -1;
    iVar2 = iVar2 + 5;
  } while (-1 < iVar3);
  return;
}

/* @k10d nv_settings_mgr_load_modules @ 0x1048389c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void nv_settings_mgr_load_modules(void *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  iVar3 = 5;
  do {
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1);
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar2 + 1);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1);
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar2 + 2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1);
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar2 + 3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1);
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar2 + 4);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1);
    }
    iVar3 = iVar3 + -1;
    iVar2 = iVar2 + 5;
  } while (-1 < iVar3);
  return;
}

/* @k10d nv_settings_mgr_validate_modules @ 0x10483952
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Loops over 9 indices in steps of 3, fetching objects via nv_settings_mgr_get_module and
 *   dispatching virtual calls based on a slot-2 result.
 * summary:
 *   The function iterates 9 times (3 groups of 3). For each index, it calls
 *   nv_settings_mgr_get_module to retrieve an object pointer. If non-null, it invokes virtual slot
 *   2 (offset 0x1c) to get a status/flag. If the result is 0, it calls virtual slot 4
 *   (offset 0x34); otherwise, it calls virtual slot 5 (offset 0x3c). The specific subsystem
 *   (e.g., AE, AF, WB) is not determinable from the generic virtual dispatch pattern and
 *   the single unknown callee.
 * @end */
void nv_settings_mgr_validate_modules(void *param_1)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = 0;
  iVar4 = 9;
  do {
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3);
    if (piVar1 != (int *)0x0) {
      iVar2 = (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1);
      if (iVar2 == 0) {
        (((vtbl_entry*)(*piVar1))[6].fn)((int)((vtbl_entry*)(*piVar1))[6].adj + (int)piVar1);
      }
      else {
        (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1);
      }
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3 + 1);
    if (piVar1 != (int *)0x0) {
      iVar2 = (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1);
      if (iVar2 == 0) {
        (((vtbl_entry*)(*piVar1))[6].fn)((int)((vtbl_entry*)(*piVar1))[6].adj + (int)piVar1);
      }
      else {
        (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1);
      }
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3 + 2);
    if (piVar1 != (int *)0x0) {
      iVar2 = (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1);
      if (iVar2 == 0) {
        (((vtbl_entry*)(*piVar1))[6].fn)((int)((vtbl_entry*)(*piVar1))[6].adj + (int)piVar1);
      }
      else {
        (((vtbl_entry*)(*piVar1))[7].fn)((int)((vtbl_entry*)(*piVar1))[7].adj + (int)piVar1);
      }
    }
    iVar4 = iVar4 + -1;
    iVar3 = iVar3 + 3;
  } while (-1 < iVar4);
  return;
}

/* @k10d nv_settings_mgr_save_modules @ 0x10483a46
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Iterates through an array of object pointers, calling three virtual methods on each and
 *   passing the results to a helper function.
 * summary:
 *   The function loops through indices 0 to 23 (6 iterations of 4) of an object array
 *   accessed via nv_settings_mgr_get_module. For each non-null object, it invokes virtual slots 8,
 *   7, and 9 (offsets 0x44, 0x4c, 0x54) and passes the return values along with a pointer
 *   from param_1+4 to copy_words_to_buffer. It also calls dispatch_param_based_on_check and
 *   dispatch_param_with_fallback with specific constants and the pointer from param_1+4.
 * @end */
/* WARNING: Instruction at (ram,0x10483be6) overlaps instruction at (ram,0x10483be4)
    */

int nv_settings_mgr_save_modules(void *param_1)

{
  int *piVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint32_t uVar4;
  int iVar5;
  int iVar6;
  uint32_t uVar7;
  int iStack_38;
  
  dispatch_param_based_on_check(*(uint32_t *)((int)param_1 + 4),(void*)(&DAT_10006000/*ROM*/));
  iVar6 = 0;
  iStack_38 = 6;
  while( true ) {
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar6);
    if (piVar1 != (int *)0x0) {
      uVar7 = *(uint32_t *)((int)param_1 + 4);
      uVar2 = (((vtbl_entry*)(*piVar1))[9].fn)((int)((vtbl_entry*)(*piVar1))[9].adj + (int)piVar1);
      uVar3 = (((vtbl_entry*)(*piVar1))[8].fn)((int)((vtbl_entry*)(*piVar1))[8].adj + (int)piVar1);
      uVar4 = (((vtbl_entry*)(*piVar1))[10].fn)((int)((vtbl_entry*)(*piVar1))[10].adj + (int)piVar1);
      copy_words_to_buffer(uVar7,(void*)(uVar2),uVar3,uVar4);
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar6 + 1);
    if (piVar1 != (int *)0x0) {
      uVar7 = *(uint32_t *)((int)param_1 + 4);
      uVar2 = (((vtbl_entry*)(*piVar1))[9].fn)((int)((vtbl_entry*)(*piVar1))[9].adj + (int)piVar1);
      uVar3 = (((vtbl_entry*)(*piVar1))[8].fn)((int)((vtbl_entry*)(*piVar1))[8].adj + (int)piVar1);
      uVar4 = (((vtbl_entry*)(*piVar1))[10].fn)((int)((vtbl_entry*)(*piVar1))[10].adj + (int)piVar1);
      copy_words_to_buffer(uVar7,(void*)(uVar2),uVar3,uVar4);
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar6 + 2);
    if (piVar1 != (int *)0x0) {
      uVar7 = *(uint32_t *)((int)param_1 + 4);
      uVar2 = (((vtbl_entry*)(*piVar1))[9].fn)((int)((vtbl_entry*)(*piVar1))[9].adj + (int)piVar1);
      uVar3 = (((vtbl_entry*)(*piVar1))[8].fn)((int)((vtbl_entry*)(*piVar1))[8].adj + (int)piVar1);
      uVar4 = (((vtbl_entry*)(*piVar1))[10].fn)((int)((vtbl_entry*)(*piVar1))[10].adj + (int)piVar1);
      copy_words_to_buffer(uVar7,(void*)(uVar2),uVar3,uVar4);
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar6 + 3);
    if (piVar1 != (int *)0x0) {
      uVar7 = *(uint32_t *)((int)param_1 + 4);
      uVar2 = (((vtbl_entry*)(*piVar1))[9].fn)((int)((vtbl_entry*)(*piVar1))[9].adj + (int)piVar1);
      uVar3 = (((vtbl_entry*)(*piVar1))[8].fn)((int)((vtbl_entry*)(*piVar1))[8].adj + (int)piVar1);
      uVar4 = (((vtbl_entry*)(*piVar1))[10].fn)((int)((vtbl_entry*)(*piVar1))[10].adj + (int)piVar1);
      copy_words_to_buffer(uVar7,(void*)(uVar2),uVar3,uVar4);
    }
    iStack_38 = iStack_38 + -1;
    if (iStack_38 < 0) break;
    iVar6 = iVar6 + 4;
  }
  iVar6 = dispatch_param_with_fallback(*(uint32_t *)((int)param_1 + 4),(void*)(&DAT_10006000/*ROM*/));
  dispatch_param_based_on_check(*(uint32_t *)((int)param_1 + 4),(char *)0x107e0000);
  piVar1 = (int *)nv_settings_mgr_get_module(param_1,0x1c);
  if (piVar1 != (int *)0x0) {
    uVar7 = *(uint32_t *)((int)param_1 + 4);
    uVar2 = (((vtbl_entry*)(*piVar1))[9].fn)((int)((vtbl_entry*)(*piVar1))[9].adj + (int)piVar1);
    uVar3 = (((vtbl_entry*)(*piVar1))[8].fn)((int)((vtbl_entry*)(*piVar1))[8].adj + (int)piVar1);
    uVar4 = (((vtbl_entry*)(*piVar1))[10].fn)((int)((vtbl_entry*)(*piVar1))[10].adj + (int)piVar1);
    copy_words_to_buffer(uVar7,(void*)(uVar2),uVar3,uVar4);
  }
  piVar1 = (int *)nv_settings_mgr_get_module(param_1,0x1d);
  if (piVar1 != (int *)0x0) {
    uVar7 = *(uint32_t *)((int)param_1 + 4);
    uVar2 = (((vtbl_entry*)(*piVar1))[9].fn)((int)((vtbl_entry*)(*piVar1))[9].adj + (int)piVar1);
    uVar3 = (((vtbl_entry*)(*piVar1))[8].fn)((int)((vtbl_entry*)(*piVar1))[8].adj + (int)piVar1);
    uVar4 = (((vtbl_entry*)(*piVar1))[10].fn)((int)((vtbl_entry*)(*piVar1))[10].adj + (int)piVar1);
    copy_words_to_buffer(uVar7,(void*)(uVar2),uVar3,uVar4);
  }
  iVar5 = dispatch_param_with_fallback(*(uint32_t *)((int)param_1 + 4),(char *)0x107e0000);
  if (iVar5 < iVar6) {
    iVar5 = iVar6;
  }
  return iVar5;
}

/* @k10d nv_settings_mgr_apply_module_flags @ 0x10483ce0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
void nv_settings_mgr_apply_module_flags(void *param_1,int param_2)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int uStack_c;
  
  iVar3 = 0;
  uStack_c = 5;
  iVar2 = 0;
  do {
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)
                ((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,*(uint32_t *)(param_2 + iVar2));
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3 + 1);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)
                ((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,*(uint32_t *)(param_2 + iVar2 + 4))
      ;
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3 + 2);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)
                ((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,*(uint32_t *)(param_2 + iVar2 + 8))
      ;
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3 + 3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)
                ((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,
                 *(uint32_t *)(param_2 + iVar2 + 0xc));
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar3 + 4);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[4].fn)
                ((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,
                 *(uint32_t *)(param_2 + iVar2 + 0x10));
    }
    iVar3 = iVar3 + 5;
    uStack_c = uStack_c + -1;
    iVar2 = iVar2 + 0x14;
  } while (-1 < uStack_c);
  return;
}

/* @k10d nv_settings_mgr_collect_module_status @ 0x10483dc2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
uint32_t nv_settings_mgr_collect_module_status(void *param_1,int param_2)

{
  int *piVar1;
  uint32_t uVar2;
  int iVar3;
  int iVar4;
  int uStack_c;
  
  iVar4 = 0;
  uStack_c = 5;
  iVar3 = 0;
  do {
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar4);
    if (piVar1 == (int *)0x0) {
      *(uint32_t *)(param_2 + iVar3) = 0;
    }
    else {
      uVar2 = (((vtbl_entry*)(*piVar1))[5].fn)((int)((vtbl_entry*)(*piVar1))[5].adj + (int)piVar1);
      *(uint32_t *)(param_2 + iVar3) = uVar2;
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar4 + 1);
    if (piVar1 == (int *)0x0) {
      *(uint32_t *)(param_2 + iVar3 + 4) = 0;
    }
    else {
      uVar2 = (((vtbl_entry*)(*piVar1))[5].fn)((int)((vtbl_entry*)(*piVar1))[5].adj + (int)piVar1);
      *(uint32_t *)(param_2 + iVar3 + 4) = uVar2;
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar4 + 2);
    if (piVar1 == (int *)0x0) {
      *(uint32_t *)(param_2 + iVar3 + 8) = 0;
    }
    else {
      uVar2 = (((vtbl_entry*)(*piVar1))[5].fn)((int)((vtbl_entry*)(*piVar1))[5].adj + (int)piVar1);
      *(uint32_t *)(param_2 + iVar3 + 8) = uVar2;
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar4 + 3);
    if (piVar1 == (int *)0x0) {
      *(uint32_t *)(param_2 + iVar3 + 0xc) = 0;
    }
    else {
      uVar2 = (((vtbl_entry*)(*piVar1))[5].fn)((int)((vtbl_entry*)(*piVar1))[5].adj + (int)piVar1);
      *(uint32_t *)(param_2 + iVar3 + 0xc) = uVar2;
    }
    piVar1 = (int *)nv_settings_mgr_get_module(param_1,iVar4 + 4);
    if (piVar1 == (int *)0x0) {
      *(uint32_t *)(param_2 + iVar3 + 0x10) = 0;
    }
    else {
      uVar2 = (((vtbl_entry*)(*piVar1))[5].fn)((int)((vtbl_entry*)(*piVar1))[5].adj + (int)piVar1);
      *(uint32_t *)(param_2 + iVar3 + 0x10) = uVar2;
    }
    iVar4 = iVar4 + 5;
    uStack_c = uStack_c + -1;
    iVar3 = iVar3 + 0x14;
  } while (-1 < uStack_c);
  return 0x1e;
}

/* @k10d nv_settings_mgr_verify_flash @ 0x10483ece
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Writes four settings blocks to flash and verifies them by reading back and comparing
 *   against expected values.
 * summary:
 *   Iterates four times, writing a block from DAT_105ab898 via
 *   write_field_at_offset_four_104282f8, saving settings via nv_settings_mgr_save_block0, writing
 *   a magic pattern (0xa55a5aa5), and calling nv_settings_mgr_load_block0. It then
 *   reads back via get_field_at_offset_four_104282fe and compares to the expected value. If
 *   any mismatch occurs, it calls nv_settings_mgr_reset_block0, re-saves settings, and
 *   returns 0; otherwise returns 1.
 * @end */
int nv_settings_mgr_verify_flash(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iStack_c;
  
  uVar1 = get_sram_address_0x8001dedc();
  iStack_c = 1;
  uVar4 = 0;
  iVar3 = 0;
  do {
    write_field_at_offset_four_104282f8(uVar1,*(uint32_t *)(DAT_105ab898/*ROM*/ + iVar3));
    nv_settings_mgr_save_block0(param_1);
    write_field_at_offset_four_104282f8(uVar1,0xa55a5aa5);
    nv_settings_mgr_load_block0(param_1);
    iVar2 = get_field_at_offset_four_104282fe(uVar1);
    if (iVar2 != *(int *)(DAT_105ab898/*ROM*/ + iVar3)) {
      iStack_c = 0;
      break;
    }
    uVar4 = uVar4 + 1;
    iVar3 = iVar3 + 4;
  } while (uVar4 < 4);
  if (iStack_c == 0) {
    nv_settings_mgr_reset_block0(param_1);
    nv_settings_mgr_save_block0(param_1);
  }
  return iStack_c;
}

/* @k10d nv_settings_mgr_set_block0 @ 0x10483f6c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Stores param_2 into the 8th byte-offset field of param_1 only if that field is
 *   currently zero, returning 1 on success.
 * summary:
 *   The function checks if param_2 is non-zero and the integer at param_1+8 is zero. If
 *   both conditions hold, it writes param_2 to that location and returns 1; otherwise it
 *   returns 0. No callees are invoked, and the specific role of the object at param_1 is
 *   not determinable from the code alone.
 * @end */
uint32_t nv_settings_mgr_set_block0(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_2 != 0) && (*(int *)((int)param_1 + 8) == 0)) {
    *(int *)((int)param_1 + 8) = param_2;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d nv_settings_mgr_set_block1 @ 0x10483f84
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Stores param_2 into the struct field at offset 0xc if that field is currently zero,
 *   returning 1 on success.
 * summary:
 *   Checks if the integer at offset 0xc of the object pointed to by param_1 is zero. If so,
 *   and if param_2 is non-zero, it writes param_2 to that location and returns 1.
 *   Otherwise, it returns 0. No other side effects or callees are present.
 * @end */
uint32_t nv_settings_mgr_set_block1(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_2 != 0) && (*(int *)((int)param_1 + 0xc) == 0)) {
    *(int *)((int)param_1 + 0xc) = param_2;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d nv_settings_mgr_set_module @ 0x10483f9c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
uint32_t nv_settings_mgr_set_module(void *param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_2 < 0x1e) && (param_3 != 0)) {
    if (*(int *)((int)param_1 + param_2 * 4 + 0x10) == 0) {
      *(int *)((int)param_1 + param_2 * 4 + 0x10) = param_3;
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d nv_settings_mgr_get_block0 @ 0x10483fc0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
uint32_t nv_settings_mgr_get_block0(void *param_1)

{
  return *(uint32_t *)((int)param_1 + 8);
}
