/* ---------------------------------------------------------------------------
 * dcf_ext_registry.c — DcfExtRegistry (vtable 0x105aae0c, 0x1c bytes, singleton 0x80048814: 3-char DCF file extension registry), 10 functions (Unit 169)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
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
    dcf_ext_registry_new((DcfExtRegistry *)0x80048814/*SDRAM*/);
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
void dcf_ext_registry_stop(DcfExtRegistry *self)

{
  void **it;
  
  it = self->entries.begin;
  if (it != self->entries.end) {
    do {
      heap_free_2(*it);
      it = ptr_vec_erase(&self->entries, it);
    } while (it != self->entries.end);
  }
  return;
}

/* @k10d dcf_ext_registry_find_by_type @ 0x1047ddec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 169_settings_manager (unit names are model-proposed)
 * @end */
int *dcf_ext_registry_find_by_type(DcfExtRegistry *self, int type_id)

{
  void **it;
  
  it = self->entries.begin;
  if (it != self->entries.end) {
    do {
      if (type_id == *(int *)*it) {
        return (int *)*it + 1;
      }
      it = it + 1;
    } while (it != self->entries.end);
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
uint32_t dcf_ext_registry_find_by_ext(DcfExtRegistry *self, void *ext)

{
  int iVar1;
  void **it;
  uint32_t *entry;
  
  it = self->entries.begin;
  if (it != self->entries.end) {
    do {
      entry = (uint32_t *)*it;
      iVar1 = dcf_ext_strcasecmp(ext, (byte *)(entry + 1));
      if (iVar1 == 0) {
        return *entry;
      }
      it = it + 1;
    } while (it != self->entries.end);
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
uint32_t dcf_ext_registry_register(DcfExtRegistry *self, int type_id, char *ext)

{
  int iVar1;
  int *piVar2;
  uint32_t uVar3;
  int *piStack_c;
  
  iVar1 = count_string_bytes(ext);
  uVar3 = 0;
  if ((((iVar1 == 3) && (type_id != -1)) && (iVar1 = dcf_ext_registry_find_by_ext(self, ext), iVar1 == -1)) &&
     (iVar1 = (int)dcf_ext_registry_find_by_type(self, type_id), iVar1 == 0)) {
    piVar2 = (int *)heap_alloc((void *)sizeof(DcfExtEntry));
    *piVar2 = type_id;
    copy_null_terminated_string(piVar2 + 1, ext);
    piStack_c = piVar2;
    uVar3 = ptr_vec_push_back(&self->entries, &piStack_c);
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
DcfExtRegistry *dcf_ext_registry_new(DcfExtRegistry *self)

{
  if ((self != (DcfExtRegistry *)0x0) ||
     (self = (DcfExtRegistry *)heap_alloc((void *)sizeof(DcfExtRegistry)), self != (DcfExtRegistry *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    self->vtable = 0x105aae0c/*ROM*/;
    ptr_vec_new(&self->entries, NULL);
  }
  return self;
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
void dcf_ext_registry_delete(DcfExtRegistry *self, uint flags)

{
  if (self != (DcfExtRegistry *)0x0) {
    self->vtable = 0x105aae0c/*ROM*/;
    ptr_vec_delete(&self->entries, 2);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)&self->vtable),0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
