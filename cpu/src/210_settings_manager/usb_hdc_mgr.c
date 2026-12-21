#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_rx_ep.h"
#include "usb_tx_ep.h"
#include "usb_hdc_ctrl.h"
#include "usb_dma_channel.h"
#include "usb_ep_cmd_reg.h"
#include "usb_ep_ctrl_reg.h"
#include "usb_ep_status_reg.h"
#include "usb_hdc_mgr.h"

/* @k10d get_or_init_ram_buffer_104aba0c @ 0x104aba0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 210_settings_manager (unit names are model-proposed)
 * @end */
void * usb_hdc_mgr_get_instance(void)

{
  if (iRam8004919c == 0) {
    iRam8004919c = 1;
    usb_hdc_mgr_new((void *)0x80049170/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8001063c/*SDRAM*/);
  }
  return (void *)0x80049170/*SDRAM*/;
}

/* @k10d initialize_exposure_metering_state @ 0x104aba3e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs and initializes a complex state object for the exposure metering subsystem,
 *   including multiple arrays of sub-objects and configuration parameters.
 * summary:
 *   The function allocates and initializes a large structure pointed to by param_1,
 *   populating it with arrays of objects created via cls_105b709c_new, cls_105b703c_new,
 *   and cls_105b719c_new. It also initializes several other fields using
 *   build_parameter_table_entry and lookup_table_entry_by_key, and finally creates an
 *   object via cls_105b71d4_new, calling a virtual method on it and invoking
 *   store_value_if_valid and init_object_field_via_helper with specific constants (0xaa,
 *   0x1d) that likely correspond to metering modes or configuration flags. The caller is a
 *   virtual method of cls_105b7418, suggesting this is an initialization routine for a
 *   camera subsystem, likely related to exposure metering given the complexity and specific
 *   constants.
 * @end */
uint32_t usb_hdc_mgr_init(byte *param_1)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint16_t *puVar7;
  uint32_t *puVar8;
  uint32_t auStack_40[3];
  uint16_t metering_keys[6];          /* contiguous: passed to the class ctors as a uint16_t table */
  
  puVar8 = (uint32_t *)auStack_40;
  uVar1 = get_or_init_sram_block_1052b652();
  uVar4 = 0;
  *param_1 = bRam105f9bc8;
  uVar2 = heap_alloc_2(8);
  *(uint32_t *)(param_1 + 4) = uVar2;
  do {
    iVar6 = *(int *)(param_1 + 4);
    iVar5 = uVar4 * 4;
    uVar2 = (uint32_t)(usb_ep_cmd_reg_new((UsbEpCmdReg *)(uintptr_t)((cls_105b709c *)0x0),uVar4));
    uVar4 = uVar4 + 1 & 0xff;
    *(uint32_t *)(iVar6 + iVar5) = uVar2;
  } while (uVar4 < 2);
  uVar2 = heap_alloc_2(0xc);
  *(uint32_t *)(param_1 + 8) = uVar2;
  uVar4 = 0;
  do {
    iVar6 = *(int *)(param_1 + 8);
    iVar5 = uVar4 * 4;
    uVar2 = (uint32_t)(usb_ep_cmd_reg_new((UsbEpCmdReg *)(uintptr_t)((cls_105b709c *)0x0),uVar4 + 2 & 0xff));
    uVar4 = uVar4 + 1 & 0xff;
    *(uint32_t *)(iVar6 + iVar5) = uVar2;
  } while (uVar4 < 3);
  uVar2 = heap_alloc_2(8);
  *(uint32_t *)(param_1 + 0xc) = uVar2;
  uVar4 = 0;
  do {
    iVar6 = *(int *)(param_1 + 0xc);
    iVar5 = uVar4 * 4;
    uVar2 = (uint32_t)(usb_ep_ctrl_reg_new((UsbEpCtrlReg *)(uintptr_t)((cls_105b703c *)0x0),uVar4));
    uVar4 = uVar4 + 1 & 0xff;
    *(uint32_t *)(iVar6 + iVar5) = uVar2;
  } while (uVar4 < 2);
  uVar2 = heap_alloc_2(0xc);
  *(uint32_t *)(param_1 + 0x10) = uVar2;
  uVar4 = 0;
  do {
    iVar6 = *(int *)(param_1 + 0x10);
    iVar5 = uVar4 * 4;
    uVar2 = (uint32_t)(usb_ep_ctrl_reg_new((UsbEpCtrlReg *)(uintptr_t)((cls_105b703c *)0x0),uVar4 + 2 & 0xff));
    uVar4 = uVar4 + 1 & 0xff;
    *(uint32_t *)(iVar6 + iVar5) = uVar2;
  } while (uVar4 < 3);
  uVar2 = heap_alloc_2(8);
  *(uint32_t *)(param_1 + 0x14) = uVar2;
  uVar4 = 0;
  do {
    iVar6 = *(int *)(param_1 + 0x14);
    iVar5 = uVar4 * 4;
    uVar2 = (uint32_t)(usb_ep_status_reg_new((UsbEpStatusReg *)(uintptr_t)((cls_105b719c *)0x0),uVar4));
    uVar4 = uVar4 + 1 & 0xff;
    *(uint32_t *)(iVar6 + iVar5) = uVar2;
  } while (uVar4 < 2);
  uVar2 = heap_alloc_2(0xc);
  *(uint32_t *)(param_1 + 0x18) = uVar2;
  uVar4 = 0;
  do {
    iVar6 = *(int *)(param_1 + 0x18);
    iVar5 = uVar4 * 4;
    uVar2 = (uint32_t)(usb_ep_status_reg_new((UsbEpStatusReg *)(uintptr_t)((cls_105b719c *)0x0),uVar4 + 2 & 0xff));
    uVar4 = uVar4 + 1 & 0xff;
    *(uint32_t *)(iVar6 + iVar5) = uVar2;
  } while (uVar4 < 3);
  uVar2 = (uint32_t)(usb_dma_channel_new((UsbDmaChannel *)(uintptr_t)((uint32_t *)0x0),2,1));
  *(uint32_t *)(param_1 + 0x1c) = uVar2;
  uVar2 = heap_alloc_2((uint)*param_1 << 2);
  *(uint32_t *)(param_1 + 0x20) = uVar2;
  uVar2 = heap_alloc_2((uint)*param_1 << 2);
  *(uint32_t *)(param_1 + 0x24) = uVar2;
  puVar7 = metering_keys;
  metering_keys[0] = lookup_table_entry_by_key(uVar1,0,0,1);
  metering_keys[1] = lookup_table_entry_by_key(uVar1,0,1,1);
  metering_keys[2] = lookup_table_entry_by_key(uVar1,2,0,1);
  metering_keys[3] = lookup_table_entry_by_key(uVar1,2,1,1);
  metering_keys[4] = lookup_table_entry_by_key(uVar1,3,0,1);
  metering_keys[5] = lookup_table_entry_by_key(uVar1,3,1,1);
  uVar1 = **(uint32_t **)(param_1 + 4);
  uVar2 = **(uint32_t **)(param_1 + 0xc);
  uVar4 = 0;
  *puVar8 = **(uint32_t **)(param_1 + 0x14);
  puVar8[1] = 2;
  puVar8[2] = (uint32_t)(puVar7);
  uVar1 = (uint32_t)(cls_106210ec_new((cls_106210ec *)0x0,0,uVar1,uVar2,*puVar8,puVar8[1],puVar8[2]));
  if (*param_1 != 0) {
    do {
      iVar5 = uVar4 * 4;
      *(uint32_t *)(*(int *)(param_1 + 0x20) + iVar5) = 0;
      if (uVar4 == 0) {
        **(uint32_t **)(param_1 + 0x20) = uVar1;
      }
      else if (uVar4 < 2) {
        iVar6 = *(int *)(param_1 + 0x20);
        uVar2 = *(uint32_t *)(*(int *)(param_1 + 4) + iVar5);
        uVar3 = *(uint32_t *)(*(int *)(param_1 + 0xc) + iVar5);
        *puVar8 = *(uint32_t *)(*(int *)(param_1 + 0x14) + iVar5);
        puVar8[1] = 2;
        puVar8[2] = (uint32_t)(puVar7);
        uVar2 = (uint32_t)(usb_tx_ep_new((cls_105b7288 *)0x0,uVar4,uVar2,uVar3,*puVar8,puVar8[1],puVar8[2]));
        *(uint32_t *)(iVar6 + iVar5) = uVar2;
      }
      *(uint32_t *)(*(int *)(param_1 + 0x24) + iVar5) = 0;
      if (uVar4 < 3) {
        iVar6 = *(int *)(param_1 + 0x24);
        uVar2 = *(uint32_t *)(*(int *)(param_1 + 8) + iVar5);
        uVar3 = *(uint32_t *)(*(int *)(param_1 + 0x10) + iVar5);
        *puVar8 = *(uint32_t *)(*(int *)(param_1 + 0x18) + iVar5);
        puVar8[1] = 2;
        puVar8[2] = (uint32_t)(puVar7);
        uVar2 = (uint32_t)(usb_rx_ep_new((cls_105b72e0 *)0x0,uVar4,uVar2,uVar3,*puVar8,puVar8[1],puVar8[2]));
        *(uint32_t *)(iVar6 + iVar5) = uVar2;
      }
      uVar4 = uVar4 + 1 & 0xff;
      puVar7 = puVar7 + 2;
    } while (uVar4 < *param_1);
  }
  *(uint32_t *)(*(int *)(*(int *)(param_1 + 0x20) + 4) + 0x20) = *(uint32_t *)(param_1 + 0x1c);
  *(uint32_t *)(*(int *)(*(int *)(param_1 + 0x24) + 4) + 0x20) = *(uint32_t *)(param_1 + 0x1c);
  iVar5 = (int)usb_hdc_ctrl_new((UsbHdcCtrl *)(uintptr_t)((cls_105b71d4 *)0x0),2,3);
  *(int *)(param_1 + 0x28) = iVar5;
  iVar5 = (((vtbl_entry*)(*(int *)(iVar5 + 4)))[2].fn)
                    (iVar5 + ((vtbl_entry*)(*(int *)(iVar5 + 4)))[2].adj,0);
  if (iVar5 == 0) {
    uVar1 = 0;
  }
  else {
    uVar4 = 0;
    do {
      iVar5 = uVar4 * 4;
      uVar4 = uVar4 + 1 & 0xff;
      *(uint32_t *)(*(int *)(*(int *)(param_1 + 0x28) + 0x1c) + iVar5) =
           *(uint32_t *)(*(int *)(param_1 + 0x20) + iVar5);
    } while (uVar4 < 2);
    uVar4 = 0;
    do {
      iVar5 = uVar4 * 4;
      uVar4 = uVar4 + 1 & 0xff;
      *(uint32_t *)(*(int *)(*(int *)(param_1 + 0x28) + 0x20) + iVar5) =
           *(uint32_t *)(*(int *)(param_1 + 0x24) + iVar5);
    } while (uVar4 < 3);
    iVar5 = store_value_if_valid((cls_1059e2b8 *)(void *)((*(uint32_t *)(param_1 + 0x28))),0xaa);
    if (iVar5 == 0) {
      uVar1 = 0;
    }
    else {
      iVar5 = init_object_field_via_helper(*(int *)(param_1 + 0x28),0x1d);
      uVar1 = 1;
      if (iVar5 == 0) {
        uVar1 = 0;
      }
    }
  }
  return uVar1;
}

/* @k10d iterate_virtual_object_arrays @ 0x104abdbc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 210_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over two arrays of object pointers, calling a virtual method on each and
 *   returning early if any call returns zero.
 * summary:
 *   The function reads two array pointers from offsets 0x20 and 0x24 of the input object.
 *   It first calls a virtual method (slot 3) on an object at offset 0x28. It then loops
 *   through the first array (2 elements) and the second array (3 elements), calling a
 *   virtual method (slot 5) on each element. If any of these virtual calls returns 0, the
 *   function returns 0; otherwise, it returns 1. The specific camera subsystem role is not
 *   determinable from the pseudocode alone.
 * @end */
uint32_t usb_hdc_mgr_enable_all(void *param_1)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = *(int *)(*(int *)((int)param_1 + 0x28) + 4);
  (((vtbl_entry*)(iVar3))[3].fn)(*(int *)((int)param_1 + 0x28) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
  uVar2 = 0;
  do {
    piVar1 = *(int **)(uVar2 * 4 + *(int *)((int)param_1 + 0x20));
    iVar3 = *piVar1;
    iVar3 = (((vtbl_entry*)(iVar3))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(iVar3))[5].adj);
    if (iVar3 == 0) {
      return 0;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 2);
  uVar2 = 0;
  do {
    piVar1 = *(int **)(uVar2 * 4 + *(int *)((int)param_1 + 0x24));
    iVar3 = *piVar1;
    iVar3 = (((vtbl_entry*)(iVar3))[5].fn)((int)piVar1 + (int)((vtbl_entry*)(iVar3))[5].adj);
    if (iVar3 == 0) {
      return 0;
    }
    uVar2 = uVar2 + 1 & 0xff;
  } while (uVar2 < 3);
  return 1;
}

/* @k10d release_object_slot_references @ 0x104abe42
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 210_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_mgr_teardown(int param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0x28);
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 4)))[1].fn)(*(short *)(*(int *)(iVar1 + 4) + 8) + iVar1,3);
  }
  if (*(int *)(param_1 + 0x18) != 0) {
    usb_hdc_mgr_delete_reg_array_b(param_1,*(int *)(param_1 + 0x18),3);
    heap_free_2(*(void **)(param_1 + 0x18));
  }
  if (*(int *)(param_1 + 0x14) != 0) {
    usb_hdc_mgr_delete_reg_array_b(param_1,*(int *)(param_1 + 0x14),2);
    heap_free_2(*(void **)(param_1 + 0x14));
  }
  if (*(int *)(param_1 + 0x10) != 0) {
    usb_hdc_mgr_delete_reg_array_a(param_1,*(int *)(param_1 + 0x10),3);
    heap_free_2(*(void **)(param_1 + 0x10));
  }
  if (*(int *)(param_1 + 0xc) != 0) {
    usb_hdc_mgr_delete_reg_array_a(param_1,*(int *)(param_1 + 0xc),2);
    heap_free_2(*(void **)(param_1 + 0xc));
  }
  return;
}

/* @k10d FUN_104abed0 @ 0x104abed0
 * unit: 210_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
uint32_t usb_hdc_mgr_get_ctrl(int param_1)

{
  return *(uint32_t *)(param_1 + 0x28);
}

/* @k10d invoke_virtual_slot_on_array_104abf04 @ 0x104abf04
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over an array of object pointers and calls virtual slot 1 on each non-null
 *   object.
 * summary:
 *   The function loops through param_3 elements of a 4-byte pointer array at param_2. For
 *   each non-null pointer, it performs a Cfront-style virtual call to slot 1 (offset 0xc in
 *   the vtable) with an argument of 3. The loop counter is masked to 8 bits, limiting the
 *   iteration count. No specific camera subsystem is identifiable from the code alone.
 * @end */
void usb_hdc_mgr_delete_reg_array_a(uint32_t param_1,int param_2,uint param_3)

{
  int iVar1;
  
  if (((param_2 != 0) && (param_3 != 0)) && (0 < (int)param_3)) {
    do {
      iVar1 = *(int *)(param_2 + (param_3 - 1) * 4);
      if (iVar1 != 0) {
        (((vtbl_entry*)(*(int *)(iVar1 + 0x10)))[1].fn)
                  (*(short *)(*(int *)(iVar1 + 0x10) + 8) + iVar1,3,param_3);
      }
      param_3 = param_3 - 1 & 0xff;
    } while (param_3 != 0);
  }
  return;
}

/* @k10d invoke_virtual_slot_on_array_104abf48 @ 0x104abf48
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over an array of object pointers and calls virtual slot 1 on each non-null
 *   object.
 * summary:
 *   The function loops through param_3 elements of a 4-byte pointer array at param_2. For
 *   each non-null pointer, it performs a Cfront-style virtual call to slot 1 (offset 0xc in
 *   the vtable) with the argument 3. The loop count is masked to 8 bits. No specific camera
 *   subsystem is identifiable from the code alone.
 * @end */
void usb_hdc_mgr_delete_reg_array_b(uint32_t param_1,int param_2,uint param_3)

{
  int iVar1;
  
  if (((param_2 != 0) && (param_3 != 0)) && (0 < (int)param_3)) {
    do {
      iVar1 = *(int *)(param_2 + (param_3 - 1) * 4);
      if (iVar1 != 0) {
        (((vtbl_entry*)(*(int *)(iVar1 + 0x10)))[1].fn)
                  (*(short *)(*(int *)(iVar1 + 0x10) + 8) + iVar1,3,param_3);
      }
      param_3 = param_3 - 1 & 0xff;
    } while (param_3 != 0);
  }
  return;
}

/* @k10d alloc_and_zero_struct_104abf8c @ 0x104abf8c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 211_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x2c-byte structure on the heap and zero-initializes all of its fields.
 * summary:
 *   If the input pointer is NULL, it calls heap_alloc for 0x2c bytes. It then writes zero
 *   to the first byte and to the ten subsequent 4-byte words, covering the entire 0x2c-byte
 *   block. The function returns void, so the allocated pointer is not returned to the
 *   caller.
 * @end */
void usb_hdc_mgr_new(uint8_t *param_1)

{
  if ((param_1 != (uint8_t *)0x0) ||
     (param_1 = (uint8_t *)heap_alloc((void *)0x2c), param_1 != (uint8_t *)0x0)) {
    *param_1 = 0;
    *(uint32_t *)(param_1 + 4) = 0;
    *(uint32_t *)(param_1 + 8) = 0;
    *(uint32_t *)(param_1 + 0xc) = 0;
    *(uint32_t *)(param_1 + 0x10) = 0;
    *(uint32_t *)(param_1 + 0x14) = 0;
    *(uint32_t *)(param_1 + 0x18) = 0;
    *(uint32_t *)(param_1 + 0x1c) = 0;
    *(uint32_t *)(param_1 + 0x20) = 0;
    *(uint32_t *)(param_1 + 0x24) = 0;
    *(uint32_t *)(param_1 + 0x28) = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104abfd2 @ 0x104abfd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 211_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_mgr_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}
