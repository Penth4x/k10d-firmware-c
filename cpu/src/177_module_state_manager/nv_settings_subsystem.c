/* ---------------------------------------------------------------------------
 * nv_settings_subsystem.c — NvSettingsSubsystem (vtable 0x105ab8d4, 0x08 bytes, singleton 0x800488fc: owns NvSettingsMgr & registers 32 static NV blocks), 7 functions (Unit 177)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"

/* @k10d nv_settings_subsystem_get_instance @ 0x10483fc6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_sr_driver_singleton)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a singleton object at 0x800488fc, initializing it on first call.
 * summary:
 *   Checks the flag at 0x80048904; if zero, sets it to 1, calls nv_settings_subsystem_new to
 *   construct the object at 0x800488fc, and calls prepend_to_singly_linked_list with
 *   0x8001007c. Returns the object pointer 0x800488fc. Prior notes identify this as the SR
 *   (Shake Reduction) driver singleton, which aligns with the camera subsystem context.
 * @end */
/* Lazily constructs the SR driver object at 0x800488fc on first call,
 * registers it in the linked list at 0x8001007c, and returns its address. */
uint32_t nv_settings_subsystem_get_instance(void)
{
    if (_DAT_80048904 == 0) {
        _DAT_80048904 = 1;
        nv_settings_subsystem_new((cls_105ab8d4 *)0x800488fc);
        prepend_to_singly_linked_list((void *)0x8001007c);
    }
    return 0x800488fc;
}

/* @k10d nv_settings_subsystem_init @ 0x10483ff8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Allocates and initializes a 0x88-byte object, then registers 30 event handlers via
 *   virtual calls.
 * summary:
 *   Allocates a 0x88-byte block and constructs an object of class cls_105ab8ac. It stores
 *   the pointer in param_1+4, invokes virtual slot 2 with argument 0, and then calls
 *   nv_settings_mgr_set_module 30 times with indices 0-29 and descending negative constants.
 *   The callees nv_settings_mgr_set_block0, nv_settings_mgr_set_block1, and nv_settings_mgr_set_module
 *   are unnamed, preventing definitive identification of the specific camera subsystem
 *   (e.g., AE, AF, or OSDC) being configured.
 * @end */
uint32_t nv_settings_subsystem_init(void *param_1)

{
  int *piVar1;
  uint32_t uVar2 = 0;
  
  piVar1 = (int *)heap_alloc((void *)0x88);
  *(int **)((int)param_1 + 4) = piVar1;
  if (piVar1 != (int *)0x0) {
    nv_settings_mgr_new(piVar1);
    uVar2 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0);
  }
  nv_settings_mgr_set_block0(*(void **)((int)param_1 + 4),-0x7ffb7784);
  nv_settings_mgr_set_block1(*(void **)((int)param_1 + 4),-0x7ffb7780);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0,-0x7ffb777c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),1,-0x7ffb7778);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),2,-0x7ffb7774);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),3,-0x7ffb7770);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),4,-0x7ffb776c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),5,-0x7ffb7768);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),6,-0x7ffb7764);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),7,-0x7ffb7760);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),8,-0x7ffb775c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),9,-0x7ffb7758);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),10,-0x7ffb7754);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0xb,-0x7ffb7750);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0xc,-0x7ffb774c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0xd,-0x7ffb7748);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0xe,-0x7ffb7744);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0xf,-0x7ffb7740);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x10,-0x7ffb773c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x11,-0x7ffb7738);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x12,-0x7ffb7734);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x13,-0x7ffb7730);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x14,-0x7ffb772c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x15,-0x7ffb7728);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x16,-0x7ffb7724);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x17,-0x7ffb7720);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x18,-0x7ffb771c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x19,-0x7ffb7718);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x1a,-0x7ffb7714);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x1b,-0x7ffb7710);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x1c,-0x7ffb770c);
  nv_settings_mgr_set_module(*(void **)((int)param_1 + 4),0x1d,-0x7ffb7708);
  return uVar2;
}

/* @k10d nv_settings_subsystem_start @ 0x104842ba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Dereferences a pointer at offset 4 of the input object and invokes virtual slot 3 of
 *   the resulting object with argument 0.
 * summary:
 *   The function retrieves a pointer from the second field (offset 4) of the input object.
 *   If the pointer is non-null, it performs a virtual call to slot 3 (vtable offset 0x1c)
 *   of the pointed-to object, passing 0 as the first argument. The return value of the
 *   virtual call is returned; otherwise, 0 is returned. No specific camera subsystem
 *   behavior is evident from the pseudocode alone.
 * @end */
uint32_t nv_settings_subsystem_start(cls_105ab8d4 *param_1)

{
  int *piVar1;
  uint32_t uVar2;
  
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 == (int *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(*piVar1))[3].fn)
                      ((void *)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1),0);
  }
  return uVar2;
}

/* @k10d nv_settings_subsystem_stop @ 0x104842e2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Destroys and clears the object pointer stored at offset 4 of the given structure.
 * summary:
 *   Reads the pointer at param_1+4. If non-null, invokes virtual slot 3 (offset 0x24) on
 *   that object, then re-reads the pointer and, if still non-null, invokes virtual slot 1
 *   (offset 0xc) with argument 3. Finally writes 0 to param_1+4. No other side effects are
 *   visible.
 * @end */
void nv_settings_subsystem_stop(cls_105ab8d4 *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[4].fn)((void *)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1));
    piVar1 = (int *)param_1->field_0x4;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  param_1->field_0x4 = (uintptr_t)((void *)0x0);
  return;
}

/* @k10d nv_settings_subsystem_new @ 0x10484328
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105ab8d4; returns param_1)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105ab8d4 (vtable 0x105ab8d4, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105ab8d4; returns param_1
 * @end */
cls_1059e380 * nv_settings_subsystem_new(cls_105ab8d4 *obj)

{
  if ((obj != (cls_105ab8d4 *)0x0) ||
     (obj = (cls_105ab8d4 *)heap_alloc((void *)8), (cls_1059e380 *)obj != (cls_1059e380 *)0x0)) {
    cls_1059e380_new((cls_1059e380 *)obj);
    ((cls_1059e380 *)obj)->field_0x0 = (uint32_t)&DAT_105ab8d4/*ROM*/;
    ((cls_1059e380 *)obj)->field1_0x4 = (uint32_t)(void *)0x0;
  }
  return (cls_1059e380 *)obj;
}

/* @k10d nv_settings_subsystem_delete @ 0x10484362
 * name: verified (structural evidence: stores vtable 0x105ab8d4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab8d4 (vtable 0x105ab8d4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab8d4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void nv_settings_subsystem_delete(cls_105ab8d4 *param_1,uint param_2)

{
  if (param_1 != (cls_105ab8d4 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105ab8d4/*ROM*/;
    nv_settings_subsystem_stop(param_1);
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d nv_settings_subsystem_init_blocks @ 0x1048439c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a sequence of 32 objects at consecutive SDRAM addresses and registers each
 *   with a helper.
 * summary:
 *   The function calls a series of distinct `cls_*_new` constructors, each writing to a
 *   4-byte slot starting at 0x8004887c and incrementing by 4. After each construction, it
 *   calls prepend_to_singly_linked_list with a corresponding pointer in the 0x800100xx
 *   range. The pattern suggests initializing a fixed-size array of objects and registering
 *   them, but the specific subsystem or object types are not identifiable from the provided
 *   callees.
 * @end */
void nv_settings_subsystem_init_blocks(void)

{
  cls_1059e508_new((cls_1059e508 *)0x8004887c/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001008c/*SDRAM*/));
  cls_105d7168_new((cls_105d7168 *)0x80048880/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001009c/*SDRAM*/));
  cls_1059f93c_new((cls_1059f93c *)0x80048884/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800100ac/*SDRAM*/));
  cls_1059f86c_new((cls_1059f86c *)0x80048888/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800100bc/*SDRAM*/));
  cls_105a0024_new((cls_105a0024 *)0x8004888c/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800100cc/*SDRAM*/));
  cls_1059f664_new((cls_1059f664 *)0x80048890/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800100dc/*SDRAM*/));
  cls_105a015c_new((cls_105a015c *)0x80048894/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800100ec/*SDRAM*/));
  cls_1059f734_new((cls_1059f734 *)0x80048898/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800100fc/*SDRAM*/));
  cls_1059f79c_new((cls_1059f79c *)0x8004889c/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001010c/*SDRAM*/));
  cls_1059f8d4_new((cls_1059f8d4 *)0x800488a0/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001011c/*SDRAM*/));
  cls_1059f6cc_new((cls_1059f6cc *)0x800488a4/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001012c/*SDRAM*/));
  cls_1059f5fc_new((cls_1059f5fc *)0x800488a8/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001013c/*SDRAM*/));
  cls_1059f804_new((cls_1059f804 *)0x800488ac/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001014c/*SDRAM*/));
  cls_105fa7c0_new((cls_105fa7c0 *)0x800488b0/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001015c/*SDRAM*/));
  cls_1059f9a4_new((cls_1059f9a4 *)0x800488b4/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001016c/*SDRAM*/));
  cls_1059fa0c_new((cls_1059fa0c *)0x800488b8/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001017c/*SDRAM*/));
  cls_1059fa74_new((cls_1059fa74 *)0x800488bc/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001018c/*SDRAM*/));
  cls_1059fadc_new((cls_1059fadc *)0x800488c0/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001019c/*SDRAM*/));
  cls_1059fb44_new((cls_1059fb44 *)0x800488c4/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800101ac/*SDRAM*/));
  cls_1059fbac_new((cls_1059fbac *)0x800488c8/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800101bc/*SDRAM*/));
  cls_1059fc14_new((cls_1059fc14 *)0x800488cc/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800101cc/*SDRAM*/));
  cls_1059fc7c_new((cls_1059fc7c *)0x800488d0/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800101dc/*SDRAM*/));
  cls_1059fce4_new((cls_1059fce4 *)0x800488d4/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800101ec/*SDRAM*/));
  cls_1059fd4c_new((cls_1059fd4c *)0x800488d8/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x800101fc/*SDRAM*/));
  cls_1059fdb4_new((cls_1059fdb4 *)0x800488dc/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001020c/*SDRAM*/));
  cls_1059fe1c_new((cls_1059fe1c *)0x800488e0/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001021c/*SDRAM*/));
  cls_1059fe84_new((cls_1059fe84 *)0x800488e4/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001022c/*SDRAM*/));
  cls_1059feec_new((cls_1059feec *)0x800488e8/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001023c/*SDRAM*/));
  cls_1059ff54_new((cls_1059ff54 *)0x800488ec/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001024c/*SDRAM*/));
  cls_1059ffbc_new((cls_1059ffbc *)0x800488f0/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001025c/*SDRAM*/));
  cls_105a008c_new((cls_105a008c *)0x800488f4/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001026c/*SDRAM*/));
  cls_105a00f4_new((cls_105a00f4 *)0x800488f8/*SDRAM*/);
  prepend_to_singly_linked_list((uint32_t *)(0x8001027c/*SDRAM*/));
  return;
}
