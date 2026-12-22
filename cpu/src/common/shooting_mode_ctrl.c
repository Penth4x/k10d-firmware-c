#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "playback_disp_state_ctrl.h"
#include "ae_register_writer_ops.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "irq_dispatcher.h"
#include "rtos_task.h"
#include "camera_settings_mgr.h"
#include "camera_settings_store.h"
#include "img_proc_subsys_mgr.h"
#include "rtos_heap_pool.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_status_channel.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "cpucom_cam_ctrl.h"
#include "cpucom_camera_channel.h"
#include "ui_mode_subsys_mgr.h"
#include "irq_driver_base.h"

/* @k10d cls_1059c10c_new @ 0x10412a46
 * name: verified (structural evidence: heap_alloc(0x15d4) when NULL; stores vtable 0x1059c10c; returns param_1)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059c10c (vtable 0x1059c10c, 0x15d4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x15d4) when NULL; stores vtable 0x1059c10c; returns param_1
 * @end */

uint32_t * cls_1059c10c_new(cls_1059c10c *_self_p1)

{
  uint32_t *param_1 = (uint32_t *)(void *)_self_p1;
  uint32_t *puVar1;
  int iVar2;
  int iVar3;
  
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x15d4), param_1 != (uint32_t *)0x0)) {
    cls_1059e128_new(param_1);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 0x10));
    irq_source_slot_new((IrqSourceSlot *)(param_1 + 0x11));
    *param_1 = 0x1059c10c/*ROM*/;
    param_1[1] = 0x1059c1cc/*ROM*/;
    param_1[6] = 0x1059c1ec/*ROM*/;
    param_1[0xb] = 0x1059c21c/*ROM*/;
    param_1[0xc] = 0x1059c234/*ROM*/;
    param_1[0xd] = 0x1059c254/*ROM*/;
    param_1[0x10] = 0x1059c294/*ROM*/;
    param_1[0x11] = 0x1059c2ac/*ROM*/;
    param_1[0x13] = 0;
    param_1[0x14] = 0;
    param_1[0x15] = 0;
    param_1[0x16] = 0;
    param_1[0x17] = 0;
    cls_105c2050_new(param_1 + 0x18);
    param_1[0x1f] = 0;
    *(uint8_t *)(param_1 + 0x20) = 0;
    param_1[0x21] = 0;
    param_1[0x22] = 0;
    param_1[0x23] = 0;
    *(uint8_t *)(param_1 + 0x24) = 0;
    *(uint8_t *)((int)param_1 + 0x91) = 0;
    *(uint8_t *)((int)param_1 + 0x92) = 0;
    *(uint8_t *)((int)param_1 + 0x93) = 0;
    *(uint8_t *)(param_1 + 0x25) = 0;
    param_1[0x26] = 0;
    init_0x142_byte_buffer(param_1 + 0x27);
    init_0x142_byte_buffer((char *)((int)param_1 + 0x1de));
    init_0x142_byte_buffer(param_1 + 200);
    init_0x142_byte_buffer((char *)((int)param_1 + 0x462));
    init_0x142_byte_buffer(param_1 + 0x169);
    init_0x142_byte_buffer((char *)((int)param_1 + 0x6e6));
    init_0x142_byte_buffer(param_1 + 0x20a);
    init_0x142_byte_buffer((char *)((int)param_1 + 0x96a));
    init_0x142_byte_buffer(param_1 + 0x2ab);
    init_0x142_byte_buffer((char *)((int)param_1 + 0xbee));
    init_0x142_byte_buffer((void *)(param_1 + 0x34c));
    init_0x142_byte_buffer((char *)((int)param_1 + 0xe72));
    init_0x142_byte_buffer((void *)(param_1 + 0x3ed));
    init_0x142_byte_buffer((char *)((int)param_1 + 0x10f6));
    init_0x142_byte_buffer((void *)(param_1 + 0x48e));
    init_0x142_byte_buffer((char *)((int)param_1 + 0x137a));
    cls_105d54e0_new((cls_105d54e0 *)(param_1 + 0x52f));
    param_1[0x538] = 0;
    param_1[0x539] = 0;
    param_1[0x53a] = 0;
    param_1[0x53b] = 0;
    param_1[0x53c] = 0;
    *(uint8_t *)(param_1 + 0x53d) = 0;
    param_1[0x53e] = 0;
    *(uint8_t *)(param_1 + 0x53f) = 0;
    *(uint8_t *)((int)param_1 + 0x14fd) = 0;
    param_1[0x540] = 0;
    param_1[0x541] = 0;
    param_1[0x542] = 0;
    *(uint8_t *)(param_1 + 0x543) = 0;
    *(uint8_t *)((int)param_1 + 0x150d) = 0;
    *(uint8_t *)((int)param_1 + 0x150e) = 0;
    *(uint8_t *)((int)param_1 + 0x150f) = 0;
    *(uint8_t *)(param_1 + 0x544) = 0;
    param_1[0x545] = 0;
    param_1[0x546] = 0;
    *(uint8_t *)(param_1 + 0x547) = 0;
    *(uint8_t *)((int)param_1 + 0x151d) = 0;
    *(uint8_t *)((int)param_1 + 0x151e) = 0;
    *(uint8_t *)((int)param_1 + 0x151f) = 0;
    *(uint8_t *)(param_1 + 0x548) = 0;
    *(uint8_t *)((int)param_1 + 0x1521) = 0;
    *(uint8_t *)((int)param_1 + 0x1522) = 0;
    param_1[0x549] = 0;
    param_1[0x54a] = 0;
    param_1[0x54b] = 0;
    param_1[0x54c] = 0;
    *(uint8_t *)(param_1 + 0x54d) = 0;
    *(uint8_t *)((int)param_1 + 0x1535) = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x54e)));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x550)));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(param_1 + 0x552)));
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(param_1 + 0x554)));
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(param_1 + 0x556)));
    param_1[0x558] = 0;
    param_1[0x559] = 0;
    param_1[0x55a] = 0;
    param_1[0x55b] = 0;
    *(uint8_t *)(param_1 + 0x55c) = 0;
    *(uint8_t *)((int)param_1 + 0x1571) = 0;
    *(uint16_t *)((int)param_1 + 0x1572) = 0;
    *(uint16_t *)(param_1 + 0x55d) = 0;
    *(uint8_t *)((int)param_1 + 0x1576) = 0;
    param_1[0x55e] = 1000;
    param_1[0x55f] = 0x2000;
    *(uint16_t *)(param_1 + 0x560) = 0x200;
    *(uint8_t *)((int)param_1 + 0x1582) = 0;
    param_1[0x561] = 0;
    get_lens_fw_update_status((char *)param_1 + 0x1588, 9, 8, (vec_ctor_fn)alloc_and_zero_small_struct_1041a71a);
    param_1[0x574] = 100;
    iVar3 = 2;
    iVar2 = 0;
    do {
      puVar1 = (uint32_t *)((int)param_1 + iVar2 + 0x1588);
      *puVar1 = 0;
      *(uint8_t *)(puVar1 + 1) = 0;
      *(uint8_t *)((int)puVar1 + 5) = 0;
      puVar1 = (uint32_t *)((int)param_1 + iVar2 + 0x1590);
      *puVar1 = 0;
      *(uint8_t *)(puVar1 + 1) = 0;
      *(uint8_t *)((int)puVar1 + 5) = 0;
      puVar1 = (uint32_t *)((int)param_1 + iVar2 + 0x1598);
      *puVar1 = 0;
      *(uint8_t *)(puVar1 + 1) = 0;
      *(uint8_t *)((int)puVar1 + 5) = 0;
      iVar3 = iVar3 + -1;
      iVar2 = iVar2 + 0x18;
    } while (-1 < iVar3);
  }
  return param_1;
}

/* @k10d cls_1059c10c_delete @ 0x10412d92
 * name: verified (structural evidence: stores vtable 0x1059c10c to *this; heap_free(this) under (param_2 & 1))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059c10c (vtable 0x1059c10c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059c10c to *this; heap_free(this) under (param_2 & 1)
 * @end */

/* WARNING: Instruction at (ram,0x10412da6) overlaps instruction at (ram,0x10412da4)
    */
/* WARNING: Struct "cls_1059e128": ignoring overlapping field "field_0x8" */

void cls_1059c10c_delete(cls_1059c10c *param_1,uint param_2)

{
  if (param_1 != (cls_1059c10c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1059c10c/*ROM*/);
    param_1->field_0x4 = (uintptr_t)((void *)0x1059c1cc/*ROM*/);
    param_1->field_0x18 = (uintptr_t)((void *)0x1059c1ec/*ROM*/);
    param_1->field_0x2c = (uintptr_t)((void *)0x1059c21c/*ROM*/);
    param_1->field_0x30 = (uintptr_t)((void *)0x1059c234/*ROM*/);
    param_1->field_0x34 = (uintptr_t)((void *)0x1059c254/*ROM*/);
    param_1->field_0x40 = 0x1059c294/*ROM*/;
    param_1->field_0x44 = 0x1059c2ac/*ROM*/;
    lens_fw_update_teardown((int)((uint32_t)param_1 + 0x1588),0x9,0x8,(void *)free_heap_if_flag_set_1041a740,0);
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)(&param_1[1].field_0x5a0), 2);
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)(&param_1[1].field_0x598), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1[1].field_0x590), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1[1].field_0x588), 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1[1].field_0x580), 2);
    cls_105d54e0_delete((cls_105d54e0 *)&param_1[1].field_0x504,2);
    free_heap_if_flag_set_10513bb2(&param_1[1].field_0x3c2,2);
    free_heap_if_flag_set_10513bb2(&param_1[1].field_0x280,2);
    free_heap_if_flag_set_10513bb2(&param_1[1].field_0x13e,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0xfb4,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0xe72,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0xd30,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0xbee,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0xaac,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0x96a,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0x828,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0x6e6,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0x5a4,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0x462,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0x320,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0x1de,2);
    free_heap_if_flag_set_10513bb2(&param_1->field_0x9c,2);
    cls_105c2050_delete((cls_105c2050 *)&param_1->field_0x60,2);
    irq_source_slot_delete((IrqSourceSlot *)&param_1->field_0x44,0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    cls_1059e128_delete((cls_1059e128 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_object_fields_and_buffers @ 0x10412fc0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes a large object by copying a value from a global and calling helper
 *   functions to set up internal buffers and fields.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs initialization. It
 *   calls camera_settings_mgr_get_instance to get a base address, copies a 4-byte
 *   value from offset 8 of that address to offset 0x7c of the object. It then calls
 *   rtos_task_alloc_and_create with parameters suggesting buffer setup (offset 0x1c, size
 *   0xc, 0x2000, 4). It calls wait_flg_obj three times to zero out or initialize fields at
 *   offsets 0x1538, 0x1540, and 0x1548. It calls forward_three_args_to_helper_10459d64
 *   twice to initialize fields at 0x1550 and 0x1558 with values 1 and 0x1f. Finally, it
 *   calls set_field_and_call_helper_1050b06c to initialize a field at 0x14bc with value
 *   0x1e. The function returns 1.
 * @end */

uint32_t init_object_fields_and_buffers(cls_1059c10c *param_1)

{
  int iVar1;
  
  iVar1 = camera_settings_mgr_get_instance();
  param_1->field_0x7c = *(uint32_t *)(iVar1 + 8);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2c1c),0xc,0x2000,4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1[1].field_0x580), 0);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1[1].field_0x588), 0);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1[1].field_0x590), 0);
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)(&param_1[1].field_0x598), 1, 0x1f);
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)(&param_1[1].field_0x5a0), 1, 0x1f);
  set_field_and_call_helper_1050b06c(&param_1[1].field_0x504,0x1e);
  return 1;
}

/* @k10d init_object_with_two_ids_10413058 @ 0x10413058
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting pointer fields and calling two helper functions on a
 *   sub-structure.
 * summary:
 *   The function takes a pointer to an object and writes a value from
 *   get_or_create_singleton_object_1050b118 to offset 0x78. It sets offsets 0x6c and 0x70
 *   to pointers relative to the object base (base+4 and base+0x40). It then calls
 *   copy_fields_into_linked_object and dispatch_mode_event_request on the sub-structure at
 *   offset 0x60, passing the constant 0x130005 to the latter. It returns 1.
 * @end */

uint32_t init_object_with_two_ids_10413058(cls_1059c10c *param_1)

{
  uint32_t uVar1;
  
  uVar1 = get_or_create_singleton_object_1050b118();
  param_1->field_0x78 = uVar1;
  param_1->field_0x6c = (int)&param_1->field_0x4;
  param_1->field_0x70 = (int)&param_1->field_0x40;
  copy_fields_into_linked_object(&param_1->field_0x60);
  dispatch_mode_event_request((cls_105c2050 *)&param_1->field_0x60,0x130005,(uint32_t)((uint8_t *)param_1 + 0x98));
  return 1;
}

/* @k10d empty_stub_104130a4 @ 0x104130a4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after init_object_with_two_ids_10413058 0x10413058)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104130a4(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d return_0_stub_104130a6 @ 0x104130a6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after init_object_with_two_ids_10413058 0x10413058)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_104130a6(void)

{
  return 0;
}

/* @k10d dispatch_event_by_id_104130aa @ 0x104130aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Dispatches an event based on param_2, calling specific handlers or setting flags in the
 *   object at param_1.
 * summary:
 *   The function acts as a large switch statement on param_2. For many values, it calls
 *   specific helper functions (e.g., clear_linked_object_and_flags,
 *   configure_exposure_state) passing param_1. For other values, it modifies fields within
 *   the object pointed to by param_1 (e.g., at offsets 0x1508, 0x1518, 0x14fc) or sets a
 *   flag at a calculated offset (param_1 + iVar2) using set_flg_obj. The specific subsystem
 *   is not identifiable from the code alone.
 * @end */

/* WARNING: Instruction at (ram,0x104130c2) overlaps instruction at (ram,0x104130c0)
    */

uint32_t dispatch_event_by_id_104130aa(cls_1059c10c *param_1,int param_2,uint param_3)

{
  uint32_t uVar1;
  int iVar2;
  uint32_t bit;
  
  if (param_2 == 0xd00010) {
    iVar2 = 0x1540;
  }
  else if (param_2 < 0xd00011) {
    if (param_2 == 0xd00008) {
      empty_stub_10416d0e((uint32_t)(param_1));
      return 0;
    }
    if (param_2 < 0xd00009) {
      if (param_2 == 0xd00004) {
        empty_stub_10416bfa((uint32_t)(param_1));
        return 0;
      }
      if (param_2 < 0xd00005) {
        if (param_2 == 0xd00001) {
          clear_linked_object_and_flags((int)(param_1));
          return 0;
        }
        if (param_2 == 0xd00002) {
          uVar1 = configure_exposure_state((int)(param_1));
          return uVar1;
        }
        if (param_2 == 0xd00003) {
          empty_stub_10416bf8((uint32_t)(param_1));
          return 0;
        }
        return 0;
      }
      if (param_2 != 0xd00005) {
        if (param_2 == 0xd00006) {
          FUN_10416bfc((int)(param_1));
          return 0;
        }
        if (param_2 == 0xd00007) {
          empty_stub_10416d0c((uint32_t)(param_1));
          return 0;
        }
        return 0;
      }
      iVar2 = 0x1538;
    }
    else {
      if (param_2 == 0xd0000c) {
        invoke_virtual_and_check_flag((int)(param_1));
        return 0;
      }
      if (0xd0000c < param_2) {
        if (param_2 == 0xd0000d) {
          set_object_flag_and_notify((int)(param_1),(int)(0));
          return 0;
        }
        if (param_2 == 0xd0000e) {
          set_object_flag_and_notify((int)(param_1),(int)(1));
          return 0;
        }
        if (param_2 != 0xd0000f) {
          return 0;
        }
        iVar2 = check_and_dispatch_state_flags((int)(param_1));
        if (iVar2 != 0) {
          return 1;
        }
        return 0;
      }
      if (param_2 != 0xd00009) {
        if (param_2 == 0xd0000a) {
          uVar1 = poll_until_flag_clear_10416cbc((int)(param_1));
          return uVar1;
        }
        if (param_2 == 0xd0000b) {
          set_flag_and_call_helper_10416bd2((int)(param_1));
          return 0;
        }
        return 0;
      }
      rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1[1].field_0x580), 0x40);
      iVar2 = 0x1540;
    }
  }
  else {
    if (param_2 == 0xf00008) {
      return 0;
    }
    if (param_2 < 0xf00009) {
      if (param_2 == 0xf00004) {
        iVar2 = 0x1538;
        *(uint32_t *)&param_1[1].field_0x560 = *(uint32_t *)(param_3 + 0x8c8);
      }
      else if (param_2 < 0xf00005) {
        if (param_2 == 0xf00001) {
          iVar2 = 0x1538;
        }
        else {
          if (param_2 == 0xf00002) {
            return 0;
          }
          if (param_2 != 0xf00003) {
            return 0;
          }
          iVar2 = 0x1538;
        }
      }
      else if (param_2 == 0xf00005) {
        param_1[1].field_0x544 = 1;
        iVar2 = 0x1540;
      }
      else if (param_2 == 0xf00006) {
        if ((*(uint *)&param_1[1].field_0x550 == param_3) && (*(int *)&param_1[1].field_0x550 != 0))
        {
          return 0;
        }
        if ((param_3 & 0x2000000) == 0) {
          *(uint *)&param_1[1].field_0x550 = *(uint *)&param_1[1].field_0x550 | param_3;
        }
        else {
          *(uint32_t *)&param_1[1].field_0x550 = 0x2000000;
        }
        iVar2 = 0x1538;
      }
      else {
        if (param_2 != 0xf00007) {
          return 0;
        }
        iVar2 = 0x1538;
        *(uint *)&param_1[1].field_0x550 = *(uint *)&param_1[1].field_0x550 | param_3;
      }
    }
    else if (param_2 == 0x1140002) {
      iVar2 = 0x1548;
    }
    else if (param_2 < 0x1140003) {
      if (param_2 == 0xf00009) {
        return 0;
      }
      if (param_2 == 0xf0000b) {
        iVar2 = 0x1538;
      }
      else {
        if (param_2 != 0x1140001) {
          return 0;
        }
        iVar2 = 0x1548;
      }
    }
    else if (((param_2 == 0x1170001) || (param_2 == 0x1170002)) || (param_2 == 0x1170003)) {
      iVar2 = 0x1540;
    }
    else {
      if (param_2 != 0x1170004) {
        return 0;
      }
      iVar2 = 0x1540;
    }
  }
  /* stock enters this tail with a per-event bit in r5 (sim_case_table.py --func 104130aa --all) */
  switch (param_2) {
  case 0x1140001: case 0x1170001: bit = 0x1; break;
  case 0x1140002: case 0x1170002: bit = 0x2; break;
  case 0x1170003: bit = 0x4; break;
  case 0x1170004: bit = 0x8; break;
  case 0xf00005: bit = 0x10; break;
  case 0xd00005: case 0xd00009: bit = 0x20; break;
  case 0xd00010: bit = 0x100; break;
  case 0xf00001: bit = 0x400; break;
  case 0xf00004: bit = 0x1000; break;
  case 0xf00003: bit = 0x2000; break;
  case 0xf0000b: bit = 0x4000; break;
  default: bit = 0x8000; break;          /* 0xf00006, 0xf00007 */
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)((int)&param_1->field_0x0 + iVar2)), bit);
  return 0;
}

/* @k10d return_1_stub_10413562 @ 0x10413562
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after dispatch_event_by_id_104130aa 0x104130aa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10413562(void)

{
  return 1;
}

/* @k10d mode_nav_request @ 0x10413566
 * name: verified (structural evidence: decomp + emulator: MENU -> screen 0x10002 parked here)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Navigator request handler: event 0x130066 parks the target screen id at obj+0x1528
 *   (gated by obj+0x151d/0x151e), 0x50001 stores the launcher, 0x13006d toggles a flag;
 *   posts the mode task flag (obj+0x1538).
 * summary:
 *   VERIFIED: decomp + emulator: MENU -> screen 0x10002 parked here
 * @end */

uint32_t mode_nav_request(cls_1059c10c *param_1,int param_2,int param_3)

{
  int bit;
  if (param_2 != 0x130068) {
    if (param_2 < 0x130069) {
      if (param_2 == 0x50001) {
        *(int *)&param_1[1].field_0x5a8 = param_3;
        return 1;
      }
      if (param_2 == 0x130064) {
        set_flag_and_toggle_state((int)(param_1),(int)(1));
        return 1;
      }
      if (param_2 == 0x130065) {
        set_flag_and_toggle_state((int)(param_1),(int)(0));
        return 1;
      }
      if (param_2 != 0x130066) {
        return 1;
      }
      if (param_1[1].field_0x565 != '\0') {
        return 1;
      }
      if (param_1[1].field_0x566 != '\0') {
        return 1;
      }
      *(int *)&param_1[1].field_0x570 = param_3;
      bit = 0x200000;
    }
    else if (param_2 != 0x13006b) {
      if (param_2 < 0x13006c) {
        if ((param_2 != 0x130069) && (param_2 != 0x13006a)) {
          return 1;
        }
        if (param_2 == 0x130069) {
          bit = 0x18000000;
        }
        else {
          bit = 0x10000;
        }
      }
      else {
        if (param_2 == 0x13006d) {
          param_1[1].field_0x569 = param_3 != 0;
          return 1;
        }
        if (param_2 != 0x13006e) {
          return 1;
        }
        bit = 0x40000;
      }
    }
    else {
      bit = 0x80000000;
    }
  }
  else {
    if (param_3 == 1) {
      bit = 0x8400000;
    }
    else if (param_3 == 2) {
      bit = 0x400000;
    }
    else {
      bit = 0x800000;
    }
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1[1].field_0x580), bit);
  return 1;
}

/* @k10d return_1_stub_104136cc @ 0x104136cc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after mode_nav_request 0x10413566)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_104136cc(void)

{
  return 1;
}

/* @k10d poll_input_and_update_state @ 0x104136d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t poll_input_and_update_state(cls_1059c10c *param_1,int *param_2)

{
  char cVar1;
  char cVar2;
  int iVar3;
  ushort uVar4;
  uint8_t uVar5;
  uint32_t uStack_1c;
  
  uStack_1c = 1;
  if (*(int *)&param_1[1].field_0x5cc < 0x65) {
    iVar3 = *(int *)&param_1[1].field_0x5cc + 1;
  }
  else {
    iVar3 = 100;
  }
  *(int *)&param_1[1].field_0x5cc = iVar3;
  iVar3 = (((vtbl_entry*)(*param_2))[4].fn)((int)((vtbl_entry*)(*param_2))[4].adj + (int)param_2,0x1c);
  if (iVar3 == 0) {
    if (cRam8000fb98 == '\0') {
      uRam8000fb96 = 0;
      goto LAB_1041375e;
    }
  }
  else {
    cRam8000fb98 = '\x01';
  }
  uVar4 = uRam8000fb96 << 1;
  uRam8000fb96 = uVar4;
  iVar3 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x1c);
  uRam8000fb96 = uVar4 | iVar3 != 0;
LAB_1041375e:
  iVar3 = (((vtbl_entry*)(*param_2))[6].fn)((int)((vtbl_entry*)(*param_2))[6].adj + (int)param_2,0x2e);
  if (iVar3 != 0) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1[1].field_0x580), 0x20000000);
  }
  iVar3 = (((vtbl_entry*)(*param_2))[3].fn)((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,1);
  if ((iVar3 != 0) &&
     (iVar3 = (((vtbl_entry*)(*param_2))[3].fn)((int)((vtbl_entry*)(*param_2))[3].adj + (int)param_2,0x24),
     iVar3 != 0)) {
    if (param_1[1].field_0x56a != '\0') {
      rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1[1].field_0x580), 0x40000000);
    }
    if ((uRam8000fb96 & 7) == 7) {
      iVar3 = FUN_104efd30((int)(*(uint32_t *)&param_1->field_0x5c));
      if (iVar3 == 0) {
        if (param_1[1].field_0x53c != '\0') {
          rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1[1].field_0x580), 0xc000000);
        }
        else {
          rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1[1].field_0x580), 0x4000000);
        }
      }
      uRam8000fb96 = 0;
      cRam8000fb98 = '\0';
    }
  }
  if ((param_1[1].field_0x53c != '\0') &&
     (iVar3 = query_object_property_via_temp_104f2570(*(uint32_t *)&param_1->field_0x5c), iVar3 == 0)) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1[1].field_0x580), 0x8000000);
  }
  cVar1 = param_1[1].field_0x565;
  cVar2 = param_1[1].field_0x566;
  uVar5 = 0;
  iVar3 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,1);
  if ((((iVar3 != 0) ||
       (iVar3 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x27)
       , iVar3 != 0)) ||
      (iVar3 = (**(code **)(*param_2 + 0x14))((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x23),
      iVar3 != 0)) ||
     (iVar3 = (**(code **)(*param_2 + 0x14))((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0x24),
     iVar3 != 0)) {
    uVar5 = 1;
  }
  param_1[1].field_0x565 = uVar5;
  uVar5 = (((vtbl_entry*)(*param_2))[2].fn)((int)((vtbl_entry*)(*param_2))[2].adj + (int)param_2,0);
  param_1[1].field_0x566 = uVar5;
  if (((cVar1 != '\0') || (cVar2 != '\0')) &&
     ((param_1[1].field_0x565 == '\0' && (param_1[1].field_0x566 == '\0')))) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1[1].field_0x580), 0x80);
  }
  iVar3 = (((vtbl_entry*)(*param_2))[5].fn)((int)((vtbl_entry*)(*param_2))[5].adj + (int)param_2,0);
  if ((iVar3 != 0) && (param_1[1].field_0x564 != '\0')) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1[1].field_0x580), 0x1000);
  }
  iVar3 = invoke_virtual_slot_7_104ea29c((cls_105c2050 *)&param_1->field_0x60);
  if (iVar3 != 0) {
    uStack_1c = invoke_virtual_slot_8_on_member((cls_105c2050 *)&param_1->field_0x60,(uint32_t)param_2);
  }
  return uStack_1c;
}

/* @k10d check_status_flag_condition @ 0x10413968
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint8_t check_status_flag_condition(cls_1059c10c *param_1)

{
  uint8_t uVar1;
  int iVar2;
  
  iVar2 = count_active_entries_in_seven_slots_105136e0(param_1->field_0x54);
  uVar1 = 0;
  if (iVar2 == 0) {
    iVar2 = get_setting_by_mode_flag_104f147e(*(uint32_t *)&param_1->field_0x5c,0);
    if ((iVar2 == 4) || (iVar2 = get_setting_by_mode_flag_104f147e(*(uint32_t *)&param_1->field_0x5c,0), iVar2 == 5)) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  if (param_1[1].field_0x569 == '\0') {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d empty_noop_function_104139c4 @ 0x104139c4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t empty_noop_function_104139c4(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d call_helper_with_flag_one_104139c6 @ 0x104139c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void call_helper_with_flag_one_104139c6(cls_1059c10c *param_1)

{
  init_system_if_flag_set((uint32_t)(param_1),(int)(1));
  return;
}

/* @k10d empty_stub_104139d0 @ 0x104139d0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after call_helper_with_flag_one_104139c6 0x104139c6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104139d0(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d run_mode_event_loop @ 0x104139d2
 * name: verified (structural evidence: emulator trace: task 26 body; MENU from idle reaches the menu only once this loop runs)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Shooting/record mode event-loop task body (task 26): posts event 0xd00001, then loops
 *   waiting on its flag group (obj+0x1538), reading the request word at +0x152c and
 *   dispatching via process_mode_event_flags; screen-change requests parked at +0x1528 are
 *   launched here.
 * summary:
 *   VERIFIED: emulator trace: task 26 body; MENU from idle reaches the menu only once this
 *   loop runs
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void run_mode_event_loop(cls_1059c10c *param_1)

{
  struct {
    uint uStack_14;
    uint uStack_10;
    uint uStack_c;
  } _cfg_14;
  uint8_t *puVar1;
  uint32_t uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  _cfg_14.uStack_14 = 0;
  arw_set_mode_state_and_notify(param_1->field_0x50,1,0);
  *(uint *)&param_1[1].field_0x578 =
       *(uint *)&param_1[1].field_0x578 &
       (*(uint *)&param_1[1].field_0x578 & 0xfffffffe ^ 0xffffffff);
  puVar1 = (void*)(&param_1[1].field_0x580);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((void*)(puVar1)), 0xfffffffe);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1[1].field_0x588), 0xffffffff);
  iVar5 = *(int *)param_1->field_0x4c;
  (((vtbl_entry*)(iVar5))[8].fn)
            ((int)param_1->field_0x4c + (int)((vtbl_entry*)(iVar5))[8].adj,&param_1->field_0x40);
  process_mode_event_flags_10418c04((uint32_t)(param_1));
  param_1->field_0x90 = 1;
  param_1->field_0x91 = 0;
  param_1[1].field_0x554 = 0;
  param_1[1].field_0x555 = 0;
  *(uint32_t *)&param_1[1].field_0x550 = 0;
  param_1[1].field_0x556 = 0;
  *(uint32_t *)&param_1[1].field_0x574 = 0;
  param_1->field_0x92 = 0;
  param_1->field_0x93 = 0;
  param_1[1].field_0x56a = 0;
  param_1->field_0x94 = 0;
  param_1[1].field_0x57c = 0;
  param_1[1].field_0x57d = 0;
  param_1[1].field_0x564 = 0;
  *(uint32_t *)&param_1[1].field_0x5cc = 0;
  param_1[1].field_0x568 = 1;
  param_1[1].field_0x558 = 1;
  uVar2 = test_mode_config_singleton();
  apply_setting_pair_to_target(uVar2,0,0);
  iVar5 = check_state_mismatch(*(uint32_t *)&param_1->field_0x5c);
  if (iVar5 == 0) {
    iVar5 = 0;
    do {
      check_kernel_call_success_10459fea(0xa);
      iVar5 = iVar5 + 1;
      if (100 < iVar5) break;
      iVar3 = check_state_mismatch(*(uint32_t *)&param_1->field_0x5c);
    } while (iVar3 == 0);
  }
  iVar5 = arw_check_mode_flag_or_byte(param_1->field_0x50);
  if (iVar5 == 0) {
    init_mode_state_and_check((uint32_t)(param_1));
  }
  check_and_set_flag_if_zero_10417ce6((uint32_t)(param_1));
  send_exposure_timer_command((uint32_t)(param_1));
  dispatch_mode_event_flags((uint32_t)(param_1));
  set_mode_state_flag((uint32_t)(param_1),1,1);
  if (cRam8000fb95 != '\0') {
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)puVar1), 4, (uint32_t *)(void *)(&_cfg_14.uStack_14), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((void*)(puVar1)), 4);
    cRam8000fb95 = '\0';
    iVar5 = *(int *)param_1->field_0x4c;
    iVar5 = (((vtbl_entry*)(iVar5))[13].fn)((int)param_1->field_0x4c + (int)((vtbl_entry*)(iVar5))[13].adj);
    if (iVar5 == 0xf) {
      settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)((char*)(param_1) ->field_0x7c));
      iVar5 = camera_settings_store_get_field_1a((CameraSettingsStore *)(uintptr_t)(param_1->field_0x7c));
      if (iVar5 < 0x3e9) {
        uVar4 = iVar5 + 1;
      }
      else {
        uVar4 = 1000;
      }
      camera_settings_store_set_field_1a((CameraSettingsStore *)(uintptr_t)(param_1->field_0x7c),uVar4 & 0xffff);
    }
    iVar5 = call_single_helper_104185ec();
    if ((iVar5 != 0) && (iVar5 = check_virtual_slot_15_result((uint32_t)(param_1)), iVar5 != 0)) {
      _cfg_14.uStack_10 = 0;
      _cfg_14.uStack_c = 0;
      iVar5 = *(int *)param_1->field_0x4c;
      (((vtbl_entry*)(iVar5))[14].fn)
                ((int)param_1->field_0x4c + (int)((vtbl_entry*)(iVar5))[14].adj,&_cfg_14.uStack_10,&_cfg_14.uStack_c);
      _cfg_14.uStack_c = _cfg_14.uStack_c / 10000;
      _cfg_14.uStack_10 = _cfg_14.uStack_10 / 10000 << 0x10 | _cfg_14.uStack_c & 0xffff;
    }
  }
  check_two_flags_and_write_values((uint32_t)(param_1));
  store_word_at_offset_0x1500((uint32_t)(param_1),0);
  store_word_at_offset_0x1504((uint32_t)(param_1),0);
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)puVar1), 0x80);
  while( true ) {
    do {
      puVar1 = (void*)(&param_1[1].field_0x580);
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)puVar1), 0xfcf7ffff, (uint32_t *)(void *)(&_cfg_14.uStack_14), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)((void*)(puVar1)), _cfg_14.uStack_14 & 0xfcf7ffff);
      *(uint *)&param_1[1].field_0x574 = _cfg_14.uStack_14;
      if (((_cfg_14.uStack_14 & 0x20) != 0) && (iVar5 = check_and_handle_mode_transition((uint32_t)(param_1)), iVar5 == 0)) {
        check_kernel_call_success_10459fea(0xa);
        rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)puVar1), 0x20);
      }
      if (((*(uint *)&param_1[1].field_0x574 & 0x40) != 0) &&
         (iVar5 = check_and_trigger_pending_action((uint32_t)(param_1)), iVar5 == 0)) {
        check_kernel_call_success_10459fea(0xa);
        rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)puVar1), 0x40);
      }
      if ((*(uint *)&param_1[1].field_0x574 & 2) != 0) {
        iVar5 = get_setting_by_mode_flag_104f147e(*(uint32_t *)&param_1->field_0x5c,0);
        param_1[1].field_0x56a = iVar5 == 1;
        if ((param_1->field_0x91 == '\0') || (*(int *)&param_1[1].field_0x55c == 0)) {
          set_mode_state_flag((uint32_t)(param_1),0,0);
        }
        else {
          dispatch_mode_event_request((cls_105c2050 *)&param_1->field_0x60,0x130007,
                       *(uint32_t *)&param_1[1].field_0x55c);
          param_1[1].field_0x56a = 0;
        }
        iVar5 = check_status_bit1(*(uint32_t *)&param_1->field_0x5c);
        if ((iVar5 == 0) && (iVar5 = test_bit_in_object_field(*(uint32_t *)&param_1->field_0x5c), iVar5 == 0))
        {
          param_1->field_0x91 = 0;
          *(uint *)&param_1[1].field_0x578 = *(uint *)&param_1[1].field_0x578 & 0xffffbfff;
        }
        else {
          *(uint *)&param_1[1].field_0x578 = *(uint *)&param_1[1].field_0x578 | 0x10000;
        }
        if (param_1->field_0x91 != '\0') {
          *(uint *)&param_1[1].field_0x578 = *(uint *)&param_1[1].field_0x578 | 0x4000;
        }
        uVar4 = *(uint *)&param_1[1].field_0x578;
        *(uint *)&param_1[1].field_0x578 = uVar4 & 0xfff7ffff;
        *(uint *)&param_1[1].field_0x578 = uVar4 & 0xffe7ffff;
        if (param_1[1].field_0x555 != '\0') {
          param_1[1].field_0x556 = 0;
        }
        param_1[1].field_0x564 = 0;
        if (param_1[1].field_0x53c == '\0') {
          check_mode_transition_preconditions((uint32_t)(param_1),1);
        }
      }
      if (((*(uint *)&param_1[1].field_0x574 & 4) != 0) && (param_1->field_0x94 != '\0')) {
        param_1->field_0x92 = 0;
        param_1[1].field_0x56a = 0;
        param_1->field_0x94 = 0;
        rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)puVar1), 0x80);
        if (param_1[1].field_0x53c != '\0') {
          init_event_queue_and_send_msg((uint32_t)(param_1));
        }
        if (param_1->field_0x91 != '\0') {
          *(uint *)&param_1[1].field_0x578 = *(uint *)&param_1[1].field_0x578 & 0xffffbfff;
        }
      }
      if ((*(uint *)&param_1[1].field_0x574 & 8) != 0) {
        param_1[1].field_0x57c = 0;
        store_word_at_offset_0x1504((uint32_t)(param_1),2);
      }
      if ((*(uint *)&param_1[1].field_0x574 & 0x10) != 0) {
        param_1[1].field_0x57c = 0;
        store_word_at_offset_0x1504((uint32_t)(param_1),0);
      }
      if (((*(uint *)&param_1[1].field_0x574 & 8) != 0) &&
         ((*(uint *)&param_1[1].field_0x574 & 0x10) != 0)) {
        uVar2 = 2;
        if (param_1[1].field_0x57d == '\0') {
          uVar2 = 0;
        }
        store_word_at_offset_0x1504((uint32_t)(param_1),uVar2);
      }
      if ((*(uint *)&param_1[1].field_0x574 & 0x10000) != 0) {
        *(uint *)&param_1[1].field_0x578 = *(uint *)&param_1[1].field_0x578 | 4;
      }
      if ((*(uint *)&param_1[1].field_0x574 & 0x8000) != 0) {
        *(uint *)&param_1[1].field_0x578 = *(uint *)&param_1[1].field_0x578 | 8;
      }
      process_mode_event_flags_1041745e((uint32_t)(param_1));
      if (param_1[1].field_0x57c == '\0') {
        iVar5 = *(int *)&param_1[1].field_0x54c;
        if (iVar5 == 0) {
          process_mode_event_flags_10416f34((uint32_t)(param_1));
        }
        else if (iVar5 == 1) {
          empty_stub_104173f8((uint32_t)(param_1));
        }
        else if (iVar5 == 2) {
          check_mode_state_and_dispatch((uint32_t)(param_1));
        }
        else if (iVar5 == 3) {
          empty_stub_1041745c((uint32_t)(param_1));
        }
      }
    } while ((*(uint *)&param_1[1].field_0x574 & 1) == 0);
    *(uint *)&param_1[1].field_0x578 = *(uint *)&param_1[1].field_0x578 | 1;
    iVar5 = check_and_init_mode_state((uint32_t)(param_1));
    if (iVar5 != 0) break;
    check_kernel_call_success_10459fea(0xa);
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1[1].field_0x580), 0x1);
  }
  param_1[1].field_0x558 = 0;
  uVar2 = test_mode_config_singleton();
  apply_setting_pair_to_target(uVar2,0,0);
  playback_disp_state_ctrl_set_run_request((PlaybackDispStateCtrl *)(uintptr_t)param_1->field_0x4c, 0);
  set_mode_state_flag((uint32_t)(param_1),0,0);
  puVar1 = (void*)(&param_1[1].field_0x588);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((void*)(puVar1)), 2);
  invoke_virtual_slot_13_104ea3ca((cls_105c2050 *)&param_1->field_0x60);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)puVar1), 2, (uint32_t *)(void *)(&_cfg_14.uStack_14), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((void*)(puVar1)), 2);
  if (*(int *)&param_1[1].field_0x5ac != 1) {
    release_mode_event_resources((uint32_t)(param_1),(void*)(param_1->field_0x84));
    param_1->field_0x84 = 0;
  }
  param_1[1].field_0x557 = 0;
  rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1[1].field_0x580), 1);
  *(uint32_t *)&param_1[1].field_0x578 = 0;
  arw_set_mode_state_and_notify(param_1->field_0x50,0,0);
  return;
}

/* @k10d set_flag_and_init_object @ 0x10414132
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void set_flag_and_init_object(cls_1059c10c *param_1)

{
  param_1[1].field_0x557 = 1;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&param_1[1].field_0x580), 0x1);
  return;
}

/* @k10d init_system_if_flag_set @ 0x10414152
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Performs one-time system initialization gated by a RAM flag, calling setup helpers and
 *   clearing the flag.
 * summary:
 *   Checks if cRam8000fb94 is non-zero. If so, calls get_sysparam_store_instance,
 *   initialize_sysparam_flag_if_empty, populate_sequential_config_tables, and
 *   init_object_state_once with param_1. If param_2 is 0, it also calls
 *   init_mode_state_and_check. Finally, it clears cRam8000fb94 to 0 to prevent re-
 *   initialization.
 * @end */

void init_system_if_flag_set(uint32_t param_1,int param_2)

{
  if (cRam8000fb94 != '\0') {
    initialize_sysparam_flag_if_empty((char *)get_sysparam_store_instance());
    populate_sequential_config_tables(param_1);
    init_object_state_once(param_1);
    if (param_2 == 0) {
      init_mode_state_and_check(param_1);
    }
    cRam8000fb94 = '\0';
  }
  return;
}

/* @k10d init_object_state_once @ 0x10414196
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes a struct's state fields and calls two setup functions if a flag at offset
 *   0x80 is zero.
 * summary:
 *   Checks if the byte at param_1 + 0x80 is zero; if so, sets it to 1 to prevent re-
 *   initialization. It populates a local stack structure with constants and values derived
 *   from param_1 + 0x4c, calls read_exposure_params_via_vtable, then calls
 *   init_three_buffer_pools with param_1 + 0x50. Finally, it writes a pointer to param_1 +
 *   0x40 into the object at param_1 + 0x50 and calls a function at 0x10514e52.
 * @end */

void init_object_state_once(int param_1)

{
  struct {
    uint32_t uStack_24;
    uint32_t uStack_20;
    ushort uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint32_t uStack_10;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_24;
  struct {
    ushort uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint32_t uStack_48;
    int iStack_44;
    uint8_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint32_t uStack_38;
  
  uint8_t tail_[4];
} _cfg_50;
  struct {   /* stock frame layout: the callee reads past auStack_34 */
    uint8_t auStack_34[4];
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint32_t uStack_28;
  
  uint8_t tail_[4];
} _cfg_34;
  if (*(char *)(param_1 + 0x80) == '\0') {
    *(uint8_t *)(param_1 + 0x80) = 1;
    _cfg_50.iStack_44 = 8;
    _cfg_50.uStack_3e = 0x80;
    _cfg_50.uStack_50 = 0;
    _cfg_50.uStack_4e = 0;
    _cfg_50.uStack_4c = 0;
    _cfg_50.uStack_4a = 0;
    _cfg_50.uStack_48 = 0;
    _cfg_50.uStack_40 = 1;
    _cfg_50.uStack_3c = 0x20;
    _cfg_50.uStack_38 = 0;
    playback_disp_state_ctrl_read_exposure_params((PlaybackDispStateCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x4c)), &_cfg_50.uStack_50);
    _cfg_24.uStack_20 = 4;
    _cfg_24.uStack_1a = 0;
    _cfg_34.uStack_30 = 2;
    _cfg_34.uStack_2c = 3;
    _cfg_34.uStack_28 = 0;
    _cfg_34.auStack_34[0] = 0;
    _cfg_24.uStack_24 = _cfg_50.uStack_48;
    if (_cfg_50.iStack_44 == 8) {
      _cfg_24.uStack_20 = 4;
      _cfg_24.uStack_1a = (uint16_t)(((uint)_cfg_50.uStack_50 << 1) / 3);
    }
    else if (_cfg_50.iStack_44 == 0xc) {
      _cfg_24.uStack_20 = 3;
      _cfg_24.uStack_1a = (uint16_t)((int)(uint)_cfg_50.uStack_50 >> 1);
    }
    _cfg_24.uStack_1c = _cfg_50.uStack_50;
    _cfg_24.uStack_10 = _cfg_50.uStack_38;
    _cfg_24.uStack_18 = _cfg_50.uStack_4e;
    _cfg_24.uStack_16 = _cfg_50.uStack_3e;
    _cfg_24.uStack_14 = _cfg_50.uStack_3c;
    _cfg_24.uStack_c = _cfg_50.uStack_4c;
    _cfg_24.uStack_a = _cfg_50.uStack_4a;
    arw_init_three_buffer_pools(*(int *)(param_1 + 0x50),_cfg_34.auStack_34,&_cfg_24.uStack_24);
    *(int *)(*(int *)(param_1 + 0x50) + 0x68) = param_1 + 0x40;
    arw_FUN_10514e52((int)(*(uint32_t *)(param_1 + 0x50)), (uint8_t)(1));
  }
  return;
}

/* @k10d populate_sequential_config_tables @ 0x104142da
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes fixed 16-bit configuration values into multiple sequential arrays within a large
 *   object, setting associated flags.
 * summary:
 *   The function iterates through several memory regions within the object pointed to by
 *   param_1, using write_two_words_to_struct_10513bca to write specific 16-bit values into
 *   arrays at offsets like 0x9c, 0x1de, 0x318, etc. It sets flag words at preceding offsets
 *   (e.g., 0x1dc, 0x31e) to 1 or 2. It branches based on the return value of
 *   get_sysparam_store_byte to select between two sets of values for certain sections, but
 *   the specific subsystem (display, UI, etc.) is not determinable from the code alone.
 * @end */

/* WARNING: Instruction at (ram,0x1041477c) overlaps instruction at (ram,0x1041477a)
    */

void populate_sequential_config_tables(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  void *pvVar3;
  
  pvVar3 = (void *)(param_1 + 0x9c);
  *(uint16_t *)(param_1 + 0x1dc) = 1;
  write_two_words_to_struct_10513bca(pvVar3,0,2,1);
  write_two_words_to_struct_10513bca(pvVar3,1,3,0);
  write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,5,1,4);
  write_two_words_to_struct_10513bca(pvVar3,6,2,2);
  write_two_words_to_struct_10513bca(pvVar3,7,8,7);
  write_two_words_to_struct_10513bca(pvVar3,8,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,9,1,1);
  write_two_words_to_struct_10513bca(pvVar3,10,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0xb,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xc,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0xd,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xe,1,2);
  write_two_words_to_struct_10513bca(pvVar3,0xf,1,0xc);
  write_two_words_to_struct_10513bca(pvVar3,0x10,1,5);
  write_two_words_to_struct_10513bca(pvVar3,0x11,1,9);
  write_two_words_to_struct_10513bca(pvVar3,0x12,1,0xe);
  write_two_words_to_struct_10513bca(pvVar3,0x13,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0x14,0x13,0);
  pvVar3 = (void *)(param_1 + 0x1de);
  *(uint16_t *)(param_1 + 0x31e) = 1;
  write_two_words_to_struct_10513bca(pvVar3,0,2,1);
  write_two_words_to_struct_10513bca(pvVar3,1,3,0);
  write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,5,1,4);
  write_two_words_to_struct_10513bca(pvVar3,6,2,2);
  write_two_words_to_struct_10513bca(pvVar3,7,8,0xf);
  write_two_words_to_struct_10513bca(pvVar3,8,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,9,1,1);
  write_two_words_to_struct_10513bca(pvVar3,10,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0xb,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xc,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0xd,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xe,1,2);
  write_two_words_to_struct_10513bca(pvVar3,0xf,1,0xc);
  write_two_words_to_struct_10513bca(pvVar3,0x10,1,5);
  write_two_words_to_struct_10513bca(pvVar3,0x11,1,9);
  write_two_words_to_struct_10513bca(pvVar3,0x12,1,0xe);
  write_two_words_to_struct_10513bca(pvVar3,0x13,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0x14,0x13,0);
  uVar1 = get_sysparam_store_instance();
  iVar2 = get_sysparam_store_byte((uint8_t *)(uVar1),(uint32_t)(0x11));
  if (iVar2 == 0) {
    uVar1 = get_sysparam_store_instance();
    iVar2 = get_sysparam_store_byte((uint8_t *)(uVar1),(uint32_t)(0x12));
    pvVar3 = (void *)(param_1 + 800);
    *(uint16_t *)(param_1 + 0x460) = 1;
    if (iVar2 == 0) {
      write_two_words_to_struct_10513bca(pvVar3,0,2,1);
      write_two_words_to_struct_10513bca(pvVar3,1,3,0);
      write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
      write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,5,0x1c,0);
      write_two_words_to_struct_10513bca(pvVar3,6,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,7,0xd,0);
      write_two_words_to_struct_10513bca(pvVar3,8,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,9,1,4);
      write_two_words_to_struct_10513bca(pvVar3,10,1,5);
      write_two_words_to_struct_10513bca(pvVar3,0xb,2,2);
      write_two_words_to_struct_10513bca(pvVar3,0xc,8,7);
      write_two_words_to_struct_10513bca(pvVar3,0xd,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,0xe,1,1);
      write_two_words_to_struct_10513bca(pvVar3,0xf,0xb,1);
      write_two_words_to_struct_10513bca(pvVar3,0x10,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,0x11,0x1a,0);
      write_two_words_to_struct_10513bca(pvVar3,0x12,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,0x13,0xc,0);
      write_two_words_to_struct_10513bca(pvVar3,0x14,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,0x15,1,2);
      write_two_words_to_struct_10513bca(pvVar3,0x16,0xf,0);
      write_two_words_to_struct_10513bca(pvVar3,0x17,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,0x18,1,0xc);
      write_two_words_to_struct_10513bca(pvVar3,0x19,0x14,0);
      iVar2 = 0x1a;
    }
    else {
      write_two_words_to_struct_10513bca(pvVar3,0,2,1);
      write_two_words_to_struct_10513bca(pvVar3,1,3,0);
      write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
      write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,5,0x12,5);
      write_two_words_to_struct_10513bca(pvVar3,6,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,7,0x1c,0);
      write_two_words_to_struct_10513bca(pvVar3,8,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,9,0x12,6);
      write_two_words_to_struct_10513bca(pvVar3,10,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,0xb,1,4);
      write_two_words_to_struct_10513bca(pvVar3,0xc,1,5);
      write_two_words_to_struct_10513bca(pvVar3,0xd,2,2);
      write_two_words_to_struct_10513bca(pvVar3,0xe,8,7);
      write_two_words_to_struct_10513bca(pvVar3,0xf,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,0x10,1,1);
      write_two_words_to_struct_10513bca(pvVar3,0x11,0xb,1);
      write_two_words_to_struct_10513bca(pvVar3,0x12,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,0x13,0x1a,0);
      write_two_words_to_struct_10513bca(pvVar3,0x14,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,0x15,0xc,0);
      write_two_words_to_struct_10513bca(pvVar3,0x16,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,0x17,1,2);
      write_two_words_to_struct_10513bca(pvVar3,0x18,0xf,0);
      write_two_words_to_struct_10513bca(pvVar3,0x19,0x13,0);
      write_two_words_to_struct_10513bca(pvVar3,0x1a,1,0xc);
      write_two_words_to_struct_10513bca(pvVar3,0x1b,0x14,0);
      iVar2 = 0x1c;
    }
  }
  else {
    pvVar3 = (void *)(param_1 + 800);
    *(uint16_t *)(param_1 + 0x460) = 1;
    write_two_words_to_struct_10513bca(pvVar3,0,2,1);
    write_two_words_to_struct_10513bca(pvVar3,1,3,0);
    write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
    write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,5,0x1c,0);
    write_two_words_to_struct_10513bca(pvVar3,6,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,7,1,5);
    write_two_words_to_struct_10513bca(pvVar3,8,2,2);
    write_two_words_to_struct_10513bca(pvVar3,9,8,7);
    write_two_words_to_struct_10513bca(pvVar3,10,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0xb,1,1);
    write_two_words_to_struct_10513bca(pvVar3,0xc,0xb,1);
    write_two_words_to_struct_10513bca(pvVar3,0xd,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0xe,0x1a,0);
    write_two_words_to_struct_10513bca(pvVar3,0xf,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0x10,0xc,0);
    write_two_words_to_struct_10513bca(pvVar3,0x11,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0x12,1,2);
    write_two_words_to_struct_10513bca(pvVar3,0x13,0xf,0);
    write_two_words_to_struct_10513bca(pvVar3,0x14,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0x15,1,4);
    write_two_words_to_struct_10513bca(pvVar3,0x16,1,0xc);
    write_two_words_to_struct_10513bca(pvVar3,0x17,0x14,0);
    iVar2 = 0x18;
  }
  write_two_words_to_struct_10513bca((uint16_t *)(param_1 + 800),iVar2,0x13,0);
  pvVar3 = (void *)(param_1 + 0x462);
  *(uint16_t *)(param_1 + 0x5a2) = 1;
  write_two_words_to_struct_10513bca(pvVar3,0,2,1);
  write_two_words_to_struct_10513bca(pvVar3,1,3,0);
  write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,5,0x1c,0);
  write_two_words_to_struct_10513bca(pvVar3,6,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,7,0xd,0);
  write_two_words_to_struct_10513bca(pvVar3,8,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,9,1,4);
  write_two_words_to_struct_10513bca(pvVar3,10,1,5);
  write_two_words_to_struct_10513bca(pvVar3,0xb,2,2);
  write_two_words_to_struct_10513bca(pvVar3,0xc,8,7);
  write_two_words_to_struct_10513bca(pvVar3,0xd,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xe,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0xf,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x10,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0x11,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x12,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0x13,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x14,1,2);
  write_two_words_to_struct_10513bca(pvVar3,0x15,0xf,0);
  write_two_words_to_struct_10513bca(pvVar3,0x16,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x17,1,1);
  write_two_words_to_struct_10513bca(pvVar3,0x18,1,0xc);
  write_two_words_to_struct_10513bca(pvVar3,0x19,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1a,0x13,0);
  pvVar3 = (void *)(param_1 + 0x5a4);
  *(uint16_t *)(param_1 + 0x6e4) = 1;
  write_two_words_to_struct_10513bca(pvVar3,0,2,1);
  write_two_words_to_struct_10513bca(pvVar3,1,3,0);
  write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,5,0x1c,0);
  write_two_words_to_struct_10513bca(pvVar3,6,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,7,1,5);
  write_two_words_to_struct_10513bca(pvVar3,8,0xd,0);
  write_two_words_to_struct_10513bca(pvVar3,9,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,10,2,2);
  write_two_words_to_struct_10513bca(pvVar3,0xb,8,7);
  write_two_words_to_struct_10513bca(pvVar3,0xc,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xd,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0xe,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xf,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0x10,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x11,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0x12,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x13,1,2);
  write_two_words_to_struct_10513bca(pvVar3,0x14,0xf,0);
  write_two_words_to_struct_10513bca(pvVar3,0x15,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x16,1,4);
  write_two_words_to_struct_10513bca(pvVar3,0x17,1,1);
  write_two_words_to_struct_10513bca(pvVar3,0x18,1,0xc);
  write_two_words_to_struct_10513bca(pvVar3,0x19,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1a,0x13,0);
  uVar1 = get_sysparam_store_instance();
  iVar2 = get_sysparam_store_byte((uint8_t *)(uVar1),(uint32_t)(0x11));
  pvVar3 = (void *)(param_1 + 0x6e6);
  *(uint16_t *)(param_1 + 0x826) = 1;
  if (iVar2 == 0) {
    write_two_words_to_struct_10513bca(pvVar3,0,2,1);
    write_two_words_to_struct_10513bca(pvVar3,1,3,0);
    write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
    write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,5,0x1c,0);
    write_two_words_to_struct_10513bca(pvVar3,6,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,7,0xd,0);
    write_two_words_to_struct_10513bca(pvVar3,8,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,9,1,4);
    write_two_words_to_struct_10513bca(pvVar3,10,1,5);
    write_two_words_to_struct_10513bca(pvVar3,0xb,2,2);
    write_two_words_to_struct_10513bca(pvVar3,0xc,8,7);
    write_two_words_to_struct_10513bca(pvVar3,0xd,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0xe,0xb,1);
    write_two_words_to_struct_10513bca(pvVar3,0xf,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0x10,0x1a,0);
    write_two_words_to_struct_10513bca(pvVar3,0x11,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0x12,0xc,0);
    write_two_words_to_struct_10513bca(pvVar3,0x13,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0x14,1,2);
    write_two_words_to_struct_10513bca(pvVar3,0x15,0xf,0);
    write_two_words_to_struct_10513bca(pvVar3,0x16,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0x17,1,1);
    write_two_words_to_struct_10513bca(pvVar3,0x18,1,0xc);
    write_two_words_to_struct_10513bca(pvVar3,0x19,1,0xe);
    write_two_words_to_struct_10513bca(pvVar3,0x1a,0x14,0);
    iVar2 = 0x1b;
  }
  else {
    write_two_words_to_struct_10513bca(pvVar3,0,2,1);
    write_two_words_to_struct_10513bca(pvVar3,1,3,0);
    write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
    write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,5,0x1c,0);
    write_two_words_to_struct_10513bca(pvVar3,6,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,7,1,5);
    write_two_words_to_struct_10513bca(pvVar3,8,2,2);
    write_two_words_to_struct_10513bca(pvVar3,9,8,7);
    write_two_words_to_struct_10513bca(pvVar3,10,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0xb,0xb,1);
    write_two_words_to_struct_10513bca(pvVar3,0xc,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0xd,0x1a,0);
    write_two_words_to_struct_10513bca(pvVar3,0xe,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0xf,0xc,0);
    write_two_words_to_struct_10513bca(pvVar3,0x10,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0x11,1,2);
    write_two_words_to_struct_10513bca(pvVar3,0x12,0xf,0);
    write_two_words_to_struct_10513bca(pvVar3,0x13,0x13,0);
    write_two_words_to_struct_10513bca(pvVar3,0x14,1,4);
    write_two_words_to_struct_10513bca(pvVar3,0x15,1,1);
    write_two_words_to_struct_10513bca(pvVar3,0x16,1,0xc);
    write_two_words_to_struct_10513bca(pvVar3,0x17,1,0xe);
    write_two_words_to_struct_10513bca(pvVar3,0x18,0x14,0);
    iVar2 = 0x19;
  }
  write_two_words_to_struct_10513bca(pvVar3,iVar2,0x13,0);
  pvVar3 = (void *)(param_1 + 0x828);
  *(uint16_t *)(param_1 + 0x968) = 1;
  write_two_words_to_struct_10513bca(pvVar3,0,2,1);
  write_two_words_to_struct_10513bca(pvVar3,1,3,0);
  write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,5,0x1c,0);
  write_two_words_to_struct_10513bca(pvVar3,6,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,7,1,5);
  write_two_words_to_struct_10513bca(pvVar3,8,0xd,0);
  write_two_words_to_struct_10513bca(pvVar3,9,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,10,2,2);
  write_two_words_to_struct_10513bca(pvVar3,0xb,8,7);
  write_two_words_to_struct_10513bca(pvVar3,0xc,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xd,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0xe,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xf,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0x10,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x11,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0x12,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x13,1,2);
  write_two_words_to_struct_10513bca(pvVar3,0x14,0xf,0);
  write_two_words_to_struct_10513bca(pvVar3,0x15,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x16,1,4);
  write_two_words_to_struct_10513bca(pvVar3,0x17,1,1);
  write_two_words_to_struct_10513bca(pvVar3,0x18,1,0xc);
  write_two_words_to_struct_10513bca(pvVar3,0x19,1,0xe);
  write_two_words_to_struct_10513bca(pvVar3,0x1a,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1b,0x13,0);
  pvVar3 = (void *)(param_1 + 0x96a);
  *(uint16_t *)(param_1 + 0xaaa) = 2;
  write_two_words_to_struct_10513bca(pvVar3,0,2,1);
  write_two_words_to_struct_10513bca(pvVar3,1,3,0);
  write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,5,0x1c,0);
  write_two_words_to_struct_10513bca(pvVar3,6,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,7,1,5);
  write_two_words_to_struct_10513bca(pvVar3,8,1,4);
  write_two_words_to_struct_10513bca(pvVar3,9,2,2);
  write_two_words_to_struct_10513bca(pvVar3,10,8,7);
  write_two_words_to_struct_10513bca(pvVar3,0xb,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xc,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0xd,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xe,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0xf,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x10,0x10,0);
  write_two_words_to_struct_10513bca(pvVar3,0x11,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x12,0x17,0);
  write_two_words_to_struct_10513bca(pvVar3,0x13,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x14,8,6);
  write_two_words_to_struct_10513bca(pvVar3,0x15,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x16,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0x17,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x18,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0x19,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1a,0x10,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1b,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1c,0x18,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1d,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1e,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1f,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x20,1,1);
  write_two_words_to_struct_10513bca(pvVar3,0x21,1,2);
  write_two_words_to_struct_10513bca(pvVar3,0x22,1,0xc);
  write_two_words_to_struct_10513bca(pvVar3,0x23,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0x24,0x13,0);
  pvVar3 = (void *)(param_1 + 0xaac);
  *(uint16_t *)(param_1 + 0xbec) = 2;
  write_two_words_to_struct_10513bca(pvVar3,0,2,1);
  write_two_words_to_struct_10513bca(pvVar3,1,3,0);
  write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,5,0x1c,0);
  write_two_words_to_struct_10513bca(pvVar3,6,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,7,1,5);
  write_two_words_to_struct_10513bca(pvVar3,8,1,4);
  write_two_words_to_struct_10513bca(pvVar3,9,2,2);
  write_two_words_to_struct_10513bca(pvVar3,10,8,7);
  write_two_words_to_struct_10513bca(pvVar3,0xb,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xc,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0xd,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xe,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0xf,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x10,0x10,0);
  write_two_words_to_struct_10513bca(pvVar3,0x11,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x12,0x17,0);
  write_two_words_to_struct_10513bca(pvVar3,0x13,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x14,8,6);
  write_two_words_to_struct_10513bca(pvVar3,0x15,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x16,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0x17,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x18,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0x19,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1a,0x10,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1b,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1c,0x18,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1d,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1e,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1f,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x20,0x11,0);
  write_two_words_to_struct_10513bca(pvVar3,0x21,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x22,1,1);
  write_two_words_to_struct_10513bca(pvVar3,0x23,1,2);
  write_two_words_to_struct_10513bca(pvVar3,0x24,1,0xc);
  write_two_words_to_struct_10513bca(pvVar3,0x25,1,0xe);
  write_two_words_to_struct_10513bca(pvVar3,0x26,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0x27,0x13,0);
  pvVar3 = (void *)(param_1 + 0xbee);
  *(uint16_t *)(param_1 + 0xd2e) = 2;
  write_two_words_to_struct_10513bca(pvVar3,0,2,1);
  write_two_words_to_struct_10513bca(pvVar3,1,3,0);
  write_two_words_to_struct_10513bca(pvVar3,2,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,5,0x1c,0);
  write_two_words_to_struct_10513bca(pvVar3,6,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,7,1,5);
  write_two_words_to_struct_10513bca(pvVar3,8,2,2);
  write_two_words_to_struct_10513bca(pvVar3,9,8,7);
  write_two_words_to_struct_10513bca(pvVar3,10,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xb,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0xc,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xd,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0xe,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xf,0x10,0);
  write_two_words_to_struct_10513bca(pvVar3,0x10,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x11,0x17,0);
  write_two_words_to_struct_10513bca(pvVar3,0x12,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x13,8,6);
  write_two_words_to_struct_10513bca(pvVar3,0x14,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x15,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0x16,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x17,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0x18,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x19,0x10,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1a,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1b,0x18,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1c,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1d,0xd,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1e,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1f,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0x20,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x21,0x11,0);
  write_two_words_to_struct_10513bca(pvVar3,0x22,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x23,1,4);
  write_two_words_to_struct_10513bca(pvVar3,0x24,1,1);
  write_two_words_to_struct_10513bca(pvVar3,0x25,1,2);
  write_two_words_to_struct_10513bca(pvVar3,0x26,1,0xc);
  write_two_words_to_struct_10513bca(pvVar3,0x27,1,0xe);
  write_two_words_to_struct_10513bca(pvVar3,0x28,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0x29,0x13,0);
  pvVar3 = (void *)(param_1 + 0xd30);
  *(uint16_t *)(param_1 + 0xe70) = 2;
  write_two_words_to_struct_10513bca(pvVar3,0,2,1);
  write_two_words_to_struct_10513bca(pvVar3,1,2,2);
  write_two_words_to_struct_10513bca(pvVar3,2,3,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,5,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,6,0x1c,0);
  write_two_words_to_struct_10513bca(pvVar3,7,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,8,8,7);
  write_two_words_to_struct_10513bca(pvVar3,9,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,10,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0xb,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xc,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0xd,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xe,0x15,0);
  write_two_words_to_struct_10513bca(pvVar3,0xf,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x10,3,1);
  write_two_words_to_struct_10513bca(pvVar3,0x11,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x12,0x1e,1);
  write_two_words_to_struct_10513bca(pvVar3,0x13,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x14,0x1d,0);
  write_two_words_to_struct_10513bca(pvVar3,0x15,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x16,7,0);
  write_two_words_to_struct_10513bca(pvVar3,0x17,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x18,7,1);
  write_two_words_to_struct_10513bca(pvVar3,0x19,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1a,7,2);
  write_two_words_to_struct_10513bca(pvVar3,0x1b,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1c,8,4);
  write_two_words_to_struct_10513bca(pvVar3,0x1d,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1e,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0x1f,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x20,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0x21,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x22,0x16,0);
  write_two_words_to_struct_10513bca(pvVar3,0x23,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x24,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0x25,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x26,0xf,0);
  write_two_words_to_struct_10513bca(pvVar3,0x27,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x28,1,5);
  write_two_words_to_struct_10513bca(pvVar3,0x29,1,9);
  write_two_words_to_struct_10513bca(pvVar3,0x2a,1,4);
  write_two_words_to_struct_10513bca(pvVar3,0x2b,1,1);
  write_two_words_to_struct_10513bca(pvVar3,0x2c,1,2);
  write_two_words_to_struct_10513bca(pvVar3,0x2d,1,0xc);
  write_two_words_to_struct_10513bca(pvVar3,0x2e,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0x2f,0x13,0);
  pvVar3 = (void *)(param_1 + 0xe72);
  *(uint16_t *)(param_1 + 0xfb2) = 2;
  write_two_words_to_struct_10513bca(pvVar3,0,2,1);
  write_two_words_to_struct_10513bca(pvVar3,1,2,2);
  write_two_words_to_struct_10513bca(pvVar3,2,3,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,5,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,6,0x1c,0);
  write_two_words_to_struct_10513bca(pvVar3,7,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,8,8,7);
  write_two_words_to_struct_10513bca(pvVar3,9,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,10,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0xb,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xc,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0xd,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xe,0x15,0);
  write_two_words_to_struct_10513bca(pvVar3,0xf,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x10,3,1);
  write_two_words_to_struct_10513bca(pvVar3,0x11,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x12,0x1e,1);
  write_two_words_to_struct_10513bca(pvVar3,0x13,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x14,0x1d,0);
  write_two_words_to_struct_10513bca(pvVar3,0x15,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x16,7,0);
  write_two_words_to_struct_10513bca(pvVar3,0x17,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x18,7,1);
  write_two_words_to_struct_10513bca(pvVar3,0x19,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1a,7,2);
  write_two_words_to_struct_10513bca(pvVar3,0x1b,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1c,8,4);
  write_two_words_to_struct_10513bca(pvVar3,0x1d,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1e,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0x1f,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x20,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0x21,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x22,0x16,0);
  write_two_words_to_struct_10513bca(pvVar3,0x23,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x24,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0x25,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x26,0xf,0);
  write_two_words_to_struct_10513bca(pvVar3,0x27,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x28,1,5);
  write_two_words_to_struct_10513bca(pvVar3,0x29,1,9);
  write_two_words_to_struct_10513bca(pvVar3,0x2a,1,4);
  write_two_words_to_struct_10513bca(pvVar3,0x2b,1,1);
  write_two_words_to_struct_10513bca(pvVar3,0x2c,1,2);
  write_two_words_to_struct_10513bca(pvVar3,0x2d,1,0xc);
  write_two_words_to_struct_10513bca(pvVar3,0x2e,1,0xe);
  write_two_words_to_struct_10513bca(pvVar3,0x2f,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0x30,0x13,0);
  pvVar3 = (void *)(param_1 + 0xfb4);
  *(uint16_t *)(param_1 + 0x10f4) = 2;
  write_two_words_to_struct_10513bca(pvVar3,0,2,1);
  write_two_words_to_struct_10513bca(pvVar3,1,2,2);
  write_two_words_to_struct_10513bca(pvVar3,2,3,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,5,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,6,0x1c,0);
  write_two_words_to_struct_10513bca(pvVar3,7,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,8,8,7);
  write_two_words_to_struct_10513bca(pvVar3,9,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,10,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0xb,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xc,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0xd,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0xe,0x15,0);
  write_two_words_to_struct_10513bca(pvVar3,0xf,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x10,3,1);
  write_two_words_to_struct_10513bca(pvVar3,0x11,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x12,0x1e,1);
  write_two_words_to_struct_10513bca(pvVar3,0x13,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x14,0x1d,0);
  write_two_words_to_struct_10513bca(pvVar3,0x15,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x16,7,0);
  write_two_words_to_struct_10513bca(pvVar3,0x17,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x18,7,1);
  write_two_words_to_struct_10513bca(pvVar3,0x19,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1a,7,2);
  write_two_words_to_struct_10513bca(pvVar3,0x1b,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1c,8,4);
  write_two_words_to_struct_10513bca(pvVar3,0x1d,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x1e,0xb,1);
  write_two_words_to_struct_10513bca(pvVar3,0x1f,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x20,0x1a,0);
  write_two_words_to_struct_10513bca(pvVar3,0x21,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x22,0x16,0);
  write_two_words_to_struct_10513bca(pvVar3,0x23,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x24,0xc,0);
  write_two_words_to_struct_10513bca(pvVar3,0x25,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x26,0xd,0);
  write_two_words_to_struct_10513bca(pvVar3,0x27,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x28,0xf,0);
  write_two_words_to_struct_10513bca(pvVar3,0x29,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,0x2a,1,5);
  write_two_words_to_struct_10513bca(pvVar3,0x2b,1,9);
  write_two_words_to_struct_10513bca(pvVar3,0x2c,1,4);
  write_two_words_to_struct_10513bca(pvVar3,0x2d,1,1);
  write_two_words_to_struct_10513bca(pvVar3,0x2e,1,2);
  write_two_words_to_struct_10513bca(pvVar3,0x2f,1,0xc);
  write_two_words_to_struct_10513bca(pvVar3,0x30,1,0xe);
  write_two_words_to_struct_10513bca(pvVar3,0x31,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0x32,0x13,0);
  pvVar3 = (void *)(param_1 + 0x10f6);
  *(uint16_t *)(param_1 + 0x1236) = 3;
  write_two_words_to_struct_10513bca(pvVar3,0,3,0);
  write_two_words_to_struct_10513bca(pvVar3,1,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,2,0x1e,0);
  write_two_words_to_struct_10513bca(pvVar3,3,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,4,0x1c,0);
  write_two_words_to_struct_10513bca(pvVar3,5,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,6,1,4);
  write_two_words_to_struct_10513bca(pvVar3,7,1,5);
  write_two_words_to_struct_10513bca(pvVar3,8,0x19,0);
  write_two_words_to_struct_10513bca(pvVar3,9,0x13,0);
  write_two_words_to_struct_10513bca(pvVar3,10,1,6);
  write_two_words_to_struct_10513bca(pvVar3,0xb,0x14,0);
  write_two_words_to_struct_10513bca(pvVar3,0xc,0x13,0);
  *(uint16_t *)(param_1 + 0x14ba) = 1;
  write_two_words_to_struct_10513bca((uint16_t *)(param_1 + 0x137a),0,0x14,0);
  write_two_words_to_struct_10513bca((uint16_t *)(param_1 + 0x137a),1,0x13,0);
  return;
}

/* @k10d store_word_at_offset_0x1500 @ 0x104165b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void store_word_at_offset_0x1500(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1500) = param_2;
  return;
}

/* @k10d clear_linked_object_and_flags @ 0x104165be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void clear_linked_object_and_flags(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x88) != 0) {
    if (*(char *)(*(int *)(param_1 + 0x88) + 0x29) != '\0') {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), 0x20, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    }
    if (*(char *)(*(int *)(param_1 + 0x88) + 0x2e) != '\0') {
      iVar1 = allocate_pool_block_for_object_1041819e(param_1,*(uint32_t *)(param_1 + 0x88));
      while (iVar1 == 0) {
        check_kernel_call_success_10459fea(0xa);
        iVar1 = allocate_pool_block_for_object_1041819e(param_1,*(uint32_t *)(param_1 + 0x88));
      }
    }
    if (*(char *)(*(int *)(param_1 + 0x88) + 0x2d) != '\0') {
      iVar1 = allocate_and_init_buffer_1041820a(param_1,*(uint32_t *)(param_1 + 0x88));
      while (iVar1 == 0) {
        check_kernel_call_success_10459fea(0xa);
        iVar1 = allocate_and_init_buffer_1041820a(param_1,*(uint32_t *)(param_1 + 0x88));
      }
    }
    *(uint32_t *)(param_1 + 0x88) = 0;
  }
  *(uint8_t *)(param_1 + 0x92) = 0;
  store_word_at_offset_0x1500(param_1,0);
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1538)), 0x14);
  return;
}

/* @k10d configure_exposure_state @ 0x1041668e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t configure_exposure_state(int param_1)

{
  uint8_t *puVar1;
  char cVar6;
  uint32_t uVar2;
  int iVar3;
  void *pvVar4;
  uint uVar5;
  cls_105a6eac cStack_10;
  
  puVar1 = (uint8_t *)get_sysparam_store_instance();
  cVar6 = read_sysparam_byte(puVar1);
  if (cVar6 != '\0') {
    uVar2 = get_sysparam_store_instance();
    iVar3 = get_sysparam_store_byte((uint8_t *)(uVar2),(uint32_t)(0x10));
    if (iVar3 != 0) {
      run_test_mode_sequence(param_1);
    }
  }
  *(uint8_t *)(param_1 + 0x92) = 1;
  store_word_at_offset_0x1500(param_1,2);
  cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10));
  iVar3 = cpucom_channel_mgr_get_instance();
  cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(iVar3 + 0x1c)),&cStack_10);
  pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
  uVar5 = read_bounded_array_element_1051d696(pvVar4,0x18);
  if ((uVar5 & 2) == 0) {
    iVar3 = cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 9);
    if (iVar3 == 0) {
      uVar2 = 0;
    }
    else {
      pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
      uVar5 = read_bounded_array_element_1051d696(pvVar4,0x18);
      uVar2 = 1;
      if ((uVar5 & 1) != 0) {
        *(uint32_t *)(param_1 + 0x1514) = 2;
        goto LAB_10416762;
      }
    }
LAB_1041675c:
    *(uint32_t *)(param_1 + 0x1514) = uVar2;
  }
  else {
    iVar3 = cpucom_status_at_pkt_has_field((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 9);
    if (iVar3 == 0) {
      uVar2 = 3;
      goto LAB_1041675c;
    }
    *(uint32_t *)(param_1 + 0x1514) = 2;
  }
LAB_10416762:
  *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x8c8) = *(uint32_t *)(param_1 + 0x1514);
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1538)), 0x2);
  *(uint8_t *)(*(int *)(param_1 + 0x50) + 0x354) = 1;
  arw_set_flag_at_offset_0x34c(*(uint32_t *)(param_1 + 0x50));
  *(uint32_t *)(param_1 + 0x14d8) = 0;
  if ((*(char *)(param_1 + 0x14f4) != '\0') || (*(int *)(param_1 + 0x1564) == 1)) {
    if (*(int *)(param_1 + 0x1564) == 1) {
      *(uint8_t *)(*(int *)(param_1 + 0x84) + 0x8c4) = *(uint8_t *)(param_1 + 0x1570);
      *(uint8_t *)(*(int *)(param_1 + 0x84) + 0x8c5) = *(uint8_t *)(param_1 + 0x1571);
      iVar3 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
      iVar3 = *(int *)(iVar3 + 0x78);
      *(uint8_t *)(*(int *)(param_1 + 0x84) + 0x6b9) = *(uint8_t *)(iVar3 + 0x20);
      *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x6bc) = *(uint32_t *)(iVar3 + 0x30);
      *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x6c0) = *(uint32_t *)(iVar3 + 0x34);
      *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x6c4) = *(uint32_t *)(iVar3 + 0x38);
      *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x6c8) = *(uint32_t *)(iVar3 + 0x3c);
      if (*(char *)(param_1 + 0x1576) != '\0') {
        *(uint8_t *)(*(int *)(param_1 + 0x84) + 0x6b9) = 0;
        *(uint8_t *)(param_1 + 0x1576) = 0;
      }
      iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
      (((vtbl_entry*)(iVar3))[14].fn)(*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[14].adj,5);
      iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
      (((vtbl_entry*)(iVar3))[10].fn)
                (*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[10].adj,
                 *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x54));
      iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
      (((vtbl_entry*)(iVar3))[6].fn)
                (*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[6].adj,
                 *(uint32_t *)(param_1 + 0x156c));
      set_object_field_0x20(*(int *)(param_1 + 0x84),(char *)(param_1 + 0x10f6));
      iVar3 = find_index_in_struct_array(param_1, *(uint32_t *)(param_1 + 0x84));
      *(int *)(param_1 + 0x15d0) = iVar3;
      if (iVar3 == -1) {
        *(uint32_t *)(param_1 + 0x15d0) = 100;
      }
    }
    else {
      iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
      (((vtbl_entry*)(iVar3))[16].fn)(*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[16].adj);
      iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
      (((vtbl_entry*)(iVar3))[17].fn)(*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[17].adj);
      *(uint8_t *)(param_1 + 0x14fc) = 0;
    }
    goto code_r0x10416bb2;
  }
  *(uint8_t *)(*(int *)(param_1 + 0x84) + 0x8c4) = *(uint8_t *)(param_1 + 0x1570);
  *(uint8_t *)(*(int *)(param_1 + 0x84) + 0x8c5) = *(uint8_t *)(param_1 + 0x1571);
  if (*(int *)(param_1 + 0x1514) == 3) {
    iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
    (((vtbl_entry*)(iVar3))[14].fn)(*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[14].adj,2);
    iVar3 = 0x1de;
LAB_104168c8:
    set_object_field_0x20(*(int *)(param_1 + 0x84),(char *)(iVar3 + param_1));
  }
  else {
    if (*(int *)(param_1 + 0x1514) == 1) {
      pvVar4 = (void *)get_or_init_singleton_object_1051d40e();
      uVar5 = read_bounded_array_element_1051d696(pvVar4,0x18);
      iVar3 = *(int *)(param_1 + 0x84);
      if ((uVar5 & 2) == 0) {
        (((vtbl_entry*)(*(int *)(iVar3 + 0x8d4)))[14].fn)
                  (iVar3 + ((vtbl_entry*)(*(int *)(iVar3 + 0x8d4)))[14].adj,1);
        goto LAB_1041686c;
      }
      (((vtbl_entry*)(*(int *)(iVar3 + 0x8d4)))[14].fn)
                (iVar3 + ((vtbl_entry*)(*(int *)(iVar3 + 0x8d4)))[14].adj,2);
      iVar3 = 0x1de;
      goto LAB_104168c8;
    }
    if (*(int *)(param_1 + 0x1514) == 2) {
      iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
      (((vtbl_entry*)(iVar3))[14].fn)(*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[14].adj,1);
LAB_1041686c:
      iVar3 = 0x9c;
      goto LAB_104168c8;
    }
    if ((*(uint *)(param_1 + 0x1508) & 0x2000000) != 0) {
      iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
      (((vtbl_entry*)(iVar3))[14].fn)(*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[14].adj,3);
      goto LAB_1041686c;
    }
    iVar3 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
    iVar3 = *(int *)(iVar3 + 0x78);
    *(uint8_t *)(*(int *)(param_1 + 0x84) + 0x6b9) = *(uint8_t *)(iVar3 + 0x20);
    *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x6bc) = *(uint32_t *)(iVar3 + 0x30);
    *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x6c0) = *(uint32_t *)(iVar3 + 0x34);
    *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x6c4) = *(uint32_t *)(iVar3 + 0x38);
    *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x6c8) = *(uint32_t *)(iVar3 + 0x3c);
    uVar2 = get_sysparam_store_instance();
    iVar3 = get_sysparam_store_byte((uint8_t *)(uVar2),(uint32_t)(0x14));
    if (iVar3 != 0) {
      *(uint8_t *)(*(int *)(param_1 + 0x84) + 0x6b9) = 0;
    }
    iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
    (((vtbl_entry*)(iVar3))[14].fn)(*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[14].adj,0);
    if (*(char *)(*(int *)(param_1 + 0x84) + 0x2d) == '\0') {
      *(uint8_t *)(param_1 + 0x14fd) = 0;
    }
    else {
      initialize_settings_context(param_1);
    }
    copy_flagged_data_blocks(param_1);
  }
  if (*(int *)(*(int *)(param_1 + 0x84) + 0x74) == *(int *)(*(int *)(param_1 + 0x84) + 0x70)) {
    iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
    (((vtbl_entry*)(iVar3))[10].fn)
              (*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[10].adj,
               *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x54));
  }
  else {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    pvVar4 = (void *)get_system_heap();
    mempool_release_block(pvVar4,*(void **)(*(int *)(param_1 + 0x84) + 0x54));
    pvVar4 = (void *)get_system_heap();
    uVar2 = mempool_get_block(pvVar4,*(void **)(*(int *)(param_1 + 0x84) + 0x70),0);
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
    (((vtbl_entry*)(iVar3))[10].fn)(*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[10].adj,uVar2);
  }
code_r0x10416bb2:
  uVar2 = *(uint32_t *)(*(int *)(param_1 + 0x84) + 0x7e4);
  cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)(&cStack_10), 2);
  return uVar2;
}

/* @k10d set_flag_and_call_helper_10416bd2 @ 0x10416bd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void set_flag_and_call_helper_10416bd2(int param_1)

{
  *(uint8_t *)(param_1 + 0x94) = 1;
  store_word_at_offset_0x1500(param_1,0);
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1538)), 0x14);
  return;
}

/* @k10d empty_stub_10416bf8 @ 0x10416bf8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_and_call_helper_10416bd2 0x10416bd2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10416bf8(uint32_t param_x0)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}

/* @k10d empty_stub_10416bfa @ 0x10416bfa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_and_call_helper_10416bd2 0x10416bd2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10416bfa(uint32_t param_x0)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}

/* @k10d FUN_10416bfc @ 0x10416bfc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 097_display_spi_state (address-natural: after set_flag_and_call_helper_10416bd2 0x10416bd2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10416bfc(int param_1)

{
  if (*(int *)(param_1 + 0x84) != 0) {
    *(uint32_t *)(param_1 + 0x88) = *(uint32_t *)(param_1 + 0x84);
    *(uint32_t *)(param_1 + 0x8c) = *(uint32_t *)(param_1 + 0x84);
    *(uint32_t *)(param_1 + 0x84) = 0;
    *(uint8_t *)(param_1 + 0x93) = 1;
  }
  return;
}

/* @k10d invoke_virtual_and_check_flag @ 0x10416c1e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object if a pointer field is set, then checks a flag in a
 *   global state.
 * summary:
 *   The function first checks if the field at offset 0x88 of the input object is non-null.
 *   If so, it retrieves a vtable pointer from offset 0x8d4 of that sub-object and invokes
 *   the virtual method at slot 15 (offset 0x7c), passing the adjusted object pointer. It
 *   then calls test_mode_config_singleton twice and checks if the 6th byte of the returned
 *   pointer is non-zero; if true, it calls update_setting_pair_from_working_copy. The
 *   specific subsystem is not identifiable from the provided callees.
 * @end */

void invoke_virtual_and_check_flag(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x88) != 0) {
    iVar1 = *(int *)(*(int *)(param_1 + 0x88) + 0x8d4);
    (((vtbl_entry*)(iVar1))[15].fn)(*(int *)(param_1 + 0x88) + (int)((vtbl_entry*)(iVar1))[15].adj);
  }
  iVar1 = test_mode_config_singleton();
  if (*(char *)(iVar1 + 5) != '\0') {
    update_setting_pair_from_working_copy((uint32_t)test_mode_config_singleton());
  }
  return;
}

/* @k10d check_and_handle_mode_transition @ 0x10416c66
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Checks a mode state flag and dispatches to initialization or cleanup routines based on
 *   a sub-state byte.
 * summary:
 *   Reads a pointer at offset 0x8c and a flag at offset 0x88. If the pointer is valid and
 *   the byte at offset 0x29 is zero, it calls finalize_and_clear_object_state and clears a
 *   byte at 0x93. If the byte is non-zero, it calls eventflag_clr_flg and
 *   set_flag_at_offset_0x7c_1041b42e. Returns 1 if action was taken, 0 otherwise. Called
 *   from the shooting mode event loop.
 * @end */

uint32_t check_and_handle_mode_transition(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x8c) != 0) {
    if (*(char *)(*(int *)(param_1 + 0x8c) + 0x29) == '\0') {
      if (*(int *)(param_1 + 0x88) == 0) {
        finalize_and_clear_object_state(param_1);
        *(uint8_t *)(param_1 + 0x93) = 0;
        uVar1 = 1;
      }
    }
    else {
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), (uint)(0x20));
      playback_disp_state_ctrl_signal_reset((PlaybackDispStateCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x4c)));
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d poll_until_flag_clear_10416cbc @ 0x10416cbc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Polls a sub-object until a status check returns non-zero, sleeping between attempts.
 * summary:
 *   Checks a byte at offset 0x29 of the object pointed to by param_1+0x8c. If non-zero, it
 *   repeatedly calls allocate_pool_block_for_object_1041812a with that sub-object pointer,
 *   sleeping for 10 units via check_kernel_call_success_10459fea, until the check returns
 *   non-zero. Finally, it returns the value at offset 0x7e4 of the sub-object.
 * @end */

uint32_t poll_until_flag_clear_10416cbc(int param_1)

{
  int iVar1;
  
  if (*(char *)(*(int *)(param_1 + 0x8c) + 0x29) != '\0') {
    iVar1 = allocate_pool_block_for_object_1041812a(param_1,*(uint32_t *)(param_1 + 0x8c));
    while (iVar1 == 0) {
      check_kernel_call_success_10459fea(0xa);
      iVar1 = allocate_pool_block_for_object_1041812a(param_1,*(uint32_t *)(param_1 + 0x8c));
    }
  }
  return *(uint32_t *)(*(int *)(param_1 + 0x8c) + 0x7e4);
}

/* @k10d empty_stub_10416d0c @ 0x10416d0c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after poll_until_flag_clear_10416cbc 0x10416cbc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10416d0c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d empty_stub_10416d0e @ 0x10416d0e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after poll_until_flag_clear_10416cbc 0x10416cbc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10416d0e(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d check_and_trigger_pending_action @ 0x10416d10
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Checks if a pending action is ready and triggers it, returning a status flag.
 * summary:
 *   The function checks three conditions on the object pointed to by param_1: a pointer at
 *   offset 0x8c is non-null, a character at offset 0x29 of that pointer is non-zero, and an
 *   integer at offset 0x88 is zero. If all conditions are met, it calls
 *   finalize_and_clear_object_state with the object, clears a byte at offset 0x93, and
 *   returns 1. Otherwise, it returns 0. The caller is a mode event loop, suggesting this
 *   checks for a specific state transition or event readiness.
 * @end */

uint32_t check_and_trigger_pending_action(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((*(int *)(param_1 + 0x8c) != 0) && (*(char *)(*(int *)(param_1 + 0x8c) + 0x29) != '\0')) &&
     (*(int *)(param_1 + 0x88) == 0)) {
    finalize_and_clear_object_state(param_1);
    *(uint8_t *)(param_1 + 0x93) = 0;
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d set_object_flag_and_notify @ 0x10416d46
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Sets a byte flag at offset 0x1535 based on param_2, calls a helper with the same value,
 *   and sets two flag objects.
 * summary:
 *   The function writes 0 or 1 to the byte at param_1+0x1535 depending on whether param_2
 *   is zero. It then calls store_word_at_offset_0x1500 with param_1 and the
 *   inverted/derived value (0 if param_2==0, else 1). Finally, it calls set_flg_obj on two
 *   4-byte fields at offsets 0x1538 and 0x1540 within the object pointed to by param_1. The
 *   specific camera subsystem is not identifiable from the pseudocode alone.
 * @end */

void set_object_flag_and_notify(int param_1,int param_2)

{
  int notify;
  if (param_2 == 0) {
    *(uint8_t *)(param_1 + 0x1535) = 0;
    store_word_at_offset_0x1500(param_1,0);
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1538)), 0x10);
    notify = 0x80;
  }
  else {
    *(uint8_t *)(param_1 + 0x1535) = 1;
    store_word_at_offset_0x1500(param_1,1);
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1538)), 0x8);
    notify = 0x40;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), notify);
  return;
}

/* @k10d finalize_and_clear_object_state @ 0x10416da0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Performs final cleanup on an object, computes derived values from sub-objects, and
 *   nulls the primary pointer.
 * summary:
 *   The function accesses a sub-object at offset 0x8c of the input parameter. It calls a
 *   virtual method on a nested object, checks a counter condition to potentially call two
 *   cleanup helpers, and then calculates two 32-bit values by inverting and incrementing
 *   16-bit fields from another sub-object. It stores these results and calls two more
 *   virtual methods on a different sub-object at offset 0x4c. Finally, it calls a helper on
 *   the object at offset 0x50 and sets the pointer at offset 0x8c to zero.
 * @end */

void finalize_and_clear_object_state(int param_1)

{
  ushort uVar1;
  ushort uVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = *(int *)(*(int *)(param_1 + 0x8c) + 0x8d4);
  (((vtbl_entry*)(iVar4))[18].fn)(*(int *)(param_1 + 0x8c) + (int)((vtbl_entry*)(iVar4))[18].adj);
  if (*(ushort *)(*(int *)(param_1 + 0x8c) + 0x690) + 1 ==
      (int)*(ushort *)(*(int *)(param_1 + 0x8c) + 0x692)) {
    init_event_queue_and_send_msg(param_1);
    check_mode_transition_preconditions(param_1,0);
  }
  iVar4 = *(int *)(param_1 + 0x8c);
  uVar1 = *(ushort *)(*(int *)(*(int *)(param_1 + 0x8c) + 0x82c) + 0x5c);
  uVar2 = *(ushort *)(*(int *)(*(int *)(param_1 + 0x8c) + 0x82c) + 0x5e);
  *(uint *)(iVar4 + 0x658) =
       CONCAT22((*(ushort *)(*(int *)(*(int *)(param_1 + 0x8c) + 0x82c) + 0x58) ^ 0xffff) + 1,
                (*(ushort *)(*(int *)(*(int *)(param_1 + 0x8c) + 0x82c) + 0x5a) ^ 0xffff) + 1);
  *(uint *)(iVar4 + 0x65c) = CONCAT22((uVar1 ^ 0xffff) + 1,(uVar2 ^ 0xffff) + 1);
  iVar5 = **(int **)(param_1 + 0x4c);
  (((vtbl_entry*)(iVar5))[14].fn)
            ((int)*(int **)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar5))[14].adj,iVar4 + 0x660,
             iVar4 + 0x664);
  iVar5 = **(int **)(param_1 + 0x4c);
  uVar3 = (((vtbl_entry*)(iVar5))[13].fn)
                    ((int)*(int **)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar5))[13].adj);
  *(uint32_t *)(iVar4 + 0x674) = uVar3;
  arw_call_two_helpers_on_object_10514cfa(*(int *)(param_1 + 0x50),*(uint *)(param_1 + 0x8c));
  *(uint32_t *)(param_1 + 0x8c) = 0;
  return;
}

/* @k10d set_state_flag_and_notify @ 0x10416eb2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Updates a state field and calls three helpers based on the value of param_2 and a
 *   status word at offset 0x1504.
 * summary:
 *   The function branches on param_2. If param_2 is 0 and the word at param_1+0x1504 is 2,
 *   it calls store_word_at_offset_0x1504 with 3, eventflag_clr_flg with 0x80, and
 *   set_flag_and_store_byte_1041b406 with 0, then sets the byte at param_1+0x1534 to 1. If
 *   param_2 is non-zero and the word at param_1+0x1504 is 0, it calls
 *   store_word_at_offset_0x1504 with 1, eventflag_clr_flg with 0x40, and
 *   set_flag_and_store_byte_1041b406 with 1, then sets the byte at param_1+0x1534 to 1. The
 *   specific subsystem is not identifiable from the provided callees.
 * @end */

uint32_t set_state_flag_and_notify(int param_1, int param_2)

{
  uint32_t uVar1;
  uVar1 = (uint32_t)param_1;
  if (param_2 == 0) {
    if (*(int *)(param_1 + 0x1504) == 2) {
      store_word_at_offset_0x1504(param_1,3);
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), (uint)(0x80));
      uVar1 = playback_disp_state_ctrl_set_run_request((PlaybackDispStateCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x4c)), 0);
      *(uint8_t *)(param_1 + 0x1534) = 1;
    }
  }
  else if (*(int *)(param_1 + 0x1504) == 0) {
    store_word_at_offset_0x1504(param_1,1);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), (uint)(0x40));
    uVar1 = playback_disp_state_ctrl_set_run_request((PlaybackDispStateCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x4c)), 1);
    *(uint8_t *)(param_1 + 0x1534) = 1;
  }
  return uVar1;
}

/* @k10d store_word_at_offset_0x1504 @ 0x10416f2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void store_word_at_offset_0x1504(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1504) = param_2;
  return;
}

/* @k10d process_mode_event_flags_10416f34 @ 0x10416f34
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void process_mode_event_flags_10416f34(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  char cVar4;
  uint uVar5;
  
  if ((*(char *)(param_1 + 0x1522) != '\0') && (*(char *)(param_1 + 0x151d) == '\0')) {
    *(uint8_t *)(param_1 + 0x1522) = 0;
  }
  if ((((*(char *)(param_1 + 0x92) == '\0') && (*(char *)(param_1 + 0x93) == '\0')) &&
      (*(char *)(param_1 + 0x1522) == '\0')) &&
     ((*(char *)(param_1 + 0x151d) == '\0' && (*(char *)(param_1 + 0x151e) == '\0')))) {
    set_mode_state_flag(param_1,1,0);
  }
  uVar5 = *(uint *)(param_1 + 0x1530);
  if ((uVar5 & 4) != 0) {
    if (*(char *)(param_1 + 0x14fd) != '\0') {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),0x60,(uint)*(byte *)(param_1 + 0x14fd));
      set_setting_and_notify_object(*(uint32_t *)(param_1 + 0x5c),*(uint8_t *)(param_1 + 0x14fd));
      *(uint8_t *)(param_1 + 0x14fd) = 0;
    }
    init_mode_state_and_check(param_1);
    compute_image_size_divisor(param_1,1);
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xfffffffb;
  }
  if ((uVar5 & 8) != 0) {
    set_status_flags_by_condition(param_1);
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xfffffff7;
  }
  if ((uVar5 & 0x20) != 0) {
    clear_flag_and_dispatch_event(param_1);
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xffffffdf;
  }
  if ((uVar5 & 0x40) != 0) {
    check_and_trigger_event(param_1);
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xffffffbf;
  }
  if ((((uVar5 & 0x100) != 0) && (iVar1 = check_flag_and_call_helper_10418b5a(param_1), iVar1 != 0)) &&
     (iVar1 = check_state_and_dispatch_10418b7a(param_1,0), iVar1 != 0)) {
    *(uint8_t *)(param_1 + 0x14fd) = 0;
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xfffffeff;
  }
  if ((((uVar5 & 0x200) != 0) && (iVar1 = check_flag_and_call_helper_10418b5a(param_1), iVar1 != 0)) &&
     (iVar1 = check_state_and_dispatch_10418b7a(param_1,1), iVar1 != 0)) {
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xfffffdff;
  }
  if ((uVar5 & 0x400) != 0) {
    iVar1 = FUN_1052482c((int)test_mode_config_singleton());
    uVar2 = test_mode_config_singleton();
    apply_setting_pair_to_target(uVar2,iVar1 == 0,0);
    iVar1 = cpucom_channel_mgr_get_instance();
    cpucom_cam_cmd_0x83((CpucomCameraChannel *)(uintptr_t)(*(int **)(iVar1 + 0x28)), 1);
    check_kernel_call_success_10459fea(0x80);
    uVar3 = check_object_property_43(*(int *)(param_1 + 0x5c));
    if (uVar3 == 0) {
      iVar1 = 0x5b;
    }
    else {
      iVar1 = 0x16b;
    }
    iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),iVar1);
    if (iVar1 != 0) {
      if (uVar3 == 0) {
        uVar2 = 0x5b;
      }
      else {
        uVar2 = 0x16b;
      }
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),uVar2,0);
      iVar1 = cpucom_cam_ctrl_mgr_instance();
      cpucom_cam_ctrl_disp1f_28((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)),0);
    }
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xfffffbff;
  }
  if ((uVar5 & 0x800) != 0) {
    iVar1 = FUN_1052482c((int)test_mode_config_singleton());
    if (iVar1 != 0) {
      uVar2 = test_mode_config_singleton();
      apply_setting_pair_to_target(uVar2,0,0);
    }
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xfffff7ff;
  }
  if (((uVar5 & 0x1000) != 0) && (1 < *(int *)(param_1 + 0x1584))) {
    iVar1 = check_state_mismatch(*(uint32_t *)(param_1 + 0x5c));
    if (iVar1 == 0) {
      if (7 < *(int *)(param_1 + 0x1584)) {
        *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xffffefff;
      }
    }
    else {
      *(uint8_t *)(param_1 + 0x1520) = 1;
      *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xffffefff;
    }
  }
  if (((uVar5 & 0x100000) != 0) && (0 < *(int *)(param_1 + 0x1584))) {
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xffe7ffff;
  }
  if ((uVar5 & 0x2000) != 0) {
    *(uint8_t *)(param_1 + 0x1522) = 0;
    iVar1 = FUN_1052482c((int)test_mode_config_singleton());
    if (((iVar1 != 0) && (iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),0xc9), iVar1 == 0)) &&
       (iVar1 = check_object_property_15(*(uint32_t *)(param_1 + 0x5c)), iVar1 == 0)) {
      uVar2 = test_mode_config_singleton();
      apply_setting_pair_to_target(uVar2,0,0);
    }
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xffffdfff;
  }
  iVar1 = check_status_bit1(*(uint32_t *)(param_1 + 0x5c));
  if ((iVar1 == 0) && (iVar1 = test_bit_in_object_field(*(uint32_t *)(param_1 + 0x5c)), iVar1 == 0)) {
    *(uint8_t *)(param_1 + 0x91) = 0;
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xfffebfff;
  }
  if ((uVar5 & 0x4000) != 0) {
    check_kernel_call_success_10459fea(0xa);
  }
  if ((uVar5 & 0x8000) != 0) {
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xffff7fff;
  }
  if ((uVar5 & 0x40000) != 0) {
    cVar4 = process_sensor_readout_data(param_1,*(uint32_t *)(param_1 + 0x1578),*(int *)(param_1 + 0x157c),
                         *(uint16_t *)(param_1 + 0x1580));
    *(char *)(param_1 + 0x1582) = cVar4;
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xfffbffff;
  }
  if ((uVar5 & 0x200000) != 0) {
    check_kernel_call_success_10459fea(0xa);
  }
  if (*(char *)(param_1 + 0x150e) != '\0') {
    *(uint8_t *)(param_1 + 0x150e) = 0;
    set_mode_state_flag(param_1,1,0);
    check_kernel_call_success_10459fea(0x4);
    uVar2 = classify_mode_from_flags(param_1);
    dispatch_mode_event_request((cls_105c2050 *)(param_1 + 0x60),0x130003,uVar2);
    *(uint *)(param_1 + 0x1508) = *(uint *)(param_1 + 0x1508) & 0xfffeffff;
  }
  if ((*(int *)(param_1 + 0x1530) == 0) && (iVar1 = check_and_init_object_state(param_1), iVar1 != 0)) {
    set_state_flag_and_notify(param_1,1);
  }
  else {
    check_kernel_call_success_10459fea(0xa);
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1538)), 0x80);
  }
  return;
}

/* @k10d empty_stub_104173f8 @ 0x104173f8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after process_mode_event_flags_10416f34 0x10416f34)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_104173f8(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d check_mode_state_and_dispatch @ 0x104173fa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Checks specific byte and int fields in a mode object and conditionally calls two helper
 *   functions.
 * summary:
 *   The function inspects several fields at offsets 0x92, 0x93, 0x1522, 0x151d, 0x151e,
 *   0x1500, and 0x1530 within the object pointed to by param_1. If the first set of bytes
 *   are zero, it calls set_mode_state_flag with arguments 1 and 0. If the int at 0x1500 is
 *   not 2 and the int at 0x1530 is not 0, it calls set_state_flag_and_notify with argument
 *   0. It is called from the shooting mode event loop.
 * @end */

uint32_t check_mode_state_and_dispatch(int param_1)

{
  uint32_t uVar1;
  uVar1 = (uint32_t)param_1;
  if ((((*(char *)(param_1 + 0x92) == '\0') && (*(char *)(param_1 + 0x93) == '\0')) &&
      (*(char *)(param_1 + 0x1522) == '\0')) &&
     ((*(char *)(param_1 + 0x151d) == '\0' && (*(char *)(param_1 + 0x151e) == '\0')))) {
    uVar1 = set_mode_state_flag(param_1,1,0);
  }
  if ((*(int *)(param_1 + 0x1500) != 2) && (*(int *)(param_1 + 0x1530) != 0)) {
    uVar1 = set_state_flag_and_notify(param_1,0);
  }
  return uVar1;
}

/* @k10d empty_stub_1041745c @ 0x1041745c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after check_mode_state_and_dispatch 0x104173fa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1041745c(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d process_mode_event_flags_1041745e @ 0x1041745e
 * name: verified (structural evidence: emulator: runs 8x during a MENU press; +0x1528 carries the requested screen id)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Applies one pass of the mode event-request bits (obj+0x152c): bit 0x200000 launches the
 *   parked screen request at +0x1528 (call_helper_with_0x50000), other bits drive
 *   mode/display state.
 * summary:
 *   VERIFIED: emulator: runs 8x during a MENU press; +0x1528 carries the requested screen
 *   id
 * @end */

void process_mode_event_flags_1041745e(int param_1)

{
  int iVar1;
  
  if ((*(uint *)(param_1 + 0x152c) & 0x400) != 0) {
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x20;
  }
  if (((((*(uint *)(param_1 + 0x152c) & 0x1000) != 0) && (*(char *)(param_1 + 0x92) == '\0')) &&
      (*(char *)(param_1 + 0x93) == '\0')) &&
     (((iVar1 = get_setting_delay_ms_104f1868(*(uint32_t *)(param_1 + 0x5c)), iVar1 != 0 ||
       ((*(uint *)(param_1 + 0x1508) & 0x2000000) != 0)) || (*(int *)(param_1 + 0x1518) == 1)))) {
    if (*(char *)(param_1 + 0x151e) == '\0') {
      *(uint8_t *)(param_1 + 0x151c) = 0;
      *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x40;
    }
    else {
      *(uint8_t *)(param_1 + 0x151c) = 1;
    }
  }
  if ((*(uint *)(param_1 + 0x152c) & 0x8000000) != 0) {
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x100;
  }
  if ((*(uint *)(param_1 + 0x152c) & 0x80000000/*SDRAM*/) != 0) {
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x200;
  }
  if ((*(uint *)(param_1 + 0x152c) & 0x10000000/*ROM*/) != 0) {
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x800;
  }
  if ((*(uint *)(param_1 + 0x152c) & 0x20000000) != 0) {
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x1000;
    *(uint32_t *)(param_1 + 0x1584) = 0;
  }
  if ((*(uint *)(param_1 + 0x152c) & 0x40000000) != 0) {
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x2000;
  }
  if ((*(uint *)(param_1 + 0x152c) & 0x200) != 0) {
    *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x200000;
  }
  if ((*(uint *)(param_1 + 0x152c) & 0x4000) != 0) {
    empty_stub_10418340((uint32_t)(param_1));
  }
  if ((*(uint *)(param_1 + 0x152c) & 0x2000) != 0) {
    increment_counter_and_reset_flag(param_1);
  }
  if ((*(char *)(param_1 + 0x1522) != '\0') && (*(char *)(param_1 + 0x151d) == '\0')) {
    *(uint8_t *)(param_1 + 0x1522) = 0;
  }
  if (((*(int *)(param_1 + 0x1500) != 2) && (*(char *)(param_1 + 0x92) == '\0')) &&
     (*(char *)(param_1 + 0x93) == '\0')) {
    if (((*(uint *)(param_1 + 0x152c) & 0x4000000) != 0) &&
       (iVar1 = check_mode_flag_condition(*(uint32_t *)(param_1 + 0x5c)), iVar1 == 0)) {
      *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x400;
    }
    if (((*(uint *)(param_1 + 0x152c) & 0x200000) != 0) && (*(char *)(param_1 + 0x1522) == '\0')) {
      *(uint32_t *)(param_1 + 0x1524) = *(uint32_t *)(param_1 + 0x1528);
      call_helper_with_0x50000(param_1,*(uint32_t *)(param_1 + 0x1528));
    }
  }
  if (((*(int *)(param_1 + 0x1500) != 2) && (*(char *)(param_1 + 0x92) == '\0')) &&
     (*(char *)(param_1 + 0x93) == '\0')) {
    if ((*(uint *)(param_1 + 0x152c) & 0x40000) != 0) {
      *(uint8_t *)(param_1 + 0x91) = 1;
      *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xffffbfff;
      iVar1 = arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x50));
      if (iVar1 != 0) {
        *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x10000;
      }
    }
    if ((*(uint *)(param_1 + 0x152c) & 0x400000) != 0) {
      *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x80000;
      *(uint32_t *)(param_1 + 0x1584) = 0;
    }
    if ((*(uint *)(param_1 + 0x152c) & 0x800000) != 0) {
      *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x100000;
      *(uint32_t *)(param_1 + 0x1584) = 0;
    }
    if ((*(uint *)(param_1 + 0x152c) & 0x20000) != 0) {
      *(uint8_t *)(param_1 + 0x91) = 0;
      *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xfffebfff;
      if (*(char *)(param_1 + 0x150c) != '\0') {
        *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) | 0x8000;
      }
    }
  }
  return;
}

/* @k10d check_and_init_object_state @ 0x1041775c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes an object and returns 1 if a series of state checks and a final validation
 *   pass succeed.
 * summary:
 *   The function first calls two initialization routines on the object passed in param_1.
 *   It then performs a sequence of checks: it calls toggle_state_flag_0x20000000 and
 *   check_flag_and_call_helper_10418b5a, verifying their non-zero return values, and checks
 *   that three specific bytes at offsets 0x150c, 0x150e, and 0x150f in the object are zero.
 *   If all these conditions are met, it calls check_and_log_exposure_params and returns 1
 *   if that call also succeeds, otherwise it returns 0.
 * @end */

uint32_t check_and_init_object_state(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  compute_image_size_divisor(param_1,0);
  send_exposure_timer_command(param_1);
  iVar1 = toggle_state_flag_0x20000000(param_1);
  uVar2 = 0;
  if ((((iVar1 != 0) && (iVar1 = check_flag_and_call_helper_10418b5a(param_1), iVar1 != 0)) &&
      (*(char *)(param_1 + 0x150c) == '\0')) &&
     (((*(char *)(param_1 + 0x150e) == '\0' && (*(char *)(param_1 + 0x150f) == '\0')) &&
      (iVar1 = check_and_log_exposure_params(param_1), iVar1 != 0)))) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d check_and_log_exposure_params @ 0x104177be
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Validates exposure-related fields in a struct and logs them if conditions are met.
 * summary:
 *   The function checks several integer fields at offsets 0x14d0 and 0x14d4 within the
 *   object pointed to by param_1. If the values are valid (non-zero and 0x14d4 > 0x14d0),
 *   it calls helper functions call_single_helper_104185ec and get_sysparam_store_byte. If
 *   those succeed, it writes two values (from 0x14d0 and 0x14d4) to a buffer at
 *   param_1+0x84+0x880 using copy_stream_bytes_into_struct, bracketed by calls to
 *   append_bytes_to_ring_buffer with string pointers. This pattern suggests logging or
 *   recording exposure parameters (likely EV or ISO values given the K10D context).
 * @end */

uint32_t check_and_log_exposure_params(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  if ((((*(char *)(param_1 + 0x14c8) == '\0') ||
       (FUN_1050b0ba((int)(param_1 + 0x14bc)), *(int *)(param_1 + 0x14d0) == 0)) ||
      (*(int *)(param_1 + 0x14d4) == 0)) ||
     (*(int *)(param_1 + 0x14d4) <= *(int *)(param_1 + 0x14d0))) {
    if (*(int *)(param_1 + 0x1564) == 1) {
      iVar1 = init_object_buffers_and_dispatch(param_1,0);
    }
    else {
      iVar1 = allocate_and_init_subobject_1041792e((uint32_t)param_1);
    }
    if (iVar1 != 0) {
      iVar1 = call_single_helper_104185ec();
      if (iVar1 != 0) {
        uVar2 = get_sysparam_store_instance();
        iVar1 = get_sysparam_store_byte((uint8_t *)(uVar2),(uint32_t)(0x18));
        if ((iVar1 != 0) &&
           (iVar1 = *(int *)(param_1 + 0x84) + 0x880,
           *(char *)(*(int *)(param_1 + 0x84) + 0x8c0) != '\0')) {
          append_bytes_to_ring_buffer(iVar1,0x1059c70c/*ROM*/,0);
          copy_stream_bytes_into_struct((int)(iVar1),(char *)(*(uint32_t *)(param_1 + 0x14d0)),(int)(1),(void *)(0));
          copy_stream_bytes_into_struct((int)(iVar1),(char *)(*(uint32_t *)(param_1 + 0x14d4)),(int)(1),(void *)(0));
          append_bytes_to_ring_buffer(iVar1,0x1059c72c/*ROM*/,0);
        }
      }
      *(uint32_t *)(param_1 + 0x14e0) = 0;
      return 1;
    }
  }
  check_kernel_call_success_10459fea(0xa);
  return 0;
}

/* @k10d check_and_dispatch_state_flags @ 0x104178bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t check_and_dispatch_state_flags(int param_1)

{
  uint8_t *puVar1;
  char cVar4;
  uint32_t uVar2;
  int iVar3;
  uint32_t uVar5;
  
  uVar5 = 1;
  puVar1 = (uint8_t *)get_sysparam_store_instance();
  cVar4 = read_sysparam_byte(puVar1);
  if (cVar4 != '\0') {
    uVar2 = (uint32_t)(uintptr_t)get_sysparam_store_instance();
    iVar3 = get_sysparam_store_byte((void *)uVar2,0x10);
    if (iVar3 != 0) {
      run_test_mode_sequence(param_1);
    }
  }
  if (*(int *)(param_1 + 0x1530) == 0) {
    uVar2 = (uint32_t)(uintptr_t)get_sysparam_store_instance();
    iVar3 = get_sysparam_store_byte((void *)uVar2,3);
    if (iVar3 != 0) {
      allocate_and_configure_buffer_1041941c(param_1);
    }
  }
  else {
    uVar5 = 0;
  }
  return uVar5;
}

/* @k10d allocate_and_init_subobject_1041792e @ 0x1041792e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Allocates two memory blocks from a mempool and initializes a sub-object via virtual
 *   calls.
 * summary:
 *   The function checks a flag at param_1+0x14f4 and ensures a pointer at param_1+0x84 is
 *   valid, calling alloc_first_ring_entry if necessary. If the sub-object at param_1+0x84
 *   is not already initialized (offset 0x34 is 0), it allocates two blocks from the system
 *   heap mempool using sizes stored in the sub-object. It then invokes three virtual
 *   methods on the sub-object to configure the allocated blocks and a value from
 *   param_1+0x98. Finally, it calls call_kernel_with_short_id and
 *   check_kernel_call_success_10459d88 on a structure at param_1+0x1550, likely for locking
 *   or state management.
 * @end */

uint32_t allocate_and_init_subobject_1041792e(int param_1)

{
  uint32_t uVar1;
  void *pvVar2;
  void *pvVar3;
  int iVar4;
  uint32_t uVar5;
  int iVar6;
  
  uVar5 = 0;
  if (*(char *)(param_1 + 0x14f4) != '\0') {
    *(uint32_t *)(param_1 + 0x84) = *(uint32_t *)(param_1 + 0x14f8);
  }
  if (*(int *)(param_1 + 0x84) == 0) {
    uVar1 = (uintptr_t)(alloc_first_ring_entry(*(uint32_t *)(param_1 + 0x54),param_1 + 0x40));
    *(uint32_t *)(param_1 + 0x84) = uVar1;
  }
  if (*(int *)(param_1 + 0x84) == 0) {
    return 0;
  }
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
  if (*(int *)(*(int *)(param_1 + 0x84) + 0x34) == 0) {
    pvVar2 = (void *)get_system_heap();
    pvVar2 = (void *)mempool_get_block(pvVar2,*(void **)(*(int *)(param_1 + 0x84) + 0x60),0);
    if (pvVar2 != 0) {
      pvVar3 = (void *)get_system_heap();
      iVar4 = mempool_get_block(pvVar3,*(void **)(*(int *)(param_1 + 0x84) + 0x74),0);
      if (iVar4 != 0) {
        iVar6 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
        (((vtbl_entry*)(iVar6))[2].fn)(*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar6))[2].adj,pvVar2)
        ;
        iVar6 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
        (((vtbl_entry*)(iVar6))[10].fn)(*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar6))[10].adj,iVar4);
        iVar4 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
        (((vtbl_entry*)(iVar4))[11].fn)
                  (*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar4))[11].adj,
                   *(uint32_t *)(param_1 + 0x98));
        uVar5 = 1;
        goto LAB_10417a4e;
      }
      pvVar3 = (void *)get_system_heap();
      mempool_release_block(pvVar3,pvVar2);
    }
    pvVar2 = (void *)get_system_heap();
    mempool_release_block(pvVar2,(void *)0x0);
  }
  else {
    uVar5 = 1;
  }
LAB_10417a4e:
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
  return uVar5;
}

/* @k10d allocate_mempool_blocks @ 0x10417a62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

int allocate_mempool_blocks(int param_1)

{
  int iVar1;
  int iVar2;
  void *pvVar3;
  void *pvVar4;
  int iVar5;
  uint8_t *puVar6;
  int iVar7;
  int iStack_118;
  int aiStack_108 [64];
  
  iVar5 = 0;
  iVar7 = 0;
  iVar2 = 0xf;
  iVar1 = 0;
  do {
    *(uint32_t *)((int)aiStack_108 + iVar1) = 0;
    *(uint32_t *)((int)aiStack_108 + iVar1 + 4) = 0;
    *(uint32_t *)((int)aiStack_108 + iVar1 + 8) = 0;
    *(uint32_t *)((int)aiStack_108 + iVar1 + 0xc) = 0;
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 0x10;
  } while (-1 < iVar2);
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
  puVar6 = ((uint8_t *)aiStack_108 + 0x100);
  for (iVar1 = 0; iVar1 < 0x100; iVar1 = iVar1 + 4) {
    pvVar3 = (void *)get_system_heap();
    iVar2 = mempool_get_block(pvVar3,(void *)0x1312d00,0);
    *(int *)(puVar6 + -0x100) = iVar2;
    if (iVar2 == 0) break;
    iVar5 = iVar5 + 1;
    puVar6 = puVar6 + 4;
    iVar7 = iVar7 + 20000000;
  }
  iVar1 = iVar5 * 4;
  puVar6 = ((uint8_t *)aiStack_108 + 0x100) + iVar1;
  for (; iVar1 < 0x100; iVar1 = iVar1 + 4) {
    pvVar3 = (void *)get_system_heap();
    iVar2 = mempool_get_block(pvVar3,(void *)0x989680,0);
    *(int *)(puVar6 + -0x100) = iVar2;
    if (iVar2 == 0) break;
    iVar5 = iVar5 + 1;
    puVar6 = puVar6 + 4;
    iVar7 = iVar7 + 10000000;
  }
  iVar5 = iVar5 * 4;
  puVar6 = ((uint8_t *)aiStack_108 + 0x100) + iVar5;
  for (; iVar5 < 0x100; iVar5 = iVar5 + 4) {
    pvVar3 = (void *)get_system_heap();
    iVar1 = mempool_get_block(pvVar3,(void *)0x4c4b40,0);
    *(int *)(puVar6 + -0x100) = iVar1;
    if (iVar1 == 0) break;
    puVar6 = puVar6 + 4;
    iVar7 = iVar7 + 5000000;
  }
  iStack_118 = 0xf;
  iVar1 = 0;
  do {
    pvVar3 = *(void **)((int)aiStack_108 + iVar1);
    if (pvVar3 != 0) {
      pvVar4 = (void *)get_system_heap();
      mempool_release_block(pvVar4,pvVar3);
      *(uint32_t *)((int)aiStack_108 + iVar1) = 0;
    }
    pvVar3 = *(void **)((int)aiStack_108 + iVar1 + 4);
    if (pvVar3 != 0) {
      pvVar4 = (void *)get_system_heap();
      mempool_release_block(pvVar4,pvVar3);
      *(uint32_t *)((int)aiStack_108 + iVar1 + 4) = 0;
    }
    pvVar3 = *(void **)((int)aiStack_108 + iVar1 + 8);
    if (pvVar3 != 0) {
      pvVar4 = (void *)get_system_heap();
      mempool_release_block(pvVar4,pvVar3);
      *(uint32_t *)((int)aiStack_108 + iVar1 + 8) = 0;
    }
    pvVar3 = *(void **)((int)aiStack_108 + iVar1 + 0xc);
    if (pvVar3 != 0) {
      pvVar4 = (void *)get_system_heap();
      mempool_release_block(pvVar4,pvVar3);
      *(uint32_t *)((int)aiStack_108 + iVar1 + 0xc) = 0;
    }
    iStack_118 = iStack_118 + -1;
    iVar1 = iVar1 + 0x10;
  } while (-1 < iStack_118);
  *(int *)(param_1 + 0x14ec) = iVar7;
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
  return iVar7;
}

/* @k10d check_and_init_mode_state @ 0x10417c36
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Validates object state flags and initializes a 24-byte structure if conditions are met.
 * summary:
 *   Checks specific byte and integer fields at offsets 0x92, 0x93, 0x1500, 0x14f4, 0x88,
 *   and 0x8c of the input object. If the initial conditions are met and
 *   check_flag_and_call_helper_10418b5a returns non-zero, it calls
 *   reset_state_and_copy_buffer if offset 0x14f4 is non-zero and offsets 0x88/0x8c are
 *   zero. It then calls set_setting_and_notify_object with the pointer at offset 0x5c and
 *   0, allocates/copies 0x18 bytes using get_or_init_singleton_object_1051d40e and
 *   read_bounded_array_element_1051d696, and returns 1. Returns 0 otherwise.
 * @end */

uint32_t check_and_init_mode_state(int param_1)

{
  int iVar1;
  void *pvVar2;
  void *pvVar3;
  uint uVar4;
  
  if ((((*(char *)(param_1 + 0x92) == '\0') && (*(char *)(param_1 + 0x93) == '\0')) &&
      (*(int *)(param_1 + 0x1500) == 0)) && (iVar1 = check_flag_and_call_helper_10418b5a(param_1), iVar1 != 0)) {
    if (((*(char *)(param_1 + 0x14f4) != '\0') && (*(int *)(param_1 + 0x88) == 0)) &&
       (*(int *)(param_1 + 0x8c) == 0)) {
      reset_state_and_copy_buffer(param_1);
    }
    if ((*(int *)(param_1 + 0x88) == 0) && (*(int *)(param_1 + 0x8c) == 0)) {
      set_setting_and_notify_object(*(uint32_t *)(param_1 + 0x5c),0);
      pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
      pvVar3 = (void *)get_or_init_singleton_object_1051d40e();
      uVar4 = read_bounded_array_element_1051d696(pvVar3,0x18);
      update_camera_state_flags(pvVar2,0x18,uVar4 & 0xfffffff7);
      return 1;
    }
  }
  return 0;
}

/* @k10d check_and_set_flag_if_zero_10417ce6 @ 0x10417ce6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Reads a value from an object field, and if a helper returns zero, sets a flag on the
 *   object.
 * summary:
 *   The function dereferences the pointer at offset 0x50 of the object in param_1 and
 *   passes it to check_mode_flag_or_byte. If the result is zero, it calls
 *   compute_image_size_divisor with the object and the value 1. The specific roles of the
 *   callees and the object field are unknown.
 * @end */

void check_and_set_flag_if_zero_10417ce6(int param_1)

{
  int iVar1;
  
  iVar1 = arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x50));
  if (iVar1 == 0) {
    compute_image_size_divisor(param_1,1);
  }
  return;
}

/* @k10d compute_image_size_divisor @ 0x10417d08
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Reads camera settings to determine image dimensions and computes a divisor and base
 *   offset for image processing.
 * summary:
 *   The function refreshes the settings working copy and retrieves configuration values
 *   using setting_get, selecting between two sets of setting IDs based on a mode flag. It
 *   calculates a base offset (uVar5) and a divisor (stored at param_1+0x14e8) by dividing a
 *   size value (param_1+0x14ec) by the computed offset. It also instantiates a class object
 *   (cls_1059e05c) and calls a virtual method on it.
 * @end */

void compute_image_size_divisor(int param_1,uint8_t param_2)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  uint uVar4;
  uint uVar5;
  uint32_t uVar6;
  int iVar7;
  int iVar8;
  uint32_t extraout_r4;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  uint8_t *puVar13;
  uint32_t *puVar13_w;
  uint32_t auStack_44[4];
  cls_1059e05c cStack_10;
  uint8_t uStack_9;
  
  puVar13 = (uint8_t *)auStack_44;
  
  puVar13_w = (uint32_t *)auStack_44;
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0x7c)));
  uVar5 = check_object_property_43(*(int *)(param_1 + 0x5c));
  if (uVar5 == 0) {
    iVar9 = 0x51;
  }
  else {
    iVar9 = 0x161;
  }
  iVar9 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),iVar9);
  if (uVar5 == 0) {
    iVar10 = 0x52;
  }
  else {
    iVar10 = 0x162;
  }
  iVar10 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),iVar10);
  if (uVar5 == 0) {
    iVar11 = 0x53;
  }
  else {
    iVar11 = 0x163;
  }
  iVar11 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),iVar11);
  uVar6 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),0xc2);
  if (uVar5 == 0) {
    iVar12 = 0x5b;
  }
  else {
    iVar12 = 0x16b;
  }
  iVar7 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),iVar12);
  iVar8 = call_two_helpers_in_sequence_104f1b02(*(uint32_t *)(param_1 + 0x5c));
  iVar12 = 0;
  if (iVar8 != 10) {
    iVar12 = iVar7;
  }
  iVar7 = FUN_1052482c((int)test_mode_config_singleton());
  if (iVar7 != 0) {
    iVar9 = 2;
  }
  iVar7 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),0x54);
  puVar13[3] = (char)iVar10;
  puVar13[7] = (char)uVar6;
  puVar13[0xb] = (char)iVar12;
  iVar7 = compute_conditional_offset(&uStack_9,iVar9,iVar7,iVar11,puVar13[3],puVar13[7],puVar13[0xb]);
  uVar6 = 0;
  *(int *)(param_1 + 0x14f0) = iVar7;
  uVar5 = 0;
  iVar8 = *(int *)(param_1 + 0x88);
  iVar7 = *(int *)(param_1 + 0x8c);
  if (iVar8 == 0) {
    if (iVar7 != 0) {
      uVar6 = *(uint32_t *)(iVar7 + 0x698);
      if (*(char *)(iVar7 + 0x2c) == '\0') {
        uVar5 = 1;
      }
      else {
        uVar5 = (uint)*(ushort *)(iVar7 + 0x67a);
      }
    }
  }
  else {
    uVar6 = *(uint32_t *)(iVar8 + 0x698);
    if (*(char *)(iVar8 + 0x2c) == '\0') {
      uVar5 = 1;
    }
    else {
      uVar5 = (uint)*(ushort *)(iVar8 + 0x67a);
    }
  }
  if ((*(uint *)(param_1 + 0x1508) & 0x2000000) == 0) {
    iVar7 = *(int *)(param_1 + 0x50);
    iVar8 = *(int *)(param_1 + 0x14f0);
    if (iVar12 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = 3;
    }
    puVar13[3] = param_2;
    puVar13_w[1] = uVar6;
    puVar13_w[2] = uVar5;
    puVar13_w[3] = uVar3;
    extraout_r4 = arw_prepare_and_dispatch_event_10515402(iVar7,(int *)(param_1 + 0x40),0,iVar8,puVar13[3],((int *)puVar13_w)[1],
                 ((int *)puVar13_w)[2],puVar13_w[3]);
    *(uint32_t *)(param_1 + 0x14e4) = extraout_r4;
  }
  else {
    *(uint32_t *)(param_1 + 0x14e4) = 0;
  }
  if (*(int *)(param_1 + 0x1564) == 1) {
    *(uint32_t *)(param_1 + 0x14e4) = 9999;
  }
  iVar12 = *(int *)(*(int *)(param_1 + 0x54) + 0x60);
  uVar5 = *(uint *)(*(int *)(param_1 + 0x54) + 0x74);
  cls_1059e05c_new(&cStack_10);
  if (iVar9 == 0) {
    iVar11 = lookup_table_value_minus_offset(&cStack_10,iVar11,iVar10);
    uVar5 = iVar11 + 0x1a500;
  }
  else if (iVar9 == 1) {
    uVar5 = 0x18a500;
  }
  else if (iVar9 == 2) {
    iVar11 = lookup_table_value_minus_offset(&cStack_10,iVar11,iVar10);
    uVar5 = iVar11 + 0x18a500;
  }
  allocate_mempool_blocks(param_1);
  uVar1 = *(uint *)(param_1 + 0x14ec);
  iVar11 = *(int *)(param_1 + 0x84);
  if ((iVar11 != 0) && (*(int *)(iVar11 + 0x34) != 0)) {
    uVar1 = *(int *)(iVar11 + 0x74) + *(int *)(iVar11 + 0x60) + uVar1;
  }
  uVar2 = iVar12 + uVar5;
  uVar4 = uVar2;
  if ((iVar9 == 2) && (iVar10 != 0)) {
    if (iVar10 == 1) {
      uVar4 = uVar2 + 0xb79840;
    }
    else {
      uVar4 = uVar2 + 0x43b040;
    }
  }
  if (uVar4 == 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = uVar1 / uVar4;
  }
  *(uint *)(param_1 + 0x14e8) = uVar4;
  if ((iVar9 == 0) && (uVar2 * 2 < uVar1)) {
    *(uint *)(param_1 + 0x14e8) = (uVar1 + iVar12 * -2) / uVar5;
  }
  virtual_destructor_free_104266ce((uint32_t *)&cStack_10, 2);
  return;
}

/* @k10d send_exposure_timer_command @ 0x10418028
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Computes a 32-bit exposure/timer value from object fields and sends it via a
 *   communication helper.
 * summary:
 *   Reads two integers at offsets 0x14e4 and 0x14e8, taking the minimum. If a flag at
 *   0x1564 is set, it overrides the value to 9999. It constructs a 32-bit word by shifting
 *   the value left 16 bits and ORing it with the lower 16 bits of the first field,
 *   conditionally setting bit 31 based on a flag at 0x1508. It calls
 *   get_or_init_singleton_object_1051d40e to get a pointer and update_camera_state_flags to
 *   send the constructed word with ID 0x19. If a byte at 0x1520 is non-zero, it calls a
 *   sequence of helpers (test_mode_config_singleton, a function pointer at 0x1052482c,
 *   apply_setting_pair_to_target) and clears the byte.
 * @end */

void send_exposure_timer_command(int param_1)

{
  void *pvVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint uVar4;
  int iVar5;
  
  if (*(int *)(param_1 + 0x14e4) < *(int *)(param_1 + 0x14e8)) {
    iVar5 = *(int *)(param_1 + 0x14e4);
  }
  else {
    iVar5 = *(int *)(param_1 + 0x14e8);
  }
  if (*(int *)(param_1 + 0x1564) == 1) {
    iVar5 = 9999;
  }
  if ((*(uint *)(param_1 + 0x1508) & 0x2000000) == 0) {
    pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
    uVar4 = iVar5 << 0x10 | *(uint *)(param_1 + 0x14e4);
  }
  else {
    pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
    uVar4 = iVar5 << 0x10 | 0x80000000U | *(uint *)(param_1 + 0x14e4);
  }
  update_camera_state_flags(pvVar1,0x19,uVar4);
  if (*(char *)(param_1 + 0x1520) != '\0') {
    uVar2 = test_mode_config_singleton();
    uVar3 = FUN_1052482c((int)test_mode_config_singleton());
    apply_setting_pair_to_target(uVar2,uVar3,0);
    *(uint8_t *)(param_1 + 0x1520) = 0;
  }
  return;
}

/* @k10d set_status_flags_by_condition @ 0x104180e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void set_status_flags_by_condition(int param_1)

{
  int iVar1;
  
  iVar1 = check_state_flag_at_offset((uint32_t)param_1);
  if (iVar1 != 0) {
    if ((*(uint *)(param_1 + 0x1508) & 0x10000) == 0) {
      *(uint8_t *)(param_1 + 0x150e) = 1;
      if ((*(uint *)(param_1 + 0x1508) & 0x2000000) == 0) {
        iVar1 = 0x150c;
      }
      else {
        iVar1 = 0x150d;
      }
    }
    else {
      iVar1 = 0x150e;
    }
    *(uint8_t *)(iVar1 + param_1) = 1;
  }
  return;
}

/* @k10d allocate_pool_block_for_object_1041812a @ 0x1041812a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t allocate_pool_block_for_object_1041812a(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 1;
  if (*(int *)(param_2 + 0x38) == 0) {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    pvVar1 = (void *)get_system_heap();
    iVar2 = mempool_get_block(pvVar1,*(void **)(param_2 + 0x60),0);
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    if (iVar2 == 0) {
      uVar3 = 0;
    }
    else {
      (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[3].fn)
                (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[3].adj + param_2,iVar2);
      *(int *)(*(int *)(param_2 + 0x7e4) + 4) = iVar2;
    }
  }
  return uVar3;
}

/* @k10d allocate_pool_block_for_object_1041819e @ 0x1041819e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t allocate_pool_block_for_object_1041819e(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 1;
  if (*(int *)(param_2 + 0x5c) == 0) {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    pvVar1 = (void *)get_system_heap();
    iVar2 = mempool_get_block(pvVar1,*(void **)(param_2 + 0x78),0);
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    if (iVar2 == 0) {
      uVar3 = 0;
    }
    else {
      (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[12].fn)
                (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[12].adj + param_2,iVar2);
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d allocate_and_init_buffer_1041820a @ 0x1041820a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t allocate_and_init_buffer_1041820a(int param_1,int param_2)

{
  void *pvVar1;
  int iVar2;
  uint32_t uVar3;
  
  uVar3 = 1;
  if (*(int *)(param_2 + 0x48) == 0) {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    pvVar1 = (void *)get_system_heap();
    iVar2 = mempool_get_block(pvVar1,*(void **)(param_2 + 100),0);
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    if (iVar2 == 0) {
      uVar3 = 0;
    }
    else {
      (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[7].fn)
                (((vtbl_entry*)(*(int *)(param_2 + 0x8d4)))[7].adj + param_2,iVar2);
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d init_mode_state_and_check @ 0x10418276
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

bool init_mode_state_and_check(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = arw_build_feature_flag_mask(*(uint32_t *)(param_1 + 0x50),0);
  *(uint32_t *)(param_1 + 0x1508) = uVar1;
  iVar2 = check_state_flag_at_offset(param_1);
  return iVar2 == 0;
}

/* @k10d clear_flag_and_dispatch_event @ 0x104182a4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Clears a specific bit in a status word and conditionally triggers an event handler
 *   based on two status checks.
 * summary:
 *   The function first calls set_object_flag_and_reset with an offset and zero. It then
 *   acquires two pointers via get_or_init_singleton_object_1051d40e, reads a value from the
 *   second pointer using read_bounded_array_element_1051d696, and writes a modified version
 *   (with bit 3 cleared) to the first pointer using update_camera_state_flags. It clears
 *   bit 16 (0x10000) of the 32-bit value at param_1 + 0x1530. It then checks two conditions
 *   via test_bit_in_object_field and check_status_bit1 on the value at param_1 + 0x5c. If
 *   either is non-zero, it calls set_mode_state_flag and dispatch_mode_event_request with a
 *   specific event code (0x130006).
 * @end */

void clear_flag_and_dispatch_event(int param_1)

{
  void *pvVar1;
  void *pvVar2;
  uint uVar3;
  int iVar4;
  
  set_object_flag_and_reset((int *)(param_1 + 0x14bc),(int)(0));
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
  uVar3 = read_bounded_array_element_1051d696(pvVar2,0x18);
  update_camera_state_flags(pvVar1,0x18,uVar3 & 0xffffffef);
  *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xfffeffff;
  iVar4 = test_bit_in_object_field(*(uint32_t *)(param_1 + 0x5c));
  if ((iVar4 != 0) || (iVar4 = check_status_bit1(*(uint32_t *)(param_1 + 0x5c)), iVar4 != 0)) {
    set_mode_state_flag(param_1,1,0);
    dispatch_mode_event_request((cls_105c2050 *)(param_1 + 0x60),0x130006,*(uint32_t *)(param_1 + 0x1518));
  }
  return;
}

/* @k10d empty_stub_10418340 @ 0x10418340
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 097_display_spi_state (address-natural: after clear_flag_and_dispatch_event 0x104182a4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10418340(uint32_t param_x0)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}

/* @k10d check_and_trigger_event @ 0x10418342
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Checks two status functions and a state field, then calls two handlers if conditions
 *   are met.
 * summary:
 *   The function reads a pointer from offset 0x5c of the input object and passes it to
 *   test_bit_in_object_field and check_status_bit1. If both return 0 and the integer at
 *   offset 0x1518 is either 0 or 1, it calls set_mode_state_flag with arguments (param_1,
 *   1, 0) and dispatch_mode_event_request with a pointer to offset 0x60 and the constant
 *   0x130004. The specific roles of the callees and the object structure are unknown.
 * @end */

void check_and_trigger_event(int param_1)

{
  int iVar1;
  
  iVar1 = test_bit_in_object_field(*(uint32_t *)(param_1 + 0x5c));
  if (((iVar1 == 0) && (iVar1 = check_status_bit1(*(uint32_t *)(param_1 + 0x5c)), iVar1 == 0)) &&
     ((*(int *)(param_1 + 0x1518) == 0 || (*(int *)(param_1 + 0x1518) == 1)))) {
    set_mode_state_flag(param_1,1,0);
    dispatch_mode_event_request((cls_105c2050 *)(param_1 + 0x60),0x130004,(uint)(*(int *)(param_1 + 0x1518) != 0));
  }
  return;
}

/* @k10d toggle_state_flag_0x20000000 @ 0x104183aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Sets or clears bit 29 of a state word and associated flags based on a condition at
 *   offset 0x14e4.
 * summary:
 *   The function checks an integer at param_1+0x14e4. If zero, it sets bit 29 (0x20000000)
 *   in the word at param_1+0x1508 and sets bytes at 0x150c and 0x150e to 1 if other
 *   conditions are met, returning 0. If non-zero, it clears bit 29, resets the byte at
 *   0x150c, calls classify_mode_from_flags, and calls dispatch_mode_event_request with a
 *   pointer to param_1+0x60 and constant 0x130003. Returns 1 if no state change occurred.
 * @end */

uint32_t toggle_state_flag_0x20000000(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 1;
  if (*(int *)(param_1 + 0x14e4) == 0) {
    if ((((*(int *)(param_1 + 0x1564) != 1) && ((*(uint *)(param_1 + 0x1508) & 0x2000000) == 0)) &&
        (*(char *)(param_1 + 0x14f4) == '\0')) &&
       (*(uint *)(param_1 + 0x1508) = *(uint *)(param_1 + 0x1508) | 0x20000000,
       *(char *)(param_1 + 0x150c) == '\0')) {
      *(uint8_t *)(param_1 + 0x150c) = 1;
      *(uint8_t *)(param_1 + 0x150e) = 1;
      uVar1 = 0;
    }
  }
  else if (*(char *)(param_1 + 0x150c) != '\0') {
    *(uint *)(param_1 + 0x1508) = *(uint *)(param_1 + 0x1508) & 0xdfffffff;
    *(uint8_t *)(param_1 + 0x150c) = 0;
    classify_mode_from_flags((uint32_t)param_1);
    dispatch_mode_event_request((cls_105c2050 *)(param_1 + 0x60),0x130003,uVar1);
  }
  return uVar1;
}

/* @k10d set_flag_and_toggle_state @ 0x10418444
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void set_flag_and_toggle_state(int param_1,int param_2)

{
  *(char *)(param_1 + 0x90) = (char)param_2;
  if (param_2 == 0) {
    call_single_helper_104185ec();
  }
  else {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1538)), 0x20000);
  }
  return;
}

/* @k10d set_mode_state_flag @ 0x1041846c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Sets a state byte at offset 0x151f in the mode object based on input parameters and a
 *   global status flag.
 * summary:
 *   The function reads a status byte from a global object (via
 *   get_or_create_sram_object_1039fa94) and branches on param_2. If param_2 is 0, it may
 *   call eventflag_clr_flg and dispatch_mode_event_request with specific arguments and set
 *   the byte at param_1+0x151f to 0. If param_2 is non-zero, it calls similar helpers and
 *   sets the byte to 1. The logic depends on the value of the global status byte and
 *   param_3.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t set_mode_state_flag(int param_1,int param_2,int param_3)

{
  char cVar1;
  uint32_t iVar2;
  uint32_t uVar3;
  
  iVar2 = (uint32_t)(uintptr_t)ui_mode_subsys_mgr_get_instance();
  cVar1 = *(char *)(*(int *)(iVar2 + 4) + 0x35);
  if (param_2 == 0) {
    if (((cVar1 == '\x01') || (param_3 != 0)) && (iVar2 = call_single_helper_104185ec(), iVar2 == 0)) {
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), 8);
      dispatch_mode_event_request((cls_105c2050 *)(param_1 + 0x60),0x130002,0);
      uVar3 = rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), 8, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
      *(uint8_t *)(param_1 + 0x151f) = 0;
      return uVar3;
    }
    return iVar2;
  }
  if ((cVar1 == '\0') || (param_3 != 0)) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), 4);
    dispatch_mode_event_request((cls_105c2050 *)(param_1 + 0x60),0x130001,0);
    uVar3 = rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), 4, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
    *(uint8_t *)(param_1 + 0x151f) = 1;
    return uVar3;
  }
  return iVar2;
}

/* @k10d check_state_flag_at_offset @ 0x1041852c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Returns 1 if a specific state condition is met based on two integer fields in the
 *   object.
 * summary:
 *   The function reads two integer values from offsets 0x1564 and 0x1508 of the object
 *   pointed to by param_1. It returns 0 if the value at 0x1564 is 1, otherwise it returns 1
 *   unless the value at 0x1508 is 0, in which case it returns 0. No callees are invoked,
 *   and the specific meaning of these state fields is not determinable from the pseudocode
 *   alone.
 * @end */

uint32_t check_state_flag_at_offset(int param_1)

{
  uint32_t uVar1;
  
  if (*(int *)(param_1 + 0x1564) == 1) {
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
    if (*(int *)(param_1 + 0x1508) == 0) {
      uVar1 = 0;
    }
  }
  return uVar1;
}

/* @k10d classify_mode_from_flags @ 0x1041854a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Returns an index 0-9 by testing a priority-ordered set of bits in a 32-bit flag word at
 *   offset 0x1508.
 * summary:
 *   The function reads a single uint32 at param_1+0x1508 and performs a nested chain of bit
 *   tests to map the flag pattern to one of ten integer codes (0-9). No memory writes, no
 *   MMIO, and no callees are invoked. The specific meaning of the flag bits and the
 *   returned codes cannot be determined from the pseudocode alone.
 * @end */

uint32_t classify_mode_from_flags(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*(uint *)(param_1 + 0x1508) & 0x2000000) == 0) {
    if ((*(uint *)(param_1 + 0x1508) & 0x10000000/*ROM*/) == 0) {
      if ((*(uint *)(param_1 + 0x1508) & 0x80000000/*SDRAM*/) == 0) {
        if ((*(uint *)(param_1 + 0x1508) & 0x4000000) == 0) {
          if ((*(uint *)(param_1 + 0x1508) & 0x8000000) == 0) {
            if ((*(uint *)(param_1 + 0x1508) & 0x40000000) == 0) {
              if ((*(uint *)(param_1 + 0x1508) & 0x20000000) == 0) {
                if ((*(uint *)(param_1 + 0x1508) & 0x10000) != 0) {
                  uVar1 = 9;
                }
              }
              else {
                uVar1 = 1;
              }
            }
            else {
              uVar1 = 2;
            }
          }
          else {
            uVar1 = 4;
          }
        }
        else {
          uVar1 = 8;
        }
      }
      else {
        uVar1 = 6;
      }
    }
    else {
      uVar1 = 5;
    }
  }
  else {
    uVar1 = 3;
  }
  return uVar1;
}

/* @k10d call_single_helper_104185ec @ 0x104185ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls debug_mode_wrapper and returns its result unchanged.
 * summary:
 *   A one-line wrapper that invokes debug_mode_wrapper with no arguments and returns the
 *   value in r4. No local state is modified and no other side effects are visible in this
 *   function. The role of debug_mode_wrapper is unknown, so the wrapper's semantic role
 *   cannot be determined beyond forwarding the call.
 * @end */

uint32_t call_single_helper_104185ec(void)

{
  uint32_t uVar1;
  
  uVar1 = debug_mode_wrapper();
  return uVar1;
}

/* @k10d check_mode_transition_preconditions @ 0x104185fe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Validates a series of state flags and virtual object properties before invoking a
 *   transition handler.
 * summary:
 *   The function checks a byte flag at offset 0x1522 of the context object to determine
 *   which validation path to take. It calls test_mode_config_singleton and a function
 *   pointer at 0x1052482c, then checks setting 0xc9 via setting_get. It further validates
 *   state using check_object_property_15 and, if a pointer at offset 0x84 is set, performs
 *   two virtual calls on an object at offset 0x148 to verify a relationship between two
 *   integer properties (slots 2 and 3). If all checks pass, it calls
 *   apply_setting_pair_to_target with the result of test_mode_config_singleton and the
 *   second parameter.
 * @end */

void check_mode_transition_preconditions(int param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int *piVar4;
  
  if (*(char *)(param_1 + 0x1522) == '\0') {
    iVar1 = FUN_1052482c((int)test_mode_config_singleton());
    if (iVar1 == 0) {
      return;
    }
    iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),0xc9);
    if (iVar1 != 0) {
      return;
    }
    iVar1 = check_object_property_15(*(uint32_t *)(param_1 + 0x5c));
    if (iVar1 == 0) {
      if (*(int *)(param_1 + 0x1514) != 0) {
        return;
      }
    }
    else {
      if (*(int *)(param_1 + 0x84) == 0) {
        return;
      }
      piVar4 = (int *)(*(int *)(param_1 + 0x84) + 0x148);
      iVar1 = (((vtbl_entry*)(*piVar4))[2].fn)((int)((vtbl_entry*)(*piVar4))[2].adj + (int)piVar4,0x12);
      iVar2 = (((vtbl_entry*)(*piVar4))[2].fn)((int)piVar4 + (int)((vtbl_entry*)(*piVar4))[2].adj,0x13);
      if (iVar1 != iVar2 + 1) {
        return;
      }
    }
  }
  else {
    iVar1 = FUN_1052482c((int)test_mode_config_singleton());
    if (iVar1 == 0) {
      return;
    }
    iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),0xc9);
    if (iVar1 != 0) {
      return;
    }
    iVar1 = check_object_property_15(*(uint32_t *)(param_1 + 0x5c));
    if (iVar1 == 0) {
      return;
    }
    if (*(int *)(param_1 + 0x84) == 0) {
      return;
    }
    piVar4 = (int *)(*(int *)(param_1 + 0x84) + 0x148);
    iVar1 = (((vtbl_entry*)(*piVar4))[2].fn)((int)((vtbl_entry*)(*piVar4))[2].adj + (int)piVar4,0x12);
    iVar2 = (((vtbl_entry*)(*piVar4))[2].fn)((int)piVar4 + (int)((vtbl_entry*)(*piVar4))[2].adj,0x13);
    if (iVar1 != iVar2 + 1) {
      return;
    }
  }
  uVar3 = test_mode_config_singleton();
  apply_setting_pair_to_target(uVar3,0,param_2);
  return;
}

/* @k10d increment_counter_and_reset_flag @ 0x10418720
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void increment_counter_and_reset_flag(int param_1)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x14c8) != '\0') {
    FUN_1050b0de((int)(param_1 + 0x14bc));
    *(uint32_t *)(param_1 + 0x14dc) = 0;
    iVar1 = *(int *)(param_1 + 0x14e0) + 1;
    *(int *)(param_1 + 0x14e0) = iVar1;
    if (1 < iVar1) {
      set_object_flag_and_reset((int *)(param_1 + 0x14bc),0);
    }
  }
  return;
}

/* @k10d release_mode_event_resources @ 0x10418764
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x10418776) overlaps instruction at (ram,0x10418774)
    */

void release_mode_event_resources(int param_1,uint32_t *param_2)

{
  void *pvVar1;
  
  if (param_2 != (uint32_t *)0x0) {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    if (param_2[0xd] != 0) {
      pvVar1 = (void *)get_system_heap();
      mempool_release_block(pvVar1,(void *)param_2[0xd]);
      (((vtbl_entry*)(param_2[0x235]))[2].fn)((int)((vtbl_entry*)(param_2[0x235]))[2].adj + (int)param_2,0);
    }
    if (param_2[0x15] != 0) {
      pvVar1 = (void *)get_system_heap();
      mempool_release_block(pvVar1,(void *)param_2[0x15]);
      (((vtbl_entry*)(param_2[0x235]))[10].fn)((int)((vtbl_entry*)(param_2[0x235]))[10].adj + (int)param_2,0);
    }
    if (param_2[0xe] != 0) {
      pvVar1 = (void *)get_system_heap();
      mempool_release_block(pvVar1,(void *)param_2[0xe]);
      (((vtbl_entry*)(param_2[0x235]))[3].fn)((int)((vtbl_entry*)(param_2[0x235]))[3].adj + (int)param_2,0);
    }
    if (param_2[0x17] != 0) {
      pvVar1 = (void *)get_system_heap();
      mempool_release_block(pvVar1,(void *)param_2[0x17]);
      (((vtbl_entry*)(param_2[0x235]))[12].fn)((int)((vtbl_entry*)(param_2[0x235]))[12].adj + (int)param_2,0);
    }
    if (param_2[0x12] != 0) {
      pvVar1 = (void *)get_system_heap();
      mempool_release_block(pvVar1,(void *)param_2[0x12]);
      (((vtbl_entry*)(param_2[0x235]))[7].fn)((int)((vtbl_entry*)(param_2[0x235]))[7].adj + (int)param_2,0);
    }
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    remove_node_from_list(*(int *)(param_1 + 0x54),param_2);
  }
  return;
}

/* @k10d initialize_settings_context @ 0x104188aa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes a settings object by refreshing the working copy and caching specific
 *   setting values.
 * summary:
 *   The function calls get_or_init_singleton_object_1051d40e twice and passes the results
 *   to read_bounded_array_element_1051d696 and update_camera_state_flags, likely for memory
 *   or context setup. It then calls settings_refresh_working_copy on the object at param_1
 *   + 0x7c to update the local settings cache. Finally, it reads setting ID 0x60 via
 *   setting_get and stores it in the object at offset 0x14fd, along with other
 *   initialization flags.
 * @end */

void initialize_settings_context(int param_1)

{
  void *pvVar1;
  void *pvVar2;
  uint uVar3;
  uint32_t uVar4;
  
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
  uVar3 = read_bounded_array_element_1051d696(pvVar2,0x18);
  update_camera_state_flags(pvVar1,0x18,uVar3 | 8);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), (uint)(0x10));
  *(uint32_t *)(param_1 + 0x14f8) = *(uint32_t *)(param_1 + 0x84);
  *(uint8_t *)(param_1 + 0x14fc) = 0;
  *(uint8_t *)(param_1 + 0x14f4) = 1;
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0x7c)));
  uVar4 = setting_get((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),0x60);
  *(char *)(param_1 + 0x14fd) = (char)uVar4;
  return;
}

/* @k10d init_event_queue_and_send_msg @ 0x1041892a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Resets a small state block in the object and sends a 0x18-byte message via two helper
 *   calls.
 * summary:
 *   Clears bytes at param_1+0x14f4 and +0x14f8, sets a flag at +0x14f8+4 to 1, and calls
 *   set_setting_and_notify_object with the value at param_1+0x5c and 0. It then calls
 *   get_or_init_singleton_object_1051d40e twice to obtain two pointers, calls
 *   read_bounded_array_element_1051d696 on the second with 0x18, and finally calls
 *   update_camera_state_flags with the first pointer, 0x18, and the masked result. The
 *   pattern resembles initializing a message queue or event slot and posting a fixed-size
 *   message.
 * @end */

void init_event_queue_and_send_msg(int param_1)

{
  void *pvVar1;
  void *pvVar2;
  uint uVar3;
  
  *(uint8_t *)(param_1 + 0x14f4) = 0;
  *(uint32_t *)(param_1 + 0x14f8) = 0;
  *(uint8_t *)(param_1 + 0x14fc) = 1;
  set_setting_and_notify_object(*(uint32_t *)(param_1 + 0x5c),0);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
  uVar3 = read_bounded_array_element_1051d696(pvVar2,0x18);
  update_camera_state_flags(pvVar1,0x18,uVar3 & 0xfffffff7);
  return;
}

/* @k10d check_flag_and_log_if_clear @ 0x10418984
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

bool check_flag_and_log_if_clear(int param_1)

{
  bool bVar1;
  
  bVar1 = *(char *)(param_1 + 0x14fc) != '\0';
  if (!bVar1) {
    check_kernel_call_success_10459fea(0xa);
  }
  return bVar1;
}

/* @k10d reset_state_and_copy_buffer @ 0x104189a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void reset_state_and_copy_buffer(int param_1)

{
  void *pvVar1;
  void *pvVar2;
  uint uVar3;
  
  *(uint8_t *)(param_1 + 0x14f4) = 0;
  arw_process_event_if_type_three(*(uint32_t *)(param_1 + 0x50),(char *)(*(uint32_t *)(param_1 + 0x14f8)));
  *(uint32_t *)(param_1 + 0x14f8) = 0;
  *(uint32_t *)(param_1 + 0x88) = 0;
  *(uint32_t *)(param_1 + 0x84) = 0;
  *(uint32_t *)(param_1 + 0x8c) = 0;
  *(uint8_t *)(param_1 + 0x14fc) = 1;
  set_setting_and_notify_object(*(uint32_t *)(param_1 + 0x5c),0);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
  uVar3 = read_bounded_array_element_1051d696(pvVar2,0x18);
  update_camera_state_flags(pvVar1,0x18,uVar3 & 0xfffffff7);
  return;
}

/* @k10d wait_for_event_and_update_setting @ 0x10418a24
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Polls an event source until non-zero, stores the result, and updates a setting with a
 *   flag value.
 * summary:
 *   The function sets a flag at offset 0x354 of a sub-object, calls several initialization
 *   or state-change helpers, and then enters a loop calling alloc_first_ring_entry until it
 *   returns non-zero. It stores the result in param_1+0x84, calls set_object_field_0x20,
 *   resets several fields in the object, and finally calls setting_set with value 0x60 and
 *   a byte from param_1+0x14fd. The specific subsystem is not identifiable from the
 *   available callee names.
 * @end */

void wait_for_event_and_update_setting(int param_1)

{
  int iVar1;
  void *pvVar2;
  void *pvVar3;
  uint uVar4;
  
  *(uint8_t *)(*(int *)(param_1 + 0x50) + 0x354) = 1;
  arw_set_flag_at_offset_0x34c(*(uint32_t *)(param_1 + 0x50));
  check_kernel_call_success_10459fea(0xfa);
  arw_process_entry_list_until_sentinel((int)(*(uint32_t *)(param_1 + 0x50)),(char *)(*(uint32_t *)(param_1 + 0x14f8)));
  while( true ) {
    iVar1 = (uintptr_t)(alloc_first_ring_entry(*(uint32_t *)(param_1 + 0x54),param_1 + 0x40));
    *(int *)(param_1 + 0x84) = iVar1;
    if (iVar1 != 0) break;
    check_kernel_call_success_10459fea(0xa);
  }
  set_object_field_0x20(*(int *)(param_1 + 0x84),(char *)(param_1 + 0x137a));
  arw_call_two_helpers_on_object_10514cfa(*(int *)(param_1 + 0x50),*(uint *)(param_1 + 0x84));
  check_kernel_call_success_10459fea(0xfa);
  *(uint8_t *)(*(int *)(param_1 + 0x50) + 0x354) = 1;
  arw_set_flag_at_offset_0x34c(*(uint32_t *)(param_1 + 0x50));
  *(uint8_t *)(param_1 + 0x14f4) = 0;
  *(uint32_t *)(param_1 + 0x14f8) = 0;
  *(uint32_t *)(param_1 + 0x88) = 0;
  *(uint32_t *)(param_1 + 0x84) = 0;
  *(uint32_t *)(param_1 + 0x8c) = 0;
  *(uint8_t *)(param_1 + 0x14fc) = 1;
  set_setting_and_notify_object(*(uint32_t *)(param_1 + 0x5c),0);
  pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
  pvVar3 = (void *)get_or_init_singleton_object_1051d40e();
  uVar4 = read_bounded_array_element_1051d696(pvVar3,0x18);
  update_camera_state_flags(pvVar2,0x18,uVar4 & 0xfffffff7);
  check_kernel_call_success_10459fea(0x1f4);
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x7c)),0x60,(uint)*(byte *)(param_1 + 0x14fd));
  set_setting_and_notify_object(*(uint32_t *)(param_1 + 0x5c),*(uint8_t *)(param_1 + 0x14fd));
  return;
}

/* @k10d check_flag_and_call_helper_10418b5a @ 0x10418b5a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t check_flag_and_call_helper_10418b5a(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 1;
  if ((*(char *)(param_1 + 0x14f4) != '\0') && (iVar1 = check_flag_and_log_if_clear((uint32_t)param_1), iVar1 == 0)) {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d check_state_and_dispatch_10418b7a @ 0x10418b7a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Checks a state flag at offset 0x14f4 and dispatches to one of three branches based on
 *   object fields.
 * summary:
 *   The function reads a byte at param_1+0x14f4. If zero, it calls
 *   set_setting_and_notify_object and performs memory operations via
 *   get_or_init_singleton_object_1051d40e/update_camera_state_flags. If non-zero, it checks
 *   four fields (0x92, 0x93, 0x88, 0x8c); if all zero, it calls either
 *   reset_state_and_copy_buffer or wait_for_event_and_update_setting based on param_2.
 *   Returns 1 on success paths, 0 otherwise.
 * @end */

uint32_t check_state_and_dispatch_10418b7a(int param_1,int param_2)

{
  void *pvVar1;
  void *pvVar2;
  uint uVar3;
  uint32_t uVar4;
  
  uVar4 = 1;
  if (*(char *)(param_1 + 0x14f4) == '\0') {
    set_setting_and_notify_object(*(uint32_t *)(param_1 + 0x5c),0);
    pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
    pvVar2 = (void *)get_or_init_singleton_object_1051d40e();
    uVar3 = read_bounded_array_element_1051d696(pvVar2,0x18);
    update_camera_state_flags(pvVar1,0x18,uVar3 & 0xfffffff7);
  }
  else if ((((*(char *)(param_1 + 0x92) == '\0') && (*(char *)(param_1 + 0x93) == '\0')) &&
           (*(int *)(param_1 + 0x88) == 0)) && (*(int *)(param_1 + 0x8c) == 0)) {
    if (param_2 == 0) {
      reset_state_and_copy_buffer((uint32_t)param_1);
      uVar4 = 1;
    }
    else {
      wait_for_event_and_update_setting((uint32_t)param_1);
      uVar4 = 1;
    }
  }
  else {
    uVar4 = 0;
  }
  return uVar4;
}

/* @k10d process_mode_event_flags_10418c04 @ 0x10418c04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void process_mode_event_flags_10418c04(int param_1)

{
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1538)), 0x200);
  *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xffdfffff;
  if (*(int *)(param_1 + 0x1564) == 0) {
    if (*(int *)(param_1 + 0x1560) == 1) {
      *(uint8_t *)(*(int *)(param_1 + 0x50) + 0x354) = 1;
      arw_set_flag_at_offset_0x34c(*(uint32_t *)(param_1 + 0x50));
      release_mode_event_resources(param_1,(uint32_t *)(*(uint32_t *)(param_1 + 0x84)));
      *(uint32_t *)(param_1 + 0x84) = 0;
      init_object_and_wait_for_idle(param_1);
    }
  }
  else if (*(int *)(param_1 + 0x1560) == 0) {
    release_object_resources_10419108(param_1);
  }
  *(int *)(param_1 + 0x1564) = *(int *)(param_1 + 0x1560);
  *(bool *)(*(int *)(param_1 + 0x5c) + 0x48) = *(int *)(param_1 + 0x1560) == 0;
  return;
}

/* @k10d init_object_buffers_and_dispatch @ 0x10418c94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t init_object_buffers_and_dispatch(int param_1, uint32_t param_x1)

{
  int iVar1;
  uint32_t *puVar2;
  int iVar3;
  int iVar4;
  void *pvVar5;
  uint32_t uVar6;
  void *pvVar7;
  void *pvVar8;
  void *pvVar9;
  uint32_t uStack_c;
  
  uStack_c = 0;
  if (*(int *)(param_1 + 0x84) == 0) {
    iVar4 = 0;
    iVar3 = 0;
    do {
      iVar1 = param_1 + 0x1588 + iVar3;
      if ((*(char *)(iVar1 + 4) != '\0') && (*(char *)(iVar1 + 5) == '\0')) {
        puVar2 = (uint32_t *)(param_1 + 0x1588 + iVar4 * 8);
        *(uint32_t *)(param_1 + 0x84) = *puVar2;
        *(uint8_t *)((int)puVar2 + 5) = 1;
        **(int **)(param_1 + 0x84) = param_1 + 0x40;
        break;
      }
      iVar3 = iVar3 + 8;
      iVar4 = iVar4 + 1;
    } while (iVar3 < 0x48);
  }
  if (*(int *)(param_1 + 0x84) != 0) {
    if (*(int *)(param_1 + 0x1568) == 0) {
      rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
      pvVar5 = (void *)get_system_heap();
      uVar6 = mempool_get_block(pvVar5,*(void **)(*(int *)(param_1 + 0x84) + 0x74),0);
      *(uint32_t *)(param_1 + 0x1568) = uVar6;
      rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    }
    if (*(int *)(param_1 + 0x156c) == 0) {
      rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
      pvVar5 = (void *)get_system_heap();
      uVar6 = mempool_get_block(pvVar5,*(void **)(*(int *)(param_1 + 0x84) + 100),0);
      *(uint32_t *)(param_1 + 0x156c) = uVar6;
      rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    }
    if ((*(int *)(param_1 + 0x1568) != 0) && (*(int *)(param_1 + 0x156c) != 0)) {
      pvVar5 = *(void **)(*(int *)(param_1 + 0x84) + 100);
      if (*(int *)(*(int *)(param_1 + 0x84) + 0x34) == 0) {
        puVar2 = (uint32_t *)(param_1 + 0x1550);
        rtos_mutex_lock((RtosMutex *)(void *)puVar2);
        pvVar7 = (void *)get_system_heap();
        pvVar7 = (void *)mempool_get_block(pvVar7,pvVar5,0);
        pvVar8 = (void *)get_system_heap();
        pvVar8 = (void *)mempool_get_block(pvVar8,pvVar5,0);
        pvVar9 = (void *)get_system_heap();
        pvVar5 = (void *)mempool_get_block(pvVar9,pvVar5,0);
        rtos_mutex_unlock((RtosMutex *)(void *)puVar2);
        if (((pvVar7 == 0) || (pvVar8 == 0)) || (pvVar5 == 0)) {
          rtos_mutex_lock((RtosMutex *)(void *)puVar2);
          if (pvVar7 != 0) {
            pvVar9 = (void *)get_system_heap();
            mempool_release_block(pvVar9,pvVar7);
          }
          if (pvVar8 != 0) {
            pvVar7 = (void *)get_system_heap();
            mempool_release_block(pvVar7,pvVar8);
          }
          if (pvVar5 != 0) {
            pvVar7 = (void *)get_system_heap();
            mempool_release_block(pvVar7,pvVar5);
          }
          rtos_mutex_unlock((RtosMutex *)(void *)puVar2);
          uStack_c = 0;
        }
        else {
          iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
          (((vtbl_entry*)(iVar3))[2].fn)
                    (*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[2].adj,pvVar7);
          iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
          (((vtbl_entry*)(iVar3))[4].fn)
                    (*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[4].adj,pvVar8);
          iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
          (((vtbl_entry*)(iVar3))[3].fn)
                    (*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[3].adj,pvVar5);
          iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
          (((vtbl_entry*)(iVar3))[6].fn)
                    (*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[6].adj,
                     *(uint32_t *)(param_1 + 0x156c));
          iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
          (((vtbl_entry*)(iVar3))[10].fn)
                    (*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[10].adj,
                     *(uint32_t *)(param_1 + 0x1568));
          iVar3 = *(int *)(*(int *)(param_1 + 0x84) + 0x8d4);
          (((vtbl_entry*)(iVar3))[11].fn)
                    (*(int *)(param_1 + 0x84) + (int)((vtbl_entry*)(iVar3))[11].adj,
                     *(uint32_t *)(param_1 + 0x98));
          uStack_c = 1;
        }
      }
      else {
        uStack_c = 1;
      }
    }
  }
  return uStack_c;
}

/* @k10d init_object_and_wait_for_idle @ 0x10418f52
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Zeroes a 0x48-byte region, fills it with values from a helper, waits for a counter to
 *   clear, and calls two setup routines.
 * summary:
 *   The function first zeroes three 0x18-byte blocks at param_1+0x1588. It then loops up to
 *   0x48 bytes, calling alloc_first_ring_entry to populate the region, stopping if the
 *   helper returns 0. It then polls check_mode_flag_or_byte until it returns 0, calling
 *   check_kernel_call_success_10459fea(10) in the wait loop. Finally, it constructs two
 *   stack structures and calls read_exposure_params_via_vtable and init_three_buffer_pools,
 *   setting param_1+0x15d0 to 100.
 * @end */

void init_object_and_wait_for_idle(int param_1)

{
  struct {
    uint32_t uStack_24;
    uint32_t uStack_20;
    ushort uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint32_t uStack_10;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_24;
  struct {
    ushort uStack_50;
    uint16_t uStack_4e;
    uint16_t uStack_4c;
    uint16_t uStack_4a;
    uint32_t uStack_48;
    int iStack_44;
    uint8_t uStack_40;
    uint16_t uStack_3e;
    uint16_t uStack_3c;
    uint32_t uStack_38;
  
  uint8_t tail_[4];
} _cfg_50;
  int iVar1;
  uint32_t *puVar2;
  int iVar3;
  int iVar4;
  int *piVar5;
  struct {   /* stock frame layout: the callee reads past auStack_34 */
    uint8_t auStack_34[4];
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint32_t uStack_28;
  
  uint8_t tail_[4];
} _cfg_34;
  iVar4 = 2;
  iVar3 = 0;
  do {
    iVar1 = param_1 + 0x1588;
    puVar2 = (uint32_t *)(iVar1 + iVar3);
    *puVar2 = 0;
    *(uint8_t *)(puVar2 + 1) = 0;
    *(uint8_t *)((int)puVar2 + 5) = 0;
    puVar2 = (uint32_t *)(iVar1 + iVar3 + 8);
    *puVar2 = 0;
    *(uint8_t *)(puVar2 + 1) = 0;
    *(uint8_t *)((int)puVar2 + 5) = 0;
    puVar2 = (uint32_t *)(iVar1 + iVar3 + 0x10);
    *puVar2 = 0;
    *(uint8_t *)(puVar2 + 1) = 0;
    *(uint8_t *)((int)puVar2 + 5) = 0;
    iVar4 = iVar4 + -1;
    iVar3 = iVar3 + 0x18;
  } while (-1 < iVar4);
  iVar3 = 0;
  do {
    piVar5 = (int *)(param_1 + 0x1588 + iVar3);
    iVar4 = (uintptr_t)(alloc_first_ring_entry(*(uint32_t *)(param_1 + 0x54),param_1 + 0x40));
    *piVar5 = iVar4;
    if (iVar4 == 0) break;
    iVar3 = iVar3 + 8;
    *(uint8_t *)(piVar5 + 1) = 1;
  } while (iVar3 < 0x48);
  iVar3 = arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x50));
  while (iVar3 != 0) {
    check_kernel_call_success_10459fea(0xa);
    iVar3 = arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x50));
  }
  _cfg_50.uStack_40 = 1;
  _cfg_50.uStack_3e = 0x80;
  _cfg_50.uStack_50 = 0;
  _cfg_50.uStack_4e = 0;
  _cfg_50.uStack_4c = 0;
  _cfg_50.uStack_4a = 0;
  _cfg_50.uStack_48 = 0;
  _cfg_50.iStack_44 = 8;
  _cfg_50.uStack_3c = 0x20;
  _cfg_50.uStack_38 = 0;
  playback_disp_state_ctrl_read_exposure_params((PlaybackDispStateCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x4c)), &_cfg_50.uStack_50);
  _cfg_24.uStack_20 = 4;
  _cfg_24.uStack_1a = 0;
  _cfg_34.uStack_30 = 0;
  _cfg_34.uStack_28 = 0;
  _cfg_34.auStack_34[0] = 0;
  _cfg_34.uStack_2c = 1;
  _cfg_24.uStack_24 = _cfg_50.uStack_48;
  if (_cfg_50.iStack_44 == 8) {
    _cfg_24.uStack_20 = 4;
    _cfg_24.uStack_1a = (uint16_t)(((uint)_cfg_50.uStack_50 << 1) / 3);
  }
  else if (_cfg_50.iStack_44 == 0xc) {
    _cfg_24.uStack_20 = 3;
    _cfg_24.uStack_1a = (uint16_t)((int)(uint)_cfg_50.uStack_50 >> 1);
  }
  _cfg_24.uStack_1c = _cfg_50.uStack_50;
  _cfg_24.uStack_10 = _cfg_50.uStack_38;
  _cfg_24.uStack_18 = _cfg_50.uStack_4e;
  _cfg_24.uStack_16 = _cfg_50.uStack_3e;
  _cfg_24.uStack_14 = _cfg_50.uStack_3c;
  _cfg_24.uStack_c = _cfg_50.uStack_4c;
  _cfg_24.uStack_a = _cfg_50.uStack_4a;
  arw_init_three_buffer_pools(*(int *)(param_1 + 0x50),_cfg_34.auStack_34,&_cfg_24.uStack_24);
  *(uint32_t *)(param_1 + 0x15d0) = 100;
  return;
}

/* @k10d release_object_resources_10419108 @ 0x10419108
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Waits for a pending flag, releases two heap blocks, clears a 6-entry table, and resets
 *   object state.
 * summary:
 *   The function polls check_mode_flag_or_byte on a field at offset 0x50 until it returns
 *   zero, calling check_kernel_call_success_10459fea(10) in the loop. It then calls
 *   release_mode_entry_objects and conditionally releases two memory blocks from the system
 *   heap (offsets 0x1568 and 0x156c) using mempool_release_block, bracketed by
 *   call_kernel_with_short_id and check_kernel_call_success_10459d88. It iterates over a
 *   6-entry table at offset 0x1588, calling remove_node_from_list for valid entries, then
 *   zeroes the table. Finally, it polls the flag again, clears a byte at offset 0x80, calls
 *   init_object_state_once, and sets offset 0x15d0 to 100.
 * @end */

void release_object_resources_10419108(int param_1)

{
  int *piVar1;
  uint32_t *puVar2;
  int iVar3;
  void *pvVar4;
  int iVar5;
  int iVar6;
  
  iVar3 = arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x50));
  while (iVar3 != 0) {
    check_kernel_call_success_10459fea(0xa);
    iVar3 = arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x50));
  }
  release_mode_entry_objects(param_1,0xffffffff,0);
  if (*(int *)(param_1 + 0x1568) != 0) {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    pvVar4 = (void *)get_system_heap();
    mempool_release_block(pvVar4,*(void **)(param_1 + 0x1568));
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
  }
  if (*(int *)(param_1 + 0x156c) != 0) {
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
    pvVar4 = (void *)get_system_heap();
    mempool_release_block(pvVar4,*(void **)(param_1 + 0x156c));
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
  }
  *(uint32_t *)(param_1 + 0x1568) = 0;
  *(uint32_t *)(param_1 + 0x156c) = 0;
  iVar6 = 2;
  iVar3 = 0;
  do {
    iVar5 = param_1 + 0x1588;
    piVar1 = (int *)(iVar5 + iVar3);
    if ((*(char *)(piVar1 + 1) != '\0') && (*piVar1 != 0)) {
      remove_node_from_list(*(int *)(param_1 + 0x54),(uint32_t *)*piVar1);
    }
    piVar1 = (int *)(iVar5 + iVar3 + 8);
    if ((*(char *)(piVar1 + 1) != '\0') && (*piVar1 != 0)) {
      remove_node_from_list(*(int *)(param_1 + 0x54),(uint32_t *)*piVar1);
    }
    piVar1 = (int *)(iVar5 + iVar3 + 0x10);
    if ((*(char *)(piVar1 + 1) != '\0') && (*piVar1 != 0)) {
      remove_node_from_list(*(int *)(param_1 + 0x54),(uint32_t *)*piVar1);
    }
    iVar6 = iVar6 + -1;
    iVar3 = iVar3 + 0x18;
  } while (-1 < iVar6);
  iVar6 = 2;
  iVar3 = 0;
  do {
    iVar5 = param_1 + 0x1588;
    puVar2 = (uint32_t *)(iVar5 + iVar3);
    *puVar2 = 0;
    *(uint8_t *)(puVar2 + 1) = 0;
    *(uint8_t *)((int)puVar2 + 5) = 0;
    puVar2 = (uint32_t *)(iVar5 + iVar3 + 8);
    *puVar2 = 0;
    *(uint8_t *)(puVar2 + 1) = 0;
    *(uint8_t *)((int)puVar2 + 5) = 0;
    puVar2 = (uint32_t *)(iVar5 + iVar3 + 0x10);
    *puVar2 = 0;
    *(uint8_t *)(puVar2 + 1) = 0;
    *(uint8_t *)((int)puVar2 + 5) = 0;
    iVar6 = iVar6 + -1;
    iVar3 = iVar3 + 0x18;
  } while (-1 < iVar6);
  iVar3 = arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x50));
  while (iVar3 != 0) {
    check_kernel_call_success_10459fea(0xa);
    iVar3 = arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x50));
  }
  *(uint8_t *)(param_1 + 0x80) = 0;
  init_object_state_once(param_1);
  *(uint32_t *)(param_1 + 0x15d0) = 100;
  return;
}

/* @k10d copy_flagged_data_blocks @ 0x104192c6
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Copies data blocks from calculated offsets in param_1 to a destination buffer based on
 *   three boolean flags.
 * summary:
 *   The function reads a pointer from param_1+0x84 and inspects three byte flags at offsets
 *   0x28, 0x2a, and 0x2b. It calls set_object_field_0x20 to copy data from a calculated
 *   offset (ranging from 0x462 to 0xfb4) in param_1 to the destination buffer. It then
 *   queries settings_getter with arguments 0x5b and 0x60 to determine if a second copy
 *   operation is required, using different offset ranges (0x96a to 0xe72) for the second
 *   call to set_object_field_0x20.
 * @end */

void copy_flagged_data_blocks(int param_1)

{
  int iVar1;
  char cVar2;
  int iVar3;
  void *pvVar4;
  
  pvVar4 = (void *)(param_1 + 800);
  set_object_field_0x20(*(int *)(param_1 + 0x84),pvVar4);
  cVar2 = *(char *)(*(int *)(param_1 + 0x84) + 0x2b);
  if (*(char *)(*(int *)(param_1 + 0x84) + 0x2a) == '\0') {
    if (cVar2 == '\0') goto LAB_10419346;
    iVar1 = *(int *)(param_1 + 0x84);
    if (*(char *)(*(int *)(param_1 + 0x84) + 0x28) == '\0') {
      iVar3 = 0x462;
    }
    else {
      iVar3 = 0x5a4;
    }
LAB_1041930c:
    pvVar4 = (void *)(iVar3 + param_1);
  }
  else {
    if (cVar2 != '\0') {
      iVar1 = *(int *)(param_1 + 0x84);
      if (*(char *)(*(int *)(param_1 + 0x84) + 0x28) == '\0') {
        iVar3 = 0x6e6;
      }
      else {
        iVar3 = 0x828;
      }
      goto LAB_1041930c;
    }
    iVar1 = *(int *)(param_1 + 0x84);
  }
  set_object_field_0x20(iVar1,pvVar4);
LAB_10419346:
  cVar2 = settings_getter(*(int *)(param_1 + 0x84) + 0x2ac,0x5b);
  if (cVar2 == '\0') {
    cVar2 = settings_getter(*(int *)(param_1 + 0x84) + 0x2ac,0x60);
    if (cVar2 == '\0') {
      return;
    }
    cVar2 = *(char *)(*(int *)(param_1 + 0x84) + 0x2b);
    if (*(char *)(*(int *)(param_1 + 0x84) + 0x2a) == '\0') {
      if (cVar2 == '\0') {
        return;
      }
      iVar1 = *(int *)(param_1 + 0x84);
      if (*(char *)(*(int *)(param_1 + 0x84) + 0x28) == '\0') {
        iVar3 = 0xe72;
      }
      else {
        iVar3 = 0xfb4;
      }
    }
    else if (cVar2 == '\0') {
      iVar3 = 0xd30;
      iVar1 = *(int *)(param_1 + 0x84);
    }
    else {
      iVar1 = *(int *)(param_1 + 0x84);
      if (*(char *)(*(int *)(param_1 + 0x84) + 0x28) == '\0') {
        iVar3 = 0xe72;
      }
      else {
        iVar3 = 0xfb4;
      }
    }
  }
  else {
    if (*(char *)(*(int *)(param_1 + 0x84) + 0x2a) == '\0') {
      return;
    }
    if (*(char *)(*(int *)(param_1 + 0x84) + 0x2b) == '\0') {
      iVar3 = 0x96a;
      iVar1 = *(int *)(param_1 + 0x84);
    }
    else {
      iVar1 = *(int *)(param_1 + 0x84);
      if (*(char *)(*(int *)(param_1 + 0x84) + 0x28) == '\0') {
        iVar3 = 0xaac;
      }
      else {
        iVar3 = 0xbee;
      }
    }
  }
  set_object_field_0x20(iVar1,(char *)(iVar3 + param_1));
  return;
}

/* @k10d allocate_and_configure_buffer_1041941c @ 0x1041941c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Allocates a heap buffer based on object fields and passes it to a configuration
 *   routine.
 * summary:
 *   Checks three fields in the object at param_1 (offsets 0x1572, 0x1574, 0x84). If valid,
 *   allocates a buffer of size (field_0x1574 + 1) using heap_alloc_2, retrying on failure
 *   with a delay. Calls forward_three_arg_call with parameters from the object and the new
 *   buffer. If successful, calls send_data_blocks_via_channel with the buffer and other
 *   object fields. Finally, releases the buffer using mempool_release_block.
 * @end */

void allocate_and_configure_buffer_1041941c(int param_1)

{
  ushort uVar1;
  void *pvVar2;
  int iVar3;
  uint32_t uVar4;
  void *pvVar5;
  uint *puVar6;
  uint32_t auStack_14[1];
  
  puVar6 = (uint *)auStack_14;
  if (((*(short *)(param_1 + 0x1572) != 0) && (*(short *)(param_1 + 0x1574) != 0)) &&
     (*(int *)(param_1 + 0x84) != 0)) {
    pvVar2 = (void *)heap_alloc_2(*(ushort *)(param_1 + 0x1574) + 1);
    while (pvVar2 == 0) {
      pvVar2 = (void *)heap_alloc_2(*(ushort *)(param_1 + 0x1574) + 1);
      check_kernel_call_success_10459fea(0xa);
    }
    iVar3 = forward_three_arg_call(*(int *)(param_1 + 0x5c),*(ushort *)(param_1 + 0x1572) + 0x3c000,
                         *(uint16_t *)(param_1 + 0x1574),pvVar2);
    if (iVar3 != 0) {
      iVar3 = *(int *)(param_1 + 0x84);
      uVar4 = test_mode_config_singleton();
      uVar1 = *(ushort *)(param_1 + 0x1574);
      *puVar6 = (uint)*(ushort *)(param_1 + 0x1572);
      send_data_blocks_via_channel(uVar4,iVar3 + 0x880,(int)pvVar2,(uint)uVar1,(void *)*puVar6);
    }
    pvVar5 = (void *)get_system_heap();
    mempool_release_block(pvVar5,pvVar2);
  }
  return;
}

/* @k10d dispatch_mode_event_flags @ 0x104194dc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Processes mode event flags by setting a state bit and invoking event handlers.
 * summary:
 *   Checks specific state words at offsets 0x14e4, 0x1564, and 0x1508 in the object
 *   structure. If conditions are met, it sets bit 29 of the word at 0x1508 and calls
 *   classify_mode_from_flags. It then calls dispatch_mode_event_request with specific
 *   constants, and manipulates a pointer at offset 0x1540 via eventflag_clr_flg and
 *   eventflag_wai_flg. The caller is the shooting mode event loop, suggesting this function
 *   handles specific event dispatch or state transitions within that mode.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_mode_event_flags(int param_1)

{
  uint32_t uVar1;
  uint32_t *puVar2;
  
  if ((*(int *)(param_1 + 0x14e4) == 0) && (*(int *)(param_1 + 0x1564) != 1)) {
    if ((*(uint *)(param_1 + 0x1508) & 0x2000000) == 0) {
      *(uint *)(param_1 + 0x1508) = *(uint *)(param_1 + 0x1508) | 0x20000000;
    }
    uVar1 = classify_mode_from_flags(param_1);
    dispatch_mode_event_request((cls_105c2050 *)(param_1 + 0x60),0x130003,uVar1);
  }
  dispatch_mode_event_request((cls_105c2050 *)(param_1 + 0x60),0x130009,(uint)(*(int *)(param_1 + 0x1564) == 1));
  puVar2 = (uint32_t *)(param_1 + 0x1540);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  invoke_virtual_slot_12_104ea3ae((cls_105c2050 *)(param_1 + 0x60),*(uint32_t *)(param_1 + 8));
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(puVar2), 1, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(puVar2), 1);
  return;
}

/* @k10d check_two_flags_and_write_values @ 0x104195a0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Checks two flags via helper calls and writes specific values to object offsets if set.
 * summary:
 *   Calls get_sysparam_store_instance and get_sysparam_store_byte to test flag 0x1d; if
 *   set, writes 1 to param_1+0x1571. Tests flag 3; if set, calls get_field_from_context
 *   four times to write values from param_1+0x1572, a zero, param_1+0x1574, and another
 *   zero to the object at param_1+0x5c. The specific subsystem is not identifiable from the
 *   pseudocode.
 * @end */

void check_two_flags_and_write_values(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  uint16_t uStack_a;
  
  uVar1 = get_sysparam_store_instance();
  iVar2 = get_sysparam_store_byte((uint8_t *)(uVar1),(uint32_t)(0x1d));
  if (iVar2 != 0) {
    *(uint8_t *)(param_1 + 0x1571) = 1;
  }
  uVar1 = get_sysparam_store_instance();
  iVar2 = get_sysparam_store_byte((uint8_t *)(uVar1),(uint32_t)(3));
  if (iVar2 != 0) {
    uStack_a = 0;
    get_field_from_context(*(uint32_t *)(param_1 + 0x5c),(char *)(param_1 + 0x1572));
    get_field_from_context(*(uint32_t *)(param_1 + 0x5c),&uStack_a);
    get_field_from_context(*(uint32_t *)(param_1 + 0x5c),(char *)(param_1 + 0x1574));
    get_field_from_context(*(uint32_t *)(param_1 + 0x5c),&uStack_a);
  }
  return;
}

/* @k10d process_sensor_readout_data @ 0x1041962c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Processes sensor readout data by invoking a virtual handler and conditionally writing
 *   result buffers to a companion chip.
 * summary:
 *   The function retrieves a global context pointer and initializes a local structure. It
 *   calls a virtual method on an object at param_1+0x4c, passing the initialized structure.
 *   If the handler sets a flag, it writes four 16-bit buffers (0x1580 words each) to a
 *   companion chip via a series of write functions, suggesting a data transfer or
 *   calibration step. The function returns the status flag from the handler.
 * @end */

/* WARNING: Instruction at (ram,0x10419716) overlaps instruction at (ram,0x10419714)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

char process_sensor_readout_data(int param_1,uint32_t param_2,int param_3,uint16_t param_4)

{
  struct {
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    int iStack_c;
  } _cfg_2c;
  char cVar1;
  int iVar2;
  ushort *puVar3;
  int iVar4;
  int iVar5;
  struct {   /* stock frame layout: SP-0x5c .. SP-0x2f (0x2d bytes) */
    uint32_t auStack_5c[4];
    uint16_t uStack_4c;
    uint8_t pad_4a[2];
    uint32_t uStack_48;
    uint32_t uStack_44;
    int iStack_40;
    int iStack_3c;
    int iStack_38;
    int iStack_34;
    char cStack_30;
  
  uint8_t tail_[3];
} _cfg_5c;
  iVar2 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
  iVar2 = *(int *)(iVar2 + 0x78);
  _cfg_5c.auStack_5c[0] = 0;
  _cfg_5c.auStack_5c[1] = 0;
  _cfg_5c.auStack_5c[2] = 0;
  _cfg_5c.auStack_5c[3] = 0;
  _cfg_5c.uStack_4c = 0;
  _cfg_5c.uStack_48 = 0;
  _cfg_5c.uStack_44 = 0;
  _cfg_5c.iStack_40 = 0;
  _cfg_5c.iStack_3c = 0;
  _cfg_5c.iStack_38 = 0;
  _cfg_5c.iStack_34 = 0;
  _cfg_5c.cStack_30 = '\0';
  alloc_and_zero_struct_1041a95a(&_cfg_2c.uStack_2c);
  _cfg_2c.iStack_c = 0;
  _cfg_5c.auStack_5c[0] = *(uint32_t *)(iVar2 + 0x30);
  _cfg_5c.auStack_5c[1] = *(uint32_t *)(iVar2 + 0x34);
  _cfg_5c.auStack_5c[2] = *(uint32_t *)(iVar2 + 0x38);
  _cfg_5c.auStack_5c[3] = *(uint32_t *)(iVar2 + 0x3c);
  _cfg_5c.uStack_48 = 0x2b00;
  if (*(int *)(param_1 + 0x84) != 0) {
    _cfg_2c.iStack_c = *(int *)(param_1 + 0x84) + 0x880;
  }
  _cfg_5c.uStack_4c = param_4;
  _cfg_5c.uStack_44 = param_2;
  _cfg_5c.iStack_40 = param_3;
  _cfg_5c.iStack_3c = param_3;
  _cfg_5c.iStack_38 = param_3;
  _cfg_5c.iStack_34 = param_3;
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), 0x100);
  iVar5 = **(int **)(param_1 + 0x4c);
  (((vtbl_entry*)(iVar5))[10].fn)
            ((int)*(int **)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar5))[10].adj,&_cfg_5c.auStack_5c[0]);
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1540)), 0x100, (uint32_t *)(void *)((uint32_t *)0x0), _DAT_105a2af0/*ROM*/);
  cVar1 = _cfg_5c.cStack_30;
  if (_cfg_5c.cStack_30 == '\0') {
    *(uint32_t *)(iVar2 + 0x40) = _cfg_2c.uStack_1c;
    *(uint32_t *)(iVar2 + 0x44) = _cfg_2c.uStack_18;
    *(uint32_t *)(iVar2 + 0x48) = _cfg_2c.uStack_14;
    *(uint32_t *)(iVar2 + 0x4c) = _cfg_2c.uStack_10;
  }
  else {
    *(uint32_t *)(iVar2 + 0x50) = _cfg_2c.uStack_2c;
    *(uint32_t *)(iVar2 + 0x54) = _cfg_2c.uStack_28;
    *(uint32_t *)(iVar2 + 0x58) = _cfg_2c.uStack_24;
    *(uint32_t *)(iVar2 + 0x5c) = _cfg_2c.uStack_20;
    *(uint32_t *)(iVar2 + 0x40) = _cfg_2c.uStack_1c;
    *(uint32_t *)(iVar2 + 0x44) = _cfg_2c.uStack_18;
    *(uint32_t *)(iVar2 + 0x48) = _cfg_2c.uStack_14;
    *(uint32_t *)(iVar2 + 0x4c) = _cfg_2c.uStack_10;
    copy_struct_fields_to_buffer_1052a012((uint32_t)iVar2);
    if ((*(int *)(param_1 + 0x84) != 0) &&
       (iVar5 = *(int *)(param_1 + 0x84) + 0x880,
       *(char *)(*(int *)(param_1 + 0x84) + 0x8c0) != '\0')) {
      append_bytes_to_ring_buffer(iVar5,0x1059c748/*ROM*/,0);
      append_newline_to_buffer(iVar5,0);
      copy_stream_bytes_into_struct((int)(iVar5),(void *)(_cfg_2c.uStack_2c),(int)(1),(void *)(0));
      copy_stream_bytes_into_struct((int)(iVar5),(void *)(_cfg_2c.uStack_28),(int)(1),(void *)(0));
      copy_stream_bytes_into_struct((int)(iVar5),(void *)(_cfg_2c.uStack_24),(int)(1),(void *)(0));
      copy_stream_bytes_into_struct((int)(iVar5),(void *)(_cfg_2c.uStack_20),(int)(1),(void *)(0));
      append_newline_to_buffer(iVar5,0);
      append_bytes_to_ring_buffer(iVar5,0x1059c758/*ROM*/,0);
      append_newline_to_buffer(iVar5,0);
      copy_stream_bytes_into_struct((int)(iVar5),(void *)(_cfg_2c.uStack_1c),(int)(1),(void *)(0));
      copy_stream_bytes_into_struct((int)(iVar5),(void *)(_cfg_2c.uStack_18),(int)(1),(void *)(0));
      copy_stream_bytes_into_struct((int)(iVar5),(void *)(_cfg_2c.uStack_14),(int)(1),(void *)(0));
      copy_stream_bytes_into_struct((int)(iVar5),(void *)(_cfg_2c.uStack_10),(int)(1),(void *)(0));
      append_newline_to_buffer(iVar5,0);
      puVar3 = *(ushort **)(iVar2 + 0x30);
      append_bytes_to_ring_buffer(iVar5,0x1059c768/*ROM*/,0);
      append_newline_to_buffer(iVar5,0);
      iVar4 = 0;
      do {
        parse_and_store_buffered_records(iVar5,(void *)(uint)*puVar3,1,0);
        append_newline_to_buffer(iVar5,0);
        iVar4 = iVar4 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar4 < 0x1580);
      puVar3 = *(ushort **)(iVar2 + 0x34);
      append_bytes_to_ring_buffer(iVar5,0x1059c774/*ROM*/,0);
      append_newline_to_buffer(iVar5,0);
      iVar4 = 0;
      do {
        parse_and_store_buffered_records(iVar5,(void *)(uint)*puVar3,1,0);
        append_newline_to_buffer(iVar5,0);
        iVar4 = iVar4 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar4 < 0x1580);
      puVar3 = *(ushort **)(iVar2 + 0x38);
      append_bytes_to_ring_buffer(iVar5,0x1059c780/*ROM*/,0);
      append_newline_to_buffer(iVar5,0);
      iVar4 = 0;
      do {
        parse_and_store_buffered_records(iVar5,(void *)(uint)*puVar3,1,0);
        append_newline_to_buffer(iVar5,0);
        iVar4 = iVar4 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar4 < 0x1580);
      puVar3 = *(ushort **)(iVar2 + 0x3c);
      append_bytes_to_ring_buffer(iVar5,0x1059c78c/*ROM*/,0);
      append_newline_to_buffer(iVar5,0);
      iVar2 = 0;
      do {
        parse_and_store_buffered_records(iVar5,(void *)(uint)*puVar3,1,0);
        append_newline_to_buffer(iVar5,0);
        iVar2 = iVar2 + 1;
        puVar3 = puVar3 + 1;
      } while (iVar2 < 0x1580);
    }
  }
  free_heap_block_if_flagged_1041a992(&_cfg_2c.uStack_2c,2);
  return cVar1;
}

/* @k10d wait_for_sensor_ready_and_trigger @ 0x104199e0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Polls status flags with timeouts and calls a trigger function if the sensor state is
 *   ready.
 * summary:
 *   Maps param_2 (1, 2, 3) to an internal mode (1, 0, 2). Calls call_kernel_with_short_id
 *   to initialize a state at param_1+0x1558. Waits for flags at param_1+0x92 and 0x93 to
 *   clear, polling with check_kernel_call_success_10459fea(0x32) up to 40 times. Calls
 *   check_mode_flag_or_byte and check_object_flag_at_offset_0x14 to check status. If ready,
 *   waits for param_1+0x1504 to become 2, then calls eventflag_clr_flg twice and
 *   dispatch_mode_transition_104b7cd0 to perform the action. Finally calls
 *   check_kernel_call_success_10459d88 to finalize the state.
 * @end */

uint32_t wait_for_sensor_ready_and_trigger(int param_1,int param_2)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  
  if (param_2 == 1) {
    uVar4 = 1;
  }
  else if (param_2 == 2) {
    uVar4 = 0;
  }
  else {
    if (param_2 != 3) {
      return 0;
    }
    uVar4 = 2;
  }
  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1558)));
  bVar2 = true;
  iVar3 = 0;
  if (*(char *)(param_1 + 0x92) != '\0') goto LAB_10419a26;
  cVar1 = *(char *)(param_1 + 0x93);
  while (cVar1 != '\0') {
LAB_10419a26:
    do {
      check_kernel_call_success_10459fea(0x32);
      iVar3 = iVar3 + 1;
      if (0x28 < iVar3) {
        bVar2 = false;
        goto LAB_10419a4c;
      }
    } while (*(char *)(param_1 + 0x92) != '\0');
    cVar1 = *(char *)(param_1 + 0x93);
  }
LAB_10419a4c:
  arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x50));
  iVar3 = check_object_flag_at_offset_0x14(*(uint32_t *)(param_1 + 0x5c));
  if ((iVar3 == 0) && (bVar2)) {
    if (*(int *)(param_1 + 0x1504) != 2) {
      iVar3 = 0;
      do {
        check_kernel_call_success_10459fea(0x32);
        iVar3 = iVar3 + 1;
        if (0x28 < iVar3) {
          bVar2 = false;
          break;
        }
      } while (*(int *)(param_1 + 0x1504) != 2);
    }
    if (bVar2) {
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1548)), (uint)(1));
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1548)), (uint)(2));
      iVar3 = cpucom_cam_ctrl_mgr_instance();
      uVar4 = cpucom_cam_ctrl_send_ctrl_78_7a((CpucomCamCtrl *)(uintptr_t)((int)(*(uint32_t *)(iVar3 + 4))),(char *)(param_1 + 0x40),(int)(uVar4));
      check_kernel_call_success_10459fea(0x12c);
    }
    else {
      uVar4 = 0;
    }
  }
  else {
    uVar4 = 0;
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1558)));
  return uVar4;
}

/* @k10d invoke_virtual_method_on_object_10419afe @ 0x10419afe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void invoke_virtual_method_on_object_10419afe(int param_1,void *param_2)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x4c);
  (((vtbl_entry*)(iVar1))[11].fn)
            ((int)*(int **)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar1))[11].adj,param_2,(int)param_2 + 4
             ,(int)param_2 + 8);
  return;
}

/* @k10d check_virtual_slot_15_result @ 0x10419b22
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 15 on the object at param_1+0x4c and returns true if the result is
 *   zero.
 * summary:
 *   The function performs a Cfront-style virtual call on the object stored at offset 0x4c
 *   of param_1. It calls virtual slot 15 (offset 0x7c) with a this-adjustment from offset
 *   0x78. The return value is compared to zero and returned as a boolean. No specific
 *   camera subsystem or MMIO operations are evident in the pseudocode.
 * @end */

bool check_virtual_slot_15_result(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x4c);
  iVar1 = (((vtbl_entry*)(iVar1))[15].fn)
                    ((int)*(int **)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar1))[15].adj);
  return iVar1 == 0;
}

/* @k10d invoke_virtual_method_on_object_10419b48 @ 0x10419b48
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void invoke_virtual_method_on_object_10419b48(int param_1,uint16_t param_2)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x4c);
  (((vtbl_entry*)(iVar1))[12].fn)((int)*(int **)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar1))[12].adj,param_2)
  ;
  return;
}

/* @k10d invoke_virtual_slot_10_10419b66 @ 0x10419b66
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 10 of an object referenced at offset 0x4c of the input structure.
 * summary:
 *   The function dereferences the pointer at param_1 + 0x4c to obtain an object pointer. It
 *   then performs a virtual call to slot 10 (offset 0x6c) of that object, passing the
 *   object pointer adjusted by the this-adjustment value stored at offset 0x68. The return
 *   value of the virtual call is returned to the caller. No specific camera subsystem
 *   behavior is evident from the pseudocode alone.
 * @end */

uint32_t invoke_virtual_slot_10_10419b66(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = **(int **)(param_1 + 0x4c);
  uVar1 = (((vtbl_entry*)(iVar2))[13].fn)
                    ((int)*(int **)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar2))[13].adj);
  return uVar1;
}

/* @k10d run_test_mode_sequence @ 0x10419b82
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Executes a nested loop of 20 outer and 4 inner iterations, calling helper functions and
 *   writing values to a buffer.
 * summary:
 *   The function checks a condition based on param_1 + 0x84 and a byte at offset 0x8c0. If
 *   true, it initializes a local struct, calls several helpers, and enters a nested loop.
 *   The outer loop runs 20 times (iStack_18 < 0x10), and the inner loop runs 4 times
 *   (iStack_20 = 4). Inside the loops, it calls invoke_virtual_method_on_object_10419afe,
 *   reset_and_query_state, and a virtual function, then writes results to iVar3 via
 *   copy_stream_bytes_into_struct. It also calls invoke_virtual_method_on_object_10419b48
 *   and check_kernel_call_success_10459fea(10) in each outer iteration.
 * @end */

/* WARNING: Instruction at (ram,0x10419e1e) overlaps instruction at (ram,0x10419e1c)
    */

void run_test_mode_sequence(int param_1)

{
  struct {
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_14;
  uint32_t uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iStack_20;
  int iStack_18;
  _cfg_14.uStack_14 = 0;
  _cfg_14.uStack_10 = 0;
  _cfg_14.uStack_c = 0;
  iVar3 = *(int *)(param_1 + 0x84) + 0x880;
  if ((iVar3 != 0) && (*(char *)(*(int *)(param_1 + 0x84) + 0x8c0) != '\0')) {
    test_mode_state_reset((char *)(*(int *)(param_1 + 0x84) + 0x148));
    append_bytes_to_ring_buffer(iVar3,0x1059c7a4/*ROM*/,0);
    invoke_virtual_method_on_object_10419afe(param_1,&_cfg_14.uStack_14);
    uVar1 = reset_and_query_state();
    copy_stream_bytes_into_struct(iVar3,(void*)(uVar1),1,0);
    piVar2 = (int *)(*(int *)(param_1 + 0x84) + 0x1e4);
    iVar4 = *piVar2;
    uVar1 = (((vtbl_entry*)(iVar4))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(iVar4))[2].adj,0);
    copy_stream_bytes_into_struct(iVar3,(void*)(uVar1),1,0);
    copy_stream_bytes_into_struct(iVar3,0,1,0);
    copy_stream_bytes_into_struct(iVar3,0,1,0);
    copy_stream_bytes_into_struct(iVar3,(void*)(_cfg_14.uStack_14),1,0);
    copy_stream_bytes_into_struct(iVar3,(void*)(_cfg_14.uStack_10),1,0);
    copy_stream_bytes_into_struct(iVar3,(void*)(_cfg_14.uStack_c),1,0);
    append_newline_to_buffer(iVar3,0);
    iStack_18 = 1;
    do {
      iVar4 = 1;
      invoke_virtual_method_on_object_10419b48(param_1,(uint16_t)(iStack_18));
      check_kernel_call_success_10459fea(0xa);
      iStack_20 = 4;
      while( true ) {
        invoke_virtual_method_on_object_10419afe(param_1,&_cfg_14.uStack_14);
        uVar1 = reset_and_query_state();
        copy_stream_bytes_into_struct(iVar3,(void*)(uVar1),1,0);
        piVar2 = (int *)(*(int *)(param_1 + 0x84) + 0x1e4);
        iVar5 = *piVar2;
        uVar1 = (((vtbl_entry*)(iVar5))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(iVar5))[2].adj,0);
        copy_stream_bytes_into_struct(iVar3,(void*)(uVar1),1,0);
        copy_stream_bytes_into_struct(iVar3,(void*)(iStack_18),1,0);
        copy_stream_bytes_into_struct(iVar3,(void*)(iVar4),1,0);
        copy_stream_bytes_into_struct(iVar3,(void*)(_cfg_14.uStack_14),1,0);
        copy_stream_bytes_into_struct(iVar3,(void*)(_cfg_14.uStack_10),1,0);
        copy_stream_bytes_into_struct(iVar3,(void*)(_cfg_14.uStack_c),1,0);
        append_newline_to_buffer(iVar3,0);
        invoke_virtual_method_on_object_10419afe(param_1,&_cfg_14.uStack_14);
        uVar1 = reset_and_query_state();
        copy_stream_bytes_into_struct(iVar3,(void*)(uVar1),1,0);
        piVar2 = (int *)(*(int *)(param_1 + 0x84) + 0x1e4);
        iVar5 = *piVar2;
        uVar1 = (((vtbl_entry*)(iVar5))[2].fn)((int)piVar2 + (int)((vtbl_entry*)(iVar5))[2].adj,0);
        copy_stream_bytes_into_struct(iVar3,(void*)(uVar1),1,0);
        copy_stream_bytes_into_struct(iVar3,(void*)(iStack_18),1,0);
        copy_stream_bytes_into_struct(iVar3,(char *)(iVar4 + 1),1,0);
        copy_stream_bytes_into_struct(iVar3,(void*)(_cfg_14.uStack_14),1,0);
        copy_stream_bytes_into_struct(iVar3,(void*)(_cfg_14.uStack_10),1,0);
        copy_stream_bytes_into_struct(iVar3,(void*)(_cfg_14.uStack_c),1,0);
        append_newline_to_buffer(iVar3,0);
        iStack_20 = iStack_20 + -1;
        if (iStack_20 < 0) break;
        iVar4 = iVar4 + 2;
      }
      check_kernel_call_success_10459fea(0xa);
      iStack_18 = iStack_18 + 1;
    } while (iStack_18 < 0x10);
  }
  return;
}

/* @k10d store_and_call_helper @ 0x10419e46
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Stores three parameters into an object at fixed offsets, calls a helper, and stores its
 *   return value.
 * summary:
 *   The function writes param_2, param_3, and param_4 to offsets 0x1578, 0x157c, and 0x1580
 *   of the object pointed to by param_1. It initializes the byte at offset 0x1582 to 0,
 *   then calls process_sensor_readout_data with the same four arguments. The return value
 *   from the helper is stored back into the byte at offset 0x1582 and returned to the
 *   caller.
 * @end */

int store_and_call_helper(int param_1,uint32_t param_2,int param_3,uint16_t param_4)

{
  char cVar1;
  
  *(uint32_t *)(param_1 + 0x1578) = param_2;
  *(int *)(param_1 + 0x157c) = param_3;
  *(uint16_t *)(param_1 + 0x1580) = param_4;
  *(uint8_t *)(param_1 + 0x1582) = 0;
  cVar1 = process_sensor_readout_data(param_1,param_2,param_3,param_4);
  *(char *)(param_1 + 0x1582) = cVar1;
  return (int)cVar1;
}

/* @k10d invoke_virtual_if_flag_clear @ 0x10419e74
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void invoke_virtual_if_flag_clear(int param_1)

{
  int iVar1;
  
  iVar1 = query_object_state_flag_104f357a();
  if (iVar1 == 0) {
    iVar1 = **(int **)(param_1 + 0x4c);
    (((vtbl_entry*)(iVar1))[16].fn)((int)*(int **)(param_1 + 0x4c) + (int)((vtbl_entry*)(iVar1))[16].adj);
  }
  return;
}

/* @k10d release_mode_entry_objects @ 0x10419ea6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Releases heap blocks and invokes virtual destructors for up to nine mode-entry objects
 *   stored in a table at param_1+0x1588.
 * summary:
 *   The function checks state flags at param_1+0x150f/0x1510 and, if active, waits for
 *   counters at 0x1504/0x1500 to clear and a bit in 0x1530 to be set. It then iterates over
 *   a table of 9 entries (param_2 selects one or all if negative), and for each valid entry
 *   (flag at +0x1c == 4) it calls six virtual methods (slots 2,3,4,5,7,8) on the object,
 *   releases three heap blocks (at offsets 0x34, 0x38, 0x3c) via mempool_release_block, and
 *   marks the entry as released. It also handles a special object at param_1+0x84
 *   similarly. Finally it clears a bit in 0x1530 and sets a value at 0x15d0.
 * @end */

/* WARNING: Instruction at (ram,0x10419ec2) overlaps instruction at (ram,0x10419ec0)
    */

uint32_t release_mode_entry_objects(int param_1,int param_2,int param_3)

{
  bool bVar1;
  void *pvVar2;
  void *pvVar3;
  void *pvVar4;
  void *pvVar5;
  int iVar6;
  int *piVar7;
  uint32_t *puVar8;
  int iVar9;
  uint uVar10;
  int iStack_60;
  uint32_t uStack_44;
  int iStack_20;
  
  uStack_44 = 0;
  if (param_2 < 9) {
    iStack_20 = param_3;
    if (*(char *)(param_1 + 0x1510) == '\0') {
      iStack_20 = 0;
    }
    if (*(char *)(param_1 + 0x150f) != '\0') {
      return 0;
    }
    if (iStack_20 != 0) {
      if ((*(char *)(param_1 + 0x92) != '\0') || (*(char *)(param_1 + 0x93) != '\0')) {
        return 0;
      }
      rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1538)), 0x200);
      iVar9 = *(int *)(param_1 + 0x1504);
      while (iVar9 != 0) {
        check_kernel_call_success_10459fea(0x32);
        iVar9 = *(int *)(param_1 + 0x1504);
      }
      uVar10 = *(uint *)(param_1 + 0x1530);
      while ((uVar10 & 0x200000) == 0) {
        check_kernel_call_success_10459fea(0x32);
        uVar10 = *(uint *)(param_1 + 0x1530);
      }
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1538)), 0x200);
      iVar9 = *(int *)(param_1 + 0x1500);
      while (iVar9 != 0) {
        check_kernel_call_success_10459fea(0x32);
        iVar9 = *(int *)(param_1 + 0x1500);
      }
      iVar9 = arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x50));
      while (iVar9 != 0) {
        check_kernel_call_success_10459fea(0x32);
        iVar9 = arw_check_mode_flag_or_byte(*(uint32_t *)(param_1 + 0x50));
      }
    }
    piVar7 = (int *)(param_1 + 0x1588 + param_2 * 8);
    iVar9 = *piVar7;
    rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1558)));
    if (param_2 < 0) {
      if ((*(int *)(param_1 + 0x84) != 0) &&
         (iVar9 = find_index_in_struct_array(param_1,*(uint32_t *)(param_1 + 0x84)), iVar9 != -1)) {
        iVar6 = *(int *)(param_1 + 0x84);
        pvVar2 = *(void **)(iVar6 + 0x34);
        pvVar3 = *(void **)(iVar6 + 0x3c);
        pvVar4 = *(void **)(iVar6 + 0x38);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[2].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[2].adj + iVar6,0);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[4].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[4].adj + iVar6,0);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[3].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[3].adj + iVar6,0);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[6].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[6].adj + iVar6,0);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[10].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[10].adj + iVar6,0);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[11].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[11].adj + iVar6,0);
        rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
        if (pvVar2 != 0) {
          pvVar5 = (void *)get_system_heap();
          mempool_release_block(pvVar5,pvVar2);
        }
        if (pvVar3 != 0) {
          pvVar2 = (void *)get_system_heap();
          mempool_release_block(pvVar2,pvVar3);
        }
        if (pvVar4 != 0) {
          pvVar2 = (void *)get_system_heap();
          mempool_release_block(pvVar2,pvVar4);
        }
        rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
        *(uint32_t *)(iVar6 + 0x1c) = 1;
        *(uint8_t *)(param_1 + iVar9 * 8 + 0x158d) = 0;
        *(uint32_t *)(param_1 + 0x84) = 0;
      }
      iStack_60 = 9;
      iVar9 = 0;
      do {
        piVar7 = (int *)(param_1 + 0x1588 + iVar9);
        if (((*piVar7 != 0) && (*(char *)(piVar7 + 1) != '\0')) &&
           (iVar6 = *piVar7, *(int *)(iVar6 + 0x1c) == 4)) {
          pvVar4 = *(void **)(iVar6 + 0x34);
          pvVar2 = *(void **)(iVar6 + 0x3c);
          pvVar3 = *(void **)(iVar6 + 0x38);
          (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[2].fn)
                    (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[2].adj + iVar6,0);
          (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[4].fn)
                    (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[4].adj + iVar6,0);
          (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[3].fn)
                    (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[3].adj + iVar6,0);
          (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[6].fn)
                    (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[6].adj + iVar6,0);
          (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[10].fn)
                    (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[10].adj + iVar6,0);
          (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[11].fn)
                    (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[11].adj + iVar6,0);
          rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
          if (pvVar4 != 0) {
            pvVar5 = (void *)get_system_heap();
            mempool_release_block(pvVar5,pvVar4);
          }
          if (pvVar2 != 0) {
            pvVar4 = (void *)get_system_heap();
            mempool_release_block(pvVar4,pvVar2);
          }
          if (pvVar3 != 0) {
            pvVar2 = (void *)get_system_heap();
            mempool_release_block(pvVar2,pvVar3);
          }
          rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
          *(uint32_t *)(iVar6 + 0x1c) = 1;
          *(uint8_t *)(param_1 + iVar9 + 0x158d) = 0;
        }
        iVar9 = iVar9 + 8;
        iVar6 = iStack_60 + -1;
        bVar1 = 0 < iStack_60;
        iStack_60 = iVar6;
      } while (bVar1 && iVar6 != 0);
      uStack_44 = 1;
    }
    else if (((iVar9 != 0) && (*(char *)(piVar7 + 1) != '\0')) && (*(int *)(iVar9 + 0x1c) == 4)) {
      pvVar2 = *(void **)(iVar9 + 0x34);
      pvVar3 = *(void **)(iVar9 + 0x3c);
      pvVar4 = *(void **)(iVar9 + 0x38);
      (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[2].fn)
                (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[2].adj + iVar9,0);
      (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[4].fn)
                (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[4].adj + iVar9,0);
      (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[3].fn)
                (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[3].adj + iVar9,0);
      (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[6].fn)
                (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[6].adj + iVar9,0);
      (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[10].fn)
                (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[10].adj + iVar9,0);
      (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[11].fn)
                (((vtbl_entry*)(*(int *)(iVar9 + 0x8d4)))[11].adj + iVar9,0);
      puVar8 = (uint32_t *)(param_1 + 0x1550);
      rtos_mutex_lock((RtosMutex *)(void *)puVar8);
      if (pvVar2 != 0) {
        pvVar5 = (void *)get_system_heap();
        mempool_release_block(pvVar5,pvVar2);
      }
      if (pvVar3 != 0) {
        pvVar2 = (void *)get_system_heap();
        mempool_release_block(pvVar2,pvVar3);
      }
      if (pvVar4 != 0) {
        pvVar2 = (void *)get_system_heap();
        mempool_release_block(pvVar2,pvVar4);
      }
      rtos_mutex_unlock((RtosMutex *)(void *)puVar8);
      *(uint32_t *)(iVar9 + 0x1c) = 1;
      *(uint8_t *)(param_2 * 8 + param_1 + 0x1588 + 5) = 0;
      if ((*(int *)(param_1 + 0x84) != 0) &&
         (iVar9 = find_index_in_struct_array(param_1,*(uint32_t *)(param_1 + 0x84)), iVar9 != -1)) {
        iVar6 = *(int *)(param_1 + 0x84);
        pvVar2 = *(void **)(iVar6 + 0x34);
        pvVar3 = *(void **)(iVar6 + 0x3c);
        pvVar4 = *(void **)(iVar6 + 0x38);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[2].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[2].adj + iVar6,0);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[4].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[4].adj + iVar6,0);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[3].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[3].adj + iVar6,0);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[6].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[6].adj + iVar6,0);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[10].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[10].adj + iVar6,0);
        (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[11].fn)
                  (((vtbl_entry*)(*(int *)(iVar6 + 0x8d4)))[11].adj + iVar6,0);
        rtos_mutex_lock((RtosMutex *)(void *)puVar8);
        if (pvVar2 != 0) {
          pvVar5 = (void *)get_system_heap();
          mempool_release_block(pvVar5,pvVar2);
        }
        if (pvVar3 != 0) {
          pvVar2 = (void *)get_system_heap();
          mempool_release_block(pvVar2,pvVar3);
        }
        if (pvVar4 != 0) {
          pvVar2 = (void *)get_system_heap();
          mempool_release_block(pvVar2,pvVar4);
        }
        rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1550)));
        *(uint32_t *)(iVar6 + 0x1c) = 1;
        *(uint8_t *)(iVar9 * 8 + param_1 + 0x1588 + 5) = 0;
        *(uint32_t *)(param_1 + 0x84) = 0;
      }
      uStack_44 = 1;
    }
    rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)(param_1 + 0x1558)));
    if (iStack_20 != 0) {
      uVar10 = *(uint *)(param_1 + 0x1530);
      while ((uVar10 & 0x200000) != 0) {
        *(uint *)(param_1 + 0x1530) = uVar10 & 0xffdfffff;
        check_kernel_call_success_10459fea(0x32);
        uVar10 = *(uint *)(param_1 + 0x1530);
      }
      *(uint *)(param_1 + 0x1530) = *(uint *)(param_1 + 0x1530) & 0xffdfffff;
      rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x1538)), 0x80);
    }
  }
  *(uint32_t *)(param_1 + 0x15d0) = 100;
  return uStack_44;
}

/* @k10d read_structured_field_by_index @ 0x1041a612
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint32_t read_structured_field_by_index(int param_1,int param_2)

{
  uint32_t uVar1;
  uint32_t *puVar2;
  
  uVar1 = 0;
  if (((param_2 < 9) &&
      (puVar2 = (uint32_t *)(param_1 + 0x1588 + param_2 * 8), *(char *)(puVar2 + 1) != '\0')) &&
     (*(char *)((int)puVar2 + 5) != '\0')) {
    uVar1 = *puVar2;
  }
  return uVar1;
}

/* @k10d check_three_status_flags @ 0x1041a638
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

uint check_three_status_flags(int param_1)

{
  uint uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  
  uVar1 = 0;
  uVar5 = 1;
  iVar6 = 2;
  iVar4 = 0;
  do {
    iVar2 = param_1 + 0x1588;
    if ((*(char *)(iVar2 + iVar4 + 5) != '\0') && (*(int *)(*(int *)(iVar2 + iVar4) + 0x1c) != 1)) {
      uVar1 = uVar1 | uVar5;
    }
    piVar3 = (int *)(iVar2 + iVar4 + 8);
    if ((*(char *)((int)piVar3 + 5) != '\0') && (*(int *)(*piVar3 + 0x1c) != 1)) {
      uVar1 = uVar1 | uVar5 << 1;
    }
    piVar3 = (int *)(iVar2 + iVar4 + 0x10);
    if ((*(char *)((int)piVar3 + 5) != '\0') && (*(int *)(*piVar3 + 0x1c) != 1)) {
      uVar1 = uVar1 | uVar5 << 2;
    }
    uVar5 = uVar5 << 3;
    iVar6 = iVar6 + -1;
    iVar4 = iVar4 + 0x18;
  } while (-1 < iVar6);
  return uVar1;
}

/* @k10d copy_six_fields_from_struct @ 0x1041a6d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void copy_six_fields_from_struct(int param_1,uint32_t *param_2)

{
  *param_2 = *(uint32_t *)(param_1 + 0x1530);
  param_2[1] = *(uint32_t *)(param_1 + 0x1504);
  param_2[2] = *(uint32_t *)(param_1 + 0x1500);
  param_2[3] = (uint)(*(char *)(param_1 + 0x92) != '\0');
  param_2[4] = (uint)(*(char *)(param_1 + 0x150f) != '\0');
  param_2[5] = *(uint32_t *)(param_1 + 0x84);
  return;
}

/* @k10d alloc_and_zero_small_struct_1041a71a @ 0x1041a71a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void alloc_and_zero_small_struct_1041a71a(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)8), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    *(uint8_t *)(param_1 + 1) = 0;
    *(uint8_t *)((int)param_1 + 5) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_1041a740 @ 0x1041a740
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1041a740(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d alloc_and_zero_12_bytes @ 0x1041a758
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Allocates a 12-byte heap block if the input pointer is null, then zeroes the first 12
 *   bytes of the resulting pointer.
 * summary:
 *   The function checks if param_1 is null. If it is, it calls heap_alloc to obtain 12
 *   bytes (0xc). If the allocation succeeds, it stores the new pointer in param_1. It then
 *   unconditionally zeroes the first 12 bytes of the memory pointed to by param_1 (two
 *   32-bit words and one byte). This acts as a constructor or initializer for a small
 *   12-byte structure.
 * @end */

void alloc_and_zero_12_bytes(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint8_t *)(param_1 + 2) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_1041a77e @ 0x1041a77e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1041a77e(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_1059c2d4_delete @ 0x1041a796
 * name: verified (structural evidence: stores vtable 0x1059c2d4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059c2d4 (vtable 0x1059c2d4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059c2d4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059c2d4_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x1059c2d4/*ROM*/;
    param_1->field_0x8 = 0x1059c444/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d free_object_if_flag_set_1041a7d8 @ 0x1041a7d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1041a7d8(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 8) = 0x1059c46c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_1041a7fa @ 0x1041a7fa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   If param_1 is non-NULL, stores the constant 0x1059c47c (a vtable pointer) into the
 *   first word of the object. If the low bit of param_2 is set, it then calls heap_free on
 *   the object. This matches the C++ operator delete idiom where the vtable is restored
 *   before freeing a polymorphic object.
 * @end */

void store_vtable_and_free_if_flagged_1041a7fa(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x1059c47c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_0_stub_1041a81a @ 0x1041a81a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a81a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a81e @ 0x1041a81e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a81e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a822 @ 0x1041a822
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a822(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a826 @ 0x1041a826
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a826(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a82a @ 0x1041a82a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a82a(void)

{
  return 0;
}

/* @k10d return_1_stub_1041a82e @ 0x1041a82e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041a82e(void)

{
  return 1;
}

/* @k10d return_1_stub_1041a832 @ 0x1041a832
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041a832(void)

{
  return 1;
}

/* @k10d return_1_stub_1041a836 @ 0x1041a836
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041a836(void)

{
  return 1;
}

/* @k10d return_1_stub_1041a83a @ 0x1041a83a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041a83a(void)

{
  return 1;
}

/* @k10d return_2_stub_1041a83e @ 0x1041a83e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_2_stub_1041a83e(void)

{
  return 2;
}

/* @k10d return_0_stub_1041a842 @ 0x1041a842
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a842(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a846 @ 0x1041a846
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a846(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a84a @ 0x1041a84a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a84a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a84e @ 0x1041a84e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a84e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a852 @ 0x1041a852
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a852(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a856 @ 0x1041a856
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a856(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a85a @ 0x1041a85a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a85a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a85e @ 0x1041a85e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a85e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a862 @ 0x1041a862
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a862(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a866 @ 0x1041a866
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a866(void)

{
  return 0;
}

/* @k10d return_1_stub_1041a86a @ 0x1041a86a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041a86a(void)

{
  return 1;
}

/* @k10d return_0_stub_1041a86e @ 0x1041a86e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a86e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a872 @ 0x1041a872
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a872(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a876 @ 0x1041a876
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a876(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a87a @ 0x1041a87a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a87a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a87e @ 0x1041a87e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a87e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a882 @ 0x1041a882
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a882(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a886 @ 0x1041a886
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a886(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a88a @ 0x1041a88a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a88a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a88e @ 0x1041a88e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a88e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a892 @ 0x1041a892
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a892(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a896 @ 0x1041a896
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a896(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a89a @ 0x1041a89a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a89a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a89e @ 0x1041a89e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a89e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8a2 @ 0x1041a8a2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8a2(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8a6 @ 0x1041a8a6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8a6(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8aa @ 0x1041a8aa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8aa(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8ae @ 0x1041a8ae
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8ae(void)

{
  return 0;
}

/* @k10d return_1_stub_1041a8b2 @ 0x1041a8b2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041a8b2(void)

{
  return 1;
}

/* @k10d return_0_stub_1041a8b6 @ 0x1041a8b6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8b6(void)

{
  return 0;
}

/* @k10d return_1_stub_1041a8ba @ 0x1041a8ba
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041a8ba(void)

{
  return 1;
}

/* @k10d return_0_stub_1041a8be @ 0x1041a8be
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8be(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8c2 @ 0x1041a8c2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8c2(void)

{
  return 0;
}

/* @k10d return_1_stub_1041a8c6 @ 0x1041a8c6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041a8c6(void)

{
  return 1;
}

/* @k10d return_0_stub_1041a8ca @ 0x1041a8ca
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8ca(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8ce @ 0x1041a8ce
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8ce(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8d2 @ 0x1041a8d2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8d2(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8d6 @ 0x1041a8d6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8d6(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8da @ 0x1041a8da
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8da(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8de @ 0x1041a8de
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8de(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8e2 @ 0x1041a8e2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8e2(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8e6 @ 0x1041a8e6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8e6(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8ea @ 0x1041a8ea
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8ea(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8ee @ 0x1041a8ee
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8ee(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8f2 @ 0x1041a8f2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8f2(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8f6 @ 0x1041a8f6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8f6(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8fa @ 0x1041a8fa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8fa(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a8fe @ 0x1041a8fe
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a8fe(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a902 @ 0x1041a902
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a902(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a906 @ 0x1041a906
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a906(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a90a @ 0x1041a90a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a90a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a90e @ 0x1041a90e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a90e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a912 @ 0x1041a912
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a912(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a916 @ 0x1041a916
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a916(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a91a @ 0x1041a91a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a91a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a91e @ 0x1041a91e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a91e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a922 @ 0x1041a922
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a922(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a926 @ 0x1041a926
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a926(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a92a @ 0x1041a92a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a92a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a92e @ 0x1041a92e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a92e(void)

{
  return 0;
}

/* @k10d return_1_stub_1041a932 @ 0x1041a932
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041a932(void)

{
  return 1;
}

/* @k10d return_0_stub_1041a936 @ 0x1041a936
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a936(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a93a @ 0x1041a93a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a93a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a93e @ 0x1041a93e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a93e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a942 @ 0x1041a942
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a942(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a946 @ 0x1041a946
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a946(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a94a @ 0x1041a94a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a94a(void)

{
  return 0;
}

/* @k10d return_1_stub_1041a94e @ 0x1041a94e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041a94e(void)

{
  return 1;
}

/* @k10d return_0_stub_1041a952 @ 0x1041a952
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a952(void)

{
  return 0;
}

/* @k10d return_0_stub_1041a956 @ 0x1041a956
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041a7fa 0x1041a7fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041a956(void)

{
  return 0;
}

/* @k10d alloc_and_zero_struct_1041a95a @ 0x1041a95a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Allocates a 32-byte structure on the heap (or uses a provided pointer) and zeroes all
 *   eight words.
 * summary:
 *   If param_1 is NULL, it calls heap_alloc(0x20) to obtain a 32-byte block. If the pointer
 *   is non-NULL or allocation succeeds, it writes zero to all eight 32-bit words of the
 *   structure. The function returns void, so the allocated pointer is not returned to the
 *   caller, implying the caller likely passes a pre-allocated buffer or the result is
 *   handled elsewhere.
 * @end */

void alloc_and_zero_struct_1041a95a(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x20), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
  }
  return;
}

/* @k10d free_heap_block_if_flagged_1041a992 @ 0x1041a992
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void free_heap_block_if_flagged_1041a992(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d cls_1059c7b8_delete @ 0x1041a9aa
 * name: verified (structural evidence: stores vtable 0x1059c7b8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059c7b8 (vtable 0x1059c7b8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059c7b8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1059c7b8_delete(cls_1059e2e0 *param_1,uint param_2)

{
  if (param_1 != (cls_1059e2e0 *)0x0) {
    param_1->field_0x4 = 0x1059c7b8/*ROM*/;
    param_1->field_0x8 = 0x1059c928/*ROM*/;
    irq_source_driver_base_delete((IrqSourceDriverBase *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d free_object_if_flag_set_1041a9ec @ 0x1041a9ec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void free_object_if_flag_set_1041a9ec(int param_1,uint param_2)

{
  if ((param_1 != 0) && (*(uint32_t *)(param_1 + 8) = 0x1059c950/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_1041aa0e @ 0x1041aa0e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes a vtable pointer into the object and frees it if the low bit of the second
 *   argument is set.
 * summary:
 *   Checks that param_1 is non-NULL, stores the constant 0x1059c960 (a vtable pointer) into
 *   the first word of the object, and then calls heap_free on param_1 if bit 0 of param_2
 *   is set. This matches the C++ operator delete idiom where the vtable is restored before
 *   freeing a heap block. No camera-specific behavior is evident from the code or callees.
 * @end */

void store_vtable_and_free_if_flagged_1041aa0e(uint32_t *param_1,uint param_2)

{
  if ((param_1 != (uint32_t *)0x0) && (*param_1 = 0x1059c960/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d return_0_stub_1041aa2e @ 0x1041aa2e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa2e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa32 @ 0x1041aa32
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa32(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa36 @ 0x1041aa36
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa36(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa3a @ 0x1041aa3a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa3a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa3e @ 0x1041aa3e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa3e(void)

{
  return 0;
}

/* @k10d return_1_stub_1041aa42 @ 0x1041aa42
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041aa42(void)

{
  return 1;
}

/* @k10d return_1_stub_1041aa46 @ 0x1041aa46
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041aa46(void)

{
  return 1;
}

/* @k10d return_1_stub_1041aa4a @ 0x1041aa4a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041aa4a(void)

{
  return 1;
}

/* @k10d return_1_stub_1041aa4e @ 0x1041aa4e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041aa4e(void)

{
  return 1;
}

/* @k10d return_2_stub_1041aa52 @ 0x1041aa52
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_2_stub_1041aa52(void)

{
  return 2;
}

/* @k10d return_0_stub_1041aa56 @ 0x1041aa56
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa56(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa5a @ 0x1041aa5a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa5a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa5e @ 0x1041aa5e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa5e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa62 @ 0x1041aa62
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa62(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa66 @ 0x1041aa66
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa66(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa6a @ 0x1041aa6a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa6a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa6e @ 0x1041aa6e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa6e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa72 @ 0x1041aa72
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa72(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa76 @ 0x1041aa76
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa76(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa7a @ 0x1041aa7a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa7a(void)

{
  return 0;
}

/* @k10d return_1_stub_1041aa7e @ 0x1041aa7e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041aa7e(void)

{
  return 1;
}

/* @k10d return_0_stub_1041aa82 @ 0x1041aa82
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa82(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa86 @ 0x1041aa86
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa86(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa8a @ 0x1041aa8a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa8a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa8e @ 0x1041aa8e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa8e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa92 @ 0x1041aa92
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa92(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa96 @ 0x1041aa96
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa96(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa9a @ 0x1041aa9a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa9a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aa9e @ 0x1041aa9e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aa9e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aaa2 @ 0x1041aaa2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aaa2(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aaa6 @ 0x1041aaa6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aaa6(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aaaa @ 0x1041aaaa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aaaa(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aaae @ 0x1041aaae
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aaae(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aab2 @ 0x1041aab2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aab2(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aab6 @ 0x1041aab6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aab6(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aaba @ 0x1041aaba
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aaba(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aabe @ 0x1041aabe
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aabe(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aac2 @ 0x1041aac2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aac2(void)

{
  return 0;
}

/* @k10d return_1_stub_1041aac6 @ 0x1041aac6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041aac6(void)

{
  return 1;
}

/* @k10d return_0_stub_1041aaca @ 0x1041aaca
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aaca(void)

{
  return 0;
}

/* @k10d return_1_stub_1041aace @ 0x1041aace
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041aace(void)

{
  return 1;
}

/* @k10d return_0_stub_1041aad2 @ 0x1041aad2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aad2(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aad6 @ 0x1041aad6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aad6(void)

{
  return 0;
}

/* @k10d return_1_stub_1041aada @ 0x1041aada
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041aada(void)

{
  return 1;
}

/* @k10d return_0_stub_1041aade @ 0x1041aade
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aade(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aae2 @ 0x1041aae2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aae2(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aae6 @ 0x1041aae6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aae6(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aaea @ 0x1041aaea
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aaea(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aaee @ 0x1041aaee
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aaee(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aaf2 @ 0x1041aaf2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aaf2(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aaf6 @ 0x1041aaf6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aaf6(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aafa @ 0x1041aafa
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aafa(void)

{
  return 0;
}

/* @k10d return_0_stub_1041aafe @ 0x1041aafe
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041aafe(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab02 @ 0x1041ab02
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab02(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab06 @ 0x1041ab06
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab06(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab0a @ 0x1041ab0a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab0a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab0e @ 0x1041ab0e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab0e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab12 @ 0x1041ab12
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab12(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab16 @ 0x1041ab16
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab16(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab1a @ 0x1041ab1a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab1a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab1e @ 0x1041ab1e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab1e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab22 @ 0x1041ab22
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab22(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab26 @ 0x1041ab26
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab26(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab2a @ 0x1041ab2a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab2a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab2e @ 0x1041ab2e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab2e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab32 @ 0x1041ab32
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab32(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab36 @ 0x1041ab36
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab36(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab3a @ 0x1041ab3a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab3a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab3e @ 0x1041ab3e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab3e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab42 @ 0x1041ab42
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab42(void)

{
  return 0;
}

/* @k10d return_1_stub_1041ab46 @ 0x1041ab46
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041ab46(void)

{
  return 1;
}

/* @k10d return_0_stub_1041ab4a @ 0x1041ab4a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab4a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab4e @ 0x1041ab4e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab4e(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab52 @ 0x1041ab52
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab52(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab56 @ 0x1041ab56
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab56(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab5a @ 0x1041ab5a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab5a(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab5e @ 0x1041ab5e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab5e(void)

{
  return 0;
}

/* @k10d return_1_stub_1041ab62 @ 0x1041ab62
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_1041ab62(void)

{
  return 1;
}

/* @k10d return_0_stub_1041ab66 @ 0x1041ab66
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab66(void)

{
  return 0;
}

/* @k10d return_0_stub_1041ab6a @ 0x1041ab6a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after store_vtable_and_free_if_flagged_1041aa0e 0x1041aa0e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_1041ab6a(void)

{
  return 0;
}
