#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sensor_config_mgr.h"
#include "settings_mgr_288.h"
#include "state_struct_utils_229.h"
#include "mode_state_ctrl_107.h"
#include "capture_param_mgr.h"
#include "display_settings_init.h"
#include "usb_pipe_base.h"
#include "usb_xfer_buf.h"
#include "usb_buf_util.h"
#include "aligned_pool_buf.h"
#include "rtos_heap_pool.h"
#include "img_proc_subsys_mgr.h"
#include "shooting_telemetry_ops.h"
#include "exif_sr_meta_ops.h"
#include "shooting_ctrl_ops_b.h"

/* @k10d resample_histogram_to_bars_1052c3a4 @ 0x1052c3a4
 * name: verified (structural evidence: reads 256 int bins (param_2[0..0xff]), interpolates to param_7 outputs, scales by param_6/param_3, clamps to min(0xff,param_6); callers pass bins at 0x8001acbc/b0bc/b4bc/b8bc with 0x4b000 (640*480))
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Resample a 256-bin int histogram into param_7 u8 bar heights (max param_6),
 *   normalised by param_3. Used for the playback histogram; not a tone-curve LUT.
 * summary:
 *   VERIFIED: reads 256 int bins (param_2[0..0xff]), interpolates to param_7 outputs, scales
 *   by param_6/param_3, clamps to min(0xff,param_6); callers pass bins at
 *   0x8001acbc/b0bc/b4bc/b8bc with 0x4b000 (640*480)
 * @end */

void resample_histogram_to_bars_1052c3a4(void *param_1,int *param_2,uint param_3,uint32_t param_4,uint8_t *param_5,
                 ushort param_6,ushort param_7)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  
  if ((param_3 != 0) && (uVar1 = (uint)param_7, uVar1 != 0)) {
    iVar5 = 1;
    uVar8 = 0x10000 / (uVar1 - 1);
    uVar9 = uVar8;
    if (1 < uVar1) {
      do {
        uVar6 = uVar9 >> 8;
        uVar2 = 0xfe;
        if (uVar6 < 0xff) {
          uVar2 = uVar6;
        }
        uVar4 = uVar9 + uVar8;
        uVar7 = uVar4 >> 8;
        uVar3 = 0xfe;
        if (uVar7 < 0xff) {
          uVar3 = uVar7;
        }
        uVar9 = (((param_2[uVar3] * ((uVar7 * 0x100 - uVar4) + 0x100) >> 8) +
                  (param_2[uVar3 + 1] * (uVar4 + uVar7 * -0x100) >> 8) +
                  (param_2[uVar2] * ((uVar6 * 0x100 - uVar9) + 0x100) >> 8) +
                  (param_2[uVar2 + 1] * (uVar9 + uVar6 * -0x100) >> 8) >> 1) * (uint)param_6) /
                param_3;
        if (0xff < uVar9) {
          uVar9 = 0xff;
        }
        if (param_6 < uVar9) {
          uVar9 = (uint)param_6;
        }
        param_5[iVar5] = (char)uVar9;
        iVar5 = iVar5 + 1;
        uVar9 = uVar4;
      } while (iVar5 < (int)(uint)param_7);
    }
    uVar9 = (uint)param_6;
    uVar8 = (*param_2 * uVar9) / param_3;
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    if (uVar9 < uVar8) {
      uVar8 = (uint)param_6;
    }
    *param_5 = (char)uVar8;
    uVar8 = (param_2[0xff] * uVar9) / param_3;
    if (0xff < uVar8) {
      uVar8 = 0xff;
    }
    if (uVar9 < uVar8) {
      uVar8 = (uint)param_6;
    }
    param_5[uVar1 - 1] = (char)uVar8;
  }
  return;
}

/* @k10d get_or_init_sram_buffer_1052c5b8 @ 0x1052c5b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_or_init_sram_buffer_1052c5b8(void)

{
  if (_DAT_8005a8f0/*SDRAM*/ == 0) {
    _DAT_8005a8f0/*SDRAM*/ = 1;
    initialize_object_with_pointers((uint32_t *)0x8005a844/*SDRAM*/);
    prepend_to_singly_linked_list((uint32_t *)0x8001368c/*SDRAM*/);
  }
  return 0x8005a844/*SDRAM*/;
}

/* @k10d empty_stub_1052c5ea @ 0x1052c5ea
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 288_settings_manager (address-natural: after get_or_init_sram_buffer_1052c5b8 0x1052c5b8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void empty_stub_1052c5ea(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3)

{
  return;
}

/* @k10d initialize_object_with_pointers @ 0x1052c5f0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0xac byte object and populates it with a mix of pointers and 16-bit
 *   constants.
 * summary:
 *   The function accepts an optional pointer; if null, it allocates 0xac bytes via
 *   heap_alloc. It then writes a series of pointers to DAT_105fa* globals and specific
 *   16-bit values (e.g., 0x2083, 0x1f64) into the allocated structure. The specific role of
 *   the structure is unclear as the DAT globals are not identified.
 * @end */

void initialize_object_with_pointers(uint32_t *obj)

{
  if ((obj != (uint32_t *)0x0) || (obj = (uint32_t *)heap_alloc((void *)0xac), obj != (uint32_t *)0x0)) {
    uint16_t *hw = (uint16_t *)obj;
    obj[0]  = (uint32_t)(&DAT_105fa3d2/*ROM*/);
    obj[1]  = (uint32_t)(&DAT_105fa3e4/*ROM*/);
    obj[2]  = (uint32_t)(&DAT_105fa312/*ROM*/);
    obj[3]  = (uint32_t)(&DAT_105fa372/*ROM*/);
    hw[8]   = 0x2083;
    hw[9]   = 0x1f64;
    hw[10]  = 0x1f7d;
    hw[11]  = 0x209c;
    hw[12]  = 0x2148;
    hw[13]  = 0x20f6;
    hw[14]  = 0x1f33;
    hw[15]  = 0x1f0a;
    obj[8]  = (uint32_t)(&DAT_105fa0ae/*ROM*/);
    obj[9]  = (uint32_t)(&DAT_105fa0d0/*ROM*/);
    obj[10] = (uint32_t)(&DAT_105fa0f2/*ROM*/);
    obj[0xb] = (uint32_t)(&DAT_105fa114/*ROM*/);
    obj[0xc] = (uint32_t)(&DAT_105fa29c/*ROM*/);
    obj[0xd] = (uint32_t)(&DAT_105fa2ac/*ROM*/);
    obj[0xe] = (uint32_t)(&DAT_105fa2bc/*ROM*/);
    obj[0xf] = (uint32_t)(&DAT_105fa2c4/*ROM*/);
    obj[0x10] = (uint32_t)(&DAT_105fa2cc/*ROM*/);
    obj[0x11] = (uint32_t)(&DAT_105fa2d4/*ROM*/);
    obj[0x12] = (uint32_t)(&DAT_105fa2dc/*ROM*/);
    obj[0x13] = (uint32_t)(&DAT_105fa2e4/*ROM*/);
    obj[0x14] = (uint32_t)(&DAT_105fa2ec/*ROM*/);
    obj[0x15] = (uint32_t)(&DAT_105fa2f4/*ROM*/);
    obj[0x16] = (uint32_t)(&DAT_105fa2fc/*ROM*/);
    obj[0x17] = (uint32_t)(&DAT_105fa304/*ROM*/);
    obj[0x18] = (uint32_t)(&DAT_105fa3f6/*ROM*/);
    obj[0x19] = (uint32_t)(&DAT_105fa402/*ROM*/);
    obj[0x1a] = (uint32_t)(&DAT_105fa410/*ROM*/);
    obj[0x1b] = (uint32_t)(&DAT_105fa458/*ROM*/);
    obj[0x1c] = (uint32_t)(&DAT_105fa4a0/*ROM*/);
    obj[0x1d] = (uint32_t)(&DAT_105fa4a8/*ROM*/);
    obj[0x1e] = (uint32_t)(&DAT_105fa4c0/*ROM*/);
    obj[0x1f] = (uint32_t)(&DAT_105fa4d8/*ROM*/);
    obj[0x20] = 0x80013670/*SDRAM*/;
    obj[0x21] = (uint32_t)(&DAT_105fa508/*ROM*/);
    obj[0x22] = (uint32_t)(&DAT_105fa50c/*ROM*/);
    obj[0x23] = (uint32_t)(&DAT_105fa510/*ROM*/);
    obj[0x24] = (uint32_t)(&DAT_105fa514/*ROM*/);
    obj[0x25] = (uint32_t)(&DAT_105fa518/*ROM*/);
    obj[0x26] = (uint32_t)(&DAT_105fa51c/*ROM*/);
    obj[0x27] = (uint32_t)(&DAT_105fa520/*ROM*/);
    obj[0x28] = (uint32_t)(&DAT_105fa542/*ROM*/);
    obj[0x29] = (uint32_t)(&DAT_105fa564/*ROM*/);
    obj[0x2a] = (uint32_t)(&DAT_105fa606/*ROM*/);
  }
  return;
}

/* @k10d free_heap_if_flag_set_1052c7d4 @ 0x1052c7d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1052c7d4(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d cls_105fa6ac_new @ 0x1052c7ec
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105fa6ac; returns param_1)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105fa6ac (vtable 0x105fa6ac, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105fa6ac; returns param_1
 * @end */

cls_105b7ee0 * cls_105fa6ac_new(cls_105fa6ac *param_1)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t uVar3;
  
  if ((param_1 != (cls_105fa6ac *)0x0) ||
     (param_1 = (cls_105fa6ac *)heap_alloc((void *)0x14), param_1 != (cls_105fa6ac *)0x0)) {
    usb_pipe_base_new((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0));
    param_1->field_0x0 = 0x105fa6ac/*ROM*/;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
    iVar1 = usb_buf_div_pow2(0x200,4,1);
    puVar2 = (uint32_t *)heap_alloc_2(iVar1 << 2);
    param_1->field_0xc = (uintptr_t)(puVar2);
    uVar3 = (uintptr_t)(usb_xfer_buf_new((UsbXferBuf *)(uintptr_t)((uint32_t *)0x0)));
    param_1->field_0x10 = uVar3;
    usb_buf_zero((uint32_t *)(param_1->field_0xc),(uint)(0x200),(uint32_t)(0));
    set_field_at_offset_c(param_1,0,0x200);
    set_field_at_offset_c(param_1,2,0x2001);
  }
  return (param_1 != (cls_105fa6ac *)0x0) ? &param_1->base_105b7ee0 : (cls_105b7ee0 *)0x0;
}

/* @k10d cls_105fa6ac_delete @ 0x1052c87c
 * name: verified (structural evidence: stores vtable 0x105fa6ac to *this; heap_free(this) under (param_2 & 1))
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105fa6ac (vtable 0x105fa6ac): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105fa6ac to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105fa6ac_delete(cls_105fa6ac *param_1,uint param_2)

{
  if (param_1 != (cls_105fa6ac *)0x0) {
    param_1->field_0x0 = 0x105fa6ac/*ROM*/;
    usb_xfer_buf_delete((UsbXferBuf *)(uintptr_t)((void *)param_1->field_0x10),3);
    heap_free_2((void *)param_1->field_0xc);
    usb_pipe_base_delete((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d release_child_object_slot_1052c8cc @ 0x1052c8cc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 3 on the object pointer stored at offset 8 of the input, then
 *   nulls the pointer.
 * summary:
 *   The function reads a pointer from param_1 + 8. If non-null, it performs a virtual call
 *   to slot 3 (offset 0x1c) of that object, passing 0 as the argument. It then sets the
 *   pointer at param_1 + 8 to 0. This is a standard cleanup/release pattern for a member
 *   object.
 * @end */

void release_child_object_slot_1052c8cc(cls_105fa6ac *param_1)

{
  int *piVar1;
  
  piVar1 = (int *)param_1->field_0x8;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[3].fn)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1,0);
    param_1->field_0x8 = 0;
  }
  return;
}

/* @k10d init_buffer_and_dispatch_event_1052c8fa @ 0x1052c8fa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

void init_buffer_and_dispatch_event_1052c8fa(cls_105fa6ac *param_1,uint32_t param_2,uint32_t param_3,int param_4,
                 int param_5)

{
  uint32_t uVar1;
  int iVar2;
  
  param_1->field_0x8 = param_5;
  if (0x200 < param_4) {
    param_4 = 0x200;
  }
  set_field_at_offset_c(param_1,0,param_4);
  uVar1 = invoke_virtual_slot_10_and_map_result(param_1);
  set_field_at_offset_c(param_1,2,uVar1);
  usb_xfer_buf_init_full((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x10)), (uint32_t)(param_1->field_0xc), (uint32_t)(param_4), (uint8_t)(0));
  iVar2 = *(int *)param_1->field_0x8;
  iVar2 = (((vtbl_entry*)(iVar2))[8].fn)
                    ((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar2))[8].adj,1,param_1->field_0x10);
  if (iVar2 == 2) {
    (((vtbl_entry*)(param_1->field_0x0))[4].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[4].adj,2);
  }
  return;
}

/* @k10d FUN_1052c97a @ 0x1052c97a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 288_settings_manager (address-natural: after init_buffer_and_dispatch_event_1052c8fa 0x1052c8fa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1052c97a(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 8) = 0;
  return param_2;
}

/* @k10d invoke_virtual_slot_10_and_map_result @ 0x1052c984
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 10 of an object and maps the result to 0x2001 or 0x2019.
 * summary:
 *   Dereferences param_1+4 to get an object pointer, then invokes virtual slot 10 (offset
 *   0x6c) with a this-adjustment from offset 0x68. If the virtual call returns 1, the
 *   function returns 0x2001; otherwise it returns 0x2019. No other side effects or memory
 *   writes are visible.
 * @end */

uint32_t invoke_virtual_slot_10_and_map_result(void *param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = **(int **)((int)param_1 + 4);
  iVar2 = (((vtbl_entry*)(iVar2))[13].fn)
                    ((int)*(int **)((int)param_1 + 4) + (int)((vtbl_entry*)(iVar2))[13].adj);
  if (iVar2 == 1) {
    uVar1 = 0x2001;
  }
  else {
    uVar1 = 0x2019;
  }
  return uVar1;
}

/* @k10d set_field_at_offset_c @ 0x1052c9ae
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes param_3 into the object field at offset 0xc plus param_2 via a helper call.
 * summary:
 *   The function dereferences param_1, adds 0xc, then adds param_2 to form an address, and
 *   passes that address along with param_3 and the constant 2 to write_little_endian_bytes.
 *   It is called from the constructor of cls_105fa6ac and from virtual slot 3 of the same
 *   class, suggesting it initializes or updates a member field. The role of
 *   write_little_endian_bytes is unknown, so the specific data being written cannot be
 *   determined.
 * @end */

void set_field_at_offset_c(void *param_1,int param_2,uint32_t param_3)

{
  usb_buf_write_le(*(int *)((int)param_1 + 0xc) + param_2,param_3,2);
  return;
}

/* @k10d cls_105fa6d4_new @ 0x1052c9c6
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105fa6d4; returns param_1)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105fa6d4 (vtable 0x105fa6d4, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105fa6d4; returns param_1
 * @end */

cls_105b7ee0 * cls_105fa6d4_new(cls_105fa6d4 *param_1)

{
  if ((param_1 != (cls_105fa6d4 *)0x0) ||
     (param_1 = (cls_105fa6d4 *)heap_alloc((void *)8), param_1 != (cls_105fa6d4 *)0x0)) {
    usb_pipe_base_new((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0));
    param_1->field_0x0 = 0x105fa6d4/*ROM*/;
    param_1->field_0x4 = 0;
  }
  return (param_1 != (cls_105fa6d4 *)0x0) ? &param_1->base_105b7ee0 : (cls_105b7ee0 *)0x0;
}

/* @k10d cls_105fa6d4_delete @ 0x1052ca00
 * name: verified (structural evidence: stores vtable 0x105fa6d4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105fa6d4 (vtable 0x105fa6d4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105fa6d4 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105fa6d4_delete(cls_105fa6d4 *param_1,uint param_2)

{
  if (param_1 != (cls_105fa6d4 *)0x0) {
    param_1->field_0x0 = 0x105fa6d4/*ROM*/;
    usb_pipe_base_delete((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d empty_stub_1052ca36 @ 0x1052ca36
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 288_settings_manager (address-natural: after cls_105fa6d4_delete 0x1052ca00)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1052ca36(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d invoke_virtual_slot_13_1052ca38 @ 0x1052ca38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

uint32_t invoke_virtual_slot_13_1052ca38(cls_105fa6d4 *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)param_1->field_0x4;
  (((vtbl_entry*)(iVar1))[6].fn)((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[6].adj);
  return 2;
}

/* @k10d FUN_1052ca58 @ 0x1052ca58
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 288_settings_manager (address-natural: after invoke_virtual_slot_13_1052ca38 0x1052ca38)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1052ca58(uint32_t param_1,uint32_t param_2)

{
  return param_2;
}

/* @k10d cls_105fa6fc_new @ 0x1052ca5c
 * name: verified (structural evidence: heap_alloc(0x18) when NULL; stores vtable 0x105fa6fc; returns param_1)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105fa6fc (vtable 0x105fa6fc, 0x18 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x18) when NULL; stores vtable 0x105fa6fc; returns param_1
 * @end */

cls_105b7ee0 * cls_105fa6fc_new(cls_105fa6fc *param_1)

{
  uint32_t *puVar1;
  uint32_t uVar2;
  
  if ((param_1 != (cls_105fa6fc *)0x0) ||
     (param_1 = (cls_105fa6fc *)heap_alloc((void *)0x18), param_1 != (cls_105fa6fc *)0x0)) {
    usb_pipe_base_new((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0));
    param_1->field_0x0 = 0x105fa6fc/*ROM*/;
    param_1->field_0x4 = 0;
    param_1->field_0x8 = 0;
    puVar1 = (uint32_t *)heap_alloc_2(8);
    param_1->field_0xc = (uintptr_t)(puVar1);
    uVar2 = (uintptr_t)(usb_xfer_buf_new((UsbXferBuf *)(uintptr_t)((uint32_t *)0x0)));
    param_1->field_0x10 = uVar2;
    param_1->field_0x14 = 0;
    usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(uVar2)),param_1->field_0xc,6,0);
  }
  return (param_1 != (cls_105fa6fc *)0x0) ? &param_1->base_105b7ee0 : (cls_105b7ee0 *)0x0;
}

/* @k10d cls_105fa6fc_delete @ 0x1052cacc
 * name: verified (structural evidence: stores vtable 0x105fa6fc to *this; heap_free(this) under (param_2 & 1))
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105fa6fc (vtable 0x105fa6fc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105fa6fc to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105fa6fc_delete(cls_105fa6fc *param_1,uint param_2)

{
  if (param_1 != (cls_105fa6fc *)0x0) {
    param_1->field_0x0 = 0x105fa6fc/*ROM*/;
    reset_two_object_fields(param_1);
    usb_xfer_buf_delete((UsbXferBuf *)(uintptr_t)((void *)param_1->field_0x10),3);
    heap_free_2((void *)param_1->field_0xc);
    usb_pipe_base_delete((UsbPipeBase *)(uintptr_t)(&param_1->base_105b7ee0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d reset_two_object_fields @ 0x1052cb20
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Zeroes the 4-byte fields at offsets 4 and 0x14 of the object passed in param_1.
 * summary:
 *   This is virtual slot 2 of class cls_105fa6fc. It performs two simple stores, setting
 *   the words at offsets 0x04 and 0x14 of the object to zero. It has no callees and no
 *   other side effects. The specific meaning of these two fields is not determinable from
 *   the pseudocode alone.
 * @end */

void reset_two_object_fields(cls_105fa6fc *param_1)

{
  param_1->field_0x4 = 0;
  param_1->field_0x14 = 0;
  return;
}

/* @k10d invoke_virtual_slot_5_and_2 @ 0x1052cb2c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets struct fields and dispatches to virtual slots 5 and 2 of two objects.
 * summary:
 *   Writes 1 to param_1[5] and a stack value to param_1[1]. Calls a non-virtual function at
 *   0x104ad2d4 with parameters from the struct. Then performs a virtual call to slot 5
 *   (offset 0x34) on the object pointed to by param_1[1], passing 1 and param_1[4]. If the
 *   result is 2, it performs a virtual call to slot 2 (offset 0x24) on the object at
 *   param_1[0], passing 2.
 * @end */

void invoke_virtual_slot_5_and_2(cls_105fa6fc *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5)

{
  int iVar1;
  
  param_1->field_0x14 = 1;
  param_1->field_0x4 = param_5;
  usb_xfer_buf_init_empty((UsbXferBuf *)(uintptr_t)((uint32_t *)(param_1->field_0x10)),param_1->field_0xc,6,0);
  iVar1 = *(int *)param_1->field_0x4;
  iVar1 = (((vtbl_entry*)(iVar1))[6].fn)
                    ((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[6].adj,1,param_1->field_0x10);
  if (iVar1 == 2) {
    (((vtbl_entry*)(param_1->field_0x0))[4].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[4].adj,2);
  }
  return;
}

/* @k10d dispatch_state_machine_step @ 0x1052cb90
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Executes a two-step state machine transition based on the value at offset 0x14 of the
 *   object.
 * summary:
 *   Checks if the object's state field (param_1[5]) is 1 or 2. If 1, it performs a virtual
 *   call on a sub-object, updates the state to 2, and potentially triggers another virtual
 *   call on the main object. If 2, it resets the state to 0 and clears a pointer field.
 *   Returns the result of the last virtual call or the input parameter.
 * @end */

int dispatch_state_machine_step(cls_105fa6fc *param_1,int param_2)

{
  int iVar1;
  
  if (param_1->field_0x4 != 0) {
    if (param_1->field_0x14 == 1) {
      iVar1 = *(int *)param_1->field_0x8;
      (((vtbl_entry*)(iVar1))[13].fn)
                ((int)param_1->field_0x8 + (int)((vtbl_entry*)(iVar1))[13].adj,param_1->field_0xc,6);
      param_1->field_0x14 = 2;
      iVar1 = *(int *)param_1->field_0x4;
      param_2 = (((vtbl_entry*)(iVar1))[8].fn)
                          ((int)param_1->field_0x4 + (int)((vtbl_entry*)(iVar1))[8].adj,1,0);
      if (param_2 == 2) {
        param_1->field_0x14 = 2;
        param_2 = (((vtbl_entry*)(param_1->field_0x0))[4].fn)
                            ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x0))[4].adj,2
                            );
      }
    }
    else if (param_1->field_0x14 == 2) {
      param_1->field_0x14 = 0;
      param_1->field_0x4 = 0;
    }
  }
  return param_2;
}

/* @k10d construct_0x254_byte_object @ 0x1052cc18
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates or reuses a 0x254-byte object, initializes two embedded sub-objects, and
 *   zeroes the remaining fields.
 * summary:
 *   If param_1 is NULL, it calls heap_alloc(0x254) to obtain memory. It then calls
 *   cls_105b9400_new on the base pointer and aligned_pool_buf_new at offset 0x1dc. The rest of
 *   the object (offsets 0x1f4 through 0x253) is explicitly zeroed out. The function returns
 *   the pointer to the initialized object.
 * @end */

int construct_0x254_byte_object(void *param_1)

{
  if ((param_1 != 0) ||
     (param_1 = (void *)heap_alloc((void *)0x254), param_1 != (cls_105b9400 *)0x0)) {
    cls_105b9400_new(param_1);
    aligned_pool_buf_new((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)((int)param_1 + 0x1dc)));
    *(uint32_t *)((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))) + 6) = 0;
    ((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x1c = 0;
    *(uint32_t *)&((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x20 = 0;
    *(uint32_t *)((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))) + 9) = 0;
    ((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x28 = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[41] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[42] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[43] = 0;
    *(uint8_t *)&((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x2c = 0;
    *(uint8_t *)((int)&((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x2c + 1) = 0;
    *(uint8_t *)((int)&((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x2c + 2) = 0;
    *(uint8_t *)((int)&((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x2c + 3) = 0;
    ((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x30 = 0;
    ((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x31 = 0;
    ((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x32 = 0;
    ((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x33 = 0;
    ((cls_105b9400 *)((int)param_1 + 0x1dc))->field_0x34 = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[53] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[54] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[55] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[14] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[57] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[58] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[59] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[15] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[61] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[62] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[63] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[16] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[65] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[66] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[67] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[17] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[69] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[70] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[71] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[18] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[73] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[74] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[75] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[19] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[77] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[78] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[79] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[20] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[81] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[82] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[83] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[21] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[85] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[86] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[87] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[22] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[89] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[90] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[91] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[23] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[93] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[94] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[95] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[24] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[97] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[98] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[99] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[25] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[101] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[102] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[103] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[26] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[105] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[106] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[107] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[27] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[109] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[110] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[111] = 0;
    ((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[28] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[113] = 0;
    ((uint8_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))))[114] = 0;
    *(uint32_t *)((uint32_t *)(((cls_105b9400 *)((int)param_1 + 0x1dc))) + 29) = 0;
  }
  return (int)param_1;
}

/* @k10d destroy_object_and_free_heap_1052cda2 @ 0x1052cda2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Destroys two nested class members at fixed offsets and frees the object if the flag bit
 *   is set.
 * summary:
 *   Takes a non-null object pointer and a flags word. Calls aligned_pool_buf_delete on the
 *   member at offset 0x1dc and cls_105b9400_delete on the object itself, both with a mode
 *   argument of 2. If bit 0 of param_2 is set, calls heap_free on the object pointer. This
 *   is a standard C++ deleting destructor pattern that cleans up members before releasing
 *   the heap block.
 * @end */

void destroy_object_and_free_heap_1052cda2(void *param_1,uint param_2)

{
  if (param_1 != 0) {
    aligned_pool_buf_delete((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)((int)param_1 + 0x1dc)),2);
    cls_105b9400_delete(param_1,2);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d allocate_and_link_heap_blocks @ 0x1052cde0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates three memory pool blocks and a large heap buffer, then links their pointers
 *   into a target object.
 * summary:
 *   The function stores the return value of construct_large_camera_object(0) at
 *   param_1+500. It allocates three blocks from the system heap via mempool_get_block,
 *   storing the pointers at param_1+0x1f8, 0x1fc, and 0x200. It allocates a 0x2050-byte
 *   buffer via heap_alloc, initializes its header with specific constants, and calls
 *   fill_byte_array to zero two 0x400-byte regions. Finally, it copies these four pointers
 *   into the object pointed to by the value at param_1+500.
 * @end */

void allocate_and_link_heap_blocks(void *param_1)

{
  uint32_t uVar1;
  void *pvVar2;
  void *pvVar3;
  uint16_t *puVar4;
  uint16_t *puVar5;
  int iVar6;
  uint8_t uStack_9;
  
  uVar1 = (uintptr_t)(construct_large_camera_object(0));
  *(uint32_t *)((int)param_1 + 500) = uVar1;
  pvVar2 = (void *)get_system_heap();
  pvVar3 = (void *)return_constant_0x33((uint32_t)(&uStack_9));
  uVar1 = mempool_get_block(pvVar2,pvVar3,0);
  *(uint32_t *)((int)param_1 + 0x1f8) = uVar1;
  pvVar2 = (void *)get_system_heap();
  pvVar3 = (void *)return_constant_0x5468((uint32_t)(&uStack_9));
  uVar1 = mempool_get_block(pvVar2,pvVar3,0);
  *(uint32_t *)((int)param_1 + 0x1fc) = uVar1;
  pvVar2 = (void *)get_system_heap();
  pvVar3 = (void *)call_subroutine_and_return_0x2026((uint32_t)(&uStack_9));
  uVar1 = mempool_get_block(pvVar2,pvVar3,0);
  *(uint32_t *)((int)param_1 + 0x200) = uVar1;
  puVar4 = (uint16_t *)heap_alloc((void *)0x2050);
  if (puVar4 == (uint16_t *)0x0) {
    puVar4 = (uint16_t *)0x0;
  }
  else {
    puVar5 = puVar4;
    if ((puVar4 != (uint16_t *)0x0) ||
       (puVar5 = (uint16_t *)heap_alloc((void *)0x2050), puVar5 != (uint16_t *)0x0)) {
      *puVar5 = 0x100;
      puVar5[1] = 0x100;
      puVar5[2] = 0x100;
      puVar5[3] = 0x100;
      puVar5[4] = 0x100;
      puVar5[5] = 0x100;
      puVar5[6] = 0x100;
      puVar5[7] = 0x100;
      puVar5[8] = 0;
      puVar5[9] = 0x2000;
      puVar5[10] = 0x2000;
      puVar5[0xb] = 0x2000;
      puVar5[0xc] = 0x2000;
      puVar5[0xd] = 0x2000;
      puVar5[0xe] = 0x2000;
      puVar5[0xf] = 0x2000;
      puVar5[0x10] = 0x2000;
      puVar5[0x11] = 0x2000;
      *(uint32_t *)(puVar5 + 0x12) = 0;
      *(uint32_t *)(puVar5 + 0x14) = 0;
      *(uint32_t *)(puVar5 + 0x1016) = 0;
      *(uint32_t *)(puVar5 + 0x1018) = 0;
      puVar5[0x101a] = 0;
      *(uint32_t *)(puVar5 + 0x1024) = 0;
      *(uint8_t *)(puVar5 + 0x1026) = 0;
      fill_byte_array(puVar5 + 0x16,0,0x400);
      fill_byte_array(puVar5 + 0x816,0,0x400);
    }
  }
  *(uint16_t **)((int)param_1 + 0x250) = puVar4;
  iVar6 = *(int *)((int)param_1 + 500);
  if (iVar6 != 0) {
    uVar1 = return_constant_0x33((uint32_t)(&uStack_9));
    *(uint32_t *)(iVar6 + 0x4ec) = uVar1;
    *(uint32_t *)(*(int *)((int)param_1 + 500) + 0x4e8) = *(uint32_t *)((int)param_1 + 0x1f8);
    iVar6 = *(int *)((int)param_1 + 500);
    uVar1 = return_constant_0x5468((uint32_t)(&uStack_9));
    *(uint32_t *)(iVar6 + 0x4fc) = uVar1;
    *(uint32_t *)(*(int *)((int)param_1 + 500) + 0x4f8) = *(uint32_t *)((int)param_1 + 0x1fc);
    iVar6 = *(int *)((int)param_1 + 500);
    uVar1 = call_subroutine_and_return_0x2026((uint32_t)(&uStack_9));
    *(uint32_t *)(iVar6 + 0x4f4) = uVar1;
    *(uint32_t *)(*(int *)((int)param_1 + 500) + 0x4f0) = *(uint32_t *)((int)param_1 + 0x200);
    *(uint32_t *)(*(int *)((int)param_1 + 500) + 0x4c4) = *(uint32_t *)((int)param_1 + 0x250);
  }
  return;
}

/* @k10d release_object_resources_1052cfd2 @ 0x1052cfd2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Frees heap and memory-pool blocks owned by an object and nulls the owning pointers.
 * summary:
 *   Calls delete_object_and_members on the pointer at offset 0x1f4 with argument 3, then
 *   frees the heap block at offset 0x250 via heap_free if non-NULL. Releases three memory-
 *   pool blocks at offsets 0x1f8, 0x1fc, and 0x200 through mempool_release_block on the
 *   system heap, and invokes virtual slot 2 (aligned_pool_buf_release) on the
 *   sub-object at offset 0x1dc. Finally zeroes the five owning pointers to prevent double-
 *   free.
 * @end */

void release_object_resources_1052cfd2(int param_1)

{
  void *pvVar1;
  
  delete_object_and_members(*(uint32_t **)(param_1 + 500),3);
  if (*(int *)(param_1 + 0x250) != 0) {
    heap_free((void *)(*(int *)(param_1 + 0x250)));
  }
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,*(void **)(param_1 + 0x1f8));
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,*(void **)(param_1 + 0x1fc));
  pvVar1 = (void *)get_system_heap();
  mempool_release_block(pvVar1,*(void **)(param_1 + 0x200));
  aligned_pool_buf_release((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)(param_1 + 0x1dc)));
  *(uint32_t *)(param_1 + 500) = 0;
  *(uint32_t *)(param_1 + 0x250) = 0;
  *(uint32_t *)(param_1 + 0x1f8) = 0;
  *(uint32_t *)(param_1 + 0x1fc) = 0;
  *(uint32_t *)(param_1 + 0x200) = 0;
  return;
}

/* @k10d copy_status_flags_to_buffer @ 0x1052d06c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies a series of status flags from a source object into a destination buffer at
 *   offset 0x164.
 * summary:
 *   The function initializes a destination buffer by calling a virtual method and a helper.
 *   It then checks a condition via check_object_property_43; if true, it iterates through a
 *   fixed set of indices (0x135-0x159) and copies corresponding values from a source object
 *   (retrieved via get_or_create_singleton_object_104fb12e) into the destination buffer
 *   using settings_getter and field_setter. Finally, it calls copy_flag_bytes_to_struct
 *   with the object and buffer pointer.
 * @end */

void copy_status_flags_to_buffer(int param_1)

{
  int iVar1;
  uint uVar2;
  uint8_t uVar3;
  
  aligned_pool_buf_release((AlignedPoolBuf *)(uintptr_t)((cls_105b934c *)(param_1 + 0x1dc)));
  test_mode_state_reset(*(void **)(param_1 + 500));
  field_setter(*(int *)(param_1 + 500) + 0x164,0xb0,1);
  iVar1 = (uint32_t)(uintptr_t)img_proc_subsys_mgr_get_instance();
  uVar2 = check_object_property_43(*(int *)(iVar1 + 0x74));
  if (uVar2 != 0) {
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x135);
    field_setter(iVar1,0xd,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x136);
    field_setter(iVar1,0xe,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x137);
    field_setter(iVar1,0xf,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x138);
    field_setter(iVar1,0x10,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x139);
    field_setter(iVar1,0x11,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x13a);
    field_setter(iVar1,0x12,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x13b);
    field_setter(iVar1,0x13,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x13c);
    field_setter(iVar1,0x14,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x13d);
    field_setter(iVar1,0x15,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x13e);
    field_setter(iVar1,0x16,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x13f);
    field_setter(iVar1,0x17,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x140);
    field_setter(iVar1,0x18,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x141);
    field_setter(iVar1,0x19,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x142);
    field_setter(iVar1,0x1a,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x143);
    field_setter(iVar1,0x1b,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x144);
    field_setter(iVar1,0x1c,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x145);
    field_setter(iVar1,0x1d,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x146);
    field_setter(iVar1,0x1e,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x147);
    field_setter(iVar1,0x1f,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x148);
    field_setter(iVar1,0x20,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x149);
    field_setter(iVar1,0x21,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x14a);
    field_setter(iVar1,0x22,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x14b);
    field_setter(iVar1,0x23,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x14c);
    field_setter(iVar1,0x24,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x14d);
    field_setter(iVar1,0x25,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x14e);
    field_setter(iVar1,0x26,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x14f);
    field_setter(iVar1,0x27,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x150);
    field_setter(iVar1,0x28,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x151);
    field_setter(iVar1,0x29,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x152);
    field_setter(iVar1,0x2a,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x154);
    field_setter(iVar1,0x2c,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x155);
    field_setter(iVar1,0x2d,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x157);
    field_setter(iVar1,0x2f,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x158);
    field_setter(iVar1,0x30,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x153);
    field_setter(iVar1,0x2b,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x156);
    field_setter(iVar1,0x2e,uVar3);
    iVar1 = *(int *)(param_1 + 500) + 0x164;
    uVar3 = settings_getter(iVar1,0x159);
    field_setter(iVar1,0x31,uVar3);
  }
  copy_flag_bytes_to_struct(param_1,*(int *)(param_1 + 500) + 0x164);
  return;
}

/* @k10d call_single_helper_with_two_args_1052d60c @ 0x1052d60c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards two pointer arguments to a single callee and returns.
 * summary:
 *   The function takes two undefined4* parameters and immediately calls copy_large_struct
 *   with them, then returns. No local state is modified and no other operations are
 *   performed. The role of the callee is unknown, so the wrapper's behavior is purely a
 *   pass-through.
 * @end */

void call_single_helper_with_two_args_1052d60c(uint32_t *param_1,uint32_t *param_2)

{
  copy_large_struct(param_1,param_2);
  return;
}

/* @k10d empty_stub_1052d61a @ 0x1052d61a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 288_settings_manager (address-natural: after call_single_helper_with_two_args_1052d60c 0x1052d60c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1052d61a(uint32_t param_1)

{
  /* a bare ret: r4 comes back unchanged, and stock callers read it */
  return param_1;
}

/* @k10d FUN_1052d61c @ 0x1052d61c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 288_settings_manager (address-natural: after call_single_helper_with_two_args_1052d60c 0x1052d60c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int FUN_1052d61c(int param_1)

{
  return param_1 + 0x1dc;
}

/* @k10d FUN_1052d626 @ 0x1052d626
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 288_settings_manager (address-natural: after call_single_helper_with_two_args_1052d60c 0x1052d60c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1052d626(int param_1)

{
  return *(uint32_t *)(param_1 + 500);
}

/* @k10d call_helper_with_offset_arg_1052d62e @ 0x1052d62e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 288_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with param_1 and a value derived from a field at offset 500 plus 0x164.
 * summary:
 *   The function reads an integer from param_1 + 500, adds 0x164 to it, and passes both
 *   param_1 and the computed value as arguments to copy_byte_flags_to_struct. It performs
 *   no other operations and returns void. The role of the helper and the meaning of the
 *   offset are not determinable from the available information.
 * @end */

void call_helper_with_offset_arg_1052d62e(int param_1)

{
  copy_byte_flags_to_struct(param_1,*(int *)(param_1 + 500) + 0x164);
  return;
}

/* @k10d write_byte_to_offset_0x22d @ 0x1052d648
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_to_offset_0x22d(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x22d) = param_2;
  return;
}

/* @k10d write_byte_to_offset_0x204 @ 0x1052d650
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_to_offset_0x204(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x204) = param_2;
  return;
}

/* @k10d write_byte_to_offset_0x205 @ 0x1052d658
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_to_offset_0x205(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x205) = param_2;
  return;
}

/* @k10d write_byte_to_offset_0x206 @ 0x1052d660
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_to_offset_0x206(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x206) = param_2;
  return;
}

/* @k10d write_byte_to_offset_0x207 @ 0x1052d668
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_to_offset_0x207(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x207) = param_2;
  return;
}

/* @k10d write_byte_to_offset_0x208 @ 0x1052d670
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_to_offset_0x208(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x208) = param_2;
  return;
}

/* @k10d write_byte_to_offset_0x209 @ 0x1052d678
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_to_offset_0x209(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x209) = param_2;
  return;
}

/* @k10d write_byte_to_offset_0x20a @ 0x1052d680
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

void write_byte_to_offset_0x20a(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x20a) = param_2;
  return;
}

/* @k10d set_byte_at_offset_0x20b @ 0x1052d688
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 288_settings_manager (unit names are model-proposed)
 * @end */

void set_byte_at_offset_0x20b(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x20b) = param_2;
  return;
}

/* @k10d FUN_1052d6a0 @ 0x1052d6a0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 288_settings_manager (address-natural: after set_byte_at_offset_0x20b 0x1052d688)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_1052d6a0(int param_1)

{
  return *(uint8_t *)(param_1 + 0x205);
}

/* @k10d FUN_1052d6a8 @ 0x1052d6a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 288_settings_manager (address-natural: after set_byte_at_offset_0x20b 0x1052d688)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_1052d6a8(int param_1)

{
  return *(uint8_t *)(param_1 + 0x206);
}
