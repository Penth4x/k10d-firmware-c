#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_init_241.h"
#include "settings_framework_238.h"
#include "gui_rect.h"
#include "exif_tag_entry.h"
#include "exif_ifd_table.h"
#include "imaging_ctx_ops.h"

/* @k10d cls_105b989c_new @ 0x104cf6e4
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b989c; returns param_1)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b989c (vtable 0x105b989c, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b989c; returns param_1
 * @end */

int cls_105b989c_new(cls_105b989c *param_1)

{
  if ((param_1 != (cls_105b989c *)0x0) ||
     (param_1 = (cls_105b989c *)heap_alloc((void *)0x10), param_1 != (cls_105b989c *)0x0)) {
    gui_rect_new((GuiRect *)(void *)(param_1));
    param_1->field_0xc = (uint32_t)&DAT_105b989c/*ROM*/;
  }
  return (int)param_1;
}

/* @k10d cls_105b989c_delete @ 0x104cf71a
 * name: verified (structural evidence: stores vtable 0x105b989c to *this; heap_free(this) under (param_2 & 1))
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b989c (vtable 0x105b989c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b989c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b989c_delete(cls_105b989c *param_1,uint param_2)

{
  if (param_1 != (cls_105b989c *)0x0) {
    param_1->field_0xc = (uint32_t)&DAT_105b989c/*ROM*/;
    gui_rect_delete((GuiRect *)(void *)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105b999c_new @ 0x104cf752
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b999c; returns param_1)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b999c (vtable 0x105b999c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b999c; returns param_1
 * @end */

void cls_105b999c_new(cls_105b999c *param_1)

{
  if ((param_1 != (cls_105b999c *)0x0) ||
     (param_1 = (cls_105b999c *)heap_alloc((void *)4), param_1 != (cls_105b999c *)0x0)) {
    param_1->field_0x0 = 0x105b999c/*ROM*/;
  }
  return;
}

/* @k10d cls_105b999c_delete @ 0x104cf772
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b999c: resets the vtable and frees the object when
 *   the heap flag is set.
 * summary:
 *   Sets the object's vtable pointer to 0x105b999c (its own class vtable) to mark it as
 *   deleted. If the low bit of param_2 is set, calls heap_free to release the object. This
 *   is virtual slot 1 of cls_105b999c, matching the standard C++ deleting destructor
 *   pattern.
 * @end */

void cls_105b999c_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105b999c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105b99ec_new @ 0x104cf792
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b99ec; returns param_1)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b99ec (vtable 0x105b99ec, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b99ec; returns param_1
 * @end */

void cls_105b99ec_new(cls_105b99ec *param_1)

{
  if ((param_1 != (cls_105b99ec *)0x0) ||
     (param_1 = (cls_105b99ec *)heap_alloc((void *)4), param_1 != (cls_105b99ec *)0x0)) {
    param_1->field_0x0 = 0x105b99ec/*ROM*/;
  }
  return;
}

/* @k10d cls_105b99ec_delete @ 0x104cf7b2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b99ec: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   Sets the object's first word (vtable pointer) to 0x105b99ec, then calls heap_free on
 *   the object if param_2 has bit 0 set. This matches the standard C++ deleting destructor
 *   pattern (store vtable, free if owned). It is virtual slot 1 of cls_105b99ec and is
 *   called by the deleting destructors of cls_105b68e8 and cls_105b9aac, indicating it is a
 *   base-class destructor.
 * @end */

void cls_105b99ec_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105b99ec/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_105b9a3c_new @ 0x104cf7d2
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b9a3c; returns param_1)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9a3c (vtable 0x105b9a3c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b9a3c; returns param_1
 * @end */

cls_105b9a3c * cls_105b9a3c_new(cls_105b9a3c *param_1)

{
  if ((param_1 != (cls_105b9a3c *)0x0) ||
     (param_1 = (cls_105b9a3c *)heap_alloc((void *)4), param_1 != (cls_105b9a3c *)0x0)) {
    param_1->field_0x0 = 0x105b9a3c/*ROM*/;
  }
  return param_1;
}

/* @k10d cls_105b9a3c_delete @ 0x104cf7f2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105b9a3c: resets the vtable pointer and frees the
 *   object if the flag bit is set.
 * summary:
 *   Sets the first word of the object (param_1) to the vtable address 0x105b9a3c, then
 *   calls heap_free on the object if param_2 has bit 0 set. This matches the standard
 *   Cfront deleting-destructor idiom: store the vtable, then free the heap block when the
 *   allocation flag is present. It is virtual slot 1 of cls_105b9a3c and is invoked by the
 *   deleting destructors of cls_105b9a7c and cls_105b9b2c, indicating it is a base-class
 *   cleanup routine.
 * @end */

void cls_105b9a3c_delete(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x105b9a3c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_1_stub_104cf812 @ 0x104cf812
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 241_settings_init (address-natural: after cls_105b9a3c_delete 0x104cf7f2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104cf812(void)

{
  return 1;
}

/* @k10d return_1_stub_104cf816 @ 0x104cf816
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 241_settings_init (address-natural: after cls_105b9a3c_delete 0x104cf7f2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104cf816(void)

{
  return 1;
}

/* @k10d empty_stub_104cf81a @ 0x104cf81a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 241_settings_init (address-natural: after cls_105b9a3c_delete 0x104cf7f2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104cf81a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_0_stub_104cf81c @ 0x104cf81c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 241_settings_init (address-natural: after cls_105b9a3c_delete 0x104cf7f2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104cf81c(void)

{
  return 0;
}

/* @k10d cls_105b9a6c_new @ 0x104cf820
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x105b9a6c; returns param_1)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9a6c (vtable 0x105b9a6c, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x105b9a6c; returns param_1
 * @end */

/* WARNING: Instruction at (ram,0x104cf83a) overlaps instruction at (ram,0x104cf838)
    */

int cls_105b9a6c_new(cls_105b9a6c *param_1)

{
  if ((param_1 != (cls_105b9a6c *)0x0) ||
     (param_1 = (cls_105b9a6c *)heap_alloc((void *)0x38), param_1 != (cls_105b9a6c *)0x0)) {
    cls_105b9664_new((cls_105b9664 *)param_1,2);
    param_1->field_0x28 = 0x105b9a6c/*ROM*/;
    param_1->field_0x2c = 0xffffffff;
    param_1->field_0x30 = 0xffffffff;
    param_1->field_0x34 = 0;
  }
  return (int)param_1;
}

/* @k10d cls_105b9a6c_delete @ 0x104cf86a
 * name: verified (structural evidence: stores vtable 0x105b9a6c to *this; heap_free(this) under (param_2 & 1))
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9a6c (vtable 0x105b9a6c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9a6c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9a6c_delete(cls_105b9a6c *param_1,uint param_2)

{
  if (param_1 != (cls_105b9a6c *)0x0) {
    param_1->field_0x28 = 0x105b9a6c/*ROM*/;
    cls_105b9664_delete((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d cls_105b9a7c_new @ 0x104cf8a2
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b9a7c; returns param_1)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9a7c (vtable 0x105b9a7c, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b9a7c; returns param_1
 * @end */

cls_105b9a3c * cls_105b9a7c_new(cls_105b9a7c *param_1)

{
  if ((param_1 != (cls_105b9a7c *)0x0) ||
     (param_1 = (cls_105b9a7c *)heap_alloc((void *)4), (cls_105b9a3c *)param_1 != (cls_105b9a3c *)0x0)) {
    cls_105b9a3c_new((cls_105b9a3c *)param_1);
    ((cls_105b9a3c *)param_1)->field_0x0 = 0x105b9a7c/*ROM*/;
  }
  return (cls_105b9a3c *)param_1;
}

/* @k10d cls_105b9a7c_delete @ 0x104cf8d6
 * name: verified (structural evidence: stores vtable 0x105b9a7c to *this; heap_free(this) under (param_2 & 1))
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9a7c (vtable 0x105b9a7c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9a7c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9a7c_delete(cls_105b9a7c *param_1,uint param_2)

{
  if (param_1 != (cls_105b9a7c *)0x0) {
    param_1->field_0x0 = 0x105b9a7c/*ROM*/;
    cls_105b9a3c_delete((uint32_t *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_1_stub_104cf90c @ 0x104cf90c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 241_settings_init (address-natural: after cls_105b9a7c_delete 0x104cf8d6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104cf90c(void)

{
  return 1;
}

/* @k10d return_1_stub_104cf910 @ 0x104cf910
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 241_settings_init (address-natural: after cls_105b9a7c_delete 0x104cf8d6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104cf910(void)

{
  return 1;
}

/* @k10d empty_stub_104cf914 @ 0x104cf914
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 241_settings_init (address-natural: after cls_105b9a7c_delete 0x104cf8d6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104cf914(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_helper_if_flag_set_104cf916 @ 0x104cf916
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Calls a helper with three args if a status check passes, then clears a byte at offset
 *   0x24.
 * summary:
 *   First calls invoke_virtual_method_on_allocated_object to get a status; if non-zero,
 *   calls return_constant_one_104cfa16 with the three parameters. If that also returns non-
 *   zero, writes 0 to the byte at param_2+0x24 and returns 1, otherwise returns 0. The
 *   specific subsystem is not identifiable from the available information.
 * @end */

uint32_t call_helper_if_flag_set_104cf916(cls_105b9a7c *param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  iVar1 = invoke_virtual_method_on_allocated_object((uint32_t)param_1, (uint32_t)param_2, (uint32_t)param_3);
  if ((iVar1 != 0) && (iVar1 = return_constant_one_104cfa16((int)param_1,param_2,param_3), iVar1 != 0)) {
    *(uint8_t *)(param_2 + 0x24) = 0;
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d invoke_virtual_method_on_allocated_object @ 0x104cf942
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Allocates an object via find_entry_by_ushort_key, configures it, and calls a virtual
 *   method on it with parameters derived from the input structs.
 * summary:
 *   The function retrieves a pointer from param_3, allocates an object of size 0x112 using
 *   find_entry_by_ushort_key, and initializes it with write_word_to_dynamic_array based on
 *   a value in param_2. It then constructs a local object (cls_105b9aac_new), gathers
 *   arguments from param_2 and param_3, and invokes a virtual method (slot 3) on the
 *   allocated object. The local object is deleted before returning the result of the
 *   virtual call.
 * @end */

uint32_t invoke_virtual_method_on_allocated_object(uint32_t param_1,int param_2,int param_3)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint16_t uVar5;
  uint32_t uVar6;
  cls_105b9aac cStack_1c;
  
  iVar3 = *(int *)(param_3 + 8);
  iVar4 = (uint32_t)(exif_ifd_table_find_tag((ExifIfdTable *)(uintptr_t)(iVar3),0x112));
  uVar6 = 0;
  if (iVar4 != 0) {
    iVar2 = *(int *)(param_2 + 0x2c);
    uVar5 = 0;
    if (iVar2 == 0) {
      uVar5 = 1;
    }
    else if (iVar2 == 1) {
      uVar5 = 6;
    }
    else if (iVar2 == 2) {
      uVar5 = 8;
    }
    else if (iVar2 == 3) {
      uVar5 = 3;
    }
    exif_tag_entry_set_u16((ExifTagEntry *)(uintptr_t)(iVar4),0,uVar5);
    cls_105b9aac_new(&cStack_1c);
    FUN_104cfcd8((int)(&cStack_1c), (uint8_t)(*(uint8_t *)(param_3 + 0x10)));
    cStack_1c.field_0x8 = *(uint32_t *)(*(int *)(param_2 + 4) + 0x10);
    cStack_1c.field_0xc = **(uint32_t **)(param_2 + 4);
    cStack_1c.field_0x10 = *(uint32_t *)(param_3 + 0x14);
    iVar2 = *(int *)(iVar4 + 0x10);
    sVar1 = *(short *)(iVar2 + 0x18);
    iVar3 = exif_ifd_table_get_tag_entry_offset((ExifIfdTable *)(uintptr_t)(iVar3),0x112);
    uVar6 = (((vtbl_entry*)(iVar2))[3].fn)(sVar1 + iVar4,&cStack_1c,iVar3);
    cls_105b9aac_delete(&cStack_1c,2);
  }
  return uVar6;
}

/* @k10d return_constant_one_104cfa16 @ 0x104cfa16
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 241_settings_init (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_104cfa16(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2)

{
  return 1;
}

/* @k10d cls_105b9aac_new @ 0x104cfa1a
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105b9aac; returns param_1)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b9aac (vtable 0x105b9aac, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105b9aac; returns param_1
 * @end */

cls_105b99ec * cls_105b9aac_new(cls_105b9aac *param_1)

{
  if ((param_1 != (cls_105b9aac *)0x0) ||
     (param_1 = (cls_105b9aac *)heap_alloc((void *)0x14), (cls_105b99ec *)param_1 != (cls_105b99ec *)0x0)) {
    cls_105b99ec_new((cls_105b99ec *)param_1);
    ((cls_105b99ec *)param_1)->field_0x0 = 0x105b9aac/*ROM*/;
    *(uint8_t *)((uint8_t *)param_1 + 0x4) = 0x0;
    *(uint8_t *)((uint8_t *)param_1 + 0x5) = 0x0;
    param_1->field_0x8 = 0x0;
    param_1->field_0xc = 0x0;
    param_1->field_0x10 = 0x0;
  }
  return (cls_105b99ec *)param_1;
}

/* @k10d cls_105b9aac_delete @ 0x104cfa68
 * name: verified (structural evidence: stores vtable 0x105b9aac to *this; heap_free(this) under (param_2 & 1))
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b9aac (vtable 0x105b9aac): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b9aac to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105b9aac_delete(cls_105b9aac *param_1,uint param_2)

{
  if (param_1 != (cls_105b9aac *)0x0) {
    param_1->field_0x0 = 0x105b9aac/*ROM*/;
    cls_105b99ec_delete((uint32_t *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_virtual_slot_two_104cfa9e @ 0x104cfa9e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 241_settings_init (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 of an object stored at offset 8, conditionally calling slot 1 if
 *   the first call returns non-zero.
 * summary:
 *   The function retrieves a pointer from param_1+8 and performs a virtual call to slot 2
 *   (vtable offset 0x34) with arguments derived from param_1 and param_4. If the result is
 *   non-zero, it performs a second virtual call to slot 1 (vtable offset 0x2c) with param_2
 *   and param_3. It returns the result of the second call or zero if the first call failed.
 * @end */

uint32_t dispatch_virtual_slot_two_104cfa9e(cls_105b9aac *param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)param_1->field_0x8;
  iVar2 = (((vtbl_entry*)(iVar2))[6].fn)
                    ((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar2))[6].adj,param_1->field_0xc,
                     param_1->field_0x10 + param_4,0);
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else {
    iVar2 = *(int *)param_1->field_0x8;
    uVar1 = (((vtbl_entry*)(iVar2))[5].fn)
                      ((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar2))[5].adj,param_1->field_0xc,
                       param_2,param_3);
  }
  return uVar1;
}

/* @k10d write_bytes_via_virtual_interface @ 0x104cfaf6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 241_settings_init (unit names are model-proposed)
 * @end */

int write_bytes_via_virtual_interface(cls_105b9aac *param_1,int param_2,uint param_3,int param_4)

{
  int iVar1;
  int iVar2;
  uint uStack_20;
  uint uStack_1c;
  uint8_t auStack_a[2];
  
  iVar2 = *(int *)param_1->field_0x8;
  iVar2 = (((vtbl_entry*)(iVar2))[6].fn)
                    ((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar2))[6].adj,param_1->field_0xc,
                     param_1->field_0x10 + param_4,0);
  iVar1 = 0;
  if (iVar2 != 0) {
    iVar1 = 1;
    if (param_1->field_0x4 == '\0') {
      uStack_20 = 0;
      if (param_3 != 0) {
        iVar2 = 0;
        do {
          auStack_a[0] = (uint8_t)*(uint16_t *)(iVar2 + param_2);
          auStack_a[1] = (uint8_t)((ushort)*(uint16_t *)(iVar2 + param_2) >> 8);
          iVar1 = *(int *)param_1->field_0x8;
          iVar1 = (((vtbl_entry*)(iVar1))[5].fn)
                            ((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[5].adj,
                             param_1->field_0xc,&auStack_a[0],2);
          if (iVar1 == 0) {
            return 0;
          }
          iVar2 = iVar2 + 2;
          uStack_20 = uStack_20 + 1;
        } while (uStack_20 < param_3);
      }
    }
    else {
      uStack_1c = 0;
      if (param_3 != 0) {
        iVar2 = 0;
        do {
          auStack_a[0] = (uint8_t)((ushort)*(uint16_t *)(iVar2 + param_2) >> 8);
          auStack_a[1] = (uint8_t)*(uint16_t *)(iVar2 + param_2);
          iVar1 = *(int *)param_1->field_0x8;
          iVar1 = (((vtbl_entry*)(iVar1))[5].fn)
                            ((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[5].adj,
                             param_1->field_0xc,&auStack_a[0],2);
          if (iVar1 == 0) {
            return 0;
          }
          iVar2 = iVar2 + 2;
          uStack_1c = uStack_1c + 1;
        } while (uStack_1c < param_3);
      }
    }
  }
  return iVar1;
}

/* @k10d write_words_via_virtual_slot @ 0x104cfbe0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 241_settings_init (unit names are model-proposed)
 * @end */

uint32_t write_words_via_virtual_slot(cls_105b9aac *param_1,int param_2,uint param_3,int param_4)

{
  struct {
    uint8_t uStack_c;
    uint8_t uStack_b;
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_c;
  uint32_t uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  iVar3 = *(int *)param_1->field_0x8;
  iVar3 = (((vtbl_entry*)(iVar3))[6].fn)
                    ((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar3))[6].adj,param_1->field_0xc,
                     param_1->field_0x10 + param_4,0);
  uVar1 = 0;
  if (iVar3 != 0) {
    uVar2 = 0;
    if (param_1->field_0x4 == '\0') {
      iVar3 = 0;
      if (param_3 != 0) {
        do {
          _cfg_c.uStack_c = (uint8_t)*(uint32_t *)(iVar3 + param_2);
          _cfg_c.uStack_b = (uint8_t)((uint)*(uint32_t *)(iVar3 + param_2) >> 8);
          _cfg_c.uStack_a = (uint8_t)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x10);
          _cfg_c.uStack_9 = (uint8_t)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x18);
          iVar4 = *(int *)param_1->field_0x8;
          iVar4 = (((vtbl_entry*)(iVar4))[5].fn)
                            ((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar4))[5].adj,
                             param_1->field_0xc,&_cfg_c.uStack_c,4);
          if (iVar4 == 0) break;
          uVar2 = uVar2 + 1;
          iVar3 = iVar3 + 4;
        } while (uVar2 < param_3);
      }
    }
    else {
      iVar3 = 0;
      if (param_3 != 0) {
        while( true ) {
          _cfg_c.uStack_c = (uint8_t)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x18);
          _cfg_c.uStack_b = (uint8_t)((uint)*(uint32_t *)(iVar3 + param_2) >> 0x10);
          _cfg_c.uStack_a = (uint8_t)((uint)*(uint32_t *)(iVar3 + param_2) >> 8);
          _cfg_c.uStack_9 = (uint8_t)*(uint32_t *)(iVar3 + param_2);
          iVar4 = *(int *)param_1->field_0x8;
          iVar4 = (((vtbl_entry*)(iVar4))[5].fn)
                            ((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar4))[5].adj,
                             param_1->field_0xc,&_cfg_c.uStack_c,4);
          if (iVar4 == 0) break;
          uVar2 = uVar2 + 1;
          iVar3 = iVar3 + 4;
          if (param_3 <= uVar2) {
            return 1;
          }
        }
      }
    }
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d empty_stub_104cfcd2 @ 0x104cfcd2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 241_settings_init (address-natural: after write_words_via_virtual_slot 0x104cfbe0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104cfcd2(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_0_stub_104cfcd4 @ 0x104cfcd4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 241_settings_init (address-natural: after write_words_via_virtual_slot 0x104cfbe0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104cfcd4(void)

{
  return 0;
}

/* @k10d FUN_104cfcd8 @ 0x104cfcd8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 241_settings_init (address-natural: after write_words_via_virtual_slot 0x104cfbe0)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_104cfcd8(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d FUN_104cfcde @ 0x104cfcde
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 241_settings_init (address-natural: after FUN_104cfcd8 0x104cfcd8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_104cfcde(int param_1)

{
  return *(uint8_t *)(param_1 + 4);
}

/* @k10d FUN_104cfce4 @ 0x104cfce4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 241_settings_init (address-natural: after FUN_104cfcd8 0x104cfcd8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_104cfce4(int param_1)

{
  return *(uint8_t *)(param_1 + 5);
}
