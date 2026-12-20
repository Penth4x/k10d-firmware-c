/* ---------------------------------------------------------------------------
 * cluster_map.c — ClusterMap (vtable 0x105aaebc, 0x10 bytes: byte map, count, cursor), 16 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cluster_map.h"

/* @k10d cluster_map_new @ 0x1047e398
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105aaebc; returns param_1)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aaebc (vtable 0x105aaebc, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105aaebc; returns param_1
 * @end */
void cluster_map_new(cls_105aaebc *param_1)

{
  if ((param_1 != (cls_105aaebc *)0x0) ||
     (param_1 = (cls_105aaebc *)heap_alloc((void *)0x10), param_1 != (cls_105aaebc *)0x0)) {
    param_1->field_0xc = (uint32_t)&DAT_105aaebc/*ROM*/;
    param_1->field_0x0 = 0;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
  }
  return;
}

/* @k10d cluster_map_delete @ 0x1047e3c6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105aaebc: resets the vtable and frees the object when
 *   the flag bit is set.
 * summary:
 *   Takes a this pointer and a flags word. If the object is non-NULL, it overwrites the
 *   vtable pointer at offset 0xc with the class vtable address 0x105aaebc. If bit 0 of the
 *   flags parameter is set, it calls heap_free on the object. This matches the standard C++
 *   deleting destructor pattern (store vtable, then free if heap-allocated).
 * @end */
void cluster_map_delete(void *param_1,uint param_2)

{
  if ((param_1 != 0) &&
     (*(void **)((int)param_1 + 0xc) = &DAT_105aaebc/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cluster_map_alloc @ 0x1047e3e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint32_t cluster_map_alloc(cls_105aaebc *param_1,int param_2,void *param_3)

{
  void *pvVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  if ((param_1->field_0x0 == 0) && (param_3 != 0)) {
    pvVar1 = (void *)get_system_heap();
    iVar2 = mempool_get_block(pvVar1,param_3,param_2);
    param_1->field_0x0 = iVar2;
    if (iVar2 != 0) {
      param_1->field_0x4 = (uintptr_t)(param_3);
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d cluster_map_release @ 0x1047e426
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint32_t cluster_map_release(cls_105aaebc *param_1)

{
  void *pvVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  if (param_1->field_0x0 != 0) {
    pvVar1 = (void *)get_system_heap();
    iVar2 = mempool_release_block(pvVar1,(char*)(param_1) ->field_0x0);
    if (iVar2 != 0) {
      param_1->field_0x0 = 0;
      param_1->field_0x4 = 0;
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d cluster_map_clear @ 0x1047e45e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if the first field of the object is non-null and calls fill_byte_array to
 *   release it, returning whether it was set.
 * summary:
 *   Reads the pointer at offset 0 of the object (param_1). If non-null, it invokes
 *   fill_byte_array with that pointer, 0, and the value at offset 4 (param_1[1]). Returns
 *   true if the pointer was non-null. The callee fill_byte_array is not named, so the
 *   specific resource being released is unknown.
 * @end */
bool cluster_map_clear(cls_105aaebc *param_1)

{
  void *pvVar1;
  
  pvVar1 = (char*)(param_1) ->field_0x0;
  if (pvVar1 != 0) {
    fill_byte_array(pvVar1,0,param_1->field_0x4);
  }
  return pvVar1 != 0;
}

/* @k10d cluster_map_set_cursor @ 0x1047e480
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void cluster_map_set_cursor(void *param_1,uint32_t param_2)

{
  *(uint32_t *)((int)param_1 + 8) = param_2;
  return;
}

/* @k10d cluster_map_get_cursor @ 0x1047e486
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 170_settings_manager (address-natural: after cluster_map_set_cursor 0x1047e480)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cluster_map_get_cursor(int param_1)

{
  return *(uint32_t *)(param_1 + 8);
}

/* @k10d cluster_map_find_first @ 0x1047e48c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls cluster_map_scan_fwd with the first argument and a second argument of 0,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that forwards param_1 to cluster_map_scan_fwd along with a
 *   constant zero as the second parameter. It returns the value produced by the callee
 *   directly in r4. No other side effects or state modifications are visible in this
 *   function.
 * @end */
uint32_t cluster_map_find_first(int *param_1)

{
  uint32_t uVar1;
  
  uVar1 = cluster_map_scan_fwd(param_1,0);
  return uVar1;
}

/* @k10d cluster_map_find_next @ 0x1047e496
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Adds one to the second argument and forwards both to cluster_map_scan_fwd, returning
 *   its result.
 * summary:
 *   This is a thin wrapper that increments param_2 by 1 and passes the adjusted value along
 *   with param_1 to cluster_map_scan_fwd. The return value of the callee is passed
 *   directly back to the caller. No other side effects or memory accesses are visible in
 *   this function.
 * @end */
uint32_t cluster_map_find_next(int *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = cluster_map_scan_fwd(param_1,param_2 + 1);
  return uVar1;
}

/* @k10d cluster_map_find_prev @ 0x1047e4a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Subtracts one from the second argument and forwards both to cluster_map_scan_back,
 *   returning its result.
 * summary:
 *   This is a thin wrapper that decrements param_2 by 1 and passes the adjusted value along
 *   with param_1 to cluster_map_scan_back. It returns whatever cluster_map_scan_back
 *   returns. No other side effects or memory accesses are visible in this function.
 * @end */
uint32_t cluster_map_find_prev(int *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = cluster_map_scan_back(param_1,param_2 + -1);
  return uVar1;
}

/* @k10d cluster_map_rank_of @ 0x1047e4aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 60 bytes)
 * unit: 170_settings_manager (address-natural: after cluster_map_find_prev 0x1047e4a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int cluster_map_rank_of(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *param_1;
  iVar1 = 0;
  if ((iVar3 != 0) && (iVar2 = 0, 0 < param_1[1])) {
    do {
      if (*(char *)(iVar3 + iVar2) == '\x01') {
        iVar1 = iVar1 + 1;
      }
      if (iVar2 == param_2) {
        if (*(char *)(iVar3 + iVar2) != '\x01') {
          return -1;
        }
        return iVar1;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 < param_1[1]);
  }
  return -1;
}

/* @k10d cluster_map_count_set @ 0x1047e4e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 170_settings_manager (address-natural: after cluster_map_find_prev 0x1047e4a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int cluster_map_count_set(int *param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  if (*param_1 != 0) {
    iVar2 = 0;
    if (0 < param_1[1]) {
      do {
        if (*(char *)(*param_1 + iVar2) == '\x01') {
          iVar1 = iVar1 + 1;
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 < param_1[1]);
    }
  }
  return iVar1;
}

/* @k10d cluster_map_set @ 0x1047e50c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 170_settings_manager (address-natural: after cluster_map_find_prev 0x1047e4a0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cluster_map_set(int *param_1,int param_2,uint8_t param_3)

{
  uint32_t uVar1;
  
  if ((param_2 < 0) || (param_1[1] <= param_2)) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
    *(uint8_t *)(*param_1 + param_2) = param_3;
  }
  return uVar1;
}

/* @k10d cluster_map_get @ 0x1047e526
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint8_t cluster_map_get(int *param_1,int param_2)

{
  uint8_t uVar1;
  
  if ((param_2 < 0) || (param_1[1] <= param_2)) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint8_t *)(*param_1 + param_2);
  }
  return uVar1;
}

/* @k10d cluster_map_scan_fwd @ 0x1047e53e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
int cluster_map_scan_fwd(int *param_1,int param_2)

{
  if (((-1 < param_2) && (param_2 < param_1[1])) && (*param_1 != 0)) {
    do {
      if (*(char *)(*param_1 + param_2) == '\x01') {
        return param_2;
      }
      param_2 = param_2 + 1;
    } while (param_2 < param_1[1]);
  }
  return -1;
}

/* @k10d cluster_map_scan_back @ 0x1047e572
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
int cluster_map_scan_back(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = -1;
  iVar2 = iVar1;
  if (((-1 < param_2) && (param_2 < param_1[1])) && (*param_1 != 0)) {
    for (; (iVar2 = iVar1, -1 < param_2 &&
           (iVar2 = param_2, *(char *)(*param_1 + param_2) != '\x01')); param_2 = param_2 + -1) {
    }
  }
  return iVar2;
}
