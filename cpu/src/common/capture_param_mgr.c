/* Target #141 Phase A: CaptureParamMgr (291_settings_manager) verbatim consolidation (82 -> 1).
 * 0x10530e4a..0x1053386c consolidated from cpu/src/291_settings_manager/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_pair_mgr.h"
#include "mode_state_ctrl_107.h"
#include "object_base.h"
#include "rtos_msg_task.h"
#include "rtos_task.h"
#include "usb_pipe_pair_base.h"
#include "usb_xfer_buf.h"
#include "usb_buf_util.h"
#include "rtos_event_flag.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_ctrl_channel.h"
#include "exif_makernote_visitor.h"
#include "exif_tag_entry.h"
#include "calendar_date.h"

/* @k10d copy_structured_buffer_blocks @ 0x10530e4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void copy_structured_buffer_blocks(void *param_1,ushort *param_2,ushort *param_3)

{
  int iVar1;
  int iVar2;
  ushort uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  int iVar13;
  
  *param_3 = *param_2;
  uVar3 = param_2[1];
  param_3[1] = uVar3;
  iVar4 = *(int *)(param_3 + 2);
  uVar10 = 0;
  if (uVar3 != 0) {
    do {
      uVar11 = (uint)*param_3;
      uVar9 = 0;
      if (uVar11 != 0) {
        do {
          iVar1 = uVar10 * 2 * uVar11;
          *(uint16_t *)(uVar9 * 2 + iVar4 + iVar1) =
               *(uint16_t *)((int)param_2 + uVar9 * 2 + iVar1 + 4);
          uVar11 = (uint)*param_3;
          uVar9 = uVar9 + 1 & 0xffff;
        } while (uVar9 < uVar11);
      }
      uVar10 = uVar10 + 1 & 0xffff;
    } while (uVar10 < param_3[1]);
  }
  iVar4 = (uint)param_3[1] * (uint)*param_3;
  iVar5 = *(int *)(param_3 + 4);
  iVar1 = iVar4 * 2 + 4;
  uVar10 = 0;
  if (param_3[1] != 0) {
    do {
      uVar11 = (uint)*param_3;
      uVar9 = 0;
      if (uVar11 != 0) {
        do {
          iVar6 = uVar10 * 2 * uVar11;
          *(uint16_t *)(uVar9 * 2 + iVar5 + iVar6) =
               *(uint16_t *)((int)param_2 + uVar9 * 2 + iVar6 + iVar1);
          uVar11 = (uint)*param_3;
          uVar9 = uVar9 + 1 & 0xffff;
        } while (uVar9 < uVar11);
      }
      uVar10 = uVar10 + 1 & 0xffff;
    } while (uVar10 < param_3[1]);
  }
  iVar5 = (uint)param_3[1] * (uint)*param_3;
  iVar6 = *(int *)(param_3 + 6);
  iVar1 = iVar5 * 2 + iVar1;
  uVar10 = 0;
  if (param_3[1] != 0) {
    do {
      uVar11 = (uint)*param_3;
      uVar9 = 0;
      if (uVar11 != 0) {
        do {
          iVar7 = uVar10 * 2 * uVar11;
          *(uint16_t *)(uVar9 * 2 + iVar6 + iVar7) =
               *(uint16_t *)((int)param_2 + uVar9 * 2 + iVar7 + iVar1);
          uVar11 = (uint)*param_3;
          uVar9 = uVar9 + 1 & 0xffff;
        } while (uVar9 < uVar11);
      }
      uVar10 = uVar10 + 1 & 0xffff;
    } while (uVar10 < param_3[1]);
  }
  iVar6 = (uint)param_3[1] * (uint)*param_3;
  iVar7 = *(int *)(param_3 + 8);
  iVar1 = iVar6 * 2 + iVar1;
  uVar10 = 0;
  if (param_3[1] != 0) {
    do {
      uVar11 = (uint)*param_3;
      uVar9 = 0;
      if (uVar11 != 0) {
        do {
          iVar8 = uVar10 * 2 * uVar11;
          *(uint16_t *)(uVar9 * 2 + iVar7 + iVar8) =
               *(uint16_t *)((int)param_2 + uVar9 * 2 + iVar8 + iVar1);
          uVar11 = (uint)*param_3;
          uVar9 = uVar9 + 1 & 0xffff;
        } while (uVar9 < uVar11);
      }
      uVar10 = uVar10 + 1 & 0xffff;
    } while (uVar10 < param_3[1]);
  }
  iVar7 = (uint)param_3[1] * (uint)*param_3;
  iVar8 = *(int *)(param_3 + 10);
  iVar1 = iVar7 * 2 + iVar1;
  uVar10 = 0;
  if (param_3[1] != 0) {
    do {
      uVar11 = (uint)*param_3;
      uVar9 = 0;
      if (uVar11 != 0) {
        do {
          iVar12 = uVar10 * 2 * uVar11;
          *(uint16_t *)(uVar9 * 2 + iVar8 + iVar12) =
               *(uint16_t *)((int)param_2 + uVar9 * 2 + iVar12 + iVar1);
          uVar11 = (uint)*param_3;
          uVar9 = uVar9 + 1 & 0xffff;
        } while (uVar9 < uVar11);
      }
      uVar10 = uVar10 + 1 & 0xffff;
    } while (uVar10 < param_3[1]);
  }
  iVar8 = (uint)param_3[1] * (uint)*param_3;
  iVar1 = iVar8 * 2 + iVar1;
  iVar12 = *(int *)(param_3 + 0xc);
  uVar10 = 0;
  if (param_3[1] != 0) {
    do {
      uVar11 = (uint)*param_3;
      uVar9 = 0;
      if (uVar11 != 0) {
        do {
          iVar13 = uVar10 * 4 * uVar11;
          *(uint32_t *)(uVar9 * 4 + iVar12 + iVar13) =
               *(uint32_t *)((int)param_2 + uVar9 * 4 + iVar13 + iVar1);
          uVar11 = (uint)*param_3;
          uVar9 = uVar9 + 1 & 0xffff;
        } while (uVar9 < uVar11);
      }
      uVar10 = uVar10 + 1 & 0xffff;
    } while (uVar10 < param_3[1]);
  }
  iVar12 = (uint)param_3[1] * (uint)*param_3;
  iVar13 = *(int *)(param_3 + 0xe);
  uVar10 = 0;
  if (param_3[1] != 0) {
    do {
      uVar11 = (uint)*param_3;
      uVar9 = 0;
      if (uVar11 != 0) {
        do {
          iVar2 = uVar10 * 4 * uVar11;
          *(uint32_t *)(uVar9 * 4 + iVar13 + iVar2) =
               *(uint32_t *)((int)param_2 + uVar9 * 4 + iVar2 + iVar12 * 4 + iVar1);
          uVar11 = (uint)*param_3;
          uVar9 = uVar9 + 1 & 0xffff;
        } while (uVar9 < uVar11);
      }
      uVar10 = uVar10 + 1 & 0xffff;
    } while (uVar10 < param_3[1]);
  }
  *(uint32_t *)(param_3 + 0x10) =
       *(uint32_t *)
        (param_2 +
        iVar4 + iVar5 + iVar6 + iVar7 + iVar8 + iVar12 * 2 +
                                                (uint)param_3[1] * (uint)*param_3 * 2 + 2);
  return;
}

/* @k10d call_subroutine_and_return_0x2026 @ 0x1053108a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls get_or_init_sram_buffer_1052c5b8 and returns the constant 0x2026.
 * summary:
 *   The function performs a single call to get_or_init_sram_buffer_1052c5b8 and then
 *   returns the fixed value 0x2026. It is invoked as virtual method slot 2 by two verified
 *   class structures and by two other functions. No other side effects or data
 *   manipulations are visible in the pseudocode.
 * @end */

uint32_t call_subroutine_and_return_0x2026(uint32_t param_x0)

{
  get_or_init_sram_buffer_1052c5b8();
  return 0x2026;
}

/* @k10d FUN_1053109c @ 0x1053109c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 218 bytes)
 * unit: 291_settings_manager (address-natural: after call_subroutine_and_return_0x2026 0x1053108a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1053109c(uint32_t param_1,uint8_t *param_2,int param_3)

{
  uint8_t *puVar1;
  int iVar2;
  
  puVar1 = (uint8_t *)(param_3 + 0x2038);
  *param_2 = 0;
  param_2[1] = 2;
  param_2[2] = 0x10;
  param_2[3] = 0x10;
  param_2[4] = 0x10;
  param_2[5] = 0x10;
  param_2 = param_2 + 6;
  iVar2 = 3;
  do {
    *param_2 = *puVar1;
    param_2[1] = puVar1[1];
    param_2[2] = puVar1[2];
    param_2[3] = puVar1[3];
    param_2 = param_2 + 4;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + 4;
  } while (-1 < iVar2);
  puVar1 = (uint8_t *)(param_3 + 0x2c);
  iVar2 = 0x3ff;
  do {
    *param_2 = *puVar1;
    param_2[1] = puVar1[1];
    param_2[2] = puVar1[2];
    param_2[3] = puVar1[3];
    param_2 = param_2 + 4;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + 4;
  } while (-1 < iVar2);
  puVar1 = (uint8_t *)(param_3 + 0x2038);
  iVar2 = 3;
  do {
    *param_2 = *puVar1;
    param_2[1] = puVar1[1];
    param_2[2] = puVar1[2];
    param_2[3] = puVar1[3];
    param_2 = param_2 + 4;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + 4;
  } while (-1 < iVar2);
  puVar1 = (uint8_t *)(param_3 + 0x102c);
  iVar2 = 0x3ff;
  do {
    *param_2 = *puVar1;
    param_2[1] = puVar1[1];
    param_2[2] = puVar1[2];
    param_2[3] = puVar1[3];
    param_2 = param_2 + 4;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + 4;
  } while (-1 < iVar2);
  return;
}

/* @k10d cls_1061e0fc_new @ 0x10531234
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x1061e0fc; returns param_1)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1061e0fc (vtable 0x1061e0fc, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x1061e0fc; returns param_1
 * @end */

uint32_t * cls_1061e0fc_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x24), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    rtos_msg_task_new((RtosMsgTask *)((param_1 + 1)));
    *param_1 = 0x1061e0fc;
    param_1[5] = 0x1061e12c;
    param_1[8] = 0;
  }
  return param_1;
}

/* @k10d cls_1061e0fc_delete @ 0x10531284
 * name: verified (structural evidence: stores vtable 0x1061e0fc to *this; heap_free(this) under (param_2 & 1))
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e0fc (vtable 0x1061e0fc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e0fc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1061e0fc_delete(cls_1061e0fc *param_1,uint param_2)

{
  if (param_1 != (cls_1061e0fc *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e0fc);
    ((uint32_t *)&(param_1->field_0x4))[4] = (uint32_t)((void *)0x1061e12c);
    rtos_msg_task_delete((RtosMsgTask *)(&param_1->base_105a2b50),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_helper_on_offset_field_105312d2 @ 0x105312d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls rtos_task_alloc_and_create on the field at param_1+4 with fixed arguments 0xf,
 *   0x1000, 4 and returns 1.
 * summary:
 *   The function takes an object pointer (param_1), passes the address of its 4th byte
 *   (param_1 + 4) as the first argument to rtos_task_alloc_and_create along with constants
 *   0xf, 0x1000, and 4. It then returns the constant 1. It is virtual method slot 2 of
 *   cls_1061e0fc. The specific role of rtos_task_alloc_and_create is unknown, so the
 *   operation is described mechanically as invoking a helper on a specific object field.
 * @end */

uint32_t call_helper_on_offset_field_105312d2(cls_1061e0fc *param_1)

{
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0xf,0x1000,4);
  return 1;
}

/* @k10d return_true_stub_105312ec @ 0x105312ec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_1061e0fc that simply returns 1.
 *   It has no callees, no side effects, and no access to memory or registers other than the
 *   return value. The specific camera subsystem role cannot be determined from the code
 *   alone.
 * @end */

uint32_t return_true_stub_105312ec(void)

{
  return 1;
}

/* @k10d empty_stub_105312f0 @ 0x105312f0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 291_settings_manager (address-natural: after return_true_stub_105312ec 0x105312ec)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_105312f0(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d dispatch_event_0x1180001 @ 0x105312f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks for event ID 0x1180001 and dispatches it to a virtual handler with optional sub-
 *   calls.
 * summary:
 *   Validates that param_2 is non-null and its third field equals 0x1180001. If valid, it
 *   calls an unknown function at 0x10529e56 with data from param_1 and param_2. It
 *   conditionally calls iterate_and_call_handler_for_entries and
 *   iterate_and_dispatch_param_records based on non-zero bytes in the event payload.
 *   Finally, it invokes virtual slot 2 of the object pointed to by param_2[0] with the
 *   event ID and a parameter from param_2[3].
 * @end */

void dispatch_event_0x1180001(cls_1061e0fc *param_1,int *param_2)

{
  uint32_t *puVar1;
  int iVar2;
  
  if ((param_2 != (int *)0x0) && (param_2[2] == 0x1180001)) {
    puVar1 = (uint32_t *)param_2[1];
    FUN_10529e56
              (param_1->field_0x20,*(uint16_t *)(puVar1 + 1),*(uint16_t *)((int)puVar1 + 6),
               puVar1[2]);
    if (*(char *)(puVar1 + 3) != '\0') {
      iterate_and_call_handler_for_entries(param_1->field_0x20,*puVar1);
    }
    if (*(char *)((int)puVar1 + 0xd) != '\0') {
      iterate_and_dispatch_param_records(param_1->field_0x20,*puVar1);
    }
    iVar2 = *(int *)*param_2;
    (((vtbl_entry*)(iVar2))[2].fn)(*param_2 + (int)((vtbl_entry*)(iVar2))[2].adj,0x1180001,param_2[3]);
  }
  return;
}

/* @k10d xor_encrypt_buffer_block @ 0x10531378
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a byte buffer and XORs it with a 4-byte key and an incrementing counter.
 * summary:
 *   The function first copies param_2 bytes from param_2 to param_3. It then derives a
 *   4-byte key from four single-byte callees (read_byte_at_offset_three,
 *   read_byte_at_offset_5, read_byte_at_offset_six, read_byte_at_offset_seven) applied to
 *   param_4. It XORs the destination buffer in 4-byte chunks with the key and a counter
 *   that increments by 0x15e6b7 per chunk, handling the tail bytes individually. The
 *   arithmetic on param_1[1]*param_1[2] suggests param_1 holds width/height or similar
 *   dimensions for the buffer size.
 * @end */

void xor_encrypt_buffer_block(uint *param_1,int param_2,int param_3,void *param_4)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  
  iVar1 = (int)(((uint)((int)(param_1[1] * param_1[2]) >> 4) >> 0x1b) + param_1[1] * param_1[2]) >>
          5;
  bVar4 = read_byte_at_offset_three(param_4);
  bVar5 = read_byte_at_offset_5(param_4);
  bVar6 = read_byte_at_offset_six(param_4);
  bVar7 = read_byte_at_offset_seven(param_4);
  *param_1 = (uint)bVar4 << 0x18 | (uint)bVar5 << 0x10 | (uint)bVar6 << 8 | (uint)bVar7;
  uVar2 = param_1[1];
  while (uVar2 != 0) {
    uVar2 = uVar2 - 1;
    *(uint8_t *)(uVar2 + param_3) = *(uint8_t *)(uVar2 + param_2);
  }
  if (0 < iVar1) {
    iVar3 = 0;
    iVar1 = iVar1 + -3;
    uVar2 = 0;
    if (2 < iVar1) {
      do {
        *(uint *)(iVar3 + param_3) = *(uint *)(iVar3 + param_3) ^ *param_1 ^ uVar2 ^ 0xffffffff;
        *(uint *)(iVar3 + 4 + param_3) =
             *(uint *)(iVar3 + 4 + param_3) ^ *param_1 ^ uVar2 + 0x15e6b7 ^ 0xffffffff;
        *(uint *)(iVar3 + 8 + param_3) =
             *(uint *)(iVar3 + 8 + param_3) ^ *param_1 ^ uVar2 + 0x2bcd6e ^ 0xffffffff;
        uVar2 = uVar2 + 0x41b425;
        iVar1 = iVar1 + -3;
        iVar3 = iVar3 + 0xc;
      } while (-1 < iVar1);
    }
    for (iVar1 = iVar1 + 2; -1 < iVar1; iVar1 = iVar1 + -1) {
      *(uint *)(iVar3 + param_3) = *(uint *)(iVar3 + param_3) ^ *param_1 ^ uVar2 ^ 0xffffffff;
      uVar2 = uVar2 + 0x15e6b7;
      iVar3 = iVar3 + 4;
    }
  }
  return;
}

/* @k10d empty_stub_1053160e @ 0x1053160e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 291_settings_manager (address-natural: after xor_encrypt_buffer_block 0x10531378)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void empty_stub_1053160e(void)

{
  return;
}

/* @k10d cls_1061e14c_new @ 0x10531614
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x1061e14c; returns param_1)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1061e14c (vtable 0x1061e14c, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x1061e14c; returns param_1
 * @end */

cls_105b81b0 *
cls_1061e14c_new(cls_1061e14c *param_1,uint32_t param_2,uint32_t param_3,int param_4)

{
  uint32_t uVar1;
  
  if ((param_1 != (cls_1061e14c *)0x0) ||
     (param_1 = (cls_1061e14c *)heap_alloc((void *)0x20), (cls_105b81b0 *)param_1 != (cls_105b81b0 *)0x0)) {
    usb_pipe_pair_base_new((UsbPipePairBase *)(uintptr_t)((cls_105b81b0 *)param_1));
    ((cls_105b81b0 *)param_1)->field_0x0 = 0x1061e14c;
    ((cls_105b81b0 *)param_1)->field1_0x4 = 0;
    ((cls_105b81b0 *)param_1)->field2_0x8 = param_2;
    ((cls_105b81b0 *)param_1)->field3_0xc = 0;
    ((cls_105b81b0 *)param_1)->field4_0x10 = param_3;
    ((cls_105b81b0 *)param_1)->field5_0x14 = param_4;
    uVar1 = (uintptr_t)(usb_xfer_buf_new((UsbXferBuf *)(uintptr_t)((uint32_t *)0x0)));
    ((cls_105b81b0 *)param_1)->field6_0x18 = uVar1;
    ((cls_105b81b0 *)param_1)->field7_0x1c = 0;
  }
  return (cls_105b81b0 *)param_1;
}

/* @k10d cls_1061e14c_delete @ 0x1053167c
 * name: verified (structural evidence: stores vtable 0x1061e14c to *this; heap_free(this) under (param_2 & 1))
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e14c (vtable 0x1061e14c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e14c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1061e14c_delete(cls_1061e14c *param_1,uint param_2)

{
  if (param_1 != (cls_1061e14c *)0x0) {
    param_1->field_0x0 = 0x1061e14c;
    usb_xfer_buf_delete((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x18)),(uint)(3));
    param_1->field_0x4 = 0;
    param_1->field_0x1c = 0;
    usb_pipe_pair_base_delete((UsbPipePairBase *)(uintptr_t)(param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d return_1_stub_105316ca @ 0x105316ca
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 291_settings_manager (address-natural: after cls_1061e14c_delete 0x1053167c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_105316ca(void)

{
  return 1;
}

/* @k10d invoke_virtual_slot_and_clear_fields_105316ce @ 0x105316ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

uint32_t invoke_virtual_slot_and_clear_fields_105316ce(cls_1061e14c *param_1)

{
  int *piVar1;
  uint32_t uVar2;
  
  piVar1 = (int *)param_1->field_0x4;
  if (piVar1 == (int *)0x0) {
    uVar2 = 1;
  }
  else {
    uVar2 = (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1);
  }
  param_1->field_0xc = 0;
  usb_xfer_buf_reset((UsbXferBuf *)(uintptr_t)((void*)(param_1->field_0x18)),0);
  param_1->field_0x1c = 0;
  return uVar2;
}

/* @k10d empty_stub_10531714 @ 0x10531714
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 291_settings_manager (address-natural: after invoke_virtual_slot_and_clear_fields_105316ce 0x105316ce)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_10531714(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d FUN_10531716 @ 0x10531716
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 291_settings_manager (address-natural: after invoke_virtual_slot_and_clear_fields_105316ce 0x105316ce)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_10531716(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 4) = param_2;
  return;
}

/* @k10d dispatch_virtual_slot_8_1053171c @ 0x1053171c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void dispatch_virtual_slot_8_1053171c(cls_1061e14c *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[8].fn)(param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[8].adj);
  return;
}

/* @k10d invoke_virtual_slot_seven_10531736 @ 0x10531736
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_slot_seven_10531736(cls_1061e14c *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[9].fn)(param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[9].adj);
  return;
}

/* @k10d dispatch_buffer_update_event @ 0x10531750
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Updates a buffer descriptor and invokes a virtual method to process the change.
 * summary:
 *   The function modifies fields in a structure pointed to by param_1, specifically at
 *   offsets 0xc, 0x1c, and 0x18. It conditionally calls a helper at 0x104ad2d4 with
 *   parameters derived from the structure. Finally, it performs a virtual function call via
 *   a vtable pointer stored at param_1 + 4, using slot 0x34 (slot 6) to pass param_2 and
 *   the updated pointer from param_1 + 0x18.
 * @end */

void dispatch_buffer_update_event(cls_1061e14c *param_1,int param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  if ((param_2 == 0) || (param_3 == 0)) {
    param_1->field_0xc = 0;
    param_1->field_0x1c = 0;
    usb_xfer_buf_reset((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x18)),(int)(0));
  }
  else {
    uVar1 = param_1->field_0xc;
    if (uVar1 == 0) {
      if ((uint)param_1->field_0x8 < (uint)(*(int *)(param_3 + 4) - *(int *)(param_3 + 0xc))) {
        param_1->field_0x1c = param_3;
        usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x18)),param_1->field_0x10,param_1->field_0x8,0);
        param_3 = param_1->field_0x18;
      }
    }
    else {
      uVar2 = param_1->field_0x14;
      if (uVar1 <= (uint)param_1->field_0x14) {
        uVar2 = uVar1;
      }
      param_1->field_0x1c = param_3;
      usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x18)),param_1->field_0x10,uVar2,0);
      param_3 = param_1->field_0x18;
    }
  }
  iVar3 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar3))[6].fn)(param_1->field_0x4 + (int)((vtbl_entry*)(iVar3))[6].adj,param_2,param_3);
  return;
}

/* @k10d dispatch_buffer_event_via_vtable @ 0x105317f6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object, and if the result is 2, processes a buffer state
 *   change and calls a second virtual method.
 * summary:
 *   The function retrieves a pointer from param_1+4 and calls virtual slot 7 (offset 0x3c).
 *   If the return value is 2 and a flag at param_1+0x1c is set, it calls
 *   read_little_endian_word_104acb5e and dispatch_buffer_copy to compute a size. It then
 *   calls a function at 0x104ad2d4 with computed parameters. Finally, it calls virtual slot
 *   6 (offset 0x34) with the result. The specific subsystem is not identifiable from the
 *   provided callees.
 * @end */

int dispatch_buffer_event_via_vtable(cls_1061e14c *param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  
  iVar5 = *(int *)param_1->field_0x4;
  iVar5 = (((vtbl_entry*)(iVar5))[7].fn)(param_1->field_0x4 + (int)((vtbl_entry*)(iVar5))[7].adj);
  if ((param_1->field_0x1c != 0) && (iVar5 == 2)) {
    uVar4 = ((uint32_t *)param_1->field_0x18)[3];
    if (param_1->field_0xc == 0) {
      uVar2 = usb_buf_read_le(*(void **)param_1->field_0x18,4);
      param_1->field_0xc = uVar2;
    }
    iVar3 = usb_xfer_buf_copy_to_buf((UsbXferBuf *)(uintptr_t)((void*)(param_1->field_0x18)),(UsbXferBuf *)(uintptr_t)((void*)(param_1->field_0x1c)),uVar4);
    uVar1 = param_1->field_0xc - iVar3;
    param_1->field_0xc = uVar1;
    uVar2 = *(int *)(param_1->field_0x1c + 4) - *(int *)(param_1->field_0x1c + 0xc);
    if (uVar1 <= uVar2) {
      uVar2 = uVar1;
    }
    if ((uVar1 == 0) || (uVar2 == 0)) {
      param_1->field_0x1c = 0;
      usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x18)),0,0,0);
    }
    else {
      usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x18)),param_1->field_0x10,uVar2,0);
      iVar5 = *(int *)param_1->field_0x4;
      iVar5 = (((vtbl_entry*)(iVar5))[6].fn)
                        (param_1->field_0x4 + (int)((vtbl_entry*)(iVar5))[6].adj,1,param_1->field_0x18);
    }
  }
  return iVar5;
}

/* @k10d cls_1061e19c_new @ 0x105318c4
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x1061e19c; returns param_1)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1061e19c (vtable 0x1061e19c, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x1061e19c; returns param_1
 * @end */

uint32_t * cls_1061e19c_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x14), param_1 != (uint32_t *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(param_1));
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(param_1 + 1));
    *param_1 = 0x1061e19c;
    param_1[1] = 0x1061e1cc;
    param_1[2] = 0;
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)((param_1 + 3))));
  }
  return param_1;
}

/* @k10d cls_1061e19c_delete @ 0x10531920
 * name: verified (structural evidence: stores vtable 0x1061e19c to *this; heap_free(this) under (param_2 & 1))
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e19c (vtable 0x1061e19c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e19c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1061e19c_delete(cls_1061e19c *param_1,uint param_2)

{
  if (param_1 != (cls_1061e19c *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x1061e19c);
    param_1->field_0x4 = 0x1061e1cc;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&param_1->field_0xc), 2);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_word_from_global_to_offset_8 @ 0x1053197c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a 32-bit word from a global pointer's offset 0x20 into param_1+8 and calls a
 *   helper on param_1+0xc.
 * summary:
 *   Calls cpucom_channel_mgr_get_instance to obtain a pointer, dereferences offset
 *   0x20 of that pointer, and stores the result at param_1+8. Then calls wait_flg_obj with
 *   param_1+0xc and 0. Returns 1. The specific subsystem role is not determinable from the
 *   available callees.
 * @end */

uint32_t copy_word_from_global_to_offset_8(cls_1061e19c *param_1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  param_1->field_0x8 = *(uint32_t *)(iVar1 + 0x20);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0xc), 0);
  return 1;
}

/* @k10d return_true_stub_105319a8 @ 0x105319a8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_1061e19c, which derives from cls_1059e4e0. No callees are present and no
 *   memory accesses occur, so the specific camera subsystem role cannot be determined from
 *   the code alone.
 * @end */

uint32_t return_true_stub_105319a8(void)

{
  return 1;
}

/* @k10d empty_stub_105319ac @ 0x105319ac
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 291_settings_manager (address-natural: after return_true_stub_105319a8 0x105319a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_105319ac(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d set_flag_on_two_event_ids_105319ae @ 0x105319ae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets a flag in an object field when the event ID matches one of two specific values.
 * summary:
 *   Checks if param_2 equals 0x1040007 or 0x1040015. If so, calls set_flg_obj on the field
 *   at offset 0xc of the object pointed to by param_1. Returns 0 unconditionally. The
 *   specific meaning of the event IDs and the flag is not determinable from the pseudocode
 *   alone.
 * @end */

uint32_t set_flag_on_two_event_ids_105319ae(cls_1061e19c *param_1,int param_2)

{
  if ((param_2 == 0x1040007) || (param_2 == 0x1040015)) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0xc), 0x1);
  }
  return 0;
}

/* @k10d init_and_check_object @ 0x105319da
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object field and conditionally sets a flag based on a check result.
 * summary:
 *   The function calls eventflag_clr_flg to initialize the field at offset 0xc of the
 *   object pointed to by param_1. It then calls cpucom_ctrl_cmd_0x76 with fields at
 *   offsets 8 and 4. If the result is non-zero, it calls twai_flg_obj to set a flag on the
 *   object at offset 0xc. The return value is the result of cpucom_ctrl_cmd_0x76.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int init_and_check_object(int param_1)

{
  int iVar1;
  
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0xc)), 1);
  iVar1 = cpucom_ctrl_cmd_0x76((CpucomCtrlChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 8))), (char *)(param_1 + 4));
  if (iVar1 != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0xc)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  }
  return iVar1;
}

/* @k10d init_and_start_timer_object @ 0x10531a24
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a timer object field and conditionally starts a timer if a setup call
 *   succeeds.
 * summary:
 *   The function calls eventflag_clr_flg to initialize the field at offset 0xc of the
 *   object passed in param_1. It then calls cpucom_ctrl_cmd_0x7f with
 *   fields at offsets 8 and 4. If cpucom_ctrl_cmd_0x7f returns non-zero,
 *   it calls twai_flg_obj to set a flag or start a timer associated with the object. The
 *   return value of cpucom_ctrl_cmd_0x7f is returned to the caller.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int init_and_start_timer_object(int param_1)

{
  int iVar1;
  
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0xc)), 1);
  iVar1 = cpucom_ctrl_cmd_0x7f((CpucomCtrlChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 8))), (char *)(param_1 + 4));
  if (iVar1 != 0) {
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0xc)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
  }
  return iVar1;
}

/* @k10d cls_1061e22c_new @ 0x10531a6e
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x1061e22c; returns param_1)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1061e22c (vtable 0x1061e22c, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x1061e22c; returns param_1
 * @end */

cls_1061e22c * cls_1061e22c_new(cls_1061e22c *param_1)

{
  if ((param_1 != (cls_1061e22c *)0x0) ||
     (param_1 = (cls_1061e22c *)heap_alloc((void *)0x24), param_1 != (cls_1061e22c *)0x0)) {
    exif_tag_visitor_base_new((ExifTagVisitorBase *)param_1);
    cls_105b9734_new((cls_105b9734 *)&param_1->field_0x4);
    param_1->field_0x0 = 0x1061e22c;
    param_1->field_0x8 = 0x1061e25c;
    param_1->field_0xc = 0;
    param_1->field_0x10 = 0;
    param_1->field_0x14 = 0;
    param_1->field_0x18 = 0;
    param_1->field_0x1c = 0;
    param_1->field_0x20 = 0;
  }
  return param_1;
}

/* @k10d cls_1061e22c_delete @ 0x10531ad4
 * name: verified (structural evidence: stores vtable 0x1061e22c to *this; heap_free(this) under (param_2 & 1))
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1061e22c (vtable 0x1061e22c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1061e22c to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_1061e22c_delete(cls_1061e22c *param_1,uint param_2)

{
  if (param_1 != (cls_1061e22c *)0x0) {
    param_1->field_0x0 = 0x1061e22c;
    param_1->field_0x8 = 0x1061e25c;
    reset_vtable_and_free_if_flagged_104cee74(&param_1->field_0x4,0);
    exif_tag_visitor_base_delete((ExifTagVisitorBase *)param_1, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d store_two_values_and_call_helper @ 0x10531b22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void store_two_values_and_call_helper(cls_1061e22c *param_1,uint32_t param_2,uint32_t param_3)

{
  param_1->field_0xc = param_2;
  param_1->field_0x10 = param_3;
  traverse_tree_with_virtual_handlers((uint32_t)&param_1->field_0x4,*(uint32_t *)(param_1->field_0xc + 4),0,0);
  return;
}

/* @k10d FUN_10531b4a @ 0x10531b4a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 82 bytes)
 * unit: 291_settings_manager (address-natural: after store_two_values_and_call_helper 0x10531b22)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10531b4a(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if (*(int *)(param_1 + 0x10) != 0) {
    iVar2 = *(int *)(*(int *)(param_1 + 0x10) + 0x1b0);
    *(int *)(param_1 + 0x14) = iVar2;
    if (iVar2 != 0) {
      *(uint32_t *)(param_1 + 0x18) = *(uint32_t *)(iVar2 + 0x4c4);
      *(int *)(param_1 + 0x1c) = *(int *)(param_1 + 0x14) + 0x164;
      *(uint32_t *)(param_1 + 0x20) = 0xffffffff;
    }
    uVar1 = 0;
    if ((*(int *)(param_1 + 0x14) != 0) && (*(int *)(param_1 + 0x18) != 0)) {
      uVar1 = 1;
    }
  }
  return uVar1;
}

/* @k10d dispatch_event_by_code_10531b9c @ 0x10531b9c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches to a specific handler function based on a 16-bit event code when the type
 *   parameter is 4.
 * summary:
 *   The function checks if param_3 equals 4. If so, it reads a 16-bit value from param_2
 *   and uses a large nested if-else chain to call one of approximately 40 distinct handler
 *   functions (store_callee_result_at_offset_0x4d4 through
 *   copy_buffer_from_callback_10532de2) based on the specific code value. It returns 1 if
 *   the type is 4 (regardless of whether a specific handler was found), and 0 otherwise.
 *   The specific camera subsystem is not identifiable from the generic handler addresses.
 * @end */

/* WARNING: Instruction at (ram,0x10531bac) overlaps instruction at (ram,0x10531baa)
    */

uint32_t dispatch_event_by_code_10531b9c(uint32_t param_1,ushort *param_2,int param_3)

{
  ushort uVar1;
  uint32_t uVar2;
  
  if (param_3 == 4) {
    uVar1 = *param_2;
    if (uVar1 == 0x5d) {
      compute_and_send_checksum((uint32_t)param_1, (uint32_t)param_2);
      uVar2 = 1;
    }
    else if (uVar1 < 0x5e) {
      if (uVar1 == 0x25) {
        set_flag_from_lookup_result((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 < 0x26) {
        if (uVar1 == 0x18) {
          dispatch_three_param_calls((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else if (uVar1 < 0x19) {
          if (uVar1 == 5) {
            store_callee_result_at_offset_0x4d4((uint32_t)param_1,(void *)(uint32_t)param_2);
            uVar2 = 1;
          }
          else if (uVar1 == 6) {
            write_four_fields_to_object((uint32_t)param_1, (uint32_t)param_2);
            uVar2 = 1;
          }
          else if (uVar1 == 7) {
            write_three_bytes_to_object((uint32_t)param_1, (uint32_t)param_2);
            uVar2 = 1;
          }
          else if (uVar1 == 0x12) {
            store_scaled_value_at_offset((uint32_t)param_1,(void *)(uint32_t)param_2);
            uVar2 = 1;
          }
          else {
            uVar2 = 1;
          }
        }
        else if (uVar1 == 0x19) {
          store_result_at_offset_0x20((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else if (uVar1 == 0x22) {
          set_flag_from_query_result_10532232((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else if (uVar1 == 0x23) {
          check_and_report_status_byte((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else if (uVar1 == 0x24) {
          check_and_log_value((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else {
          uVar2 = 1;
        }
      }
      else if (uVar1 == 0x3d) {
        store_result_at_object_offset((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 < 0x3e) {
        if (uVar1 == 0x26) {
          set_flag_from_query_result_10532316((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else if (uVar1 == 0x27) {
          write_inverted_pair_to_buffer((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else if (uVar1 == 0x28) {
          read_and_invert_four_bytes((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else if (uVar1 == 0x37) {
          write_flag_from_lookup((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else {
          uVar2 = 1;
        }
      }
      else if (uVar1 == 0x47) {
        dispatch_virtual_call_with_param_1053248a((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x49) {
        store_query_result_as_bool((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x50) {
        check_and_log_state_11((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x5c) {
        invoke_virtual_method_on_object_1053270c((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else {
        uVar2 = 1;
      }
    }
    else if (uVar1 == 0x20d) {
      scale_four_channel_values((uint32_t)param_1, (uint32_t)param_2);
      uVar2 = 1;
    }
    else if (uVar1 < 0x20e) {
      if (uVar1 == 0x207) {
        invoke_virtual_method_on_nested_object_105327a6((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 < 0x208) {
        if (uVar1 == 0x200) {
          store_four_values_from_param2((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else if (uVar1 == 0x201) {
          store_four_shifted_values((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else if (uVar1 == 0x205) {
          dispatch_virtual_call_via_offset((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else if (uVar1 == 0x206) {
          dispatch_virtual_call_via_object_10532772((uint32_t)param_1, (uint32_t)param_2);
          uVar2 = 1;
        }
        else {
          uVar2 = 1;
        }
      }
      else if (uVar1 == 0x208) {
        dispatch_virtual_call_via_object_105327da((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x209) {
        dispatch_virtual_call_with_param_1053280e((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x20a) {
        invoke_virtual_method_on_nested_object_10532842((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x20b) {
        dispatch_virtual_call_with_param_10532876((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else {
        uVar2 = 1;
      }
    }
    else if (uVar1 == 0x220) {
      copy_bytes_from_buffer_10532c4e((uint32_t)param_1, (uint32_t)param_2);
      uVar2 = 1;
    }
    else if (uVar1 < 0x221) {
      if (uVar1 == 0x215) {
        write_five_values_to_object((uint32_t)param_1,(void *)(uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x216) {
        invoke_virtual_method_on_object_10532b3e((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x21e) {
        copy_four_bytes_to_struct((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x21f) {
        invoke_virtual_method_on_object_10532c1a((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else {
        uVar2 = 1;
      }
    }
    else if (uVar1 == 0x3ff) {
      copy_32_bytes_from_callback((uint32_t)param_1, (uint32_t)param_2);
      uVar2 = 1;
    }
    else if (uVar1 < 0x400) {
      if (uVar1 == 0x222) {
        write_two_indexed_values((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else if (uVar1 == 0x224) {
        send_three_status_values((uint32_t)param_1, (uint32_t)param_2);
        uVar2 = 1;
      }
      else {
        uVar2 = 1;
      }
    }
    else if (uVar1 == 0x404) {
      copy_buffer_from_callback_10532da6((uint32_t)param_1, (uint32_t)param_2);
      uVar2 = 1;
    }
    else if (uVar1 == 0x405) {
      copy_buffer_from_callback_10532de2((uint32_t)param_1, (uint32_t)param_2);
      uVar2 = 1;
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d return_0_stub_10532034 @ 0x10532034
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 291_settings_manager (address-natural: after dispatch_event_by_code_10531b9c 0x10531b9c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0_stub_10532034(void)

{
  return 0;
}

/* @k10d store_callee_result_at_offset_0x4d4 @ 0x10532038
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void store_callee_result_at_offset_0x4d4(int param_1,void *param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x14);
  uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),0);
  *(uint32_t *)(iVar2 + 0x4d4) = uVar1;
  return;
}

/* @k10d write_four_fields_to_object @ 0x10532058
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void write_four_fields_to_object(int param_1,int param_2)

{
  uint8_t uVar1;
  uint8_t uVar2;
  byte bVar3;
  void *pvVar4;
  
  pvVar4 = (void *)(*(int *)(param_1 + 0x14) + 0x4a8);
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
  uVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),1);
  calendar_date_set_year(pvVar4,CONCAT11(uVar1,uVar2));
  bVar3 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),2);
  calendar_date_set_month(pvVar4,(uint)bVar3);
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),3);
  calendar_date_set_day(pvVar4,uVar1,0);
  return;
}

/* @k10d write_three_bytes_to_object @ 0x105320cc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads three bytes from param_2 and writes them to consecutive offsets in an object
 *   derived from param_1.
 * summary:
 *   The function calculates a pointer by adding 0x4a8 to the value stored at param_1 +
 *   0x14. It then calls read_byte_from_struct_offset_104a8c54 three times with indices 0,
 *   1, and 2 to retrieve bytes from param_2. Each retrieved byte is passed to a distinct
 *   callee (store_capped_byte_at_offset, store_clamped_byte_at_offset_6,
 *   store_clamped_byte_at_offset_7) along with the calculated pointer, suggesting
 *   sequential writes to specific fields within the target structure.
 * @end */

void write_three_bytes_to_object(int param_1,int param_2)

{
  byte bVar1;
  void *pvVar2;
  
  pvVar2 = (void *)(*(int *)(param_1 + 0x14) + 0x4a8);
  bVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
  calendar_date_set_hour(pvVar2,(uint)bVar1);
  bVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),1);
  calendar_date_set_minute(pvVar2,(uint)bVar1);
  bVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),2);
  calendar_date_set_second(pvVar2,(uint)bVar1);
  return;
}

/* @k10d store_scaled_value_at_offset @ 0x1053212a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores the result of read_table_entry_by_index divided by 100 into a field at offset
 *   0x508 of a struct.
 * summary:
 *   The function reads a pointer from offset 0x14 of the first parameter. It calls
 *   read_table_entry_by_index with the second parameter and 0, then divides the result by
 *   100 and writes it to offset 0x508 of the struct pointed to by the first parameter's
 *   field. The specific camera subsystem is not identifiable from the provided code and
 *   callees.
 * @end */

void store_scaled_value_at_offset(int param_1,void *param_2)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x14);
  uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),0);
  *(uint *)(iVar2 + 0x508) = uVar1 / 100;
  return;
}

/* @k10d dispatch_three_param_calls @ 0x10532192
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes three indirect functions with arguments derived from param_2 and stores results
 *   via a helper.
 * summary:
 *   The function calls read_u16_from_struct_array three times with param_2 and 1 to obtain
 *   arguments. It then performs indirect calls to code pointers at 0x10532efe, 0x10532f34,
 *   and 0x1053386c, passing param_1 and the derived arguments. The results of the first two
 *   indirect calls are passed to field_setter along with a value from *(param_1 + 0x1c) and
 *   constants 0x5b or the third result. The third indirect call's result is checked for
 *   non-zero before the second field_setter call.
 * @end */

void dispatch_three_param_calls(int param_1,int param_2)

{
  uint16_t uVar2;
  uint8_t uVar3;
  uint8_t uVar4;
  int iVar1;
  
  uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),1);
  uVar3 = FUN_10532efe((uint32_t)(param_1), (uint)(uVar2));
  uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),1);
  uVar4 = FUN_10532f34((uint32_t)(param_1), (uint)(uVar2));
  uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),1);
  iVar1 = FUN_1053386c((uint32_t)(param_1), (int)(uVar2));
  field_setter(*(int *)(param_1 + 0x1c),0x5b,uVar3);
  if (iVar1 != 0) {
    field_setter(*(int *)(param_1 + 0x1c),iVar1,uVar4);
  }
  return;
}

/* @k10d store_result_at_offset_0x20 @ 0x10532216
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void store_result_at_offset_0x20(int param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  *(uint *)(param_1 + 0x20) = (uint)uVar1;
  return;
}

/* @k10d set_flag_from_query_result_10532232 @ 0x10532232
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void set_flag_from_query_result_10532232(int param_1,int param_2)

{
  short sVar1;
  
  sVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  field_setter(*(int *)(param_1 + 0x1c),0x96,sVar1 == 1);
  return;
}

/* @k10d check_and_report_status_byte @ 0x10532262
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status value from a helper and conditionally reports a byte from a fixed
 *   offset.
 * summary:
 *   Calls read_u16_from_struct_array with param_2 and 0 to get a ushort status. If the
 *   status is less than 0x48, it calls field_setter with a value from param_1+0x1c, the
 *   constant 0xa5, and a byte read from a fixed address offset from the status value. The
 *   function appears to be a simple conditional check-and-report routine.
 * @end */

void check_and_report_status_byte(int param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  if (uVar1 < 0x48) {
    uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
    field_setter(*(int *)(param_1 + 0x1c),0xa5,*(uint8_t *)(uVar1 + 0x1061e1e4));
  }
  return;
}

/* @k10d check_and_log_value @ 0x105322a4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a value from a helper and conditionally logs a byte from a large table.
 * summary:
 *   Calls read_u16_from_struct_array with param_2 and 0 to get a ushort. If the result is
 *   less than 0x48, it calls field_setter with a pointer from param_1+0x1c, the constant
 *   0xa6, and a byte from a large offset (0x1061e1e4) relative to the helper's return
 *   value. The specific roles of the callees and the data table are unknown.
 * @end */

void check_and_log_value(int param_1,int param_2)

{
  ushort uVar1;
  
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  if (uVar1 < 0x48) {
    uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
    field_setter(*(int *)(param_1 + 0x1c),0xa6,*(uint8_t *)(uVar1 + 0x1061e1e4));
  }
  return;
}

/* @k10d set_flag_from_lookup_result @ 0x105322e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void set_flag_from_lookup_result(int param_1,int param_2)

{
  short sVar1;
  
  sVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  field_setter(*(int *)(param_1 + 0x1c),0xa7,sVar1 == 1);
  return;
}

/* @k10d set_flag_from_query_result_10532316 @ 0x10532316
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Queries a value via a helper and stores a boolean result into an object field.
 * summary:
 *   Calls read_u16_from_struct_array with param_2 and 0 to obtain a short value. Compares
 *   the result to 1 to form a boolean. Calls field_setter with the field at offset 0x1c of
 *   param_1, the constant 0xa8, and the boolean result. The specific subsystem is not
 *   identifiable from the available information.
 * @end */

void set_flag_from_query_result_10532316(int param_1,int param_2)

{
  short sVar1;
  
  sVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  field_setter(*(int *)(param_1 + 0x1c),0xa8,sVar1 == 1);
  return;
}

/* @k10d write_inverted_pair_to_buffer @ 0x10532346
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void write_inverted_pair_to_buffer(int param_1,int param_2)

{
  uint8_t uVar1;
  uint8_t uVar2;
  uint8_t uVar3;
  uint8_t uVar4;
  
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
  uVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),1);
  uVar3 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),2);
  uVar4 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),3);
  *(ushort *)(*(int *)(param_1 + 0x14) + 0x4d8) = CONCAT11(uVar1,uVar2) ^ 0xffff;
  *(ushort *)(*(int *)(param_1 + 0x14) + 0x4da) = CONCAT11(uVar3,uVar4) ^ 0xffff;
  return;
}

/* @k10d read_and_invert_four_bytes @ 0x105323b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void read_and_invert_four_bytes(int param_1,int param_2)

{
  struct {
    byte bStack_10;
    byte bStack_f;
    byte bStack_e;
    byte bStack_d;
  
  uint8_t tail_[4];
} _cfg_10;
  int *piVar1;
  piVar1 = (int *)(*(int *)(param_1 + 0x14) + 0xa4);
  (((vtbl_entry*)(*piVar1))[4].fn)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1,&_cfg_10.bStack_10);
  _cfg_10.bStack_10 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
  _cfg_10.bStack_10 = _cfg_10.bStack_10 ^ 0xff;
  _cfg_10.bStack_f = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),1);
  _cfg_10.bStack_f = _cfg_10.bStack_f ^ 0xff;
  _cfg_10.bStack_e = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),2);
  _cfg_10.bStack_e = _cfg_10.bStack_e ^ 0xff;
  _cfg_10.bStack_d = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),3);
  _cfg_10.bStack_d = _cfg_10.bStack_d ^ 0xff;
  (((vtbl_entry*)(*piVar1))[8].fn)((int)((vtbl_entry*)(*piVar1))[8].adj + (int)piVar1,&_cfg_10.bStack_10);
  return;
}

/* @k10d write_flag_from_lookup @ 0x1053243c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Looks up a value for param_2 and writes a boolean result to an object field.
 * summary:
 *   Calls read_u16_from_struct_array with param_2 and 0 to obtain a short value. Tests if
 *   that value is non-zero and passes the boolean result, along with the constant 0xc2, to
 *   field_setter. The target of the write is the integer located at offset 0x1c of the
 *   object pointed to by param_1.
 * @end */

void write_flag_from_lookup(int param_1,int param_2)

{
  short sVar1;
  
  sVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  field_setter(*(int *)(param_1 + 0x1c),0xc2,sVar1 != 0);
  return;
}

/* @k10d store_result_at_object_offset @ 0x1053246c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores the 16-bit result of a helper call into a field at offset 0x22 of a sub-object.
 * summary:
 *   Reads a pointer from offset 0x18 of the object in param_1. Calls
 *   read_u16_from_struct_array with param_2 and 0, then writes the returned 16-bit value to
 *   offset 0x22 of the sub-object. The role of the sub-object and the helper is unknown.
 * @end */

void store_result_at_object_offset(int param_1,int param_2)

{
  uint16_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x18);
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  *(uint16_t *)(iVar2 + 0x22) = uVar1;
  return;
}

/* @k10d dispatch_virtual_call_with_param_1053248a @ 0x1053248a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves a virtual method pointer from an object and invokes it with a computed this-
 *   pointer and a transformed parameter.
 * summary:
 *   The function dereferences a pointer at offset 0x14 of param_1, adds 0x9c to get a sub-
 *   object, and reads a short value at offset 0x40 of that sub-object. It calls an unknown
 *   function at 0x104a8c94 with param_2 to obtain a value. Finally, it performs a virtual
 *   call through the function pointer at offset 0x44 of the sub-object, passing the
 *   adjusted this-pointer (sub-object address plus the short offset) and the result from
 *   the helper call. No camera-specific subsystem is identifiable from the code alone.
 * @end */

void dispatch_virtual_call_with_param_1053248a(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0x9c);
  iVar4 = *piVar3;
  sVar1 = *(short *)(iVar4 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar4))[8].fn)((int)piVar3 + (int)sVar1,uVar2);
  return;
}

/* @k10d check_and_log_state_11 @ 0x105324be
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks if a field at offset 0x20 equals 0x11, then computes a value and calls a logging
 *   function.
 * summary:
 *   The function first checks if the integer at param_1 + 0x20 is 0x11. If so, it calls
 *   read_u16_from_struct_array with param_2 and 0, XORs the result with 0xffff and adds
 *   0xcfc7. It then calls an unknown function at 0x10532f92 with param_1 and the computed
 *   value. If the result is non-negative, it calls field_setter with the value at param_1 +
 *   0x1c, 0x2b, and the result. The specific subsystem is not clear from the available
 *   information.
 * @end */

void check_and_log_state_11(int param_1,int param_2)

{
  ushort uVar2;
  int iVar1;
  
  if (*(int *)(param_1 + 0x20) == 0x11) {
    uVar2 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
    iVar1 = FUN_10532f92((uint32_t)(param_1), (int)((uVar2 ^ 0xffff) + 0xcfc7));
    if (-1 < iVar1) {
      field_setter(*(int *)(param_1 + 0x1c),0x2b,(char)iVar1);
    }
  }
  return;
}

/* @k10d store_query_result_as_bool @ 0x10532514
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with param_2 and 0, then stores whether the result equals 1 into a bool
 *   field of an object.
 * summary:
 *   Invokes read_u16_from_struct_array(param_2, 0) and compares the returned short to 1.
 *   The boolean outcome is written to offset 0x4e6 within the object pointed to by
 *   *(param_1 + 0x14). The role of the helper and the object field is not determinable from
 *   the available information.
 * @end */

void store_query_result_as_bool(int param_1,int param_2)

{
  short sVar1;
  
  sVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  *(bool *)(*(int *)(param_1 + 0x14) + 0x4e6) = sVar1 == 1;
  return;
}

/* @k10d compute_and_send_checksum @ 0x1053253e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void compute_and_send_checksum(int param_1,int param_2)

{
  struct {
    uint8_t uStack_c;
    uint8_t uStack_b;
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_c;
  int iVar1;
  uint uVar2;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  int *piVar3;
  void *pvVar13;
  pvVar13 = (void *)(*(int *)(param_1 + 0x14) + 0x4a8);
  iVar1 = read_first_word_1045c66c(pvVar13);
  uVar2 = read_first_word_1045c66c(pvVar13);
  bVar4 = read_byte_at_offset_two(pvVar13);
  bVar5 = read_byte_at_offset_three(pvVar13);
  bVar6 = read_byte_at_offset_5(pvVar13);
  bVar7 = read_byte_at_offset_six(pvVar13);
  bVar8 = read_byte_at_offset_seven(pvVar13);
  bVar9 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
  bVar10 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),1);
  bVar11 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),2);
  bVar12 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),3);
  uVar2 = ((uint)bVar9 << 0x18 | (uint)bVar10 << 0x10 | (uint)bVar11 << 8 | (uint)bVar12) ^
          ((uint)bVar6 << 0x18 | (uint)bVar7 << 0x10 | (uint)bVar8 << 8) ^ 0xffffffff ^
          ((iVar1 >> 8) << 0x18 | (uVar2 & 0xff) << 0x10 | (uint)bVar4 << 8 | (uint)bVar5);
  _cfg_c.uStack_c = (uint8_t)(uVar2 >> 0x18);
  _cfg_c.uStack_b = (uint8_t)(uVar2 >> 0x10);
  _cfg_c.uStack_a = (uint8_t)(uVar2 >> 8);
  _cfg_c.uStack_9 = (uint8_t)uVar2;
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0x10c);
  iVar1 = *piVar3;
  (((vtbl_entry*)(iVar1))[8].fn)((int)piVar3 + (int)((vtbl_entry*)(iVar1))[8].adj,&_cfg_c.uStack_c);
  return;
}

/* @k10d store_four_values_from_param2 @ 0x10532640
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls read_u16_from_struct_array with param_2 and indices 0-3, storing each 16-bit
 *   result into consecutive words at offset 0x4dc in the object pointed to by
 *   *(param_1+0x14).
 * summary:
 *   The function dereferences param_1+0x14 to get a base pointer, then invokes
 *   read_u16_from_struct_array four times with param_2 and sequential integer arguments
 *   0,1,2,3. Each returned 16-bit value is written to offsets 0x4dc, 0x4de, 0x4e0, and
 *   0x4e2 of that base object. The callee read_u16_from_struct_array is not named, so the
 *   specific data being extracted is unknown.
 * @end */

void store_four_values_from_param2(int param_1,int param_2)

{
  uint16_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x14);
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  *(uint16_t *)(iVar2 + 0x4dc) = uVar1;
  iVar2 = *(int *)(param_1 + 0x14);
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),1);
  *(uint16_t *)(iVar2 + 0x4de) = uVar1;
  iVar2 = *(int *)(param_1 + 0x14);
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),2);
  *(uint16_t *)(iVar2 + 0x4e0) = uVar1;
  iVar2 = *(int *)(param_1 + 0x14);
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),3);
  *(uint16_t *)(iVar2 + 0x4e2) = uVar1;
  return;
}

/* @k10d store_four_shifted_values @ 0x105326a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void store_four_shifted_values(int param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x18);
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  *(short *)(iVar2 + 8) = (short)((int)(uint)uVar1 >> 5);
  iVar2 = *(int *)(param_1 + 0x18);
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),1);
  *(short *)(iVar2 + 10) = (short)((int)(uint)uVar1 >> 5);
  iVar2 = *(int *)(param_1 + 0x18);
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),2);
  *(short *)(iVar2 + 0xc) = (short)((int)(uint)uVar1 >> 5);
  iVar2 = *(int *)(param_1 + 0x18);
  uVar1 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),3);
  *(short *)(iVar2 + 0xe) = (short)((int)(uint)uVar1 >> 5);
  return;
}

/* @k10d invoke_virtual_method_on_object_1053270c @ 0x1053270c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves a virtual method pointer from an object and calls it with a computed this
 *   pointer and a transformed argument.
 * summary:
 *   The function dereferences a pointer at offset 0x14 of param_1, adds 0x4bc to get a base
 *   address, and reads an object pointer from that location. It extracts a short offset
 *   from the object at 0x40 and calls an unknown function at 0x104a8c94 with param_2.
 *   Finally, it invokes a virtual method (slot 8) on the object, passing the adjusted this
 *   pointer and the result of the helper call. No camera-specific subsystem is identifiable
 *   from the code or callees.
 * @end */

void invoke_virtual_method_on_object_1053270c(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0x4bc);
  iVar4 = *piVar3;
  sVar1 = *(short *)(iVar4 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar4))[8].fn)((int)piVar3 + (int)sVar1,uVar2);
  return;
}

/* @k10d dispatch_virtual_call_via_offset @ 0x10532742
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a virtual offset from an object and invokes a virtual method with a computed this
 *   pointer and a transformed argument.
 * summary:
 *   The function dereferences a pointer at offset 0x14 of param_1 to get an object pointer.
 *   It reads a 16-bit value at offset 0x40 of that object, which serves as a this-
 *   adjustment. It calls an unknown function at 0x104a8c94 with param_2, then performs a
 *   virtual call using the adjusted this pointer and the result of the helper call. The
 *   virtual slot is determined by the offset 0x44 (slot 5). No camera-specific subsystem is
 *   identifiable from the code alone.
 * @end */

void dispatch_virtual_call_via_offset(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int iVar3;
  int *piVar4;
  
  piVar4 = *(int **)(param_1 + 0x14);
  iVar3 = *piVar4;
  sVar1 = *(short *)(iVar3 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar3))[8].fn)((int)piVar4 + (int)sVar1,uVar2);
  return;
}

/* @k10d dispatch_virtual_call_via_object_10532772 @ 0x10532772
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves a virtual method pointer from an object structure and invokes it with a
 *   computed this-pointer and a transformed argument.
 * summary:
 *   The function dereferences a pointer at offset 0x14 of param_1, then accesses offset
 *   0x1c of that object. It reads a short value at offset 0x40 of the resulting sub-object
 *   and calls an external function at 0x104a8c94 with param_2. Finally, it performs a
 *   virtual call through the function pointer at offset 0x44 of the sub-object, passing the
 *   adjusted this-pointer (piVar3 + sVar1) and the return value from the external call.
 *   This follows the Cfront virtual call idiom where the short value is a this-adjustment.
 * @end */

void dispatch_virtual_call_via_object_10532772(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0x1c);
  iVar4 = *piVar3;
  sVar1 = *(short *)(iVar4 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar4))[8].fn)((int)piVar3 + (int)sVar1,uVar2);
  return;
}

/* @k10d invoke_virtual_method_on_nested_object_105327a6 @ 0x105327a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_method_on_nested_object_105327a6(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0x30);
  iVar4 = *piVar3;
  sVar1 = *(short *)(iVar4 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar4))[8].fn)((int)piVar3 + (int)sVar1,uVar2);
  return;
}

/* @k10d dispatch_virtual_call_via_object_105327da @ 0x105327da
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves a virtual function pointer from an object structure and invokes it with a
 *   computed this-pointer and a transformed argument.
 * summary:
 *   The function dereferences a pointer at offset 0x14 of param_1, then accesses offset
 *   0x7c to get a base object pointer. It reads a short offset from the object at 0x40 and
 *   a function pointer at 0x44. It calls an external function at 0x104a8c94 with param_2,
 *   then invokes the virtual function with the adjusted this-pointer (base + short offset)
 *   and the result of the external call. This follows the Cfront virtual call idiom.
 * @end */

void dispatch_virtual_call_via_object_105327da(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0x7c);
  iVar4 = *piVar3;
  sVar1 = *(short *)(iVar4 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar4))[8].fn)((int)piVar3 + (int)sVar1,uVar2);
  return;
}

/* @k10d dispatch_virtual_call_with_param_1053280e @ 0x1053280e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves a virtual function pointer from an object and calls it with a computed this
 *   pointer and a transformed parameter.
 * summary:
 *   The function dereferences a pointer at offset 0x14 of param_1, adds 0xb0 to get a base
 *   address, and reads a value from that location. It then reads a short offset from the
 *   object at offset 0x40 and a function pointer from offset 0x44. It calls an unknown
 *   function at 0x104a8c94 with param_2, and finally invokes the virtual function with the
 *   adjusted this pointer and the result of the helper call. No camera-specific subsystem
 *   is identifiable from the code or callees.
 * @end */

void dispatch_virtual_call_with_param_1053280e(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0xb0);
  iVar4 = *piVar3;
  sVar1 = *(short *)(iVar4 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar4))[8].fn)((int)piVar3 + (int)sVar1,uVar2);
  return;
}

/* @k10d invoke_virtual_method_on_nested_object_10532842 @ 0x10532842
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_method_on_nested_object_10532842(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0xc4);
  iVar4 = *piVar3;
  sVar1 = *(short *)(iVar4 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar4))[8].fn)((int)piVar3 + (int)sVar1,uVar2);
  return;
}

/* @k10d dispatch_virtual_call_with_param_10532876 @ 0x10532876
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resolves a virtual function pointer from an object and invokes it with a computed this-
 *   pointer and a transformed parameter.
 * summary:
 *   The function dereferences a pointer at offset 0x14 of param_1, then accesses offset
 *   0xd8 to get a base pointer. It reads a short value at offset 0x40 of that base and a
 *   function pointer at offset 0x44. It calls an unknown function at 0x104a8c94 with
 *   param_2, then invokes the virtual function with the adjusted this-pointer (base + short
 *   offset) and the result of the helper call. No camera-specific subsystem is identifiable
 *   from the code alone.
 * @end */

void dispatch_virtual_call_with_param_10532876(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0xd8);
  iVar4 = *piVar3;
  sVar1 = *(short *)(iVar4 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar4))[8].fn)((int)piVar3 + (int)sVar1,uVar2);
  return;
}

/* @k10d scale_four_channel_values @ 0x105328aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void scale_four_channel_values(int param_1,int param_2)

{
  ushort uVar1;
  int iVar2;
  int iVar3;
  ushort uVar4;
  ushort *puVar5;
  
  iVar2 = get_or_init_sram_buffer_1052c5b8();
  puVar5 = *(ushort **)(iVar2 + 0x40);
  iVar2 = *(int *)(param_1 + 0x18);
  iVar3 = get_or_init_sram_buffer_1052c5b8();
  uVar1 = **(ushort **)(iVar3 + 0x38);
  uVar4 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),0);
  *(short *)(iVar2 + 0x1a) = (short)((int)((uint)uVar1 * (uint)uVar4) / (int)(uint)*puVar5);
  iVar2 = *(int *)(param_1 + 0x18);
  iVar3 = get_or_init_sram_buffer_1052c5b8();
  uVar1 = *(ushort *)(*(int *)(iVar3 + 0x38) + 2);
  uVar4 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),1);
  *(short *)(iVar2 + 0x1c) = (short)((int)((uint)uVar1 * (uint)uVar4) / (int)(uint)puVar5[1]);
  iVar2 = *(int *)(param_1 + 0x18);
  iVar3 = get_or_init_sram_buffer_1052c5b8();
  uVar1 = *(ushort *)(*(int *)(iVar3 + 0x38) + 4);
  uVar4 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),2);
  *(short *)(iVar2 + 0x1e) = (short)((int)((uint)uVar1 * (uint)uVar4) / (int)(uint)puVar5[2]);
  iVar3 = *(int *)(param_1 + 0x18);
  iVar2 = get_or_init_sram_buffer_1052c5b8();
  uVar1 = *(ushort *)(*(int *)(iVar2 + 0x38) + 6);
  uVar4 = exif_tag_entry_get_u16((ExifTagEntry *)(uintptr_t)(param_2),3);
  *(short *)(iVar3 + 0x20) = (short)((int)((uint)uVar1 * (uint)uVar4) / (int)(uint)puVar5[3]);
  return;
}

/* @k10d write_five_values_to_object @ 0x10532ab0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads five indexed values from param_2 and writes each to a base pointer derived from
 *   param_1.
 * summary:
 *   The function loads a base pointer from *(param_1 + 0x14) + 0x4d0. It then calls
 *   read_table_entry_by_index five times with indices 0 through 4 to retrieve values from
 *   param_2. Each retrieved value is passed to a distinct callee
 *   (store_value_at_offset_four_10436d60 through store_value_at_offset_0x14) along with the
 *   base pointer, suggesting a sequence of five separate write or update operations to a
 *   structure or memory block.
 * @end */

void write_five_values_to_object(int param_1,void *param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  
  uVar2 = *(uint32_t *)(*(int *)(param_1 + 0x14) + 0x4d0);
  uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),0);
  store_value_at_offset_four_10436d60(uVar2,uVar1);
  uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),1);
  store_value_at_offset_8_10436d66(uVar2,uVar1);
  uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),2);
  store_value_at_offset_0xc_10436d6c(uVar2,uVar1);
  uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),3);
  store_value_at_offset_0x10_10436d72(uVar2,uVar1);
  uVar1 = exif_tag_entry_get_u32((ExifTagEntry *)(uintptr_t)(param_2),4);
  store_value_at_offset_0x14(uVar2,uVar1);
  return;
}

/* @k10d invoke_virtual_method_on_object_10532b3e @ 0x10532b3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_method_on_object_10532b3e(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0x4b0);
  iVar4 = *piVar3;
  sVar1 = *(short *)(iVar4 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar4))[8].fn)((int)piVar3 + (int)sVar1,uVar2);
  return;
}

/* @k10d copy_four_bytes_to_struct @ 0x10532b74
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void copy_four_bytes_to_struct(int param_1,int param_2)

{
  uint8_t uVar1;
  uint8_t uVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1 + 0x18);
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
  uVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),1);
  *(ushort *)(iVar3 + 0x12) = CONCAT11(uVar1,uVar2);
  iVar3 = *(int *)(param_1 + 0x18);
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),2);
  uVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),3);
  *(ushort *)(iVar3 + 0x14) = CONCAT11(uVar1,uVar2);
  iVar3 = *(int *)(param_1 + 0x18);
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),4);
  uVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),5);
  *(ushort *)(iVar3 + 0x16) = CONCAT11(uVar1,uVar2);
  iVar3 = *(int *)(param_1 + 0x18);
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),6);
  uVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),7);
  *(ushort *)(iVar3 + 0x18) = CONCAT11(uVar1,uVar2);
  return;
}

/* @k10d invoke_virtual_method_on_object_10532c1a @ 0x10532c1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void invoke_virtual_method_on_object_10532c1a(int param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  int *piVar3;
  int iVar4;
  
  piVar3 = (int *)(*(int *)(param_1 + 0x14) + 0xec);
  iVar4 = *piVar3;
  sVar1 = *(short *)(iVar4 + 0x40);
  uVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  (((vtbl_entry*)(iVar4))[8].fn)((int)piVar3 + (int)sVar1,uVar2);
  return;
}

/* @k10d copy_bytes_from_buffer_10532c4e @ 0x10532c4e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void copy_bytes_from_buffer_10532c4e(int param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)(param_1 + 0x14) + 0x4e8);
  if (iVar3 != 0) {
    iVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
    iVar1 = *(int *)(*(int *)(param_1 + 0x14) + 0x4ec);
    while (iVar1 != 0) {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + iVar3) = *(uint8_t *)(iVar1 + iVar2 + 2);
    }
  }
  return;
}

/* @k10d write_two_indexed_values @ 0x10532c8c
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads two bytes from a source at indices 0x10 and 0x11, and writes them to a
 *   destination if associated counts are positive.
 * summary:
 *   The function calls read_byte_from_struct_offset_104a8c54 twice with indices 0x10 and
 *   0x11 to retrieve two byte values. It checks counts via map_mode_index_to_value and
 *   map_mode_index_to_code_10532e66; if positive, it computes a value using
 *   map_index_to_offset_10532eae and writes it via field_setter to an offset derived from
 *   *(param_1 + 0x14) + 0x164. The specific subsystem is not determinable from the provided
 *   callees.
 * @end */

void write_two_indexed_values(int param_1,int param_2)

{
  signed char cVar2;
  signed char cVar3;
  int iVar1;
  uint8_t uVar4;
  int iVar5;
  
  cVar2 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0x10);
  cVar3 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0x11);
  iVar1 = map_mode_index_to_value(param_1);
  if (0 < iVar1) {
    iVar5 = *(int *)(param_1 + 0x14);
    uVar4 = map_index_to_offset_10532eae(param_1,(int)(short)-(short)cVar2);
    field_setter(iVar5 + 0x164,iVar1,uVar4);
  }
  iVar1 = map_mode_index_to_code_10532e66(param_1);
  if (0 < iVar1) {
    iVar5 = *(int *)(param_1 + 0x14);
    uVar4 = map_index_to_offset_10532eae(param_1,(int)cVar3);
    field_setter(iVar5 + 0x164,iVar1,uVar4);
  }
  return;
}

/* @k10d send_three_status_values @ 0x10532d16
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads three consecutive values from param_2 and sends them to a target object via a
 *   helper function.
 * summary:
 *   The function retrieves an object pointer from offset 0x1c of param_1. It then calls
 *   read_byte_from_struct_offset_104a8c54 with indices 0, 1, and 2 to extract values from
 *   param_2. Each extracted value is passed to field_setter along with the object pointer
 *   and a specific identifier (0xb2, 0xb3, or 99). The pattern suggests a sequence of
 *   status or data updates being dispatched to a subsystem or device.
 * @end */

void send_three_status_values(int param_1,int param_2)

{
  uint8_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0x1c);
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),0);
  field_setter(iVar2,0xb2,uVar1);
  iVar2 = *(int *)(param_1 + 0x1c);
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),1);
  field_setter(iVar2,0xb3,uVar1);
  iVar2 = *(int *)(param_1 + 0x1c);
  uVar1 = exif_tag_entry_get_u8((ExifTagEntry *)(uintptr_t)(param_2),2);
  field_setter(iVar2,99,uVar1);
  return;
}

/* @k10d copy_32_bytes_from_callback @ 0x10532d7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

void copy_32_bytes_from_callback(int param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 + 0x14);
  iVar1 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
  iVar3 = 0x20;
  do {
    iVar3 = iVar3 + -1;
    *(uint8_t *)(iVar3 + iVar2 + 0x510) = *(uint8_t *)(iVar3 + iVar1);
  } while (iVar3 != 0);
  return;
}

/* @k10d copy_buffer_from_callback_10532da6 @ 0x10532da6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a byte buffer from a location returned by a callback into an object's internal
 *   buffer.
 * summary:
 *   The function reads a pointer and a length from an object at offset 0x4f0 and 0x4f4. If
 *   the pointer is non-null, it calls the function at 0x104a8c94 with param_2 to get a
 *   source address. It then performs a backward byte-by-byte copy from the source address
 *   to the object's buffer for the specified length. The role of the callback and the
 *   specific data being copied is not determinable from the provided context.
 * @end */

void copy_buffer_from_callback_10532da6(int param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)(param_1 + 0x14) + 0x4f0);
  if (iVar3 != 0) {
    iVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
    iVar1 = *(int *)(*(int *)(param_1 + 0x14) + 0x4f4);
    while (iVar1 != 0) {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + iVar3) = *(uint8_t *)(iVar1 + iVar2);
    }
  }
  return;
}

/* @k10d copy_buffer_from_callback_10532de2 @ 0x10532de2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 291_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a byte buffer from a location returned by a callback to an offset within an
 *   object's sub-structure.
 * summary:
 *   The function reads a pointer and a length from an object at offset 0x14+0x4f8 and
 *   0x14+0x4fc. If the pointer is non-null, it calls the function at 0x104a8c94 with
 *   param_2 to obtain a source buffer address. It then performs a byte-wise copy from that
 *   source buffer to the destination pointer for the specified length. The role of the
 *   callback and the specific data being copied is not determinable from the provided
 *   context.
 * @end */

void copy_buffer_from_callback_10532de2(int param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)(param_1 + 0x14) + 0x4f8);
  if (iVar3 != 0) {
    iVar2 = (int)(uintptr_t)exif_tag_entry_get_data_ptr((ExifTagEntry *)(uintptr_t)((int)(param_2)));
    iVar1 = *(int *)(*(int *)(param_1 + 0x14) + 0x4fc);
    while (iVar1 != 0) {
      iVar1 = iVar1 + -1;
      *(uint8_t *)(iVar1 + iVar3) = *(uint8_t *)(iVar1 + iVar2);
    }
  }
  return;
}

/* @k10d map_mode_index_to_value @ 0x10532e1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

uint32_t map_mode_index_to_value(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0xffffffff;
  switch(*(uint32_t *)(param_1 + 0x20)) {
  case 0:
    uVar1 = 0x12;
    break;
  case 1:
    uVar1 = 0x14;
    break;
  case 2:
    uVar1 = 0x16;
    break;
  case 4:
    uVar1 = 0x20;
    break;
  case 5:
    uVar1 = 0x24;
    break;
  case 6:
    uVar1 = 0x1a;
    break;
  case 7:
    uVar1 = 0x1c;
    break;
  case 8:
    uVar1 = 0x1e;
    break;
  case 9:
    uVar1 = 0x22;
    break;
  case 10:
    uVar1 = 0x18;
    break;
  case 0x11:
    uVar1 = 0x2a;
  }
  return uVar1;
}

/* @k10d map_mode_index_to_code_10532e66 @ 0x10532e66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

uint32_t map_mode_index_to_code_10532e66(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0xffffffff;
  switch(*(uint32_t *)(param_1 + 0x20)) {
  case 0:
    uVar1 = 0x11;
    break;
  case 1:
    uVar1 = 0x13;
    break;
  case 2:
    uVar1 = 0x15;
    break;
  case 4:
    uVar1 = 0x1f;
    break;
  case 5:
    uVar1 = 0x23;
    break;
  case 6:
    uVar1 = 0x19;
    break;
  case 7:
    uVar1 = 0x1b;
    break;
  case 8:
    uVar1 = 0x1d;
    break;
  case 9:
    uVar1 = 0x21;
    break;
  case 10:
    uVar1 = 0x17;
    break;
  case 0x11:
    uVar1 = 0x29;
  }
  return uVar1;
}

/* @k10d map_index_to_offset_10532eae @ 0x10532eae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 291_settings_manager (unit names are model-proposed)
 * @end */

uint32_t map_index_to_offset_10532eae(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 7;
  switch(param_2) {
  case 0:
    uVar1 = 7;
    break;
  case 1:
    uVar1 = 8;
    break;
  case 2:
    uVar1 = 9;
    break;
  case 3:
    uVar1 = 10;
    break;
  case 4:
    uVar1 = 0xb;
    break;
  case 5:
    uVar1 = 0xc;
    break;
  case 6:
    uVar1 = 0xd;
    break;
  case 7:
    uVar1 = 0xe;
    break;
  case 0xfffffff9:
    uVar1 = 0;
    break;
  case 0xfffffffa:
    uVar1 = 1;
    break;
  case 0xfffffffb:
    uVar1 = 2;
    break;
  case 0xfffffffc:
    uVar1 = 3;
    break;
  case 0xfffffffd:
    uVar1 = 4;
    break;
  case 0xfffffffe:
    uVar1 = 5;
    break;
  case 0xffffffff:
    uVar1 = 6;
  default:
    break;
  }
  return uVar1;
}

/* @k10d FUN_10532efe @ 0x10532efe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 54 bytes)
 * unit: 291_settings_manager (address-natural: after map_index_to_offset_10532eae 0x10532eae)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10532efe(uint32_t param_1,uint param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((param_2 & 0xff) != 0) {
    switch((int)param_2 >> 8 & 0xff) {
    case 0:
      uVar1 = 0;
      break;
    case 1:
    case 2:
      uVar1 = 1;
      break;
    case 3:
      uVar1 = 3;
      break;
    case 4:
      uVar1 = 2;
      break;
    case 5:
      uVar1 = 4;
    }
  }
  return uVar1;
}

/* @k10d FUN_10532f34 @ 0x10532f34
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 94 bytes)
 * unit: 291_settings_manager (address-natural: after map_index_to_offset_10532eae 0x10532eae)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10532f34(uint32_t param_1,uint param_2)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar1 = (int)param_2 >> 8 & 0xff;
  param_2 = param_2 & 0xff;
  uVar2 = 0;
  if (uVar1 == 1) {
    if (param_2 == 1) {
      uVar2 = 5;
    }
    else if (param_2 == 2) {
      uVar2 = 4;
    }
    else if (param_2 == 3) {
      uVar2 = 3;
    }
  }
  else if (uVar1 == 2) {
    if (param_2 == 1) {
      uVar2 = 2;
    }
    else if (param_2 == 2) {
      uVar2 = 1;
    }
    else if (param_2 == 3) {
      uVar2 = 0;
    }
  }
  else if (param_2 == 1) {
    uVar2 = 0;
  }
  else if (param_2 == 2) {
    uVar2 = 1;
  }
  else if (param_2 == 3) {
    uVar2 = 2;
  }
  return uVar2;
}

/* @k10d FUN_10532f92 @ 0x10532f92
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 291_settings_manager (address-natural: after FUN_10532f34 0x10532f34)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Instruction at (ram,0x10532fa4) overlaps instruction at (ram,0x10532fa2)
    */

uint32_t FUN_10532f92(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0x170c) {
    uVar1 = 0x2c;
  }
  else {
    uVar1 = 0xffffffff;
    if (param_2 < 0x170d) {
      if (param_2 == 0xf3c) {
        uVar1 = 0x15;
      }
      else if (param_2 < 0xf3d) {
        if (param_2 == 0xc3a) {
          uVar1 = 10;
        }
        else if (param_2 < 0xc3b) {
          if (param_2 == 0xadc) {
            uVar1 = 4;
          }
          else if (param_2 < 0xadd) {
            if (param_2 == 0x9c4) {
              uVar1 = 0;
            }
            else if (param_2 == 0xa28) {
              uVar1 = 1;
            }
            else if (param_2 == 0xa46) {
              uVar1 = 2;
            }
            else if (param_2 == 0xa8c) {
              uVar1 = 3;
            }
          }
          else if (param_2 == 0xb7c) {
            uVar1 = 7;
          }
          else if (param_2 < 0xb7d) {
            if (param_2 == 0xaf0) {
              uVar1 = 5;
            }
            else if (param_2 == 0xb54) {
              uVar1 = 6;
            }
          }
          else if (param_2 == 3000) {
            uVar1 = 8;
          }
          else if (param_2 == 0xc1c) {
            uVar1 = 9;
          }
        }
        else if (param_2 == 0xdac) {
          uVar1 = 0xf;
        }
        else if (param_2 < 0xdad) {
          if (param_2 == 0xc80) {
            uVar1 = 0xb;
          }
          else if (param_2 == 0xce4) {
            uVar1 = 0xc;
          }
          else if (param_2 == 0xd02) {
            uVar1 = 0xd;
          }
          else if (param_2 == 0xd48) {
            uVar1 = 0xe;
          }
        }
        else if (param_2 == 0xe74) {
          uVar1 = 0x12;
        }
        else if (param_2 < 0xe75) {
          if (param_2 == 0xdf2) {
            uVar1 = 0x10;
          }
          else if (param_2 == 0xe10) {
            uVar1 = 0x11;
          }
        }
        else if (param_2 == 0xed8) {
          uVar1 = 0x13;
        }
        else if (param_2 == 0xf0a) {
          uVar1 = 0x14;
        }
      }
      else if (param_2 == 0x12c0) {
        uVar1 = 0x20;
      }
      else if (param_2 < 0x12c1) {
        if (param_2 == 0x10cc) {
          uVar1 = 0x1a;
        }
        else if (param_2 < 0x10cd) {
          if (param_2 == 4000) {
            uVar1 = 0x16;
          }
          else if (param_2 == 0x1004) {
            uVar1 = 0x17;
          }
          else if (param_2 == 0x104a) {
            uVar1 = 0x18;
          }
          else if (param_2 == 0x1068) {
            uVar1 = 0x19;
          }
        }
        else if (param_2 == 0x11c6) {
          uVar1 = 0x1d;
        }
        else if (param_2 < 0x11c7) {
          if (param_2 == 0x1130) {
            uVar1 = 0x1b;
          }
          else if (param_2 == 0x1194) {
            uVar1 = 0x1c;
          }
        }
        else if (param_2 == 0x11f8) {
          uVar1 = 0x1e;
        }
        else if (param_2 == 0x125c) {
          uVar1 = 0x1f;
        }
      }
      else if (param_2 == 0x1518) {
        uVar1 = 0x26;
      }
      else if (param_2 < 0x1519) {
        if (param_2 == 0x13ec) {
          uVar1 = 0x23;
        }
        else if (param_2 < 0x13ed) {
          if (param_2 == 0x1324) {
            uVar1 = 0x21;
          }
          else if (param_2 == 5000) {
            uVar1 = 0x22;
          }
        }
        else if (param_2 == 0x1450) {
          uVar1 = 0x24;
        }
        else if (param_2 == 0x14b4) {
          uVar1 = 0x25;
        }
      }
      else if (param_2 == 0x15e0) {
        uVar1 = 0x29;
      }
      else if (param_2 < 0x15e1) {
        if (param_2 == 0x157c) {
          uVar1 = 0x27;
        }
        else if (param_2 == 0x15b8) {
          uVar1 = 0x28;
        }
      }
      else if (param_2 == 0x1644) {
        uVar1 = 0x2a;
      }
      else if (param_2 == 0x16a8) {
        uVar1 = 0x2b;
      }
    }
    else if (param_2 == 0x1edc) {
      uVar1 = 0x42;
    }
    else if (param_2 < 0x1edd) {
      if (param_2 == 0x1af4) {
        uVar1 = 0x37;
      }
      else if (param_2 < 0x1af5) {
        if (param_2 == 0x189c) {
          uVar1 = 0x31;
        }
        else if (param_2 < 0x189d) {
          if (param_2 == 6000) {
            uVar1 = 0x2d;
          }
          else if (param_2 == 0x17d4) {
            uVar1 = 0x2e;
          }
          else if (param_2 == 0x1838) {
            uVar1 = 0x2f;
          }
          else if (param_2 == 0x186a) {
            uVar1 = 0x30;
          }
        }
        else if (param_2 == 0x19c8) {
          uVar1 = 0x34;
        }
        else if (param_2 < 0x19c9) {
          if (param_2 == 0x1900) {
            uVar1 = 0x32;
          }
          else if (param_2 == 0x1964) {
            uVar1 = 0x33;
          }
        }
        else if (param_2 == 0x1a2c) {
          uVar1 = 0x35;
        }
        else if (param_2 == 0x1a90) {
          uVar1 = 0x36;
        }
      }
      else if (param_2 == 0x1c84) {
        uVar1 = 0x3c;
      }
      else if (param_2 < 0x1c85) {
        if (param_2 == 7000) {
          uVar1 = 0x38;
        }
        else if (param_2 == 0x1bbc) {
          uVar1 = 0x39;
        }
        else if (param_2 == 0x1be4) {
          uVar1 = 0x3a;
        }
        else if (param_2 == 0x1c20) {
          uVar1 = 0x3b;
        }
      }
      else if (param_2 == 0x1db0) {
        uVar1 = 0x3f;
      }
      else if (param_2 < 0x1db1) {
        if (param_2 == 0x1ce8) {
          uVar1 = 0x3d;
        }
        else if (param_2 == 0x1d4c) {
          uVar1 = 0x3e;
        }
      }
      else if (param_2 == 0x1e14) {
        uVar1 = 0x40;
      }
      else if (param_2 == 0x1e78) {
        uVar1 = 0x41;
      }
    }
    else if (param_2 == 0x22c4) {
      uVar1 = 0x4d;
    }
    else if (param_2 < 0x22c5) {
      if (param_2 == 0x208a) {
        uVar1 = 0x47;
      }
      else if (param_2 < 0x208b) {
        if (param_2 == 8000) {
          uVar1 = 0x43;
        }
        else if (param_2 == 0x1fa4) {
          uVar1 = 0x44;
        }
        else if (param_2 == 0x2008) {
          uVar1 = 0x45;
        }
        else if (param_2 == 0x206c) {
          uVar1 = 0x46;
        }
      }
      else if (param_2 == 0x2198) {
        uVar1 = 0x4a;
      }
      else if (param_2 < 0x2199) {
        if (param_2 == 0x20d0) {
          uVar1 = 0x48;
        }
        else if (param_2 == 0x2134) {
          uVar1 = 0x49;
        }
      }
      else if (param_2 == 0x21fc) {
        uVar1 = 0x4b;
      }
      else if (param_2 == 0x2260) {
        uVar1 = 0x4c;
      }
    }
    else if (param_2 == 0x251c) {
      uVar1 = 0x53;
    }
    else if (param_2 < 0x251d) {
      if (param_2 == 0x23f0) {
        uVar1 = 0x50;
      }
      else if (param_2 < 0x23f1) {
        if (param_2 == 9000) {
          uVar1 = 0x4e;
        }
        else if (param_2 == 0x238c) {
          uVar1 = 0x4f;
        }
      }
      else if (param_2 == 0x2454) {
        uVar1 = 0x51;
      }
      else if (param_2 == 0x24b8) {
        uVar1 = 0x52;
      }
    }
    else if (param_2 == 0x2648) {
      uVar1 = 0x56;
    }
    else if (param_2 < 0x2649) {
      if (param_2 == 0x2580) {
        uVar1 = 0x54;
      }
      else if (param_2 == 0x25e4) {
        uVar1 = 0x55;
      }
    }
    else if (param_2 == 0x26ac) {
      uVar1 = 0x57;
    }
    else if (param_2 == 10000) {
      uVar1 = 0x58;
    }
  }
  return uVar1;
}

/* @k10d FUN_1053386c @ 0x1053386c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 291_settings_manager (address-natural: after map_index_to_offset_10532eae 0x10532eae)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1053386c(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0xffffffff;
  switch(param_2 >> 8 & 0xff) {
  case 1:
  case 2:
    uVar1 = 0x5c;
    break;
  case 3:
    uVar1 = 0x5e;
    break;
  case 4:
    uVar1 = 0x5d;
    break;
  case 5:
    uVar1 = 0x5f;
  }
  return uVar1;
}
