/* ---------------------------------------------------------------------------
 * dcf_ext_registry.c — DcfExtRegistry (vtable 0x105aae0c, 0x1c bytes, singleton 0x80048814: 3-char DCF file extension registry), 10 functions (Unit 169)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ptr_vec.h"
#include "dcf_ext_registry.h"

/* @k10d dcf_ext_strcasecmp @ 0x1047dd46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 169_settings_manager (unit names are model-proposed)
 * @end */
int dcf_ext_strcasecmp(byte *param_1,byte *param_2)

{
  uint uVar1;
  uint uVar2;
  
  do {
    uVar1 = (uint)*param_1;
    param_1 = param_1 + 1;
    if ((0x40 < uVar1) && (uVar1 < 0x5b)) {
      uVar1 = uVar1 + 0x20;
    }
    uVar2 = (uint)*param_2;
    param_2 = param_2 + 1;
    if ((0x40 < uVar2) && (uVar2 < 0x5b)) {
      uVar2 = uVar2 + 0x20;
    }
  } while ((uVar1 != 0) && (uVar1 == uVar2));
  return uVar1 - uVar2;
}

/* @k10d dcf_ext_registry_get_instance @ 0x1047dd7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 169_settings_manager (unit names are model-proposed)
 * @end */
uint32_t dcf_ext_registry_get_instance(void)

{
  if (iRam80048830 == 0) {
    iRam80048830 = 1;
    dcf_ext_registry_new((void *)0x80048814/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010000/*SDRAM*/);
  }
  return 0x80048814/*SDRAM*/;
}

/* @k10d dcf_ext_registry_init @ 0x1047ddac
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 2) of class cls_105aae0c that simply returns 1.
 *   It has no arguments, no side effects, and no callees. The specific camera subsystem
 *   role cannot be determined from the code alone.
 * @end */
uint32_t dcf_ext_registry_init(void)

{
  return 1;
}

/* @k10d dcf_ext_registry_start @ 0x1047ddb0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 unconditionally.
 * summary:
 *   This function is a trivial stub that returns 1. It is virtual method slot 3 of class
 *   cls_105aae0c, which derives from cls_1059e4e0. No other logic, memory access, or side
 *   effects are present.
 * @end */
uint32_t dcf_ext_registry_start(void)

{
  return 1;
}

/* @k10d dcf_ext_registry_stop @ 0x1047ddb4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a linked list stored in the object and calls a helper on each element.
 * summary:
 *   Reads the head pointer at offset 4 and the end sentinel at offset 8 of the object
 *   passed in param_1. If they differ, it loops calling heap_free_2 on the current
 *   element's value, then advances the pointer via ptr_vec_erase until reaching the
 *   sentinel. This is a standard virtual method (slot 4) that performs a per-element
 *   operation over an internal list.
 * @end */
void dcf_ext_registry_stop(int param_1)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 4);
  if (piVar1 != *(int **)(param_1 + 8)) {
    do {
      heap_free_2((void *)(uintptr_t)(*piVar1));
      piVar1 = (int *)ptr_vec_erase((PtrVec *)(param_1 + 4),(void **)piVar1);
    } while (piVar1 != *(int **)(param_1 + 8));
  }
  return;
}

/* @k10d dcf_ext_registry_find_by_type @ 0x1047ddec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 169_settings_manager (unit names are model-proposed)
 * @end */
int * dcf_ext_registry_find_by_type(int param_1,int param_2)

{
  int *piVar1;
  
  piVar1 = *(int **)(param_1 + 4);
  if (piVar1 != *(int **)(param_1 + 8)) {
    do {
      if (param_2 == *(int *)*piVar1) {
        return (int *)*piVar1 + 1;
      }
      piVar1 = piVar1 + 1;
    } while (piVar1 != *(int **)(param_1 + 8));
  }
  return (int *)0x0;
}

/* @k10d dcf_ext_registry_find_by_ext @ 0x1047de16
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates a linked list and returns the first node whose payload matches a key via a
 *   callee.
 * summary:
 *   Treats param_1 as a container with a start pointer at offset 4 and an end pointer at
 *   offset 8. It walks the list, calling dcf_ext_strcasecmp with param_2 and
 *   the second word of each node. If the callee returns 0, the first word of the node is
 *   returned; otherwise it continues. Returns 0xffffffff if no match is found.
 * @end */
uint32_t dcf_ext_registry_find_by_ext(void *param_1,void *param_2)

{
  int iVar1;
  int *piVar2;
  uint32_t *puVar3;
  
  piVar2 = *(int **)((int)param_1 + 4);
  if (piVar2 != *(int **)((int)param_1 + 8)) {
    do {
      puVar3 = (uint32_t *)*piVar2;
      iVar1 = dcf_ext_strcasecmp(param_2,(char *)(puVar3 + 1));
      if (iVar1 == 0) {
        return *puVar3;
      }
      piVar2 = piVar2 + 1;
    } while (piVar2 != *(int **)((int)param_1 + 8));
  }
  return 0xffffffff;
}

/* @k10d dcf_ext_registry_register @ 0x1047de5c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates an event type and parameters, allocates an 8-byte payload, and enqueues it
 *   via ptr_vec_push_back.
 * summary:
 *   Checks the result of count_string_bytes(param_3) for a value of 3 and ensures param_2
 *   is not -1. It then calls dcf_ext_registry_find_by_ext and dcf_ext_registry_find_by_type
 *   for further validation. If successful, it allocates 8 bytes on the heap, stores param_2
 *   in the first word, copies param_3 into the second word via copy_null_terminated_string,
 *   and passes the pointer to ptr_vec_push_back along with a pointer derived
 *   from param_1. The return value of ptr_vec_push_back is returned.
 * @end */
uint32_t dcf_ext_registry_register(void *param_1,int param_2,char *param_3)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  int *piStack_c;
  
  iVar1 = count_string_bytes(param_3);
  uVar3 = 0;
  if ((((iVar1 == 3) && (param_2 != -1)) && (iVar1 = dcf_ext_registry_find_by_ext(param_1,param_3), iVar1 == -1)) &&
     (iVar1 = (int)dcf_ext_registry_find_by_type((int)(param_1),(int)(param_2)), iVar1 == 0)) {
    piVar2 = (int *)heap_alloc((void *)8);
    *piVar2 = param_2;
    copy_null_terminated_string(piVar2 + 1,param_3);
    piStack_c = piVar2;
    uVar3 = ptr_vec_push_back((PtrVec *)((int)param_1 + 4),&piStack_c);
  }
  return uVar3;
}

/* @k10d dcf_ext_registry_new @ 0x1047dec8
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105aae0c; returns param_1)
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105aae0c (vtable 0x105aae0c, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105aae0c; returns param_1
 * @end */
uint32_t * dcf_ext_registry_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x1c), param_1 != (uint32_t *)0x0)) {
    cls_1059e4e0_new(param_1);
    *param_1 = 0x105aae0c/*ROM*/;
    ptr_vec_new((PtrVec *)(param_1 + 1), NULL);
  }
  return param_1;
}

/* @k10d dcf_ext_registry_delete @ 0x1047df0a
 * name: verified (structural evidence: stores vtable 0x105aae0c to *this; heap_free(this) under (param_2 & 1))
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aae0c (vtable 0x105aae0c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aae0c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void dcf_ext_registry_delete(cls_105aae0c *param_1, uint param_2)

{
  if (param_1 != (cls_105aae0c *)0x0) {
    param_1->field_0x0 = 0x105aae0c/*ROM*/;
    ptr_vec_delete((PtrVec *)((char *)param_1 + 0x4), 2);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
