/*
 * AeMeteringPipeOps (50 AE metering pipeline helpers from 270_/271_)
 * Consolidated from 270_test_mode_screen, 271_test_mode_manager (50 functions).
 * VA range: 0x1050d244..0x105119dc.
 */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "ae_metering_pipe_ops.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "rtos_msg_task.h"
#include "ae_metering_sensor_ops.h"
#include "display_channel_manager.h"
#include "prime_sensor_readout_ctrl.h"
#include "mode_state_ctrl_107.h"
#include "settings_buf_mgr_259.h"
#include "sys_param_mgr.h"
#include "media_root_mgr.h"
#include "shooting_mode_ctx_ops.h"
#include "nv_settings_blocks_a.h"
#include "nv_settings_record_helpers.h"
#include "display_settings_init.h"
#include "nv_settings_mgr.h"
#include "nv_settings_subsystem.h"
#include "cpucom_ae_info.h"
#include "settings_mgr_288.h"
#include "event_queue_mgr_285.h"
#include "event_handler_state_282.h"
#include "shooting_telemetry_ops.h"
#include "exif_sr_meta_ops.h"

/* @k10d cls_105d5584_new @ 0x1050d244
 * name: verified (structural evidence: heap_alloc(0x84) when NULL; stores vtable 0x105d5584; returns param_1)
 * unit: 270_test_mode_screen (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105d5584 (vtable 0x105d5584, 0x84 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x84) when NULL; stores vtable 0x105d5584; returns param_1
 * @end */

uint32_t * cls_105d5584_new(uint32_t *obj)

{
  if ((obj != (uint32_t *)0x0) ||
     (obj = (uint32_t *)heap_alloc((void *)0x84), obj != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(obj));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(obj + 1));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(obj + 2)));
    rtos_msg_task_new((RtosMsgTask *)(obj + 3));
    *obj = (uintptr_t)(&DAT_105d5584/*ROM*/);
    obj[1] = (uintptr_t)(&DAT_105d55cc/*ROM*/);
    obj[2] = (uintptr_t)(&DAT_105d55e4/*ROM*/);
    obj[7] = (uintptr_t)(&DAT_105d5604/*ROM*/);
    obj[10] = 0;
    obj[0xb] = 0;
    obj[0xc] = 0;
    obj[0xd] = 0;
    obj[0xe] = 0;
    obj[0xf] = 0;
    obj[0x10] = 0;
    obj[0x11] = 0;
    obj[0x12] = 0;
    obj[0x13] = 0;
    obj[0x14] = 0;
    obj[0x15] = 0;
    obj[0x16] = 0;
    obj[0x17] = 0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(obj + 0x18)));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)(obj + 0x1a)));
    *(uint8_t *)(obj + 0x20) = 0;
    *(uint8_t *)((int)obj + 0x81) = 0;
  }
  return obj;
}

/* @k10d cls_105d5584_delete @ 0x1050d316
 * name: verified (structural evidence: stores vtable 0x105d5584 to *this; heap_free(this) under (param_2 & 1))
 * unit: 270_test_mode_screen (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5584 (vtable 0x105d5584): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5584 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105d5584_delete(cls_105d5584 *param_1,uint param_2)

{
  if (param_1 != (cls_105d5584 *)0x0) {
    param_1->field_0x0 = (uintptr_t)(&DAT_105d5584/*ROM*/);
    param_1->field_0x4 = (uintptr_t)(&DAT_105d55cc/*ROM*/);
    param_1->field_0x8 = (uintptr_t)(&DAT_105d55e4/*ROM*/);
    ((uint32_t *)&(param_1->field_0xc))[4] = (uint32_t)(&DAT_105d5604/*ROM*/);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0x68), 2);
    rtos_mutex_delete((RtosMutex *)(void *)&param_1->field_0x60, 2);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)(&param_1->base_1059e458),0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d empty_noop_stub_1050d3b0 @ 0x1050d3b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 270_test_mode_screen (unit names are model-proposed)
 * @end */

uint32_t ae_pipe_noop_return_arg0(uint32_t param_x0, uint32_t param_x1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}

/* @k10d alloc_and_zero_twelve_bytes_1050d3b2 @ 0x1050d3b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 270_test_mode_screen (unit names are model-proposed)
 * @end */

void ae_pipe_alloc_zero_12b(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0xc), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint8_t *)(param_1 + 2) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_1050d3d8 @ 0x1050d3d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 270_test_mode_screen (unit names are model-proposed)
 * @end */

void ae_pipe_free_if_flagged(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_1059e4d0_new @ 0x1050d3f0
 * name: verified (structural evidence: heap_alloc(0x8d8) when NULL; stores vtable 0x1059e4d0; returns param_1)
 * unit: 270_test_mode_screen (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059e4d0 (vtable 0x1059e4d0, 0x8d8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8d8) when NULL; stores vtable 0x1059e4d0; returns param_1
 * @end */

cls_1059e4d0 * cls_1059e4d0_new(cls_1059e4d0 *param_1)

{
  void *pv_alloc_;
  uint uVar1;
  uint32_t *puVar2;
  uint32_t *puVar3;
  int iVar4;
  uint16_t *puVar5;
  uint16_t *puVar6;
  cls_105fa8e4 *pcVar7;
  uint32_t *puStack_4c;
  uint32_t *puStack_48;
  uint16_t *puStack_34;
  
  if ((param_1 != (cls_1059e4d0 *)0x0) ||
     (param_1 = (cls_1059e4d0 *)heap_alloc((void *)0x8d8), param_1 != (cls_1059e4d0 *)0x0)) {
    param_1->field_0x8d4 = (uintptr_t)(&test_mode_screen_vtable);
    param_1->field_0x0 = 0;
    param_1->field_0x4 = 0;
    param_1->field_0x18 = (uintptr_t)(&DAT_1059e4d0/*ROM*/);
    param_1->field_0x8 = 0;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
    param_1->field_0x24 = 0;
    param_1->field_0x28 = 0;
    param_1->field_0x29 = 0;
    param_1->field_0x2a = 1;
    param_1->field_0x2b = 0;
    param_1->field_0x2c = 0;
    param_1->field_0x2d = 0;
    param_1->field_0x2e = 0;
    param_1->field_0x2f = 0;
    param_1->field_0x30 = 0;
    param_1->field_0x34 = 0;
    param_1->field_0x38 = 0;
    param_1->field_0x3c = 0;
    param_1->field_0x40 = 0;
    param_1->field_0x44 = 0;
    param_1->field_0x48 = 0;
    param_1->field_0x4c = 0;
    param_1->field_0x50 = 0;
    param_1->field_0x54 = 0;
    param_1->field_0x58 = 0;
    param_1->field_0x5c = 0;
    param_1->field_0x60 = 0;
    param_1->field_0x64 = 0;
    param_1->field_0x68 = 0;
    param_1->field_0x6c = 0;
    param_1->field_0x70 = 0;
    param_1->field_0x74 = 0;
    param_1->field_0x78 = 0;
    param_1->field_0x7c = 0;
    param_1->field_0x80 = 0x180;
    param_1->field_0x84 = 0;
    param_1->field_0x88 = 0;
    param_1->field_0x8c = 0;
    param_1->field_0x90 = 0;
    param_1->field_0x94 = 0;
    param_1->field_0x98 = 0;
    param_1->field_0x9c = 0;
    param_1->field_0xa0 = 0;
    param_1->field_0xa4 = 0;
    param_1->field_0xa8 = 0;
    param_1->field_0xac = 0;
    param_1->field_0xb0 = 0;
    param_1->field_0xb4 = 0;
    param_1->field_0xb8 = 0;
    param_1->field_0xbc = 0;
    param_1->field_0xc0 = 0;
    param_1->field_0xc4 = 0;
    param_1->field_0xc8 = 0;
    param_1->field_0xcc = 0;
    param_1->field_0xd0 = 0;
    param_1->field_0xd4 = 0;
    param_1->field_0xd8 = 0;
    param_1->field_0xdc = 0;
    param_1->field_0xe0 = 0;
    param_1->field_0xe4 = 0;
    param_1->field_0xe8 = 0;
    param_1->field_0xec = 0;
    param_1->field_0xf0 = 0;
    param_1->field_0xf4 = 0;
    param_1->field_0xf8 = 4;
    param_1->field_0xfc = 0;
    param_1->field_0xfe = 0;
    param_1->field_0x100 = 0;
    param_1->field_0x104 = 0;
    param_1->field_0x108 = 0;
    param_1->field_0x10a = 0;
    param_1->field_0x10c = 0;
    param_1->field_0x10e = 0;
    param_1->field_0x110 = 0;
    param_1->field_0x114 = 0x100;
    param_1->field_0x116 = 0x100;
    param_1->field_0x118 = 0x100;
    param_1->field_0x11a = 0x100;
    param_1->field_0x11c = 0;
    param_1->field_0x11e = 0;
    param_1->field_0x120 = 0;
    param_1->field_0x122 = 0;
    param_1->field_0x124 = 0;
    param_1->field_0x126 = 0;
    param_1->field_0x128 = 0;
    param_1->field_0x12a = 0;
    param_1->field_0x12c = 0;
    param_1->field_0x130 = 0;
    param_1->field_0x134 = 0;
    param_1->field_0x138 = 0;
    param_1->field_0x13c = 0;
    param_1->field_0x140 = 0;
    param_1->field_0x144 = 0;
    construct_large_camera_object((cls_105a6d8c *)&param_1->field_0x148);
    param_1->field_0x678 = 0;
    param_1->field_0x67a = 0;
    param_1->field_0x690 = 0;
    param_1->field_0x692 = 3;
    param_1->field_0x694 = 0;
    param_1->field_0x695 = 1;
    param_1->field_0x698 = 0;
    param_1->field_0x69c = 0;
    param_1->field_0x6a0 = 0;
    param_1->field_0x6a4 = 0;
    param_1->field_0x6a5 = 0;
    param_1->field_0x6a6 = 0;
    param_1->field_0x6a8 = 0;
    param_1->field_0x6aa = 0;
    param_1->field_0x6ac = 0;
    param_1->field_0x6b0 = 0;
    param_1->field_0x6b4 = 0;
    param_1->field_0x6b8 = 0;
    param_1->field_0x6b9 = 0;
    param_1->field_0x6bc = 0;
    param_1->field_0x6c0 = 0;
    param_1->field_0x6c4 = 0;
    param_1->field_0x6c8 = 0;
    param_1->field_0x6cc = 1;
    param_1->field_0x6d0 = 0;
    param_1->field_0x6d4 = 0;
    param_1->field_0x6d8 = 0;
    param_1->field_0x6dc = 0;
    param_1->field_0x6de = 0;
    param_1->field_0x6e0 = 0;
    param_1->field_0x6e2 = 0;
    param_1->field_0x6e4 = 0;
    param_1->field_0x6e8 = 1;
    param_1->field_0x6ec = 0;
    param_1->field_0x6f0 = 0;
    param_1->field_0x6f4 = 0;
    param_1->field_0x6f8 = 0;
    param_1->field_0x6fa = 0;
    param_1->field_0x6fc = 0;
    param_1->field_0x6fe = 0;
    param_1->field_0x700 = 0;
    param_1->field_0x704 = 1;
    param_1->field_0x708 = 0;
    param_1->field_0x70c = 0;
    param_1->field_0x710 = 0;
    param_1->field_0x714 = 0;
    param_1->field_0x716 = 0;
    param_1->field_0x718 = 0;
    param_1->field_0x71a = 0;
    param_1->field_0x71c = 0;
    param_1->field_0x720 = 1;
    param_1->field_0x724 = 0;
    param_1->field_0x728 = 0;
    param_1->field_0x72c = 0;
    param_1->field_0x730 = 0;
    param_1->field_0x732 = 0;
    param_1->field_0x734 = 0;
    param_1->field_0x736 = 0;
    param_1->field_0x738 = 0;
    param_1->field_0x73c = 1;
    param_1->field_0x740 = 0;
    param_1->field_0x744 = 0;
    param_1->field_0x748 = 0;
    param_1->field_0x74c = 0;
    param_1->field_0x74e = 0;
    param_1->field_0x750 = 0;
    param_1->field_0x752 = 0;
    param_1->field_0x754 = 0;
    param_1->field_0x758 = 1;
    param_1->field_0x75c = 0;
    param_1->field_0x760 = 0;
    param_1->field_0x764 = 0;
    param_1->field_0x768 = 0;
    param_1->field_0x76a = 0;
    param_1->field_0x76c = 0;
    param_1->field_0x76e = 0;
    param_1->field_0x770 = 0;
    param_1->field_0x774 = 0;
    param_1->field_0x778 = 0;
    param_1->field_0x77c = 0;
    param_1->field_0x780 = 0;
    param_1->field_0x784 = 1;
    param_1->field_0x788 = 0;
    param_1->field_0x78c = 0;
    param_1->field_0x790 = 0;
    param_1->field_0x794 = 0;
    param_1->field_0x798 = 0;
    param_1->field_0x79c = 0;
    param_1->field_0x7a0 = 1;
    param_1->field_0x7a4 = 0;
    param_1->field_0x7a8 = 0;
    param_1->field_0x7ac = 0;
    param_1->field_0x7b0 = 0;
    param_1->field_0x7b4 = 0;
    param_1->field_0x7b8 = 0;
    param_1->field_0x7bc = 1;
    param_1->field_0x7c0 = 0;
    param_1->field_0x7c4 = 0;
    param_1->field_0x7c8 = 0;
    param_1->field_0x7cc = 0;
    param_1->field_0x7d0 = 0;
    param_1->field_0x7d4 = 0;
    param_1->field_0x7d8 = 1;
    param_1->field_0x7dc = 0;
    param_1->field_0x7e0 = 0;
    param_1->field_0x7e4 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x7e8 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x7ec = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x7f0 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x7f4 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x7f8 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x7fc = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x800 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x804 = 0;
    param_1->field_0x808 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x80c = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x810 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x814 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x818 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x81c = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x820 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x824 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x828 = (uintptr_t)((uint16_t *)0x0);
    param_1->field_0x82c = 0;
    param_1->field_0x830 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x834 = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x838 = 0;
    param_1->field_0x83c = (uintptr_t)((uint32_t *)0x0);
    param_1->field_0x840 = 0;
    param_1->field_0x842 = 0;
    param_1->field_0x844 = 0;
    param_1->field_0x846 = 0;
    param_1->field_0x848 = 0x280;
    param_1->field_0x84a = 0x1e0;
    param_1->field_0x84c = 0xa0;
    param_1->field_0x84e = 0x78;
    param_1->field_0x850 = 0x280;
    param_1->field_0x852 = 0x1e0;
    param_1->field_0x854 = 0x8000;
    param_1->field_0x858 = 0xa000;
    param_1->field_0x85c = 0x1800;
    param_1->field_0x860 = 0x2000;
    param_1->field_0x864 = 0x150000;
    param_1->field_0x868 = 0x170000;
    param_1->field_0x86c = 0xe100;
    param_1->field_0x870 = 0;
    param_1->field_0x874 = 0;
    param_1->field_0x878 = 0;
    param_1->field_0x87c = 0;
    prime_sensor_timing_block_init(&param_1->field_0x880);
    param_1->field_0x8c4 = 0;
    param_1->field_0x8c5 = 0;
    param_1->field_0x8c8 = 0;
    param_1->field_0x8cc = 0x100;
    param_1->field_0x8ce = 0x100;
    param_1->field_0x8d0 = 0x100;
    param_1->field_0x8d2 = 0x100;
    puVar2 = (uint32_t *)heap_alloc((void *)0xf8);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0xf8), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 0;
        puVar3[1] = 0;
        puVar3[2] = 0;
        puVar3[3] = 0;
        *(uint16_t *)(puVar3 + 4) = 0;
        *(uint16_t *)((int)puVar3 + 0x12) = 0;
        *(uint16_t *)(puVar3 + 5) = 0;
        *(uint16_t *)((int)puVar3 + 0x16) = 0;
        puVar3[6] = 0;
        puVar3[7] = 0;
        puVar3[8] = 0;
        puVar3[9] = 0;
        puVar3[10] = 0;
        puVar3[0xb] = 0;
        puVar3[0xc] = 0;
        puVar3[0xd] = 0;
        *(uint16_t *)(puVar3 + 0xe) = 0;
        *(uint16_t *)((int)puVar3 + 0x3a) = 0;
        *(uint16_t *)(puVar3 + 0xf) = 0;
        *(uint16_t *)((int)puVar3 + 0x3e) = 0;
        *(uint16_t *)(puVar3 + 0x10) = 0;
        *(uint16_t *)((int)puVar3 + 0x42) = 0;
        *(uint16_t *)(puVar3 + 0x11) = 0;
        *(uint16_t *)((int)puVar3 + 0x46) = 0;
        puVar3[0x12] = 0;
        puVar3[0x13] = 0;
        puVar3[0x14] = 0;
        puVar3[0x15] = 0;
        puVar3[0x16] = 0;
        *(uint8_t *)(puVar3 + 0x17) = 0;
        *(uint8_t *)((int)puVar3 + 0x5d) = 0;
        *(uint8_t *)((int)puVar3 + 0x5e) = 0;
        zero_init_0x94_byte_struct((uint16_t *)(puVar3 + 0x18));
        puVar3[0x3d] = 0;
      }
    }
    param_1->field_0x7e4 = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0xc);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0xc), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 0;
        puVar3[1] = 0;
        *(uint8_t *)(puVar3 + 2) = 0;
        *(uint8_t *)((int)puVar3 + 9) = 0;
      }
    }
    param_1->field_0x7e8 = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0x40);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0x40), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 1;
        *(uint16_t *)(puVar3 + 1) = 0;
        *(uint16_t *)((int)puVar3 + 6) = 0;
        *(uint16_t *)(puVar3 + 2) = 0;
        *(uint16_t *)((int)puVar3 + 10) = 0;
        *(uint16_t *)(puVar3 + 3) = 0;
        puVar3[4] = 0;
        puVar3[5] = 0;
        puVar3[6] = 0;
        puVar3[7] = 0;
        *(uint16_t *)(puVar3 + 8) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x22) = 0x80;
        *(uint16_t *)(puVar3 + 9) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x26) = 0x80;
        *(uint16_t *)(puVar3 + 10) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x2a) = 0x80;
        *(uint16_t *)(puVar3 + 0xb) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x2e) = 0x80;
        *(uint16_t *)(puVar3 + 0xc) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x32) = 0x80;
        *(uint16_t *)(puVar3 + 0xd) = 0;
        *(uint16_t *)((int)puVar3 + 0x36) = 0;
        *(uint8_t *)(puVar3 + 0xe) = 0;
        *(uint8_t *)((int)puVar3 + 0x39) = 1;
        puVar3[0xf] = 0;
      }
    }
    param_1->field_0x7ec = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0x40);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0x40), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 1;
        *(uint16_t *)(puVar3 + 1) = 0;
        *(uint16_t *)((int)puVar3 + 6) = 0;
        *(uint16_t *)(puVar3 + 2) = 0;
        *(uint16_t *)((int)puVar3 + 10) = 0;
        *(uint16_t *)(puVar3 + 3) = 0;
        puVar3[4] = 0;
        puVar3[5] = 0;
        puVar3[6] = 0;
        puVar3[7] = 0;
        *(uint16_t *)(puVar3 + 8) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x22) = 0x80;
        *(uint16_t *)(puVar3 + 9) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x26) = 0x80;
        *(uint16_t *)(puVar3 + 10) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x2a) = 0x80;
        *(uint16_t *)(puVar3 + 0xb) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x2e) = 0x80;
        *(uint16_t *)(puVar3 + 0xc) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x32) = 0x80;
        *(uint16_t *)(puVar3 + 0xd) = 0;
        *(uint16_t *)((int)puVar3 + 0x36) = 0;
        *(uint8_t *)(puVar3 + 0xe) = 0;
        *(uint8_t *)((int)puVar3 + 0x39) = 1;
        puVar3[0xf] = 0;
      }
    }
    param_1->field_0x7f0 = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0x40);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0x40), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 1;
        *(uint16_t *)(puVar3 + 1) = 0;
        *(uint16_t *)((int)puVar3 + 6) = 0;
        *(uint16_t *)(puVar3 + 2) = 0;
        *(uint16_t *)((int)puVar3 + 10) = 0;
        *(uint16_t *)(puVar3 + 3) = 0;
        puVar3[4] = 0;
        puVar3[5] = 0;
        puVar3[6] = 0;
        puVar3[7] = 0;
        *(uint16_t *)(puVar3 + 8) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x22) = 0x80;
        *(uint16_t *)(puVar3 + 9) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x26) = 0x80;
        *(uint16_t *)(puVar3 + 10) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x2a) = 0x80;
        *(uint16_t *)(puVar3 + 0xb) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x2e) = 0x80;
        *(uint16_t *)(puVar3 + 0xc) = 0x80;
        *(uint16_t *)((int)puVar3 + 0x32) = 0x80;
        *(uint16_t *)(puVar3 + 0xd) = 0;
        *(uint16_t *)((int)puVar3 + 0x36) = 0;
        *(uint8_t *)(puVar3 + 0xe) = 0;
        *(uint8_t *)((int)puVar3 + 0x39) = 1;
        puVar3[0xf] = 0;
      }
    }
    param_1->field_0x7f4 = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0x2188);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puStack_4c = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puStack_4c = (uint32_t *)heap_alloc((void *)0x2188), puStack_4c != (uint32_t *)0x0)) {
        *puStack_4c = 0;
        puStack_4c[1] = 4;
        puStack_4c[2] = 1;
        puStack_4c[3] = 0;
        *(uint16_t *)(puStack_4c + 4) = 7;
        *(uint16_t *)((int)puStack_4c + 0x12) = 0;
        puStack_4c[5] = 0;
        puStack_4c[6] = 0;
        puStack_4c[7] = 0;
        *(uint16_t *)(puStack_4c + 8) = 0;
        *(uint16_t *)((int)puStack_4c + 0x22) = 0;
        *(uint16_t *)(puStack_4c + 9) = 0;
        *(uint8_t *)((int)puStack_4c + 0x26) = 0;
        *(uint16_t *)(puStack_4c + 10) = 1;
        *(uint16_t *)((int)puStack_4c + 0x2a) = 1;
        puStack_4c[0xb] = 0;
        puStack_4c[0xc] = 0;
        *(uint16_t *)(puStack_4c + 0xd) = 0;
        *(uint16_t *)((int)puStack_4c + 0x36) = 0;
        *(uint8_t *)(puStack_4c + 0xe) = 1;
        *(uint8_t *)((int)puStack_4c + 0x39) = 1;
        *(uint8_t *)((int)puStack_4c + 0x3a) = 0;
        *(uint8_t *)((int)puStack_4c + 0x3b) = 0;
        zero_init_36_byte_struct((uint16_t *)(puStack_4c + 0xf));
        init_0x20_byte_object((uint8_t *)(puStack_4c + 0x18));
        init_100_byte_struct(puStack_4c + 0x20);
        zero_initialize_60_byte_object(puStack_4c + 0x39);
        alloc_and_init_0x2050_buffer((uint16_t *)(puStack_4c + 0x48));
        init_16_byte_struct((uint16_t *)(puStack_4c + 0x85c));
        *(uint8_t *)(puStack_4c + 0x860) = 0;
        puStack_4c[0x861] = 0;
      }
    }
    param_1->field_0x7f8 = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0x24);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0x24), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 0;
        puVar3[1] = 0;
        puVar3[2] = 0;
        puVar3[3] = 0;
        *(uint8_t *)(puVar3 + 4) = 0;
        *(uint8_t *)((int)puVar3 + 0x11) = 1;
        *(uint8_t *)((int)puVar3 + 0x12) = 1;
        puVar3[5] = 0;
        *(uint8_t *)(puVar3 + 6) = 0;
        puVar3[7] = 0;
        *(uint8_t *)(puVar3 + 8) = 0;
      }
    }
    param_1->field_0x7fc = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0x24);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0x24), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 0;
        puVar3[1] = 0;
        puVar3[2] = 0;
        puVar3[3] = 0;
        puVar3[4] = 0;
        puVar3[5] = 0;
        puVar3[6] = 0;
        puVar3[7] = 0;
        *(uint8_t *)(puVar3 + 8) = 1;
        *(uint8_t *)((int)puVar3 + 0x21) = 0;
        *(uint8_t *)((int)puVar3 + 0x22) = 0;
        *(uint8_t *)((int)puVar3 + 0x23) = 0;
      }
    }
    param_1->field_0x800 = (uintptr_t)(puVar2);
    pv_alloc_ = heap_alloc((void *)0x30);
    iVar4 = (uintptr_t)pv_alloc_;
    if (iVar4 == 0) {
      iVar4 = 0;
    }
    else {
      zero_initialize_0x30_struct((uint32_t *)(iVar4));
    }
    param_1->field_0x804 = iVar4;
    puVar2 = (uint32_t *)heap_alloc((void *)0xe8);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0xe8), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 0;
        init_0x38_byte_struct(puVar3 + 1);
        init_0x38_byte_struct(puVar3 + 0xf);
        init_0x38_byte_struct(puVar3 + 0x1d);
        init_0x38_byte_struct(puVar3 + 0x2b);
        puVar3[0x39] = 0;
      }
    }
    param_1->field_0x808 = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0xe8);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0xe8), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 0;
        init_0x38_byte_struct(puVar3 + 1);
        init_0x38_byte_struct(puVar3 + 0xf);
        init_0x38_byte_struct(puVar3 + 0x1d);
        init_0x38_byte_struct(puVar3 + 0x2b);
        puVar3[0x39] = 0;
      }
    }
    param_1->field_0x80c = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0xe8);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0xe8), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 0;
        init_0x38_byte_struct(puVar3 + 1);
        init_0x38_byte_struct(puVar3 + 0xf);
        init_0x38_byte_struct(puVar3 + 0x1d);
        init_0x38_byte_struct(puVar3 + 0x2b);
        puVar3[0x39] = 0;
      }
    }
    param_1->field_0x810 = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0xe8);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0xe8), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 0;
        init_0x38_byte_struct(puVar3 + 1);
        init_0x38_byte_struct(puVar3 + 0xf);
        init_0x38_byte_struct(puVar3 + 0x1d);
        init_0x38_byte_struct(puVar3 + 0x2b);
        puVar3[0x39] = 0;
      }
    }
    param_1->field_0x814 = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0x60);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puStack_48 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puStack_48 = (uint32_t *)heap_alloc((void *)0x60), puStack_48 != (uint32_t *)0x0)) {
        *puStack_48 = 0;
        puStack_48[1] = 0;
        initialize_lens_update_object(puStack_48 + 2,0x50);
        puStack_48[0x16] = 0;
        puStack_48[0x17] = 0;
      }
    }
    param_1->field_0x818 = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0x60);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puStack_48 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puStack_48 = (uint32_t *)heap_alloc((void *)0x60), puStack_48 != (uint32_t *)0x0)) {
        *puStack_48 = 0;
        puStack_48[1] = 0;
        initialize_lens_update_object(puStack_48 + 2,0x50);
        puStack_48[0x16] = 0;
        puStack_48[0x17] = 0;
      }
    }
    param_1->field_0x81c = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0x60);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puStack_48 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puStack_48 = (uint32_t *)heap_alloc((void *)0x60), puStack_48 != (uint32_t *)0x0)) {
        *puStack_48 = 0;
        puStack_48[1] = 0;
        initialize_lens_update_object(puStack_48 + 2,0x50);
        puStack_48[0x16] = 0;
        puStack_48[0x17] = 0;
      }
    }
    param_1->field_0x820 = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0x60);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puStack_48 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puStack_48 = (uint32_t *)heap_alloc((void *)0x60), puStack_48 != (uint32_t *)0x0)) {
        *puStack_48 = 0;
        puStack_48[1] = 0;
        initialize_lens_update_object(puStack_48 + 2,0x50);
        puStack_48[0x16] = 0;
        puStack_48[0x17] = 0;
      }
    }
    param_1->field_0x824 = (uintptr_t)(puVar2);
    puVar5 = (uint16_t *)heap_alloc((void *)0x54);
    if (puVar5 == (uint16_t *)0x0) {
      puVar5 = (uint16_t *)0x0;
    }
    else {
      puStack_34 = puVar5;
      if ((puVar5 != (uint16_t *)0x0) ||
         (puStack_34 = (uint16_t *)heap_alloc((void *)0x54), puStack_34 != (uint16_t *)0x0)) {
        puVar6 = puStack_34;
        if ((puStack_34 != (uint16_t *)0x0) ||
           (puVar6 = (uint16_t *)heap_alloc((void *)0x34), puVar6 != (uint16_t *)0x0)) {
          *puVar6 = 0;
          puVar6[1] = 0;
          puVar6[2] = 0;
          puVar6[3] = 0;
          puVar6[4] = 0;
          puVar6[5] = 0;
          puVar6[6] = 0;
          puVar6[7] = 0;
          puVar6[8] = 0;
          puVar6[9] = 0;
          puVar6[10] = 0;
          puVar6[0xb] = 0;
          puVar6[0xc] = 0;
          puVar6[0xd] = 0;
          puVar6[0xe] = 0;
          puVar6[0xf] = 0;
          puVar6[0x10] = 0;
          puVar6[0x11] = 0;
          puVar6[0x12] = 0;
          *(uint8_t *)(puVar6 + 0x13) = 0;
          *(uint8_t *)((int)puVar6 + 0x27) = 0;
          *(uint8_t *)(puVar6 + 0x14) = 0;
          *(uint8_t *)((int)puVar6 + 0x29) = 0;
          *(uint8_t *)(puVar6 + 0x15) = 0;
          *(uint8_t *)((int)puVar6 + 0x2b) = 0;
          *(uint8_t *)(puVar6 + 0x16) = 0;
          *(uint8_t *)((int)puVar6 + 0x2d) = 0;
          *(uint8_t *)(puVar6 + 0x17) = 0;
          *(uint8_t *)((int)puVar6 + 0x2f) = 0;
          *(uint8_t *)(puVar6 + 0x18) = 0;
          *(uint8_t *)((int)puVar6 + 0x31) = 0;
          *(uint8_t *)(puVar6 + 0x19) = 0;
        }
        puStack_34[0x1a] = 0;
        puStack_34[0x1b] = 0;
        *(uint32_t *)(puStack_34 + 0x1c) = 0;
        *(uint32_t *)(puStack_34 + 0x1e) = 0;
        *(uint32_t *)(puStack_34 + 0x20) = 0;
        *(uint32_t *)(puStack_34 + 0x22) = 0;
        *(uint32_t *)(puStack_34 + 0x24) = 0;
        *(uint32_t *)(puStack_34 + 0x26) = 0;
        *(uint8_t *)(puStack_34 + 0x28) = 0;
      }
    }
    param_1->field_0x828 = (uintptr_t)(puVar5);
    puVar2 = (uint32_t *)heap_alloc((void *)0x28);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0x28), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 2;
        puVar3[1] = 0;
        *(uint8_t *)(puVar3 + 2) = 0;
        *(uint16_t *)((int)puVar3 + 10) = 0;
        *(uint16_t *)(puVar3 + 3) = 0;
        *(uint16_t *)((int)puVar3 + 0xe) = 0;
        puVar3[4] = 0;
        *(uint16_t *)(puVar3 + 5) = 0;
        puVar3[6] = 0;
        puVar3[7] = 0;
        puVar3[8] = 0;
        puVar3[9] = 0;
      }
    }
    param_1->field_0x830 = (uintptr_t)(puVar2);
    puVar2 = (uint32_t *)heap_alloc((void *)0xc);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0xc), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 0;
        puVar3[1] = 0;
        puVar3[2] = 0;
      }
    }
    param_1->field_0x834 = (uintptr_t)(puVar2);
    pcVar7 = (cls_105fa8e4 *)heap_alloc((void *)0x5c);
    if (pcVar7 == (cls_105fa8e4 *)0x0) {
      pcVar7 = (cls_105fa8e4 *)0x0;
    }
    else {
      cls_105fa8e4_new(pcVar7);
    }
    param_1->field_0x838 = (int)pcVar7;
    puVar2 = (uint32_t *)heap_alloc((void *)0x10);
    if (puVar2 == (uint32_t *)0x0) {
      puVar2 = (uint32_t *)0x0;
    }
    else {
      puVar3 = puVar2;
      if ((puVar2 != (uint32_t *)0x0) ||
         (puVar3 = (uint32_t *)heap_alloc((void *)0x10), puVar3 != (uint32_t *)0x0)) {
        *puVar3 = 0;
        *(uint16_t *)(puVar3 + 1) = 0;
        *(uint16_t *)((int)puVar3 + 6) = 0;
        puVar3[2] = 0;
        *(uint8_t *)(puVar3 + 3) = 0;
        *(uint8_t *)((int)puVar3 + 0xd) = 0;
        *(uint8_t *)((int)puVar3 + 0xe) = 1;
      }
    }
    param_1->field_0x83c = (uintptr_t)(puVar2);
    uVar1 = 0;
    do {
      iVar4 = uVar1 * 2;
      *(uint16_t *)((int)&param_1->field_0x67c + iVar4) = 0;
      uVar1 = uVar1 + 1 & 0xffff;
      *(uint16_t *)((int)&param_1->field_0x686 + iVar4) = 0;
    } while (uVar1 < 5);
    param_1->field_0x60c = (int)((uint32_t *)param_1->field_0x7f8 + 0x48);
    param_1->field_0x610 = (int)((uint32_t *)param_1->field_0x7f8 + 0xf);
    param_1->field_0x614 = param_1->field_0x828;
    ((uint32_t *)(param_1->field_0x7f8))[0x36] = param_1->field_0x838;
    *(uint32_t *)(param_1->field_0x7e8) = param_1->field_0x7ec;
    ((uint32_t *)(param_1->field_0x7e8))[1] = param_1->field_0x7f0;
    *(uint32_t **)(param_1->field_0x804 + 0x18) = &param_1->field_0x880;
    *(uint32_t **)(param_1->field_0x804 + 0x20) = (uint32_t *)((uintptr_t)(param_1->field_0x818));
    *(uint32_t **)(param_1->field_0x804 + 0x24) = (uint32_t *)((uintptr_t)(param_1->field_0x81c));
    *(uint32_t **)(param_1->field_0x804 + 0x28) = (uint32_t *)((uintptr_t)(param_1->field_0x820));
    *(uint32_t **)(param_1->field_0x804 + 0x2c) = (uint32_t *)((uintptr_t)(param_1->field_0x824));
  }
  return param_1;
}

/* @k10d destroy_ui_screen_object @ 0x1050e3de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1050e3f0) overlaps instruction at (ram,0x1050e3ee)
    */

void destroy_ui_screen_object(int param_1,uint param_2)

{
  int iVar1;
  
  if (param_1 != 0) {
    *(void **)(param_1 + 0x8d4) = &test_mode_screen_vtable;
    iVar1 = *(int *)(param_1 + 0x7e4);
    if (iVar1 != 0) {
      free_heap_if_flag_set_10513050(iVar1 + 0x60,2);
      heap_free((void *)iVar1);
    }
    if (*(int *)(param_1 + 0x7e8) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x7e8));
    }
    if (*(int *)(param_1 + 0x7ec) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x7ec));
    }
    if (*(int *)(param_1 + 0x7f0) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x7f0));
    }
    if (*(int *)(param_1 + 0x7f4) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x7f4));
    }
    iVar1 = *(int *)(param_1 + 0x7f8);
    if (iVar1 != 0) {
      free_heap_if_flag_set_10512dfa(iVar1 + 0x2170,2);
      free_heap_if_flag_set_10512ed0(iVar1 + 0x120,2);
      free_heap_if_flag_set_10512ce0(iVar1 + 0xe4,2);
      free_heap_if_flag_set_10512c6e(iVar1 + 0x80,2);
      free_heap_if_flag_set_10512da6(iVar1 + 0x60,2);
      free_heap_if_flag_set_10512d3a(iVar1 + 0x3c,2);
      heap_free((void *)iVar1);
    }
    if (*(int *)(param_1 + 0x7fc) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x7fc));
    }
    if (*(int *)(param_1 + 0x800) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x800));
    }
    if (*(int *)(param_1 + 0x804) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x804));
    }
    iVar1 = *(int *)(param_1 + 0x808);
    if (iVar1 != 0) {
      free_heap_if_flag_set_10512f40(iVar1 + 0xac,2);
      free_heap_if_flag_set_10512f40(iVar1 + 0x74,2);
      free_heap_if_flag_set_10512f40(iVar1 + 0x3c,2);
      free_heap_if_flag_set_10512f40(iVar1 + 4,2);
      heap_free((void *)iVar1);
    }
    iVar1 = *(int *)(param_1 + 0x80c);
    if (iVar1 != 0) {
      free_heap_if_flag_set_10512f40(iVar1 + 0xac,2);
      free_heap_if_flag_set_10512f40(iVar1 + 0x74,2);
      free_heap_if_flag_set_10512f40(iVar1 + 0x3c,2);
      free_heap_if_flag_set_10512f40(iVar1 + 4,2);
      heap_free((void *)iVar1);
    }
    iVar1 = *(int *)(param_1 + 0x810);
    if (iVar1 != 0) {
      free_heap_if_flag_set_10512f40(iVar1 + 0xac,2);
      free_heap_if_flag_set_10512f40(iVar1 + 0x74,2);
      free_heap_if_flag_set_10512f40(iVar1 + 0x3c,2);
      free_heap_if_flag_set_10512f40(iVar1 + 4,2);
      heap_free((void *)iVar1);
    }
    iVar1 = *(int *)(param_1 + 0x814);
    if (iVar1 != 0) {
      free_heap_if_flag_set_10512f40(iVar1 + 0xac,2);
      free_heap_if_flag_set_10512f40(iVar1 + 0x74,2);
      free_heap_if_flag_set_10512f40(iVar1 + 0x3c,2);
      free_heap_if_flag_set_10512f40(iVar1 + 4,2);
      heap_free((void *)iVar1);
    }
    if (*(int *)(param_1 + 0x818) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x818));
    }
    if (*(int *)(param_1 + 0x81c) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x81c));
    }
    if (*(int *)(param_1 + 0x820) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x820));
    }
    if (*(int *)(param_1 + 0x824) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x824));
    }
    if (*(int *)(param_1 + 0x828) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x828));
    }
    if (*(int *)(param_1 + 0x830) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x830));
    }
    if (*(int *)(param_1 + 0x834) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x834));
    }
    if (*(int *)(param_1 + 0x838) != 0) {
      iVar1 = *(int *)(*(int *)(param_1 + 0x838) + 0x58);
      (((vtbl_entry*)(iVar1))[1].fn)(*(int *)(param_1 + 0x838) + (int)*(short *)(iVar1 + 8),3);
    }
    if (*(int *)(param_1 + 0x83c) != 0) {
      heap_free((void *)*(int *)(param_1 + 0x83c));
    }
    release_heap_backed_struct(param_1 + 0x880,2);
    delete_object_and_members((uint32_t *)(param_1 + 0x148),2);
    virtual_destructor_free_10428222((char *)(param_1 + 8),2);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d test_mode_state_init @ 0x1050e732
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_state_structure)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a large state structure by zeroing most fields and setting specific
 *   defaults.
 * summary:
 *   The function takes a pointer to a structure and performs extensive initialization. It
 *   sets numerous fields to zero, initializes specific 16-bit fields to 0x100 (256), and
 *   sets a field at offset 0x692 to 3. It also calls two other functions,
 *   zero_eight_words_at_offsets and copy_four_words_from_offset_0x10, to initialize sub-
 *   structures at offsets 0x52 and 0x220 respectively. The structure appears to be a
 *   complex state object, possibly related to a specific subsystem, but the exact role is
 *   not determinable from the code alone.
 * @end */

__attribute__((noinline, noipa)) void test_mode_state_init(uint32_t *param_1)

{
  uint uVar1;
  int iVar2;
  
                    /* Test mode state object initializer. Zeros most fields, sets defaults (0x100
                       for some ushort fields), calls (char*)FUN_10506998 + FUN_104f48e4 for sub-objects.
                        */
  *param_1 = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  *(uint8_t *)(param_1 + 10) = 0;
  *(uint8_t *)((int)param_1 + 0x29) = 0;
  *(uint8_t *)((int)param_1 + 0x2a) = 1;
  *(uint8_t *)((int)param_1 + 0x2b) = 0;
  *(uint8_t *)(param_1 + 0xb) = 0;
  *(uint8_t *)((int)param_1 + 0x2d) = 0;
  *(uint8_t *)((int)param_1 + 0x2e) = 0;
  *(uint8_t *)((int)param_1 + 0x2f) = 0;
  *(uint8_t *)(param_1 + 0xc) = 0;
  param_1[0xd] = 0;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  param_1[0x12] = 0;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  param_1[0x17] = 0;
  param_1[0x1c] = 0;
  param_1[0x1e] = 0;
  param_1[0x21] = 0;
  param_1[0x22] = 0;
  param_1[0x23] = 0;
  param_1[0x24] = 0;
  param_1[0x25] = 0;
  param_1[0x26] = 0;
  param_1[0x27] = 0;
  param_1[0x28] = 0;
  param_1[0x29] = 0;
  param_1[0x2b] = 0;
  param_1[0x2c] = 0;
  param_1[0x2d] = 0;
  param_1[0x2e] = 0;
  param_1[0x2f] = 0;
  param_1[0x30] = 0;
  param_1[0x31] = 0;
  param_1[0x32] = 0;
  param_1[0x33] = 0;
  param_1[0x34] = 0;
  param_1[0x35] = 0;
  param_1[0x36] = 0;
  param_1[0x37] = 0;
  param_1[0x38] = 0;
  param_1[0x39] = 0;
  param_1[0x3a] = 0;
  param_1[0x3b] = 0;
  param_1[0x3c] = 0;
  *(uint16_t *)(param_1 + 0x45) = 0x100;
  *(uint16_t *)((int)param_1 + 0x116) = 0x100;
  *(uint16_t *)(param_1 + 0x46) = 0x100;
  *(uint16_t *)((int)param_1 + 0x11a) = 0x100;
  uVar1 = 0;
  *(uint16_t *)(param_1 + 0x47) = 0;
  *(uint16_t *)((int)param_1 + 0x11e) = 0;
  *(uint16_t *)(param_1 + 0x48) = 0;
  *(uint16_t *)((int)param_1 + 0x122) = 0;
  *(uint16_t *)(param_1 + 0x49) = 0;
  *(uint16_t *)((int)param_1 + 0x126) = 0;
  param_1[0x4b] = 0;
  param_1[0x4c] = 0;
  param_1[0x4d] = 0;
  param_1[0x4e] = 0;
  param_1[0x4f] = 0;
  param_1[0x50] = 0;
  param_1[0x51] = 0;
  *(uint16_t *)(param_1 + 0x19e) = 0;
  *(uint16_t *)((int)param_1 + 0x67a) = 0;
  do {
    iVar2 = uVar1 * 2;
    *(uint16_t *)((int)param_1 + iVar2 + 0x67c) = 0;
    uVar1 = uVar1 + 1 & 0xffff;
    *(uint16_t *)((int)param_1 + iVar2 + 0x686) = 0;
  } while (uVar1 < 5);
  *(uint16_t *)(param_1 + 0x1a4) = 0;
  *(uint16_t *)((int)param_1 + 0x692) = 3;
  param_1[0x1a6] = 0;
  param_1[0x1a7] = 0;
  param_1[0x1a8] = 0;
  *(uint8_t *)(param_1 + 0x1a9) = 0;
  *(uint8_t *)((int)param_1 + 0x6a5) = 0;
  *(uint16_t *)((int)param_1 + 0x6a6) = 0;
  *(uint16_t *)(param_1 + 0x1aa) = 0;
  *(uint16_t *)((int)param_1 + 0x6aa) = 0;
  *(uint16_t *)(param_1 + 0x1ab) = 0;
  param_1[0x1ac] = 0;
  param_1[0x1ad] = 0;
  *(uint8_t *)(param_1 + 0x1ae) = 0;
  *(uint8_t *)((int)param_1 + 0x6b9) = 0;
  param_1[0x1af] = 0;
  param_1[0x1b0] = 0;
  param_1[0x1b1] = 0;
  param_1[0x1b2] = 0;
  param_1[0x232] = 0;
  *(uint16_t *)(param_1 + 0x233) = 0x100;
  *(uint16_t *)((int)param_1 + 0x8ce) = 0x100;
  *(uint16_t *)(param_1 + 0x234) = 0x100;
  *(uint16_t *)((int)param_1 + 0x8d2) = 0x100;
  zero_eight_words_at_offsets(param_1 + 0x52);
  copy_four_words_from_offset_0x10(param_1 + 0x220);
  *(uint8_t *)(param_1 + 0x231) = 0;
  *(uint8_t *)((int)param_1 + 0x8c5) = 0;
  *(uint8_t *)(param_1[0x1fe] + 0xc0) = 0;
  *(uint8_t *)(param_1[0x1fe] + 0xc1) = 0;
  *(uint8_t *)(param_1[0x1fe] + 0xe1) = 0;
  *(uint8_t *)(param_1[0x1fa] + 8) = 0;
  *(uint8_t *)(param_1[0x1fa] + 9) = 0;
  return;
}

/* @k10d set_object_field_0x20 @ 0x1050e952
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Stores a pointer at offset 0x20 and zeroes the following 32-bit field at offset 0x24 of
 *   a structure.
 * summary:
 *   The function takes a structure pointer in param_1 and a value pointer in param_2. It
 *   writes param_2 to the field at offset 0x20 and sets the field at offset 0x24 to 0. No
 *   other side effects or callees are present.
 * @end */

void set_object_field_0x20(int param_1,void *param_2)

{
  *(void **)(param_1 + 0x20) = param_2;
  *(uint32_t *)(param_1 + 0x24) = 0;
  return;
}

/* @k10d find_index_in_ushort_array @ 0x1050e95e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * @end */

uint32_t find_index_in_ushort_array(void *param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = 0;
  do {
    if (*(ushort *)(*(int *)((int)param_1 + 0x20) + iVar1) == param_2) {
      *(int *)((int)param_1 + 0x24) = iVar2;
      return 1;
    }
    iVar1 = iVar1 + 2;
    iVar2 = iVar2 + 1;
  } while (iVar1 < 0xa0);
  return 0;
}

/* @k10d dispatch_state_change_virtual @ 0x1050e986
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual handlers for state transitions and updates the state field.
 * summary:
 *   Checks if the current state (offset 0x34) matches two specific target states (0x44 and
 *   0x40). If a match is found, it calls a virtual function via a vtable pointer at offset
 *   0x8d4, passing the adjusted object pointer and param_2. Finally, it sets the state
 *   field at offset 0x34 to param_2.
 * @end */

__attribute__((noinline, noipa)) void dispatch_state_change_virtual(int param_1,uint32_t param_2)

{
  if (*(int *)(param_1 + 0x34) == *(int *)(param_1 + 0x44)) {
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[6].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[6].adj + param_1,param_2);
  }
  if (*(int *)(param_1 + 0x34) == *(int *)(param_1 + 0x40)) {
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[5].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[5].adj + param_1,param_2);
  }
  *(uint32_t *)(param_1 + 0x34) = param_2;
  return;
}

/* @k10d FUN_1050e9e0 @ 0x1050e9e0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 271_test_mode_manager (address-natural: after dispatch_state_change_virtual 0x1050e986)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_set_field_0x38(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x38) = param_2;
  return;
}

/* @k10d update_three_offsets_from_base @ 0x1050e9e6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Stores param_2 at offset 0x3c and computes three new values via align_down_to_32_bytes,
 *   storing them at offsets 0x84, 0x90, and 0x94.
 * summary:
 *   The function writes param_2 to the object at offset 0x3c. It then calls
 *   align_down_to_32_bytes three times with the object pointer and a computed address (base
 *   + param_2, then previous result + offset 0x104, then previous result + offset 0x110).
 *   The results are stored sequentially at offsets 0x84, 0x90, and 0x94. The specific role
 *   of align_down_to_32_bytes is unknown, but the pattern suggests updating a chain of
 *   pointers or offsets within a data structure.
 * @end */

void update_three_offsets_from_base(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  *(int *)(param_1 + 0x3c) = param_2;
  iVar1 = align_down_to_32_bytes(param_1,*(int *)(param_1 + 0x80) + param_2);
  *(int *)(param_1 + 0x84) = iVar1;
  iVar1 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x104));
  *(int *)(param_1 + 0x90) = iVar1;
  uVar2 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x110));
  *(uint32_t *)(param_1 + 0x94) = uVar2;
  return;
}

/* @k10d init_struct_offsets_with_helper @ 0x1050ea3a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * @end */

void init_struct_offsets_with_helper(int param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  *(uint32_t *)(param_1 + 0x40) = param_2;
  iVar1 = align_down_to_32_bytes((uint32_t)param_1, (uint32_t)param_2);
  *(int *)(param_1 + 0x88) = iVar1;
  iVar1 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x104));
  *(int *)(param_1 + 0x98) = iVar1;
  uVar2 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x110));
  *(uint32_t *)(param_1 + 0x9c) = uVar2;
  return;
}

/* @k10d store_two_fields_in_struct @ 0x1050ea86
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Writes param_2 to offset 0x44 and the return value of align_down_to_32_bytes to offset
 *   0xec of the object pointed to by param_1.
 * summary:
 *   The function performs two simple 32-bit stores into a structure. It first stores the
 *   second argument at offset 0x44, then calls align_down_to_32_bytes and stores its return
 *   value at offset 0xec. No other operations, loops, or side effects are visible.
 * @end */

void store_two_fields_in_struct(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  *(uint32_t *)(param_1 + 0x44) = param_2;
  uVar1 = align_down_to_32_bytes((uint32_t)param_1, (uint32_t)param_2);
  *(uint32_t *)(param_1 + 0xec) = uVar1;
  return;
}

/* @k10d update_three_offset_fields @ 0x1050eaa2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Stores param_2 at offset 0x48 and computes three dependent values via
 *   align_down_to_32_bytes into offsets 0x8c, 0xa0, and 0xa4.
 * summary:
 *   The function writes the second argument to the object at offset 0x48. It then calls
 *   align_down_to_32_bytes three times, each time passing the object and a sum of the
 *   previous result (or initial field at 0x80) with fields at 0x104 and 0x110. The results
 *   are stored sequentially at offsets 0x8c, 0xa0, and 0xa4. The specific role of
 *   align_down_to_32_bytes is unknown, so the operation is described mechanically as a
 *   chain of dependent calculations.
 * @end */

void update_three_offset_fields(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  *(int *)(param_1 + 0x48) = param_2;
  iVar1 = align_down_to_32_bytes(param_1,*(int *)(param_1 + 0x80) + param_2);
  *(int *)(param_1 + 0x8c) = iVar1;
  iVar1 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x104));
  *(int *)(param_1 + 0xa0) = iVar1;
  uVar2 = align_down_to_32_bytes(param_1,iVar1 + *(int *)(param_1 + 0x110));
  *(uint32_t *)(param_1 + 0xa4) = uVar2;
  return;
}

/* @k10d store_param_and_call_virtual_slot @ 0x1050eaf6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * @end */

void store_param_and_call_virtual_slot(int param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  *(uint32_t *)(param_1 + 0x4c) = param_2;
  uVar1 = align_down_to_32_bytes((uint32_t)(param_1)/* B-3: stock r4 = param_1 */, (uint32_t)param_2);
  *(uint32_t *)(param_1 + 0xa8) = uVar1;
  (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[25].fn)
            (*(short *)(*(int *)(param_1 + 0x8d4) + 200) + param_1);
  return;
}

/* @k10d set_field_and_invoke_virtual_1050eb28 @ 0x1050eb28
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * @end */

void ae_pipe_set_field_0x50_and_vcall51(int param_1,int param_2)

{
  *(int *)(param_1 + 0x50) = param_2;
  if (param_2 != 0) {
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[51].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[51].adj + param_1,param_2);
  }
  return;
}

/* @k10d set_field_and_invoke_virtual_1050eb50 @ 0x1050eb50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void ae_pipe_set_field_0x54_and_vcall52(int param_1,int param_2)

{
  *(int *)(param_1 + 0x54) = param_2;
  if (param_2 != 0) {
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[52].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[52].adj + param_1,param_2);
  }
  return;
}

/* @k10d FUN_1050eb78 @ 0x1050eb78
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 102 bytes)
 * unit: 271_test_mode_manager (address-natural: after set_field_and_invoke_virtual_1050eb50 0x1050eb50)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) void ae_pipe_init_plane_desc_0x758(int param_1,uint32_t param_2)

{
  uint uVar1;
  
  *(uint32_t *)(param_1 + 0x58) = param_2;
  uVar1 = (uint)*(ushort *)(param_1 + 0x850) * (uint)*(ushort *)(param_1 + 0x852);
  *(uint32_t *)(param_1 + 0x758) = 2;
  *(uint32_t *)(param_1 + 0x75c) = *(uint32_t *)(param_1 + 0x58);
  *(uint *)(param_1 + 0x760) = *(int *)(param_1 + 0x58) + uVar1;
  *(uint *)(param_1 + 0x764) = *(int *)(param_1 + 0x58) + uVar1 + (uVar1 >> 2);
  *(uint16_t *)(param_1 + 0x768) = *(uint16_t *)(param_1 + 0x850);
  *(uint16_t *)(param_1 + 0x76a) = *(uint16_t *)(param_1 + 0x852);
  *(uint16_t *)(param_1 + 0x76c) = *(uint16_t *)(param_1 + 0x850);
  *(uint16_t *)(param_1 + 0x76e) = 0;
  *(uint16_t *)(param_1 + 0x770) = 0;
  return;
}

/* @k10d FUN_1050ebde @ 0x1050ebde
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 271_test_mode_manager (address-natural: after FUN_1050eb78 0x1050eb78)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_set_field_0x5c(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x5c) = param_2;
  return;
}

/* @k10d init_buffer_struct_with_offsets @ 0x1050ebe4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * @end */

void init_buffer_struct_with_offsets(int param_1,uint32_t *param_2)

{
  ushort uVar1;
  uint16_t uVar2;
  uint16_t uVar3;
  int iVar4;
  uint uVar5;
  uint32_t uVar6;
  int iVar7;
  cls_1059e05c cStack_c;
  
  *(uint32_t *)(param_1 + 0xf4) = *param_2;
  *(uint32_t *)(param_1 + 0xf8) = param_2[1];
  uVar1 = *(ushort *)(param_2 + 2);
  *(ushort *)(param_1 + 0xfc) = uVar1;
  *(uint16_t *)(param_1 + 0xfe) = *(uint16_t *)((int)param_2 + 10);
  iVar7 = (uint)uVar1 * (uint)*(ushort *)(param_2 + 3);
  *(ushort *)(param_1 + 0x100) = *(ushort *)(param_2 + 3);
  *(int *)(param_1 + 0x104) = iVar7;
  uVar2 = *(uint16_t *)(param_2 + 6);
  *(uint16_t *)(param_1 + 0x108) = uVar2;
  uVar3 = *(uint16_t *)((int)param_2 + 0x1a);
  *(uint16_t *)(param_1 + 0x10a) = uVar3;
  *(uint16_t *)(param_1 + 0x10c) = *(uint16_t *)((int)param_2 + 0xe);
  *(uint16_t *)(param_1 + 0x10e) = *(uint16_t *)(param_2 + 4);
  iVar4 = param_2[5];
  *(int *)(param_1 + 0x110) = iVar4;
  *(uint16_t *)(param_1 + 0x128) = uVar2;
  *(uint16_t *)(param_1 + 0x12a) = uVar3;
  iVar4 = iVar4 * 2 + iVar7;
  *(int *)(param_1 + 100) = iVar4 + 0x80;
  *(uint32_t *)(param_1 + 0x80) = 0x600;
  uVar5 = iVar4 + 0x680;
  *(uint *)(param_1 + 100) = uVar5;
  *(uint *)(param_1 + 0x60) = iVar7 + 0x80U;
  if (iVar7 + 0x80U < uVar5) {
    uVar6 = *(uint32_t *)(param_1 + 100);
    iVar7 = 0x60;
  }
  else {
    uVar6 = *(uint32_t *)(param_1 + 0x60);
    iVar7 = 100;
  }
  *(uint32_t *)(iVar7 + param_1) = uVar6;
  *(uint *)(param_1 + 0x68) =
       (uint)*(ushort *)(param_1 + 0x10e) * 10 * (uint)*(ushort *)(param_1 + 0x10c) +
       (uint)*(ushort *)(param_1 + 0x10c) * (uint)*(ushort *)(param_1 + 0x10e) * 8 + 0x100;
  uVar1 = *(ushort *)(param_1 + 0x108);
  *(uint *)(param_1 + 0x7c) = (uint)uVar1 << 5;
  iVar7 = (uint)*(ushort *)(param_1 + 0x10a) * (uint)uVar1 * 2;
  *(int *)(param_1 + 0x6c) = iVar7;
  iVar7 = iVar7 + (uint)*(ushort *)(param_1 + 0x848) * (uint)*(ushort *)(param_1 + 0x84a) * 2;
  *(int *)(param_1 + 0x6c) = iVar7;
  *(uint *)(param_1 + 0x6c) =
       iVar7 + (uint)*(ushort *)(param_1 + 0x84c) * (uint)*(ushort *)(param_1 + 0x84e) * 2 +
       (uint)uVar1 * 0x60 + 0x300;
  cls_1059e05c_new(&cStack_c);
  iVar7 = lookup_table_value_minus_offset(&cStack_c,0,0);
  *(int *)(param_1 + 0x130) = iVar7;
  iVar7 = iVar7 + *(int *)(param_1 + 0x858) + *(int *)(param_1 + 0x860);
  *(int *)(param_1 + 0x70) = iVar7;
  iVar7 = iVar7 + *(int *)(param_1 + 0x868) + 0xc0;
  *(int *)(param_1 + 0x70) = iVar7;
  iVar7 = iVar7 + *(int *)(param_1 + 0x86c);
  *(int *)(param_1 + 0x70) = iVar7;
  *(int *)(param_1 + 0x74) = iVar7;
  *(int *)(param_1 + 0x82c) = *(int *)(param_1 + 0x7e4) + 0x60;
  iVar7 = media_root_mgr_get_instance();
  iVar4 = **(int **)(iVar7 + 8);
  uVar6 = (((vtbl_entry*)(iVar4))[6].fn)((int)*(int **)(iVar7 + 8) + (int)((vtbl_entry*)(iVar4))[6].adj,0);
  *(uint32_t *)(param_1 + 0x870) = uVar6;
  iVar7 = media_root_mgr_get_instance();
  iVar4 = **(int **)(iVar7 + 8);
  uVar6 = (((vtbl_entry*)(iVar4))[6].fn)((int)*(int **)(iVar7 + 8) + (int)((vtbl_entry*)(iVar4))[6].adj,1);
  *(uint32_t *)(param_1 + 0x874) = uVar6;
  iVar7 = media_root_mgr_get_instance();
  iVar4 = **(int **)(iVar7 + 8);
  uVar6 = (((vtbl_entry*)(iVar4))[6].fn)((int)*(int **)(iVar7 + 8) + (int)((vtbl_entry*)(iVar4))[6].adj,2);
  *(uint32_t *)(param_1 + 0x878) = uVar6;
  iVar7 = media_root_mgr_get_instance();
  iVar4 = **(int **)(iVar7 + 8);
  uVar6 = (((vtbl_entry*)(iVar4))[6].fn)((int)*(int **)(iVar7 + 8) + (int)((vtbl_entry*)(iVar4))[6].adj,3);
  *(uint32_t *)(param_1 + 0x87c) = uVar6;
  uVar6 = get_sysparam_store_instance();
  iVar7 = get_sysparam_store_byte((void*)(uVar6),0);
  if (iVar7 != 0) {
    allocate_four_buffer_blocks((int *)(param_1 + 0x880));
  }
  virtual_destructor_free_104266ce((void*)(&cStack_c),2);
  return;
}

/* @k10d test_item_dispatch_capture @ 0x1050ee3c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed configure_test_shot_params)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Initializes test-shot configuration fields and computes derived exposure/metering
 *   values based on mode flags.
 * summary:
 *   The function resets a block of flags at offset 0x28 and initializes a sub-structure at
 *   0x148 via test_mode_state_reset. It dispatches on param_2 to set a mode index, then
 *   performs a series of arithmetic operations on fields at offsets 0x70, 0x69c, and 0x6a0,
 *   likely calculating exposure or metering parameters. It invokes six virtual methods on
 *   an object pointer at 0x8d4 and copies four values from a structure at 0x2ac to a
 *   destination at 0x7f8.
 * @end */

void test_item_dispatch_capture(int param_1,uint32_t param_2, uint32_t param_3)
{
  uint8_t uVar1;
  uint32_t uVar2;
  char cVar4;
  uint16_t uVar3;
  uint32_t uVar5;
  int iVar6;
  int iVar7;
  
                    /* TEST MODE dispatcher: switches on r5 (0-5) via jump table @0x105d5fe8.
                       0=CAPTURE, 1=SYSTEM, 2=AF, 3=STRINGS DISP, 4=AF Area, 5=Focus Corr. Calls
                       test_mode_state_init + exposure_cfg_loader(mode,(int *)(uint32_t)param_2,(uint32_t)param_3), then common tail: zeros
                       state bytes, 6 vtable calls, frame geom calc, sensor arm. */
  *(uint8_t *)(param_1 + 0x6b8) = 0;
  switch(param_2) {
  case 0:
    test_mode_state_reset((char *)(param_1 + 0x148));
    uVar2 = test_mode_config_singleton();
    uVar5 = 0;
    break;
  case 1:
    test_mode_state_reset((char *)(param_1 + 0x148));
    uVar2 = test_mode_config_singleton();
    uVar5 = 2;
    break;
  case 2:
    test_mode_state_reset((char *)(param_1 + 0x148));
    uVar2 = test_mode_config_singleton();
    uVar5 = 3;
    break;
  case 3:
    test_mode_state_reset((char *)(param_1 + 0x148));
    uVar2 = test_mode_config_singleton();
    uVar5 = 4;
    break;
  case 4:
    uVar2 = test_mode_config_singleton();
    exposure_cfg_loader(uVar2,(int *)(param_1 + 0x148),5);
    uVar1 = 1;
    *(uint8_t *)(param_1 + 0x6b8) = 1;
    goto LAB_1050ef36;
  case 5:
    test_mode_state_reset((char *)(param_1 + 0x148));
    uVar2 = test_mode_config_singleton();
    uVar5 = 6;
    break;
  default:
    test_mode_state_reset((char *)(param_1 + 0x148));
    uVar2 = test_mode_config_singleton();
    uVar5 = 0;
  }
  exposure_cfg_loader(uVar2,(int *)(param_1 + 0x148),uVar5);
  uVar1 = *(uint8_t *)(param_1 + 0x6b8);
LAB_1050ef36:
  *(uint8_t *)(param_1 + 0x654) = uVar1;
  *(uint8_t *)(param_1 + 0x28) = 0;
  *(uint8_t *)(param_1 + 0x29) = 0;
  *(uint8_t *)(param_1 + 0x2a) = 0;
  *(uint8_t *)(param_1 + 0x2b) = 0;
  *(uint8_t *)(param_1 + 0x2c) = 0;
  *(uint8_t *)(param_1 + 0x2d) = 0;
  *(uint8_t *)(param_1 + 0x2e) = 0;
  *(uint8_t *)(param_1 + 0x2f) = 0;
  *(uint8_t *)(param_1 + 0x30) = 0;
  *(uint8_t *)(param_1 + 0x694) = 0;
  cVar4 = settings_getter(param_1 + 0x2ac,0xc2);
  *(bool *)(param_1 + 0x695) = cVar4 == '\0';
  *(uint8_t *)(param_1 + 0x6a4) = 1;
  *(uint8_t *)(param_1 + 0x6a5) = 0;
  (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[46].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[46].adj + param_1);
  (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[44].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[44].adj + param_1);
  (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[45].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[45].adj + param_1);
  (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[47].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[47].adj + param_1);
  (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[48].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[48].adj + param_1);
  (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[50].fn)
            (*(short *)(*(int *)(param_1 + 0x8d4) + 400) + param_1);
  if ((*(char *)(param_1 + 0x2a) == '\0') && (*(char *)(param_1 + 0x2b) == '\x01')) {
    *(int *)(param_1 + 0x70) =
         *(int *)(param_1 + 0x858) + *(int *)(param_1 + 0x868) + *(int *)(param_1 + 0x860);
  }
  else if ((*(char *)(param_1 + 0x2a) == '\x01') && (*(char *)(param_1 + 0x2b) == '\x01')) {
    iVar7 = *(int *)(param_1 + 0x858) + *(int *)(param_1 + 0x130) + *(int *)(param_1 + 0x860);
    *(int *)(param_1 + 0x70) = iVar7;
    *(int *)(param_1 + 0x70) = iVar7 + *(int *)(param_1 + 0x868);
  }
  else {
    *(int *)(param_1 + 0x70) =
         *(int *)(param_1 + 0x858) + *(int *)(param_1 + 0x130) + *(int *)(param_1 + 0x860);
  }
  iVar7 = *(int *)(param_1 + 0x70) + 0xc0;
  *(int *)(param_1 + 0x70) = iVar7;
  *(int *)(param_1 + 0x70) = iVar7 + *(int *)(param_1 + 0x86c);
  if (((*(char *)(param_1 + 0x2a) == '\x01') && (*(char *)(param_1 + 0x2b) == '\x01')) &&
     (iVar7 = compare_two_short_pairs_10511af8(param_1), iVar7 == 1)) {
    *(uint8_t *)(param_1 + 0x2e) = 1;
    *(uint *)(param_1 + 0x78) =
         (uint)*(ushort *)(param_1 + 0x126) * (uint)*(ushort *)(param_1 + 0x124) * 2 + 0x40;
  }
  if (*(char *)(param_1 + 0x695) == '\0') {
    *(int *)(param_1 + 0x69c) =
         *(int *)(param_1 + 0x130) + *(int *)(param_1 + 0x874) + *(int *)(param_1 + 0x85c);
  }
  else {
    *(int *)(param_1 + 0x69c) =
         *(int *)(param_1 + 0x130) + *(int *)(param_1 + 0x870) + *(int *)(param_1 + 0x85c);
  }
  if (*(char *)(param_1 + 0x694) == '\0') {
    *(int *)(param_1 + 0x6a0) =
         *(int *)(param_1 + 0x85c) + *(int *)(param_1 + 0x104) +
         *(int *)(param_1 + 0x864) + *(int *)(param_1 + 0x878);
  }
  else {
    *(int *)(param_1 + 0x6a0) =
         *(int *)(param_1 + 0x86c) + *(int *)(param_1 + 0x104) +
         *(int *)(param_1 + 0x864) + *(int *)(param_1 + 0x87c);
  }
  *(uint32_t *)(param_1 + 0x698) = 0;
  if (*(char *)(param_1 + 0x2c) != '\0') {
    *(uint *)(param_1 + 0x69c) = *(int *)(param_1 + 0x69c) * (uint)*(ushort *)(param_1 + 0x67a);
  }
  if (*(char *)(param_1 + 0x2a) != '\0') {
    *(int *)(param_1 + 0x698) = *(int *)(param_1 + 0x698) + *(int *)(param_1 + 0x69c);
  }
  if (*(char *)(param_1 + 0x2b) != '\0') {
    *(int *)(param_1 + 0x698) = *(int *)(param_1 + 0x698) + *(int *)(param_1 + 0x6a0);
  }
  iVar7 = *(int *)(param_1 + 0x25c);
  iVar7 = (((vtbl_entry*)(iVar7))[3].fn)(param_1 + 0x25c + (int)((vtbl_entry*)(iVar7))[3].adj,9);
  if (iVar7 != 0) {
    *(uint32_t *)(param_1 + 0x698) = 0;
    *(uint32_t *)(param_1 + 0x69c) = 0;
    *(uint32_t *)(param_1 + 0x6a0) = 0;
  }
  if (*(char *)(param_1 + 0x6b8) == '\0') {
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[17].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[17].adj + param_1);
  }
  *(uint8_t *)(param_1 + 0x62e) = *(uint8_t *)(param_1 + 0x29);
  iVar7 = *(int *)(param_1 + 0x7f8);
  iVar6 = param_1 + 0x2ac;
  uVar3 = read_two_byte_from_struct(iVar6,0,0);
  *(uint16_t *)(iVar7 + 0x120) = uVar3;
  iVar7 = *(int *)(param_1 + 0x7f8);
  uVar3 = read_two_byte_from_struct(iVar6,0,2);
  *(uint16_t *)(iVar7 + 0x122) = uVar3;
  iVar7 = *(int *)(param_1 + 0x7f8);
  uVar3 = read_two_byte_from_struct(iVar6,0,3);
  *(uint16_t *)(iVar7 + 0x124) = uVar3;
  iVar7 = *(int *)(param_1 + 0x7f8);
  uVar3 = read_two_byte_from_struct(iVar6,0,1);
  *(uint16_t *)(iVar7 + 0x126) = uVar3;
  return;
}

/* @k10d init_exposure_config_block @ 0x1050f2a8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object at offset 0x148 of param_1 by calling an init routine and
 *   registering it with a manager.
 * summary:
 *   The function takes a base pointer in param_1 and operates on the member at offset
 *   0x148. It first calls bind_struct_fields_to_object on that member, likely performing
 *   initialization. It then calls test_mode_config_singleton to obtain a handle or ID, and
 *   finally calls exposure_cfg_loader with that handle, the member pointer, and the
 *   constant 1, suggesting a registration or association step. The specific subsystem is
 *   not identifiable from the available information.
 * @end */

void init_exposure_config_block(int param_1)

{
  uint32_t uVar1;
  
  bind_struct_fields_to_object(param_1 + 0x148);
  uVar1 = test_mode_config_singleton();
  exposure_cfg_loader(uVar1,(int *)(param_1 + 0x148),1);
  return;
}

/* @k10d test_mode_capture_direct @ 0x1050f2d6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed init_subobject_and_clear_flags)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object at offset 0x148, clears two byte flags, invokes a virtual
 *   method, and copies a flag.
 * summary:
 *   The function calls test_mode_state_reset on the sub-object at param_1+0x148. It then
 *   calls test_mode_config_singleton and passes its result to exposure_cfg_loader along
 *   with the sub-object pointer and 0. It clears bytes at offsets 0x29 and 0x2f, invokes a
 *   virtual method (slot 0x17c/8) on the object at param_1+0x8d4, and finally copies the
 *   value at offset 0x29 to offset 0x62e.
 * @end */

void test_mode_capture_direct(int param_1)

{
  uint32_t uVar1;
  
  test_mode_state_reset((char *)(param_1 + 0x148));
  uVar1 = test_mode_config_singleton();
  exposure_cfg_loader(uVar1,(int *)(param_1 + 0x148),0);
  *(uint8_t *)(param_1 + 0x29) = 0;
  *(uint8_t *)(param_1 + 0x2f) = 0;
  (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[47].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[47].adj + param_1);
  *(uint8_t *)(param_1 + 0x62e) = *(uint8_t *)(param_1 + 0x29);
  return;
}

/* @k10d populate_exposure_params_and_log @ 0x1050f332
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void populate_exposure_params_and_log(int param_1)

{
  ushort uVar1;
  ushort uVar2;
  uint16_t uVar3;
  uint16_t uVar4;
  ushort uVar5;
  uint8_t uVar6;
  void *pvVar7;
  uint uVar8;
  uint *puVar9;
  uint32_t uVar10;
  uint32_t uVar11;
  uint32_t uVar12;
  char cVar16;
  uint16_t uVar14;
  uint uVar13;
  ushort uVar15;
  uint8_t uVar17;
  uint8_t uVar18;
  uint8_t uVar19;
  uint8_t uVar20;
  uint8_t uVar21;
  uint8_t uVar22;
  int iVar23;
  int iVar24;
  int iVar25;
  uint *puVar26;
  uint8_t local_6c [32];
  uint32_t auStack_10[2];
  
  puVar26 = (uint *)local_6c;
  iVar25 = *(int *)(param_1 + 0x148);
  cVar16 = (((vtbl_entry*)(iVar25))[2].fn)((int)((vtbl_entry*)(iVar25))[2].adj + param_1 + 0x148,0);
  if ((cVar16 == '\t') || (cVar16 == '\f')) {
    uVar17 = 1;
  }
  else {
    uVar17 = 0;
  }
  **(uint32_t **)(param_1 + 0x7e4) = *(uint32_t *)(param_1 + 0x34);
  *(uint32_t *)(*(int *)(param_1 + 0x7e4) + 4) = *(uint32_t *)(param_1 + 0x38);
  *(uint32_t *)(*(int *)(param_1 + 0x7e4) + 8) = *(uint32_t *)(param_1 + 0x34);
  *(uint32_t *)(*(int *)(param_1 + 0x7e4) + 0xc) = *(uint32_t *)(param_1 + 0x34);
  *(uint8_t *)(*(int *)(param_1 + 0x7e4) + 0x5c) = uVar17;
  *(uint8_t *)(*(int *)(param_1 + 0x7e4) + 0x5d) = *(uint8_t *)(param_1 + 0x29);
  iVar25 = *(int *)(param_1 + 0x7e4);
  iVar24 = param_1 + 0x164;
  uVar14 = cpucom_ae_get_tvd((CpucomAeInfo *)((void*)(iVar24)));
  *(uint16_t *)(iVar25 + 0x10) = uVar14;
  iVar25 = *(int *)(param_1 + 0x7e4);
  uVar14 = cpucom_ae_get_svd((CpucomAeInfo *)((void*)(iVar24)));
  *(uint16_t *)(iVar25 + 0x12) = uVar14;
  iVar25 = *(int *)(param_1 + 0x7e4);
  uVar14 = cpucom_ae_get_tvd((CpucomAeInfo *)((void*)(iVar24)));
  *(uint16_t *)(iVar25 + 0x14) = uVar14;
  iVar25 = *(int *)(param_1 + 0x7e4);
  uVar14 = cpucom_ae_get_svd((CpucomAeInfo *)((void*)(iVar24)));
  *(uint16_t *)(iVar25 + 0x16) = uVar14;
  iVar25 = *(int *)(param_1 + 0x7e4);
  uVar15 = *(ushort *)(param_1 + 0x116);
  uVar1 = *(ushort *)(param_1 + 0x118);
  uVar2 = *(ushort *)(param_1 + 0x11a);
  *(uint *)(iVar25 + 0x28) = (uint)*(ushort *)(param_1 + 0x114);
  *(uint *)(iVar25 + 0x2c) = (uint)uVar15;
  *(uint *)(iVar25 + 0x30) = (uint)uVar1;
  *(uint *)(iVar25 + 0x34) = (uint)uVar2;
  iVar25 = *(int *)(param_1 + 0x7e4);
  uVar14 = *(uint16_t *)(param_1 + 0x842);
  uVar3 = *(uint16_t *)(param_1 + 0x844);
  uVar4 = *(uint16_t *)(param_1 + 0x846);
  *(uint16_t *)(iVar25 + 0x38) = *(uint16_t *)(param_1 + 0x840);
  *(uint16_t *)(iVar25 + 0x3a) = uVar14;
  *(uint16_t *)(iVar25 + 0x3c) = uVar3;
  *(uint16_t *)(iVar25 + 0x3e) = uVar4;
  iVar23 = param_1 + 0x880;
  *(int *)(*(int *)(param_1 + 0x7e4) + 0xf4) = iVar23;
  uVar14 = cpucom_ae_get_svd((CpucomAeInfo *)((void*)(iVar24)));
  *(uint16_t *)(*(int *)(param_1 + 0x7e4) + 0x12) = uVar14;
  *(uint16_t *)(*(int *)(param_1 + 0x7e4) + 0x16) = uVar14;
  auStack_10[0] = 0x20002000;
  auStack_10[1] = 0x20002000;
  iVar25 = nv_settings_subsystem_get_instance();
  pvVar7 = *(void **)(iVar25 + 4);
  nv_settings_mgr_get_module(pvVar7,9);
  nv_settings_mgr_get_module(pvVar7,8);
  iVar25 = return_sram_address_0x8001e320();
  uVar13 = get_field_at_offset_four_10435b56(iVar25);
  iVar25 = return_sram_address_104357ec();
  uVar15 = read_offset_four_10435660(iVar25);
  auStack_10[0] = (auStack_10[0] & ~(((uint64_t)0xffff) << 16)) | ((((uint64_t)(uVar15)) & ((uint64_t)0xffff)) << 16);
  iVar25 = return_sram_address_104357ec();
  uVar14 = read_offset_six_word_10435666(iVar25);
  auStack_10[0] = CONCAT22(((uint16_t)((uint64_t)(auStack_10[0]) >> 16)),uVar14);
  iVar25 = return_sram_address_104357ec();
  uVar14 = read_offset_eight_word(iVar25);
  auStack_10[1] = (auStack_10[1] & ~(((uint64_t)0xffff) << 16)) | ((((uint64_t)(uVar14)) & ((uint64_t)0xffff)) << 16);
  iVar25 = return_sram_address_104357ec();
  uVar14 = read_offset_10_field(iVar25);
  auStack_10[1] = CONCAT22(((uint16_t)((uint64_t)(auStack_10[1]) >> 16)),uVar14);
  iVar25 = cpucom_ae_get_svd((CpucomAeInfo *)((void*)(iVar24)));
  uVar8 = *(uint *)(DAT_105d5698/*ROM*/ + iVar25 * 4);
  iVar25 = param_1 + 0x2ac;
  uVar17 = settings_getter(iVar25,0x51);
  cVar16 = settings_getter(iVar25,0xba);
  if (cVar16 == '\x01') {
    uVar17 = 2;
  }
  puVar9 = *(uint **)(param_1 + 0x838);
  uVar18 = cpucom_ae_get_avd((CpucomAeInfo *)((void*)(iVar24)));
  uVar19 = settings_getter(iVar25,0xd);
  uVar20 = settings_getter(iVar25,0x2b);
  uVar21 = settings_getter(iVar25,0x2e);
  uVar22 = settings_getter(iVar25,0x31);
  uVar6 = *(uint8_t *)(param_1 + 0x8c4);
  *puVar26 = 0x1bc000;
  *(uint8_t *)((int)puVar26 + 7) = uVar18;
  *(uint8_t *)((int)puVar26 + 0xb) = uVar19;
  *(uint8_t *)((int)puVar26 + 0xf) = uVar20;
  *(uint8_t *)((int)puVar26 + 0x13) = uVar21;
  *(uint8_t *)((int)puVar26 + 0x17) = uVar22;
  *(uint8_t *)((int)puVar26 + 0x1b) = uVar17;
  *(uint8_t *)((int)puVar26 + 0x1f) = uVar6;
  compute_exposure_apex_values(puVar9,uVar13 & 0xffff,(ushort *)&auStack_10[0],uVar8,*puVar26,
               *(byte *)((int)puVar26 + 7),*(uint8_t *)((int)puVar26 + 0xb),
               *(byte *)((int)puVar26 + 0xf),*(byte *)((int)puVar26 + 0x13),
               *(byte *)((int)puVar26 + 0x17),*(char *)((int)puVar26 + 0x1b),
               *(char *)((int)puVar26 + 0x1f));
  uVar15 = *(ushort *)(*(int *)(param_1 + 0x838) + 0x44);
  *(ushort *)(param_1 + 0x114) = uVar15;
  uVar1 = *(ushort *)(*(int *)(param_1 + 0x838) + 0x46);
  *(ushort *)(param_1 + 0x116) = uVar1;
  uVar2 = *(ushort *)(*(int *)(param_1 + 0x838) + 0x48);
  *(ushort *)(param_1 + 0x118) = uVar2;
  uVar5 = *(ushort *)(*(int *)(param_1 + 0x838) + 0x4a);
  *(ushort *)(param_1 + 0x11a) = uVar5;
  iVar25 = *(int *)(param_1 + 0x7e4);
  *(uint *)(iVar25 + 0x28) = (uint)uVar15;
  *(uint *)(iVar25 + 0x2c) = (uint)uVar1;
  *(uint *)(iVar25 + 0x30) = (uint)uVar2;
  *(uint *)(iVar25 + 0x34) = (uint)uVar5;
  iVar25 = *(int *)(param_1 + 0x7e4);
  uVar12 = *(uint32_t *)(*(int *)(param_1 + 0x838) + 0x1c);
  uVar11 = *(uint32_t *)(*(int *)(param_1 + 0x838) + 0x20);
  uVar10 = *(uint32_t *)(*(int *)(param_1 + 0x838) + 0x24);
  *(uint32_t *)(iVar25 + 0x18) = *(uint32_t *)(*(int *)(param_1 + 0x838) + 0x18);
  *(uint32_t *)(iVar25 + 0x1c) = uVar12;
  *(uint32_t *)(iVar25 + 0x20) = uVar11;
  *(uint32_t *)(iVar25 + 0x24) = uVar10;
  uVar10 = get_sysparam_store_instance();
  iVar25 = get_sysparam_store_byte((void*)(uVar10),4);
  if (iVar25 != 0) {
    append_bytes_to_ring_buffer(iVar23,0x105d5eec/*ROM*/,0);
    parse_and_store_buffered_records(iVar23,(char *)(uint)*(ushort *)(param_1 + 0x114),1,0);
    parse_and_store_buffered_records(iVar23,(char *)(uint)*(ushort *)(param_1 + 0x116),1,0);
    parse_and_store_buffered_records(iVar23,(char *)(uint)*(ushort *)(param_1 + 0x118),1,0);
    parse_and_store_buffered_records(iVar23,(char *)(uint)*(ushort *)(param_1 + 0x11a),1,0);
    append_newline_to_buffer(iVar23,0);
    append_bytes_to_ring_buffer(iVar23,0x105d5ef8/*ROM*/,0);
    parse_and_store_buffered_records(iVar23,*(void **)(*(int *)(param_1 + 0x838) + 0x18),1,0);
    parse_and_store_buffered_records(iVar23,*(void **)(*(int *)(param_1 + 0x838) + 0x1c),1,0);
    parse_and_store_buffered_records(iVar23,*(void **)(*(int *)(param_1 + 0x838) + 0x20),1,0);
    parse_and_store_buffered_records(iVar23,*(void **)(*(int *)(param_1 + 0x838) + 0x24),1,0);
    append_newline_to_buffer(iVar23,0);
  }
  *(uint8_t *)(*(int *)(param_1 + 0x7e4) + 0x5e) = *(uint8_t *)(param_1 + 0x6b9);
  *(uint32_t *)(*(int *)(param_1 + 0x7e4) + 0x4c) = *(uint32_t *)(param_1 + 0x6bc);
  *(uint32_t *)(*(int *)(param_1 + 0x7e4) + 0x50) = *(uint32_t *)(param_1 + 0x6c0);
  *(uint32_t *)(*(int *)(param_1 + 0x7e4) + 0x54) = *(uint32_t *)(param_1 + 0x6c4);
  *(uint32_t *)(*(int *)(param_1 + 0x7e4) + 0x58) = *(uint32_t *)(param_1 + 0x6c8);
  *(uint *)(param_1 + 0x668) = uVar13;
  *(uint32_t *)(param_1 + 0x66c) = auStack_10[0];
  *(uint32_t *)(param_1 + 0x670) = auStack_10[1];
  return;
}

/* @k10d FUN_1050f814 @ 0x1050f814
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 196 bytes)
 * unit: 271_test_mode_manager (address-natural: after populate_exposure_params_and_log 0x1050f332)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_reset_stats_and_timestamp(int param_1)

{
  /* stock frame offsets 0xc..0x4: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t uStack_c;
    uint32_t uStack_8;
  } frame_;
  *(ushort *)(param_1 + 0x11c) = (*(ushort *)(*(int *)(param_1 + 0x82c) + 0x58) ^ 0xffff) + 1;
  *(ushort *)(param_1 + 0x11e) = (*(ushort *)(*(int *)(param_1 + 0x82c) + 0x5a) ^ 0xffff) + 1;
  *(ushort *)(param_1 + 0x120) = (*(ushort *)(*(int *)(param_1 + 0x82c) + 0x5c) ^ 0xffff) + 1;
  *(ushort *)(param_1 + 0x122) = (*(ushort *)(*(int *)(param_1 + 0x82c) + 0x5e) ^ 0xffff) + 1;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2178) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x217a) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x217c) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x217e) = 0;
  *(uint16_t *)(param_1 + 0x624) = 0;
  *(uint16_t *)(param_1 + 0x626) = 0;
  *(uint16_t *)(param_1 + 0x628) = 0;
  *(uint16_t *)(param_1 + 0x62a) = 0;
  *(uint32_t *)(param_1 + 0x650) = *(uint32_t *)(*(int *)(param_1 + 0x7e4) + 0x48);
  __trap_call_kernel_service_with_param(&frame_.uStack_c);
  *(uint32_t *)(param_1 + 0x6b0) = frame_.uStack_c;
  *(uint32_t *)(param_1 + 0x6b4) = frame_.uStack_8;
  return;
}

/* @k10d populate_viewfinder_overlay_struct @ 0x1050f8ee
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Copies camera state and computed values into a viewfinder overlay structure pointed to
 *   by param_1+0x82c.
 * summary:
 *   The function reads various fields from the object at param_1 (including offsets 0x88,
 *   0x98, 0x9c, and 0x11c-0x122) and writes them into a sub-structure at *(param_1+0x82c).
 *   It calculates a value from *(param_1+0x838)+0x54 and writes it to offsets 0x68-0x6e of
 *   the sub-structure. It calls get_sysparam_store_instance and get_sysparam_store_byte,
 *   and if the result is zero, it clears offsets 0x58-0x5e. It then calls
 *   get_or_init_sram_buffer_1052c5b8 and cpucom_ae_get_svd, and invokes a function at 0x1052c5ea with
 *   the values from param_1+0x11c-0x122 (zeroed if param_1+0x29 is non-zero). The results
 *   are negated (two's complement) and written to offsets 0x58-0x5e of the sub-structure.
 *   The offsets 0x58-0x5e likely represent EV or exposure compensation values given the
 *   negation and context.
 * @end */

void populate_viewfinder_overlay_struct(int param_1,int param_2)

{
  struct {
    short sStack_10;
    short sStack_e;
    short sStack_c;
    short sStack_a;
  } _cfg_10;
  uint16_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  int iVar5;
  int iVar6;
  if (param_2 == 0) {
    iVar5 = 0x84;
  }
  else {
    iVar5 = 0x8c;
  }
  if (param_2 == 0) {
    iVar6 = 0x90;
  }
  else {
    iVar6 = 0xa0;
  }
  uVar2 = *(uint32_t *)(iVar6 + param_1);
  if (param_2 == 0) {
    iVar6 = 0x94;
  }
  else {
    iVar6 = 0xa4;
  }
  uVar3 = *(uint32_t *)(iVar6 + param_1);
  *(uint32_t *)(*(int *)(param_1 + 0x82c) + 0x28) = *(uint32_t *)(iVar5 + param_1);
  *(uint32_t *)(*(int *)(param_1 + 0x82c) + 0x2c) = *(uint32_t *)(param_1 + 0x88);
  *(uint32_t *)(*(int *)(param_1 + 0x82c) + 0x48) = uVar2;
  *(uint32_t *)(*(int *)(param_1 + 0x82c) + 0x4c) = uVar3;
  *(uint32_t *)(*(int *)(param_1 + 0x82c) + 0x50) = *(uint32_t *)(param_1 + 0x98);
  *(uint32_t *)(*(int *)(param_1 + 0x82c) + 0x54) = *(uint32_t *)(param_1 + 0x9c);
  *(uint16_t *)(param_1 + 0x624) = 0;
  *(uint16_t *)(param_1 + 0x626) = 0;
  *(uint16_t *)(param_1 + 0x628) = 0;
  *(uint16_t *)(param_1 + 0x62a) = 0;
  uVar1 = (uint16_t)((int)(uint)*(ushort *)(*(int *)(param_1 + 0x838) + 0x54) >> 5);
  *(uint16_t *)(*(int *)(param_1 + 0x82c) + 0x68) = uVar1;
  *(uint16_t *)(*(int *)(param_1 + 0x82c) + 0x6a) = uVar1;
  *(uint16_t *)(*(int *)(param_1 + 0x82c) + 0x6c) = uVar1;
  *(uint16_t *)(*(int *)(param_1 + 0x82c) + 0x6e) = uVar1;
  uVar2 = get_sysparam_store_instance();
  iVar5 = get_sysparam_store_byte((uint8_t *)(uVar2),(uint32_t)(0x1a));
  if (iVar5 == 0) {
    *(uint16_t *)(*(int *)(param_1 + 0x82c) + 0x58) = 0;
    *(uint16_t *)(*(int *)(param_1 + 0x82c) + 0x5a) = 0;
    *(uint16_t *)(*(int *)(param_1 + 0x82c) + 0x5c) = 0;
    *(uint16_t *)(*(int *)(param_1 + 0x82c) + 0x5e) = 0;
  }
  _cfg_10.sStack_10 = *(short *)(param_1 + 0x11c);
  _cfg_10.sStack_e = *(short *)(param_1 + 0x11e);
  _cfg_10.sStack_c = *(short *)(param_1 + 0x120);
  _cfg_10.sStack_a = *(short *)(param_1 + 0x122);
  if (*(char *)(param_1 + 0x29) != '\0') {
    _cfg_10.sStack_10 = 0;
    _cfg_10.sStack_e = 0;
    _cfg_10.sStack_c = 0;
    _cfg_10.sStack_a = 0;
  }
  uVar2 = get_or_init_sram_buffer_1052c5b8();
  (void)cpucom_ae_get_svd((CpucomAeInfo *)((int *)(param_1 + 0x164)));
  empty_stub_1052c5ea((uint32_t)(uVar2), (uint32_t)(&_cfg_10.sStack_10), (uint32_t)(&_cfg_10.sStack_e), (uint32_t)(&_cfg_10.sStack_c));
  *(ushort *)(*(int *)(param_1 + 0x82c) + 0x58) = _cfg_10.sStack_10 - 1U ^ 0xffff;
  *(ushort *)(*(int *)(param_1 + 0x82c) + 0x5a) = _cfg_10.sStack_e - 1U ^ 0xffff;
  *(ushort *)(*(int *)(param_1 + 0x82c) + 0x5c) = _cfg_10.sStack_c - 1U ^ 0xffff;
  *(ushort *)(*(int *)(param_1 + 0x82c) + 0x5e) = _cfg_10.sStack_a - 1U ^ 0xffff;
  return;
}

/* @k10d dispatch_two_virtual_flags_1050fac2 @ 0x1050fac2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void ae_pipe_dispatch_two_vcall_flags(int param_1,int param_2)

{
  *(uint8_t *)(*(int *)(param_1 + 0x7e8) + 8) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x7e8) + 9) = 0;
  if (*(char *)(param_1 + 0x29) != '\0') {
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[21].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[21].adj + param_1,param_2);
    *(uint8_t *)(*(int *)(param_1 + 0x7e8) + 8) = *(uint8_t *)(param_1 + 0x29);
  }
  if ((*(char *)(param_1 + 0x2f) != '\0') && (param_2 == 0)) {
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[22].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[22].adj + param_1,0);
    *(uint8_t *)(*(int *)(param_1 + 0x7e8) + 9) = *(uint8_t *)(param_1 + 0x2f);
  }
  return;
}

/* @k10d FUN_1050fb46 @ 0x1050fb46
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 262 bytes)
 * unit: 271_test_mode_manager (address-natural: after dispatch_two_virtual_flags_1050fac2 0x1050fac2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_step_strip_window_0x7ec(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  if (param_2 == 0) {
    iVar2 = *(int *)(param_1 + 0x84);
    iVar1 = iVar2 + -0x20;
    *(int *)(param_1 + 0x84) = iVar1;
  }
  else {
    iVar2 = *(int *)(param_1 + 0x8c);
    iVar1 = iVar2 + -0x20;
    *(int *)(param_1 + 0x8c) = iVar1;
  }
  **(uint32_t **)(param_1 + 0x7ec) = 1;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 4) = *(uint16_t *)(param_1 + 0xfe);
  *(short *)(*(int *)(param_1 + 0x7ec) + 4) = *(short *)(param_1 + 0xfe) + -0x20;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 6) = *(uint16_t *)(param_1 + 0x100);
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 8) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 10) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0xc) = *(uint16_t *)(param_1 + 0xfe);
  *(int *)(*(int *)(param_1 + 0x7ec) + 0x10) = iVar2;
  *(uint32_t *)(*(int *)(param_1 + 0x7ec) + 0x14) = *(uint32_t *)(param_1 + 0x88);
  *(int *)(*(int *)(param_1 + 0x7ec) + 0x18) = iVar1;
  *(uint32_t *)(*(int *)(param_1 + 0x7ec) + 0x1c) = *(uint32_t *)(param_1 + 0xf4);
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x24) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x26) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x28) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x2a) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x2c) = 0xff80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x2e) = 0xff80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x30) = 0xff80;
  *(uint16_t *)(*(int *)(param_1 + 0x7ec) + 0x32) = 0xff80;
  return;
}

/* @k10d populate_struct_from_params_and_table @ 0x1050fc4c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Fills a struct pointed to by param_1+0x7f0 with fields from param_1 and a lookup table.
 * summary:
 *   The function decrements a counter at param_1+0x84 and writes the value 8 to the head of
 *   a struct at param_1+0x7f0. It calls get_or_init_sram_buffer_1052c5b8 to get a base
 *   pointer and cpucom_ae_get_svd to get an index, using them to conditionally load two 16-bit values
 *   into offsets 0x34 and 0x36 of the target struct. The remaining fields of the struct are
 *   populated with values copied from various offsets in param_1 and constants (0x10, 6,
 *   0x80).
 * @end */

void populate_struct_from_params_and_table(int param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = *(int *)(param_1 + 0x84);
  iVar5 = iVar2 + -0x20;
  *(int *)(param_1 + 0x84) = iVar5;
  **(uint32_t **)(param_1 + 0x7f0) = 8;
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x34) = 0x10;
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x36) = 6;
  iVar1 = get_or_init_sram_buffer_1052c5b8();
  iVar4 = *(int *)(iVar1 + 0xa4);
  iVar3 = *(int *)(iVar1 + 0xa8);
  iVar1 = cpucom_ae_get_svd((CpucomAeInfo *)((int *)(param_1 + 0x164)));
  if (iVar1 < 0x51) {
    *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x34) = *(uint16_t *)(iVar4 + iVar1 * 2);
    *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x36) = *(uint16_t *)(iVar3 + iVar1 * 2);
  }
  *(short *)(*(int *)(param_1 + 0x7f0) + 4) = *(short *)(param_1 + 0xfe) + -0x20;
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 6) = *(uint16_t *)(param_1 + 0x100);
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 8) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 10) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0xc) = *(uint16_t *)(param_1 + 0xfe);
  *(int *)(*(int *)(param_1 + 0x7f0) + 0x10) = iVar2;
  *(uint32_t *)(*(int *)(param_1 + 0x7f0) + 0x14) = *(uint32_t *)(param_1 + 0x34);
  *(int *)(*(int *)(param_1 + 0x7f0) + 0x18) = iVar5;
  *(uint32_t *)(*(int *)(param_1 + 0x7f0) + 0x1c) = *(uint32_t *)(param_1 + 0xf4);
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x24) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x26) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x28) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x2a) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x2c) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x2e) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x30) = 0x80;
  *(uint16_t *)(*(int *)(param_1 + 0x7f0) + 0x32) = 0x80;
  return;
}

/* @k10d fill_descriptor_with_scaled_values @ 0x1050fd9e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Populates a descriptor struct with coordinates and eight 16-bit values scaled by a mode
 *   selector.
 * summary:
 *   Writes a header and coordinate fields to a structure pointed to by param_1+0x7f4.
 *   Adjusts a base offset (param_1+0x84 or 0x8c) by -0x20 and copies it into the
 *   descriptor. Depending on param_2, it scales eight 16-bit values by 0x40 (dividing by 4)
 *   and stores them, or sets them to a uniform value (0x80 or 0x80/divisor) and updates
 *   related state fields to 0x100. Calls settings_getter in one branch to determine a
 *   divisor.
 * @end */

/* WARNING: Instruction at (ram,0x1050fe26) overlaps instruction at (ram,0x1050fe24)
    */

void fill_descriptor_with_scaled_values(int param_1,int param_2)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort uVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  uint32_t uVar8;
  uint32_t uVar9;
  char cVar10;
  uint16_t uStack_12;
  uint16_t uStack_a;
  
  uVar8 = *(uint32_t *)(param_1 + 0x84);
  uVar9 = *(uint32_t *)(param_1 + 0x8c);
  **(uint32_t **)(param_1 + 0x7f4) = 1;
  *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 4) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 6) = *(uint16_t *)(param_1 + 0x100);
  *(short *)(*(int *)(param_1 + 0x7f4) + 4) = *(short *)(param_1 + 0xfe) + -0x20;
  *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 8) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 10) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 0xc) = *(uint16_t *)(param_1 + 0xfe);
  if (param_2 == 0) {
    *(uint32_t *)(*(int *)(param_1 + 0x7f4) + 0x1c) = *(uint32_t *)(param_1 + 0xf4);
    *(int *)(param_1 + 0x84) = *(int *)(param_1 + 0x84) + -0x20;
    *(uint32_t *)(*(int *)(param_1 + 0x7f4) + 0x10) = uVar8;
    *(uint32_t *)(*(int *)(param_1 + 0x7f4) + 0x14) = uVar8;
    *(uint32_t *)(*(int *)(param_1 + 0x7f4) + 0x18) = *(uint32_t *)(param_1 + 0x84);
    uVar1 = *(ushort *)(param_1 + 0x8ce);
    uVar2 = *(ushort *)(param_1 + 0x8d0);
    uVar3 = *(ushort *)(param_1 + 0x8d2);
    uVar4 = *(ushort *)(param_1 + 0x8cc);
    uVar5 = *(ushort *)(param_1 + 0x8ce);
    uVar6 = *(ushort *)(param_1 + 0x8d0);
    uVar7 = *(ushort *)(param_1 + 0x8d2);
    *(short *)(*(int *)(param_1 + 0x7f4) + 0x24) =
         (short)((uint)*(ushort *)(param_1 + 0x8cc) * 0x40 >> 8);
    *(short *)(*(int *)(param_1 + 0x7f4) + 0x26) = (short)((uint)uVar1 * 0x40 >> 8);
    *(short *)(*(int *)(param_1 + 0x7f4) + 0x28) = (short)((uint)uVar2 * 0x40 >> 8);
    *(short *)(*(int *)(param_1 + 0x7f4) + 0x2a) = (short)((uint)uVar3 * 0x40 >> 8);
    *(short *)(*(int *)(param_1 + 0x7f4) + 0x2c) = (short)((uint)uVar4 * 0x40 >> 8);
    *(short *)(*(int *)(param_1 + 0x7f4) + 0x2e) = (short)((uint)uVar5 * 0x40 >> 8);
    *(short *)(*(int *)(param_1 + 0x7f4) + 0x30) = (short)((uint)uVar6 * 0x40 >> 8);
    *(short *)(*(int *)(param_1 + 0x7f4) + 0x32) = (short)((uint)uVar7 * 0x40 >> 8);
  }
  else {
    *(uint32_t *)(*(int *)(param_1 + 0x7f4) + 0x1c) = *(uint32_t *)(param_1 + 0xf4);
    if (param_2 == 1) {
      *(int *)(param_1 + 0x8c) = *(int *)(param_1 + 0x8c) + -0x20;
      *(uint32_t *)(*(int *)(param_1 + 0x7f4) + 0x10) = uVar9;
      *(uint32_t *)(*(int *)(param_1 + 0x7f4) + 0x14) = uVar9;
      *(uint32_t *)(*(int *)(param_1 + 0x7f4) + 0x18) = *(uint32_t *)(param_1 + 0x8c);
      uVar2 = *(ushort *)(*(int *)(param_1 + 0x7f8) + 0x2172);
      uVar3 = *(ushort *)(*(int *)(param_1 + 0x7f8) + 0x2174);
      uVar4 = *(ushort *)(*(int *)(param_1 + 0x7f8) + 0x2176);
      uVar1 = *(ushort *)(*(int *)(param_1 + 0x7f8) + 0x2170);
      uVar5 = *(ushort *)(*(int *)(param_1 + 0x7f8) + 0x2172);
      uVar6 = *(ushort *)(*(int *)(param_1 + 0x7f8) + 0x2174);
      uVar7 = *(ushort *)(*(int *)(param_1 + 0x7f8) + 0x2176);
      *(short *)(*(int *)(param_1 + 0x7f4) + 0x24) =
           (short)((uint)*(ushort *)(*(int *)(param_1 + 0x7f8) + 0x2170) * 0x40 >> 8);
      *(short *)(*(int *)(param_1 + 0x7f4) + 0x26) = (short)((uint)uVar2 * 0x40 >> 8);
      *(short *)(*(int *)(param_1 + 0x7f4) + 0x28) = (short)((uint)uVar3 * 0x40 >> 8);
      *(short *)(*(int *)(param_1 + 0x7f4) + 0x2a) = (short)((uint)uVar4 * 0x40 >> 8);
      *(short *)(*(int *)(param_1 + 0x7f4) + 0x2c) = (short)((uint)uVar1 * 0x40 >> 8);
      *(short *)(*(int *)(param_1 + 0x7f4) + 0x2e) = (short)((uint)uVar5 * 0x40 >> 8);
      *(short *)(*(int *)(param_1 + 0x7f4) + 0x30) = (short)((uint)uVar6 * 0x40 >> 8);
      *(short *)(*(int *)(param_1 + 0x7f4) + 0x32) = (short)((uint)uVar7 * 0x40 >> 8);
    }
    else {
      *(int *)(param_1 + 0x84) = *(int *)(param_1 + 0x84) + -0x20;
      *(uint32_t *)(*(int *)(param_1 + 0x7f4) + 0x10) = uVar8;
      *(uint32_t *)(*(int *)(param_1 + 0x7f4) + 0x14) = *(uint32_t *)(param_1 + 0x8c);
      *(uint32_t *)(*(int *)(param_1 + 0x7f4) + 0x18) = *(uint32_t *)(param_1 + 0x84);
      uStack_12 = 0x80;
      uStack_a = 0x80;
      cVar10 = settings_getter(param_1 + 0x2ac,0x61);
      if ((cVar10 == '\x01') &&
         (uStack_a = (uint16_t)(0x80 / *(ushort *)(param_1 + 0x692)), uStack_12 = uStack_a,
         *(short *)(param_1 + 0x690) != 1)) {
        uStack_12 = 0x80;
      }
      *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 0x24) = uStack_12;
      *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 0x26) = uStack_12;
      *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 0x28) = uStack_12;
      *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 0x2a) = uStack_12;
      *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 0x2c) = uStack_a;
      *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 0x2e) = uStack_a;
      *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 0x30) = uStack_a;
      *(uint16_t *)(*(int *)(param_1 + 0x7f4) + 0x32) = uStack_a;
      *(uint16_t *)(param_1 + 0x8cc) = 0x100;
      *(uint16_t *)(param_1 + 0x8ce) = 0x100;
      *(uint16_t *)(param_1 + 0x8d0) = 0x100;
      *(uint16_t *)(param_1 + 0x8d2) = 0x100;
      *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x128) = 0x100;
      *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x12a) = 0x100;
      *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 300) = 0x100;
      *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x12e) = 0x100;
      if (*(char *)(param_1 + 0x2d) != '\0') {
        *(short *)(param_1 + 0x690) = *(short *)(param_1 + 0x690) + 1;
      }
    }
  }
  return;
}

/* @k10d populate_exposure_event_struct @ 0x105102e2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1051073c) overlaps instruction at (ram,0x1051073a)
    */

void populate_exposure_event_struct(int param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4)

{
  int *piVar1;
  int iVar2;
  byte bVar5;
  char cVar6;
  uint32_t uVar3;
  uint uVar4;
  uint8_t uVar7;
  int iVar8;
  uint uVar9;
  int *piVar10;
  int iVar11;
  uint uStack_40;
  
  if ((*(char *)(param_1 + 0x2c) != '\0') && (*(char *)(*(int *)(param_1 + 0x7f8) + 0xe1) == '\0'))
  {
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[49].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[49].adj + param_1);
    *(short *)(param_1 + 0x678) = *(short *)(param_1 + 0x678) + 1;
  }
  **(uint32_t **)(param_1 + 0x7f8) = *(uint32_t *)(param_1 + 0xf4);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 4) = *(uint32_t *)(param_1 + 0xf8);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 8) = 1;
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0xc) = *(uint32_t *)(param_1 + 0x84);
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x10) = 7;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x12) = *(uint16_t *)(param_1 + 0xfc);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x14) = *(uint32_t *)(param_1 + 0xac);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x18) = *(uint32_t *)(param_1 + 0xb0);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x1c) = *(uint32_t *)(param_1 + 0xb4);
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x20) = *(uint16_t *)(param_1 + 0x108);
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x22) = *(uint16_t *)(param_1 + 0x108);
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x24) = *(uint16_t *)(param_1 + 0x10a);
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0x3a) = param_2;
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0x3b) = param_3;
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0x39) = param_4;
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0x38) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0x26) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0x60) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0x61) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0x62) = *(uint8_t *)(param_1 + 0x29);
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 100) = *(uint16_t *)(param_1 + 0x10c);
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x66) = *(uint16_t *)(param_1 + 0x10e);
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x68) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x6a) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x6c) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x6e) = 0;
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x70) = *(uint32_t *)(param_1 + 0x90);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x74) = *(uint32_t *)(param_1 + 0x94);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x78) = *(uint32_t *)(param_1 + 0x98);
  *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x7c) = *(uint32_t *)(param_1 + 0x9c);
  (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[25].fn)
            (*(short *)(*(int *)(param_1 + 0x8d4) + 200) + param_1);
  iVar8 = *(int *)(param_1 + 0x7f8);
  iVar2 = param_1 + 0x2ac;
  bVar5 = settings_getter(iVar2,0x53);
  *(uint *)(iVar8 + 0x80) = (uint)bVar5;
  iVar8 = *(int *)(param_1 + 0x7f8);
  bVar5 = settings_getter(iVar2,0x50);
  *(uint *)(iVar8 + 0xb8) = (uint)bVar5;
  cVar6 = settings_getter(iVar2,0x50);
  iVar8 = *(int *)(param_1 + 0x7f8);
  if (cVar6 == '\0') {
    bVar5 = settings_getter(iVar2,0x59);
    *(uint *)(iVar8 + 0x84) = (uint)bVar5;
    iVar8 = *(int *)(param_1 + 0x7f8);
    bVar5 = settings_getter(iVar2,0x5a);
    *(uint *)(iVar8 + 0x88) = (uint)bVar5;
    iVar8 = *(int *)(param_1 + 0x7f8);
    bVar5 = settings_getter(iVar2,0x58);
    *(uint *)(iVar8 + 0x8c) = (uint)bVar5;
  }
  else {
    iVar11 = param_1 + 0x2ac;
    bVar5 = settings_getter(iVar11,0x56);
    *(uint *)(iVar8 + 0x84) = (uint)bVar5;
    iVar8 = *(int *)(param_1 + 0x7f8);
    bVar5 = settings_getter(iVar11,0x57);
    *(uint *)(iVar8 + 0x88) = (uint)bVar5;
    iVar8 = *(int *)(param_1 + 0x7f8);
    bVar5 = settings_getter(iVar11,0x55);
    *(uint *)(iVar8 + 0x8c) = (uint)bVar5;
  }
  iVar8 = *(int *)(param_1 + 0x7f8);
  uVar3 = cpucom_ae_get_svd((CpucomAeInfo *)((int *)(param_1 + 0x164)));
  *(uint32_t *)(iVar8 + 0x94) = uVar3;
  iVar8 = *(int *)(param_1 + 0x7f8);
  bVar5 = settings_getter(iVar2,0xc2);
  *(uint *)(iVar8 + 0x98) = (uint)bVar5;
  iVar8 = *(int *)(param_1 + 0x7f8);
  bVar5 = settings_getter(iVar2,0xd);
  *(uint *)(iVar8 + 0x9c) = (uint)bVar5;
  *(uint *)(*(int *)(param_1 + 0x7f8) + 0xbc) = (uint)*(ushort *)(param_1 + 0x678);
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0xc0) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0xc1) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0xe1) = 0;
  iVar8 = *(int *)(param_1 + 0x7f8);
  if (*(char *)(param_1 + 0x6b8) == '\0') {
    uVar9 = 2;
  }
  else {
    bVar5 = settings_getter(iVar2,0x84);
    uVar9 = (uint)bVar5;
  }
  *(uint *)(iVar8 + 0x90) = uVar9;
  bVar5 = settings_getter(iVar2,0x51);
  cVar6 = settings_getter(iVar2,0xba);
  uVar9 = (uint)bVar5;
  if (cVar6 == '\x01') {
    uVar9 = 2;
  }
  uVar4 = 1;
  if (*(char *)(param_1 + 0x6b8) == '\0') {
    uVar4 = uVar9;
  }
  *(uint *)(*(int *)(param_1 + 0x7f8) + 0xa0) = uVar4;
  *(int *)(*(int *)(param_1 + 0x7f8) + 0xdc) = param_1 + 0x5f0;
  cVar6 = settings_getter(iVar2,0x10);
  iVar8 = 0;
  if (cVar6 == '\f') {
    iVar8 = 0x2b;
  }
  else if (cVar6 == '\r') {
    iVar8 = 0x2e;
  }
  else if (cVar6 == '\x0e') {
    iVar8 = 0x31;
  }
  iVar11 = *(int *)(param_1 + 0x7f8);
  bVar5 = settings_getter(iVar2,iVar8);
  *(uint *)(iVar11 + 0xa4) = (uint)bVar5;
  uStack_40 = 0;
  uVar7 = settings_getter(iVar2,0xd);
  switch(uVar7) {
  case 0:
    bVar5 = settings_getter(param_1 + 0x2ac,0x11);
    iVar8 = 0x12;
    uStack_40 = (uint)bVar5;
    break;
  case 1:
    bVar5 = settings_getter(param_1 + 0x2ac,0x13);
    iVar8 = 0x14;
    uStack_40 = (uint)bVar5;
    break;
  case 2:
    bVar5 = settings_getter(param_1 + 0x2ac,0x15);
    iVar8 = 0x16;
    uStack_40 = (uint)bVar5;
    break;
  case 3:
    bVar5 = settings_getter(param_1 + 0x2ac,0x17);
    iVar8 = 0x18;
    uStack_40 = (uint)bVar5;
    break;
  case 4:
    bVar5 = settings_getter(param_1 + 0x2ac,0x19);
    iVar8 = 0x1a;
    uStack_40 = (uint)bVar5;
    break;
  case 5:
    bVar5 = settings_getter(param_1 + 0x2ac,0x1b);
    iVar8 = 0x1c;
    uStack_40 = (uint)bVar5;
    break;
  case 6:
    bVar5 = settings_getter(param_1 + 0x2ac,0x1d);
    iVar8 = 0x1e;
    uStack_40 = (uint)bVar5;
    break;
  case 7:
    bVar5 = settings_getter(param_1 + 0x2ac,0x1f);
    iVar8 = 0x20;
    uStack_40 = (uint)bVar5;
    break;
  case 8:
    bVar5 = settings_getter(param_1 + 0x2ac,0x21);
    iVar8 = 0x22;
    uStack_40 = (uint)bVar5;
    break;
  case 9:
    bVar5 = settings_getter(param_1 + 0x2ac,0x23);
    iVar8 = 0x24;
    uStack_40 = (uint)bVar5;
    break;
  case 10:
    bVar5 = settings_getter(param_1 + 0x2ac,0x25);
    iVar8 = 0x26;
    uStack_40 = (uint)bVar5;
    break;
  case 0xb:
    bVar5 = settings_getter(param_1 + 0x2ac,0x27);
    iVar8 = 0x28;
    uStack_40 = (uint)bVar5;
    break;
  case 0xc:
    bVar5 = settings_getter(param_1 + 0x2ac,0x29);
    iVar8 = 0x2a;
    uStack_40 = (uint)bVar5;
    break;
  case 0xd:
    bVar5 = settings_getter(param_1 + 0x2ac,0x2c);
    iVar8 = 0x2d;
    uStack_40 = (uint)bVar5;
    break;
  case 0xe:
    bVar5 = settings_getter(param_1 + 0x2ac,0x2f);
    iVar8 = 0x30;
    uStack_40 = (uint)bVar5;
    break;
  default:
    uVar9 = 0;
    goto LAB_10510918;
  }
  bVar5 = settings_getter(param_1 + 0x2ac,iVar8);
  uVar9 = (uint)bVar5;
LAB_10510918:
  *(uint *)(*(int *)(param_1 + 0x7f8) + 0xb0) = uStack_40;
  *(uint *)(*(int *)(param_1 + 0x7f8) + 0xac) = uVar9;
  *(uint8_t *)(*(int *)(param_1 + 0x7f8) + 0xe0) = *(uint8_t *)(param_1 + 0x8c5);
  iVar8 = *(int *)(param_1 + 0x7f8);
  piVar1 = (int *)(param_1 + 0x148);
  piVar10 = (int *)(param_1 + 0x164);
  uVar3 = cpucom_ae_get_avd((CpucomAeInfo *)(piVar10));
  *(uint32_t *)(iVar8 + 0xfc) = uVar3;
  iVar8 = *(int *)(param_1 + 0x7f8);
  uVar3 = cpucom_ae_get_tvd((CpucomAeInfo *)(piVar10));
  *(uint32_t *)(iVar8 + 0x100) = uVar3;
  iVar8 = *(int *)(param_1 + 0x7f8);
  uVar3 = cpucom_ae_get_svd((CpucomAeInfo *)(piVar10));
  *(uint32_t *)(iVar8 + 0x108) = uVar3;
  iVar8 = *(int *)(param_1 + 0x7f8);
  uVar3 = cpucom_ae_get_xvd((CpucomAeInfo *)(piVar10));
  *(uint32_t *)(iVar8 + 0x10c) = uVar3;
  *(int *)(*(int *)(param_1 + 0x7f8) + 0x11c) = param_1 + 0x880;
  iVar8 = *(int *)(param_1 + 0x7f8);
  uVar7 = (((vtbl_entry*)(*piVar10))[3].fn)((int)piVar10 + (int)((vtbl_entry*)(*piVar10))[3].adj,0xe);
  *(uint8_t *)(iVar8 + 0x118) = uVar7;
  iVar2 = *(int *)(param_1 + 0x1c4);
  iVar8 = *(int *)(param_1 + 0x7f8);
  uVar7 = (((vtbl_entry*)(iVar2))[3].fn)(param_1 + 0x1c4 + (int)((vtbl_entry*)(iVar2))[3].adj,3);
  *(uint8_t *)(iVar8 + 0x119) = uVar7;
  cVar6 = (((vtbl_entry*)(*piVar1))[2].fn)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1,0);
  if ((cVar6 == '\t') || (cVar6 == '\f')) {
    *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x100) = 0;
  }
  if ((*(char *)(param_1 + 0x6b8) == '\0') ||
     (iVar8 = (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0x10),
     iVar8 == 0)) {
    *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2170) = 0x100;
    *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2172) = 0x100;
    *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2174) = 0x100;
    *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2176) = 0x100;
  }
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x2178) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x217a) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x217c) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x217e) = 0;
  return;
}

/* @k10d FUN_10510ad2 @ 0x10510ad2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 214 bytes)
 * unit: 271_test_mode_manager (address-natural: after telemetry_cluster_B_handler_0 0x1051074a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) void ae_pipe_config_subobj_0x7f8_from_0xa8(int param_1)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  
  if (*(int *)(param_1 + 0xa8) != 0) {
    *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x3c) = *(uint16_t *)(param_1 + 0x10c);
    *(uint16_t *)(*(int *)(param_1 + 0x7f8) + 0x3e) = *(uint16_t *)(param_1 + 0x10e);
    iVar3 = *(int *)(param_1 + 0xa8);
    uVar1 = *(ushort *)(param_1 + 0x10c);
    uVar2 = *(ushort *)(param_1 + 0x10e);
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x40) = iVar3;
    iVar4 = (uint)uVar2 * (uint)uVar1 * 2;
    iVar3 = iVar3 + iVar4;
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x44) = iVar3;
    iVar3 = iVar3 + iVar4;
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x48) = iVar3;
    iVar3 = iVar3 + iVar4;
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x4c) = iVar3;
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x50) = iVar4 + iVar3;
    uVar1 = *(ushort *)(param_1 + 0x10c);
    uVar2 = *(ushort *)(param_1 + 0x10e);
    iVar3 = *(int *)(param_1 + 0xa8) + (uint)uVar2 * 10 * (uint)uVar1;
    *(int *)(*(int *)(param_1 + 0x7f8) + 0x54) = iVar3;
    *(uint *)(*(int *)(param_1 + 0x7f8) + 0x58) = (uint)uVar2 * (uint)uVar1 * 4 + iVar3;
    *(uint32_t *)(*(int *)(param_1 + 0x7f8) + 0x5c) = 0x1000;
  }
  return;
}

/* @k10d empty_stub_10510ba8 @ 0x10510ba8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 271_test_mode_manager (address-natural: after FUN_10510ad2 0x10510ad2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
__attribute__((noinline, noipa)) uint32_t ae_pipe_noop_stub_b(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_10510baa @ 0x10510baa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 170 bytes)
 * unit: 271_test_mode_manager (address-natural: after empty_stub_10510ba8 0x10510ba8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_init_desc_0x830(int param_1)

{
  **(uint32_t **)(param_1 + 0x830) = 3;
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 4) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x830) + 8) = 0;
  *(uint16_t *)(*(int *)(param_1 + 0x830) + 10) = *(uint16_t *)(param_1 + 0x108);
  *(uint16_t *)(*(int *)(param_1 + 0x830) + 0xc) = *(uint16_t *)(param_1 + 0x108);
  *(uint16_t *)(*(int *)(param_1 + 0x830) + 0xe) = *(uint16_t *)(param_1 + 0x10a);
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 0x10) = *(uint32_t *)(param_1 + 0xac);
  *(uint16_t *)(*(int *)(param_1 + 0x830) + 0x14) = *(uint16_t *)(param_1 + 0x108);
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 0x18) = *(uint32_t *)(param_1 + 0xac);
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 0x1c) = 0x105d57e0/*ROM*/;
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 0x20) = 0x105d5860/*ROM*/;
  *(uint32_t *)(*(int *)(param_1 + 0x830) + 0x24) = 0x105d5882/*ROM*/;
  return;
}

/* @k10d FUN_10510c54 @ 0x10510c54
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 271_test_mode_manager (address-natural: after empty_stub_10510ba8 0x10510ba8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_init_desc_0x834(int param_1,uint32_t param_2)

{
  **(uint32_t **)(param_1 + 0x834) = param_2;
  *(uint32_t *)(*(int *)(param_1 + 0x834) + 4) = 0;
  *(int *)(*(int *)(param_1 + 0x834) + 8) = param_1 + 0x6cc;
  return;
}

/* @k10d init_subobject_with_pointers @ 0x10510c76
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object at param_1+0x7fc by setting multiple internal pointers and
 *   copying state from param_1.
 * summary:
 *   The function writes a pointer to param_1+0x6cc into the slot at param_1+0x7fc, then
 *   populates several offsets within that sub-object with pointers to other fields in
 *   param_1 (0x6e8, 0x704, 0x720, 0x758). It calls compare_two_short_pairs_10511af8 twice
 *   to retrieve a value stored at offset 0x10, sets flags at 0x11 and 0x12 to 1, and copies
 *   a 4-byte value from param_1+0xf0 to offset 0x14. It calls compute_centered_range_bounds
 *   with several parameters derived from param_1, then halves the 16-bit values at
 *   param_1+0x6a6 and 0x6a8. The specific camera subsystem is not identifiable from the
 *   code alone.
 * @end */

__attribute__((noinline, noipa)) void init_subobject_with_pointers(int param_1,uint8_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  int *piVar4;
  /* stock frame offsets 0x2c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_2c[1];
    uint8_t pad_0_[31];
    uint8_t uStack_9;
  } frame_;
  piVar4 = (int *)frame_.auStack_2c;
  **(int **)(param_1 + 0x7fc) = param_1 + 0x6cc;
  *(int *)(*(int *)(param_1 + 0x7fc) + 4) = param_1 + 0x6e8;
  *(int *)(*(int *)(param_1 + 0x7fc) + 8) = param_1 + 0x704;
  *(int *)(*(int *)(param_1 + 0x7fc) + 0xc) = param_1 + 0x720;
  *(int *)(*(int *)(param_1 + 0x7fc) + 0x1c) = param_1 + 0x758;
  iVar1 = *(int *)(param_1 + 0x7fc);
  uVar2 = compare_two_short_pairs_10511af8(param_1);
  *(char *)(iVar1 + 0x10) = (char)uVar2;
  *(uint8_t *)(*(int *)(param_1 + 0x7fc) + 0x11) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x7fc) + 0x12) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x7fc) + 0x20) = param_2;
  *(uint32_t *)(*(int *)(param_1 + 0x7fc) + 0x14) = *(uint32_t *)(param_1 + 0xf0);
  *(bool *)(*(int *)(param_1 + 0x7fc) + 0x18) = *(int *)(param_1 + 0xf0) != 0;
  iVar3 = compare_two_short_pairs_10511af8(param_1);
  iVar1 = param_1 + 0x6e8;
  if (iVar3 == 0) {
    iVar1 = param_1 + 0x6cc;
  }
  *piVar4 = param_1 + 0x6a8;
  compute_centered_range_bounds(&frame_.uStack_9,iVar1,param_1 + 0x704,(short *)(param_1 + 0x6a6),(short *)*piVar4);
  *(short *)(param_1 + 0x6aa) = (short)((int)(uint)*(ushort *)(param_1 + 0x6a6) >> 1);
  *(short *)(param_1 + 0x6ac) = (short)((int)(uint)*(ushort *)(param_1 + 0x6a8) >> 1);
  return;
}

/* @k10d FUN_10510d86 @ 0x10510d86
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 174 bytes)
 * unit: 271_test_mode_manager (address-natural: after init_subobject_with_pointers 0x10510c76)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_bind_eight_slots_0x800(int param_1)

{
  **(int **)(param_1 + 0x800) = param_1 + 0x6e8;
  *(int *)(*(int *)(param_1 + 0x800) + 4) = param_1 + 0x704;
  *(int *)(*(int *)(param_1 + 0x800) + 8) = param_1 + 0x720;
  *(int *)(*(int *)(param_1 + 0x800) + 0xc) = param_1 + 0x73c;
  *(int *)(*(int *)(param_1 + 0x800) + 0x10) = param_1 + 0x774;
  *(int *)(*(int *)(param_1 + 0x800) + 0x14) = param_1 + 0x790;
  *(int *)(*(int *)(param_1 + 0x800) + 0x18) = param_1 + 0x7ac;
  *(int *)(*(int *)(param_1 + 0x800) + 0x1c) = param_1 + 0x7c8;
  *(uint8_t *)(*(int *)(param_1 + 0x800) + 0x20) = *(uint8_t *)(param_1 + 0x2a);
  *(uint8_t *)(*(int *)(param_1 + 0x800) + 0x21) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x800) + 0x22) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x800) + 0x23) = *(uint8_t *)(param_1 + 0x2b);
  return;
}

/* @k10d FUN_10510e34 @ 0x10510e34
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 322 bytes)
 * unit: 271_test_mode_manager (address-natural: after init_subobject_with_pointers 0x10510c76)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_accumulate_totals_0x69c_0x6a0(int param_1)

{
  *(uint32_t *)(param_1 + 0x134) = *(uint32_t *)(param_1 + 0x780);
  *(uint32_t *)(param_1 + 0x138) = *(uint32_t *)(param_1 + 0x79c);
  *(uint32_t *)(param_1 + 0x13c) = *(uint32_t *)(param_1 + 0x7b8);
  *(uint32_t *)(param_1 + 0x140) = *(uint32_t *)(param_1 + 0x7d4);
  if (*(char *)(param_1 + 0x2c) == '\0') {
    if (*(char *)(param_1 + 0x695) == '\0') {
      *(int *)(param_1 + 0x69c) =
           *(int *)(param_1 + 0x134) + *(int *)(param_1 + 0x874) + *(int *)(param_1 + 0x13c);
    }
    else {
      *(int *)(param_1 + 0x69c) =
           *(int *)(param_1 + 0x134) + *(int *)(param_1 + 0x870) + *(int *)(param_1 + 0x13c);
    }
    if (*(char *)(param_1 + 0x694) == '\0') {
      if ((*(char *)(param_1 + 0x30) == '\0') || (*(char *)(param_1 + 0x28) == '\0')) {
        *(int *)(param_1 + 0x6a0) =
             *(int *)(param_1 + 0x13c) + *(int *)(param_1 + 0x104) +
             *(int *)(param_1 + 0x140) + *(int *)(param_1 + 0x878);
      }
      else {
        *(int *)(param_1 + 0x6a0) =
             *(int *)(param_1 + 0x13c) + *(int *)(param_1 + 0x144) +
             *(int *)(param_1 + 0x140) + *(int *)(param_1 + 0x878);
      }
    }
    else {
      *(int *)(param_1 + 0x6a0) =
           *(int *)(param_1 + 0x86c) + *(int *)(param_1 + 0x104) +
           *(int *)(param_1 + 0x140) + *(int *)(param_1 + 0x87c);
    }
    *(uint32_t *)(param_1 + 0x698) = 0;
    if (*(char *)(param_1 + 0x2a) != '\0') {
      *(int *)(param_1 + 0x698) = *(int *)(param_1 + 0x698) + *(int *)(param_1 + 0x69c);
    }
    if (*(char *)(param_1 + 0x2b) != '\0') {
      *(int *)(param_1 + 0x698) = *(int *)(param_1 + 0x698) + *(int *)(param_1 + 0x6a0);
    }
  }
  return;
}

/* @k10d build_event_record_and_dispatch @ 0x10510f76
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Populates a struct at param_1+0x804 with fields from param_1+0x808-0x814 and
 *   conditionally triggers four subsystem callbacks.
 * summary:
 *   The function first performs two virtual calls (slots 2 and 3) on an object at
 *   param_1+0x8d4 if param_2 or param_3 are non-zero. It then copies four 32-bit values
 *   from offsets 0x808, 0x80c, 0x810, and 0x814 into a record at the address stored in
 *   param_1+0x804, initializing several byte fields to zero. Based on flags at
 *   param_1+0x6a4 and 0x6a5, it copies byte values from param_1+0x2a and 0x2b into the
 *   record. Finally, it checks four conditions via get_sysparam_store_byte (with indices 0,
 *   1, 0x11, and 0x13) and calls specific handlers (append_bytes_to_ring_buffer,
 *   emit_state_values_to_stream, copy_null_terminated_string, serialize_state_to_buffer) if
 *   the conditions are met, setting corresponding status bits in the record.
 * @end */

void build_event_record_and_dispatch(int param_1,int param_2,int param_3,int param_4,char param_5)

{
  uint8_t uVar3;
  uint32_t uVar1;
  int iVar2;
  
  if (param_2 != 0) {
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[33].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[33].adj + param_1,
               *(uint32_t *)(param_1 + 0x808));
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[33].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[33].adj + param_1,
               *(uint32_t *)(param_1 + 0x810));
  }
  if (param_3 != 0) {
    if (*(char *)(param_1 + 0x2c) != '\0') {
      *(int *)(param_1 + 0x64c) = *(int *)(param_1 + 0x64c) + 1;
    }
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[35].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[35].adj + param_1,
               *(uint32_t *)(param_1 + 0x80c));
    (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[35].fn)
              (((vtbl_entry*)(*(int *)(param_1 + 0x8d4)))[35].adj + param_1,
               *(uint32_t *)(param_1 + 0x814));
  }
  **(uint32_t **)(param_1 + 0x804) = *(uint32_t *)(param_1 + 0x808);
  *(uint32_t *)(*(int *)(param_1 + 0x804) + 4) = *(uint32_t *)(param_1 + 0x80c);
  *(uint32_t *)(*(int *)(param_1 + 0x804) + 0xc) = *(uint32_t *)(param_1 + 0x810);
  *(uint32_t *)(*(int *)(param_1 + 0x804) + 0x10) = *(uint32_t *)(param_1 + 0x814);
  *(uint8_t *)(*(int *)(param_1 + 0x804) + 8) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x804) + 9) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x804) + 0x14) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x804) + 0x15) = 0;
  if (*(char *)(param_1 + 0x6a4) != '\0') {
    if (param_2 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = *(uint8_t *)(param_1 + 0x2a);
    }
    *(uint8_t *)(*(int *)(param_1 + 0x804) + 8) = uVar3;
    if (param_3 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = *(uint8_t *)(param_1 + 0x2b);
    }
    *(uint8_t *)(*(int *)(param_1 + 0x804) + 9) = uVar3;
  }
  if (*(char *)(param_1 + 0x6a5) != '\0') {
    if (param_2 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = *(uint8_t *)(param_1 + 0x2a);
    }
    *(uint8_t *)(*(int *)(param_1 + 0x804) + 0x14) = uVar3;
    if (param_3 == 0) {
      uVar3 = 0;
    }
    else {
      uVar3 = *(uint8_t *)(param_1 + 0x2b);
    }
    *(uint8_t *)(*(int *)(param_1 + 0x804) + 0x15) = uVar3;
  }
  if (param_4 == 0) {
    if (param_5 != '\0') {
      *(uint8_t *)(*(int *)(param_1 + 0x804) + 8) = 1;
      *(uint8_t *)(*(int *)(param_1 + 0x804) + 9) = 0;
      **(uint32_t **)(param_1 + 0x808) = 6;
    }
  }
  else {
    *(uint8_t *)(*(int *)(param_1 + 0x804) + 8) = 1;
    *(uint8_t *)(*(int *)(param_1 + 0x804) + 9) = 0;
    **(uint32_t **)(param_1 + 0x808) = 5;
  }
  *(uint8_t *)(*(int *)(param_1 + 0x804) + 0x16) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x804) + 0x1c) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x804) + 0x1d) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x804) + 0x1e) = 0;
  *(uint8_t *)(*(int *)(param_1 + 0x804) + 0x1f) = 0;
  uVar1 = get_sysparam_store_instance();
  iVar2 = get_sysparam_store_byte((uint8_t *)(uVar1),(uint32_t)(0));
  if (iVar2 != 0) {
    iVar2 = param_1 + 0x880;
    *(uint8_t *)(*(int *)(param_1 + 0x804) + 0x16) = 1;
    append_bytes_to_ring_buffer(iVar2,0x105d5f34/*ROM*/,0);
    uVar1 = FUN_10511b1e((int)(param_1));
    copy_stream_bytes_into_struct((int)(iVar2),(void *)(uVar1),(int)(1),(void *)(0));
    append_newline_to_buffer(iVar2,0);
  }
  uVar1 = get_sysparam_store_instance();
  iVar2 = get_sysparam_store_byte((uint8_t *)(uVar1),(uint32_t)(1));
  if (iVar2 != 0) {
    uVar1 = test_mode_config_singleton();
    emit_state_values_to_stream(uVar1,param_1 + 0x880,param_1 + 0x148);
  }
  uVar1 = get_sysparam_store_instance();
  iVar2 = get_sysparam_store_byte((uint8_t *)(uVar1),(uint32_t)(0x11));
  if (iVar2 != 0) {
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 4) = *(uint32_t *)(param_1 + 0x34);
    **(uint32_t **)(param_1 + 0x818) = *(uint32_t *)(param_1 + 0x104);
    copy_null_terminated_string((char *)(*(int *)(param_1 + 0x818) + 8),(void *)0x105d5f54/*ROM*/);
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 0x5c) = 0;
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 0x58) = 0;
    *(uint8_t *)(*(int *)(param_1 + 0x804) + 0x1c) = 1;
  }
  uVar1 = get_sysparam_store_instance();
  iVar2 = get_sysparam_store_byte((uint8_t *)(uVar1),(uint32_t)(0x13));
  if (iVar2 != 0) {
    uVar1 = test_mode_config_singleton();
    serialize_state_to_buffer(uVar1,param_1 + 0x880);
  }
  return;
}

/* @k10d populate_struct_from_source_offsets @ 0x1051129a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Copies a series of 16-bit and 32-bit values from param_1 into a structured array at
 *   param_2.
 * summary:
 *   The function initializes a structure pointed to by param_2 by reading various fields
 *   from the object pointed to by param_1. It first calls an external function at
 *   0x10508af0 with param_2 as an argument. It then populates specific indices of the
 *   param_2 array with values derived from param_1, including byte flags, 16-bit values,
 *   32-bit pointers, and hardcoded constants like 0, 1, and 8. The layout suggests a
 *   complex configuration or state structure being built from a source object.
 * @end */

__attribute__((noinline, noipa)) void populate_struct_from_source_offsets(int param_1,uint *param_2)

{
  FUN_10508af0((int)(param_2));
  *param_2 = (uint)(*(char *)(param_1 + 0x695) == '\0');
  param_2[0x39] = param_1 + 0x148;
  param_2[1] = (uint)*(ushort *)(param_1 + 0x124);
  param_2[2] = (uint)*(ushort *)(param_1 + 0x126);
  param_2[3] = 0;
  param_2[4] = 0;
  param_2[5] = (uint)*(ushort *)(param_1 + 0x124);
  param_2[6] = (uint)*(ushort *)(param_1 + 0x126);
  param_2[7] = *(uint *)(param_1 + 0x134);
  param_2[8] = 1;
  param_2[9] = 1;
  *(uint16_t *)(param_2 + 10) = 8;
  param_2[0xb] = 1;
  param_2[0xc] = *(uint *)(param_1 + 0xdc);
  param_2[0xf] = (uint)*(ushort *)(param_1 + 0x848);
  param_2[0x10] = (uint)*(ushort *)(param_1 + 0x84a);
  param_2[0x11] = 0;
  param_2[0x12] = (uint)*(ushort *)(param_1 + 0x6a6);
  param_2[0x13] = (uint)*(ushort *)(param_1 + 0x848);
  param_2[0x14] = (uint)*(ushort *)(param_1 + 0x6a8);
  param_2[0x15] = *(uint *)(param_1 + 0x138);
  param_2[0x16] = 1;
  param_2[0x17] = 1;
  *(uint16_t *)(param_2 + 0x18) = 8;
  param_2[0x19] = 1;
  param_2[0x1a] = *(uint *)(param_1 + 0xe0);
  param_2[0x1d] = (uint)*(ushort *)(param_1 + 0x84c);
  param_2[0x1e] = (uint)*(ushort *)(param_1 + 0x84e);
  param_2[0x1f] = 0;
  param_2[0x20] = (uint)*(ushort *)(param_1 + 0x6aa);
  param_2[0x21] = (uint)*(ushort *)(param_1 + 0x84c);
  param_2[0x22] = (uint)*(ushort *)(param_1 + 0x6ac);
  param_2[0x23] = *(uint *)(param_1 + 0x13c);
  param_2[0x24] = 1;
  param_2[0x25] = 1;
  *(uint16_t *)(param_2 + 0x26) = 8;
  param_2[0x27] = 1;
  param_2[0x28] = *(uint *)(param_1 + 0xe4);
  return;
}

/* @k10d FUN_105113d6 @ 0x105113d6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 96 bytes)
 * unit: 271_test_mode_manager (address-natural: after populate_struct_from_source_offsets 0x1051129a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_scale_total_0x69c_to_0x698(int param_1)

{
  int iVar1;
  
  if (*(char *)(param_1 + 0x2c) == '\0') {
    *(uint32_t *)(param_1 + 0x69c) = 0;
    if (*(char *)(param_1 + 0x2b) == '\0') {
      iVar1 = 0;
    }
    else {
      iVar1 = *(int *)(param_1 + 0x6a0);
    }
  }
  else {
    *(uint *)(param_1 + 0x69c) =
         *(int *)(param_1 + 0x69c) *
         ((uint)*(ushort *)(param_1 + 0x67a) - (uint)*(ushort *)(param_1 + 0x678));
    if (*(char *)(param_1 + 0x2b) == '\0') {
      iVar1 = *(int *)(param_1 + 0x69c);
    }
    else {
      iVar1 = *(int *)(param_1 + 0x6a0) + *(int *)(param_1 + 0x69c);
    }
  }
  *(int *)(param_1 + 0x698) = iVar1;
  return;
}

/* @k10d populate_mode_config_struct @ 0x10511436
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * @end */

__attribute__((noinline, noipa)) void populate_mode_config_struct(int param_1,int *param_2)

{
  int iVar1;
  
  FUN_10508af0((int)(param_2));
  if (*(char *)(param_1 + 0x28) == '\0') {
    if (*(char *)(param_1 + 0x694) == '\0') {
      *param_2 = 3;
    }
    else {
      *param_2 = 4;
    }
  }
  else {
    *param_2 = 2;
  }
  param_2[0x39] = param_1 + 0x148;
  param_2[1] = (uint)*(ushort *)(param_1 + 0x128);
  param_2[2] = (uint)*(ushort *)(param_1 + 0x12a);
  param_2[3] = 0;
  param_2[4] = 0;
  param_2[5] = (uint)*(ushort *)(param_1 + 0x128);
  param_2[6] = (uint)*(ushort *)(param_1 + 0x12a);
  param_2[7] = *(int *)(param_1 + 0x140);
  param_2[8] = 1;
  param_2[9] = 1;
  *(uint16_t *)(param_2 + 10) = 8;
  param_2[0xb] = 1;
  param_2[0xc] = *(int *)(param_1 + 0xe8);
  param_2[0xf] = (uint)*(ushort *)(param_1 + 0x848);
  param_2[0x10] = (uint)*(ushort *)(param_1 + 0x84a);
  param_2[0x11] = 0;
  param_2[0x12] = (uint)*(ushort *)(param_1 + 0x6a6);
  param_2[0x13] = (uint)*(ushort *)(param_1 + 0x848);
  param_2[0x14] = (uint)*(ushort *)(param_1 + 0x6a8);
  param_2[0x15] = *(int *)(param_1 + 0x138);
  param_2[0x16] = 1;
  param_2[0x17] = 1;
  *(uint16_t *)(param_2 + 0x18) = 8;
  param_2[0x19] = 1;
  param_2[0x1a] = *(int *)(param_1 + 0xe0);
  if (*param_2 == 4) {
    param_2[0x1d] = (uint)*(ushort *)(param_1 + 0x84c);
    param_2[0x1e] = (uint)*(ushort *)(param_1 + 0x84e);
    param_2[0x1f] = 0;
    param_2[0x20] = (uint)*(ushort *)(param_1 + 0x6aa);
    param_2[0x21] = (uint)*(ushort *)(param_1 + 0x84c);
    param_2[0x22] = (uint)*(ushort *)(param_1 + 0x6ac);
    param_2[0x23] = *(int *)(param_1 + 0x86c);
    param_2[0x24] = 0;
    param_2[0x25] = 0;
    *(uint16_t *)(param_2 + 0x26) = 8;
    param_2[0x27] = 1;
    iVar1 = 0xf0;
  }
  else {
    param_2[0x1d] = (uint)*(ushort *)(param_1 + 0x84c);
    param_2[0x1e] = (uint)*(ushort *)(param_1 + 0x84e);
    param_2[0x1f] = 0;
    param_2[0x20] = (uint)*(ushort *)(param_1 + 0x6aa);
    param_2[0x21] = (uint)*(ushort *)(param_1 + 0x84c);
    param_2[0x22] = (uint)*(ushort *)(param_1 + 0x6ac);
    param_2[0x23] = *(int *)(param_1 + 0x13c);
    param_2[0x24] = 1;
    param_2[0x25] = 1;
    *(uint16_t *)(param_2 + 0x26) = 8;
    param_2[0x27] = 1;
    iVar1 = 0xe4;
  }
  param_2[0x28] = *(int *)(iVar1 + param_1);
  param_2[0x2b] = (uint)*(ushort *)(param_1 + 0xfe);
  param_2[0x2c] = (uint)*(ushort *)(param_1 + 0x100);
  param_2[0x2d] = 8;
  param_2[0x2e] = 8;
  param_2[0x2f] = (uint)*(ushort *)(param_1 + 0x108);
  param_2[0x30] = (uint)*(ushort *)(param_1 + 0x10a);
  iVar1 = *param_2;
  if (iVar1 == 2) {
    param_2[0x32] = 3;
    param_2[0x33] = 3;
    *(uint16_t *)(param_2 + 0x34) = 0xc;
    param_2[0x35] = 1;
    param_2[0x31] = *(int *)(param_1 + 0x144);
    iVar1 = 0xec;
  }
  else if (iVar1 == 3) {
    param_2[0x32] = 2;
    param_2[0x33] = 3;
    *(uint16_t *)(param_2 + 0x34) = 0xc;
    param_2[0x35] = 1;
    param_2[0x31] = *(int *)(param_1 + 0x104);
    iVar1 = 0x84;
  }
  else {
    if (iVar1 != 4) {
      return;
    }
    param_2[0x32] = 2;
    param_2[0x33] = 3;
    *(uint16_t *)(param_2 + 0x34) = 0xc;
    param_2[0x35] = 1;
    param_2[0x31] = *(int *)(param_1 + 0x104);
    iVar1 = 0x84;
  }
  param_2[0x36] = *(int *)(iVar1 + param_1);
  return;
}

/* @k10d FUN_10511686 @ 0x10511686
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 271_test_mode_manager (address-natural: after populate_mode_config_struct 0x10511436)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_reset_0x6a0_and_select_0x698(int param_1)

{
  uint32_t uVar1;
  
  *(uint32_t *)(param_1 + 0x6a0) = 0;
  if (*(char *)(param_1 + 0x2a) == '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)(param_1 + 0x69c);
  }
  *(uint32_t *)(param_1 + 0x698) = uVar1;
  return;
}

/* @k10d dispatch_event_by_type_105116a8 @ 0x105116a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 271_test_mode_manager (unit names are model-proposed)
 * purpose:
 *   Selects a data pair and label based on param_2, writes them to a struct at
 *   param_1+0x818, and calls a handler.
 * summary:
 *   The function switches on param_2 (0-8) to select specific offsets from the param_1
 *   struct and corresponding static data labels (DAT_105d5f58..DAT_105d5fd8). It writes the
 *   selected values into a pointer-referenced structure at param_1+0x818. Finally, it calls
 *   copy_null_terminated_string with the updated structure and the selected label. The
 *   default case calls format_string_to_buffer_10545140 before falling back to the case 0
 *   values.
 * @end */

/* WARNING: Instruction at (ram,0x105116bc) overlaps instruction at (ram,0x105116ba)
    */

void ae_pipe_dispatch_case_to_0x818(int param_1,void *param_2,uint32_t param_3,void *param_4)

{
  uint32_t uVar1;
  void *puVar2;
  int iVar3;
  uint32_t *puVar4;
  uint8_t auStack_58 [80];
  
  switch ((uintptr_t)param_2) {
  case 0x0:
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 4) = *(uint32_t *)(param_1 + 0xdc);
    puVar2 = &DAT_105d5f58/*ROM*/;
    **(uint32_t **)(param_1 + 0x818) = *(uint32_t *)(param_1 + 0x134);
    break;
  case 0x1:
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 4) = *(uint32_t *)(param_1 + 0xe0);
    puVar2 = &DAT_105d5f64/*ROM*/;
    **(uint32_t **)(param_1 + 0x818) = *(uint32_t *)(param_1 + 0x138);
    break;
  case 0x2:
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 4) = *(uint32_t *)(param_1 + 0xe4);
    puVar2 = &DAT_105d5f70/*ROM*/;
    **(uint32_t **)(param_1 + 0x818) = *(uint32_t *)(param_1 + 0x13c);
    break;
  case 0x3:
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 4) = *(uint32_t *)(param_1 + 0xec);
    puVar2 = &DAT_105d5f80/*ROM*/;
    **(uint32_t **)(param_1 + 0x818) = *(uint32_t *)(param_1 + 0x144);
    break;
  case 0x4:
    iVar3 = *(int *)(param_1 + 0x818);
    uVar1 = read_fourth_word_from_array(param_1 + 0x880,0);
    *(uint32_t *)(iVar3 + 4) = uVar1;
    puVar4 = *(uint32_t **)(param_1 + 0x818);
    uVar1 = compute_indexed_offset_delta(param_1 + 0x880,0);
    puVar2 = &DAT_105d5f8c/*ROM*/;
    *puVar4 = uVar1;
    break;
  case 0x5:
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 4) = *(uint32_t *)(param_1 + 0x84);
    puVar2 = &DAT_105d5f9c/*ROM*/;
    **(uint32_t **)(param_1 + 0x818) = *(uint32_t *)(param_1 + 0x104);
    break;
  case 0x6:
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 4) = *(uint32_t *)(param_1 + 0x84);
    puVar2 = &DAT_105d5fac/*ROM*/;
    **(uint32_t **)(param_1 + 0x818) = *(uint32_t *)(param_1 + 0x104);
    break;
  case 0x7:
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 4) = *(uint32_t *)(param_1 + 0x88);
    puVar2 = &DAT_105d5fbc/*ROM*/;
    **(uint32_t **)(param_1 + 0x818) = *(uint32_t *)(param_1 + 0x104);
    break;
  case 0x8:
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 4) = *(uint32_t *)(param_1 + 0x38);
    puVar2 = &DAT_105d5fc8/*ROM*/;
    **(uint32_t **)(param_1 + 0x818) = *(uint32_t *)(param_1 + 0x104);
    break;
  default:
    puVar2 = auStack_58;
    format_string_to_buffer_10545140(puVar2,&DAT_105d5fd8/*ROM*/,param_2,param_4);
    *(uint32_t *)(*(int *)(param_1 + 0x818) + 4) = *(uint32_t *)(param_1 + 0xdc);
    **(uint32_t **)(param_1 + 0x818) = *(uint32_t *)(param_1 + 0x134);
  }
  copy_null_terminated_string((char *)(*(int *)(param_1 + 0x818) + 8),puVar2);
  return;
}

/* @k10d FUN_10511880 @ 0x10511880
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 271_test_mode_manager (address-natural: after call_writer_with_context_and_arg 0x10511868)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_config_0x828_mode0(int param_1)

{
  *(uint16_t *)(*(int *)(param_1 + 0x828) + 0x34) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x828) + 0x36) = *(uint16_t *)(param_1 + 0x100);
  *(uint32_t *)(*(int *)(param_1 + 0x828) + 0x38) = *(uint32_t *)(param_1 + 0x84);
  *(uint32_t *)(*(int *)(param_1 + 0x828) + 0x3c) = *(uint32_t *)(param_1 + 0xec);
  *(uint32_t *)(*(int *)(param_1 + 0x828) + 0x40) = *(uint32_t *)(param_1 + 0x104);
  *(uint8_t *)(*(int *)(param_1 + 0x828) + 0x50) = 0;
  return;
}

/* @k10d FUN_105118d8 @ 0x105118d8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 172 bytes)
 * unit: 271_test_mode_manager (address-natural: after call_writer_with_context_and_arg 0x10511868)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_commit_0x828_and_sum_0x6a0(int param_1)

{
  if (*(int *)(*(int *)(param_1 + 0x828) + 0x48) == 1) {
    *(uint8_t *)(param_1 + 0x28) = 0;
  }
  else {
    *(uint32_t *)(param_1 + 0x144) = *(uint32_t *)(*(int *)(param_1 + 0x828) + 0x44);
  }
  *(uint8_t *)(param_1 + 0x30) = 1;
  if (*(char *)(param_1 + 0x28) != '\0') {
    if (*(int *)(param_1 + 0x140) == 0) {
      *(int *)(param_1 + 0x6a0) =
           *(int *)(param_1 + 0x85c) + *(int *)(param_1 + 0x144) +
           *(int *)(param_1 + 0x864) + *(int *)(param_1 + 0x878);
    }
    else {
      *(int *)(param_1 + 0x6a0) =
           *(int *)(param_1 + 0x13c) + *(int *)(param_1 + 0x144) +
           *(int *)(param_1 + 0x140) + *(int *)(param_1 + 0x878);
    }
  }
  *(uint32_t *)(param_1 + 0x698) = 0;
  if (*(char *)(param_1 + 0x2a) != '\0') {
    *(int *)(param_1 + 0x698) = *(int *)(param_1 + 0x698) + *(int *)(param_1 + 0x69c);
  }
  if (*(char *)(param_1 + 0x2b) != '\0') {
    *(int *)(param_1 + 0x698) = *(int *)(param_1 + 0x698) + *(int *)(param_1 + 0x6a0);
  }
  return;
}

/* @k10d FUN_10511984 @ 0x10511984
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 271_test_mode_manager (address-natural: after call_writer_with_context_and_arg 0x10511868)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_config_0x828_mode1(int param_1)

{
  *(uint16_t *)(*(int *)(param_1 + 0x828) + 0x34) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x828) + 0x36) = *(uint16_t *)(param_1 + 0x100);
  *(uint32_t *)(*(int *)(param_1 + 0x828) + 0x38) = *(uint32_t *)(param_1 + 0xec);
  *(uint32_t *)(*(int *)(param_1 + 0x828) + 0x3c) = *(uint32_t *)(param_1 + 0x84);
  *(uint32_t *)(*(int *)(param_1 + 0x828) + 0x40) = *(uint32_t *)(param_1 + 0x104);
  *(uint8_t *)(*(int *)(param_1 + 0x828) + 0x50) = 1;
  return;
}

/* @k10d FUN_105119dc @ 0x105119dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 90 bytes)
 * unit: 271_test_mode_manager (address-natural: after call_writer_with_context_and_arg 0x10511868)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void ae_pipe_init_desc_0x83c(int param_1)

{
  **(uint32_t **)(param_1 + 0x83c) = *(uint32_t *)(param_1 + 0x84);
  *(uint16_t *)(*(int *)(param_1 + 0x83c) + 4) = *(uint16_t *)(param_1 + 0xfe);
  *(uint16_t *)(*(int *)(param_1 + 0x83c) + 6) = *(uint16_t *)(param_1 + 0x100);
  *(uint *)(*(int *)(param_1 + 0x83c) + 8) = (uint)*(ushort *)(param_1 + 0xfc);
  *(uint8_t *)(*(int *)(param_1 + 0x83c) + 0xc) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x83c) + 0xd) = 1;
  *(uint8_t *)(*(int *)(param_1 + 0x83c) + 0xe) = 1;
  return;
}

