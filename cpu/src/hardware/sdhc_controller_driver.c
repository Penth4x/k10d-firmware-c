/* Target #103 Phase A: SdhcControllerDriver (cls_105a1a84) verbatim consolidation (85 -> 1).
 * 0x10447436..0x1044c063 (SDHC Host Controller Driver owning SdOcrReg/SdScrReg/SdCidReg/SdCsdReg/SdStatusReg)
 * consolidated from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sd_csd_reg.h"
#include "sd_cid_reg.h"
#include "sd_activity_led_driver.h"
#include "sd_ocr_reg.h"
#include "sd_scr_reg.h"
#include "sdhc_init_xfer.h"
#include "sdhc_regs.h"
#include "sdhc_cmd_transfer.h"
#include "gpio_pin_driver.h"
#include "sdhc_core_io.h"

/* @k10d cls_105a1a84_new @ 0x10447436
 * name: verified (structural evidence: heap_alloc(0x3cc) when NULL; stores vtable 0x105a1a84; returns param_1)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a1a84 (vtable 0x105a1a84, 0x3cc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x3cc) when NULL; stores vtable 0x105a1a84; returns param_1
 * @end */

int cls_105a1a84_new(cls_105a1a84 *param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  
  if ((param_1 != (cls_105a1a84 *)0x0) ||
     (param_1 = (cls_105a1a84 *)heap_alloc((void *)0x3cc), param_1 != (cls_105a1a84 *)0x0)) {
    cls_105a1798_new((cls_105a1798 *)param_1,param_2);
    param_1->field_0x4 = 0x105a1a84/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a1b04/*ROM*/;
    param_1->field_0xdc = 0;
    param_1->field_0xdd = 0;
    param_1->field_0xde = 1;
    param_1->field_0xe0 = 0;
    param_1->field_0xe4 = 0;
    param_1->field_0xe8 = 0;
    param_1->field_0xec = 0;
    param_1->field_0xf0 = 1;
    param_1->field_0xf2 = 0;
    param_1->field_0xf4 = 0;
    param_1->field_0xf6 = 0;
    param_1->field_0xf7 = 0;
    param_1->field_0xf8 = 0;
    param_1->field_0xfc = 0;
    param_1->field_0x100 = 0;
    param_1->field_0x104 = 0;
    param_1->field_0x108 = 0;
    param_1->field_0x10c = 0;
    param_1->field_0x110 = 0;
    *(uint32_t *)&param_1->field_0x114 = 0;
    param_1->field_0x118 = 0;
    param_1->field_0x11c = 0;
    param_1->field_0x120 = 0;
    sd_activity_led_driver_new((SdActivityLedDriver *)(void *)((cls_105c2120 *)&param_1->field_0x124));
    param_1->field_0x15a = 0;
    iVar1 = 0;
    iVar2 = 0x10;
    do {
      ((uint8_t *)((uint8_t *)param_1 + 0x138))[iVar1] = 0;
      ((uint8_t *)((uint8_t *)param_1 + 0x139))[iVar1] = 0;
      iVar2 = iVar2 + -1;
      iVar1 = iVar1 + 2;
    } while (-1 < iVar2);
    param_1->field_0x15c = 0;
    param_1->field_0x160 = 1;
    sd_ocr_new(&param_1->field_0x161);
    sd_cid_new(&param_1->field_0x165);
    sd_scr_new(&param_1->field_0x175);
    sd_csd_new(&param_1->field_0x17d);
    initialize_lens_update_object(&param_1->field_0x190,4);
    alloc_and_zero_16_bytes_10446ee2((uint8_t *)&param_1->field_0x194);
    alloc_and_zero_16_bytes_10446ff8((uint8_t *)&param_1->field_0x1a4);
    alloc_and_init_512_bytes(&param_1->field_0x1b4);
    param_1->field_0x3c4 = 0;
    param_1->field_0x3c8 = 0;
    param_1->field_0x3b4 = 0;
    param_1->field_0x3b8 = 0;
    param_1->field_0x3bc = 0;
    param_1->field_0x3c0 = 0;
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x18 + iVar1) = *(uint32_t *)(iVar1 + 0x105a19d8/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x20 + iVar1) = *(uint32_t *)(iVar1 + 0x105a19e0/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x28 + iVar1) = *(uint32_t *)(iVar1 + 0x105a19e8/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x30 + iVar1) = *(uint32_t *)(iVar1 + 0x105a19f0/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x38 + iVar1) = *(uint32_t *)(iVar1 + 0x105a19f8/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x40 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a00/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x48 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a08/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x50 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a10/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x58 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a18/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x60 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a20/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x68 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a28/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x70 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a30/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x78 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a38/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x80 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a40/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x88 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a48/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x90 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a50/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0x98 + iVar1) = *(uint32_t *)(iVar1 + 0x105a19f8/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0xa0 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a58/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0xa8 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a20/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0xb0 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a30/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0xb8 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a60/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0xc0 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a68/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0xc8 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a30/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
    iVar1 = 8;
    do {
      iVar2 = iVar1 + -4;
      *(uint32_t *)((int)&param_1->field_0xd0 + iVar1) = *(uint32_t *)(iVar1 + 0x105a1a70/*ROM*/);
      iVar1 = iVar2;
    } while (iVar2 != 0);
  }
  return (int)param_1;
}

/* @k10d cls_105a1a84_delete @ 0x1044779e
 * name: verified (structural evidence: stores vtable 0x105a1a84 to *this; heap_free(this) under (param_2 & 1))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a1a84 (vtable 0x105a1a84): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a1a84 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void cls_105a1a84_delete(cls_105a1a84 *param_1,uint param_2)

{
  if (param_1 != (cls_105a1a84 *)0x0) {
    param_1->field_0x4 = 0x105a1a84/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105a1b04/*ROM*/;
    free_heap_if_flagged_10447356((int)(&param_1->field_0x1b4),(uint)(2));
    free_heap_if_flagged_10447066((int)(&param_1->field_0x1a4),(uint)(2));
    free_heap_if_flagged_10446f50((int)(&param_1->field_0x194),(uint)(2));
    sd_csd_delete(&param_1->field_0x17d,(uint)(2));
    sd_scr_delete(&param_1->field_0x175, 2);
    sd_cid_delete(&param_1->field_0x165,(uint)(2));
    sd_ocr_delete(&param_1->field_0x161,2);
    sd_activity_led_driver_delete((SdActivityLedDriver *)(void *)((cls_105c2120 *)&param_1->field_0x124), 2);
    cls_105a1798_delete((cls_105a1798 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d copy_config_into_object @ 0x10447860
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies a fixed set of fields from a source struct into an object and allocates a
 *   0x200-byte buffer.
 * summary:
 *   Writes 12 scalar/word fields from param_2 into offsets 0xe4..0x118 of param_1, then
 *   calls heap_alloc_2(0x200) and stores the returned pointer at param_1+0xfc. Returns 1
 *   unconditionally. The specific meaning of the copied fields is not determinable from the
 *   pseudocode alone.
 * @end */

uint32_t copy_config_into_object(cls_105a1a84 *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  param_1->field_0x108 = param_2[4];
  param_1->field_0x10c = param_2[5];
  param_1->field_0x118 = param_2[7];
  *(uint32_t *)&param_1->field_0x114 = param_2[6];
  param_1->field_0xf0 = *(uint8_t *)((int)param_2 + 0xd);
  param_1->field_0xe4 = *param_2;
  param_1->field_0xe8 = param_2[1];
  param_1->field_0xf2 = *(uint16_t *)(param_2 + 2);
  param_1->field_0xf4 = *(uint16_t *)((int)param_2 + 10);
  param_1->field_0xf7 = *(uint8_t *)(param_2 + 3);
  param_1->field_0x110 = param_2[8];
  uVar1 = heap_alloc_2(0x200);
  param_1->field_0xfc = uVar1;
  return 1;
}

/* @k10d menu_screen_build @ 0x104478de
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed sd_card_init_entry)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes the SD/MMC card subsystem if not already built, invoking virtual setup
 *   hooks and the card init worker.
 * summary:
 *   Checks the initialization flag at offset 0xdd. If uninitialized, it calls virtual slots
 *   5 and 6 on the object, executes screen_submod_reset and menu_build_prestep, and then
 *   calls sd_card_init_worker. If the worker returns 0 and the status flag at 0x120 is 0,
 *   it sets 0x120 to 0xffffffff to indicate a failure or specific state.
 * @end */

void menu_screen_build(cls_105a1a84 *param_1)

{
  int iVar1;
  
  param_1->field_0x120 = 0;
  if (param_1->field_0xdd == '\0') {
    (((vtbl_entry*)(param_1->field_0x4))[5].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj,0);
    (((vtbl_entry*)(param_1->field_0x4))[5].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x4))[5].adj,1);
    sdhc_reset_card_state(param_1);
    sdhc_host_hw_init(param_1);
    iVar1 = sd_card_init_worker(param_1);
  }
  else {
    iVar1 = 1;
  }
  if ((iVar1 == 0) && (param_1->field_0x120 == 0)) {
    param_1->field_0x120 = 0xffffffff;
  }
  return;
}

/* @k10d call_helper_with_offset_0xfc @ 0x1044795a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads the integer at offset 0xfc of the object and passes it to a single helper
 *   function.
 * summary:
 *   This is virtual slot 4 of cls_105a1a84. It dereferences the pointer at param_1 + 0xfc
 *   and passes that value as the sole argument to heap_free_2. No other operations or side
 *   effects are visible in the pseudocode.
 * @end */

void call_helper_with_offset_0xfc(cls_105a1a84 *param_1)

{
  heap_free_2((cls_105c0074 *)(param_1->field_0xfc));
  return;
}

/* @k10d sdhc_interrupt_handler @ 0x1044796c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sdhc_interrupt_handler(cls_105a1a84 *param_1)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar1 = sdhc_read_int_status((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110));
  uVar2 = sdhc_read_err_int_status((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110));
  if ((uVar1 & 0x80) != 0) {
    param_1->field_0xdc = 1;
    param_1->field_0xdd = 0;
  }
  sdhc_ack_int_status((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110),uVar1);
  sdhc_ack_err_int_status((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110),uVar2);
  return 0;
}

/* @k10d set_timer_value_by_flag @ 0x104479cc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Selects a timer value (0xf or 200) based on param_2 and applies it to an object field.
 * summary:
 *   The function branches on param_2. If zero, it calls clear_flag_with_notify on the
 *   object at offset 0x108 and sets a local variable to 0xf. Otherwise, it calls
 *   set_flag_with_notify on the same object and sets the local variable to 200. Finally, it
 *   calls write_buffer_via_virtual_io with the original object and the selected value. The
 *   specific subsystem is not identifiable from the provided callees.
 * @end */

void set_timer_value_by_flag(cls_105a1a84 *param_1,int param_2)

{
  int iVar1;
  
  if (param_2 == 0) {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x108));
    iVar1 = 0xf;
  }
  else {
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)((char*)(param_1) ->field_0x108));
    iVar1 = 200;
  }
  sdhc_delay_ms(param_1,iVar1);
  return;
}

/* @k10d menu_screen_activate @ 0x104479fc
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed sdhc_write_block_range)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Writes a range of blocks to the SD card via SDHCI, handling single-block and multi-
 *   block cases.
 * summary:
 *   Checks if the requested block range fits within the card capacity (offset +0x14). If
 *   the card is not ready (offset +0xdd is 0), sets status +0x120 to 6. Otherwise,
 *   configures the SDHCI block size to 512 bytes (0x200) and dispatches to a single-block
 *   write (dispatch_mode_based_on_flag), a full-card write (dispatch_two_phase_write), or a
 *   multi-block write (dispatch_mode_state_update_104494dc) based on the block count and
 *   position. Sets status +0x120 to 1 on success.
 * @end */

int menu_screen_activate(cls_105a1a84 *param_1,int param_2,int param_3,uint param_4)

{
  int iVar1;
  
  iVar1 = 0;
  if ((uint)(param_2 + param_3) <= (uint)param_1->field_0x14) {
    if (param_1->field_0xdd == '\0') {
      param_1->field_0x120 = 6;
    }
    else {
      param_1->field_0x120 = 0;
      sdhc_set_sd_clock(param_1,1);
      sdhc_ack_err_int_status((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110),0x1ff);
      sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110),0x200);
      if (param_3 == 1) {
        iVar1 = dispatch_mode_based_on_flag(param_1,param_2,param_4);
      }
      else if ((int)param_1->field_0x14 == param_2 + param_3) {
        iVar1 = dispatch_two_phase_write((void *)(uint32_t)param_1,(uint32_t)param_2,(uint32_t)param_3,(uint32_t)param_4);
      }
      else {
        iVar1 = dispatch_mode_state_update_104494dc(param_1,param_2,param_3,param_4);
      }
      sdhc_set_sd_clock(param_1,0);
      if (iVar1 == 0) {
        param_1->field_0x120 = 1;
      }
    }
  }
  return iVar1;
}

/* @k10d sdhc_transfer_blocks @ 0x10447ac4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a single or multi-block SDHC transfer after validating bounds and setting the
 *   block size.
 * summary:
 *   Checks if the requested range (param_2 + param_3) fits within the object's capacity at
 *   offset 0x14. If the device is active (offset 0xdd non-zero), it sets a state flag,
 *   calls set_flag_and_notify_object, configures the SDHC block size to 0x200 (512 bytes)
 *   via sdhc_set_block_size, and dispatches to select_and_call_based_on_param3 for single-
 *   block or dispatch_state_transition_10448ddc for multi-block transfers. It updates the
 *   state at offset 0x120 based on the result.
 * @end */

int sdhc_transfer_blocks(cls_105a1a84 *param_1,int param_2,uint param_3,uint param_4)

{
  int iVar1;
  
  iVar1 = 0;
  if (param_2 + param_3 <= (uint)param_1->field_0x14) {
    if (param_1->field_0xdd == '\0') {
      param_1->field_0x120 = 6;
    }
    else {
      param_1->field_0x120 = 0;
      sdhc_set_sd_clock(param_1,1);
      sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110),0x200);
      if (param_3 == 1) {
        iVar1 = select_and_call_based_on_param3((int)param_1,param_2,param_4);
      }
      else {
        iVar1 = dispatch_state_transition_10448ddc(param_1,param_2,param_3,param_4);
      }
      sdhc_set_sd_clock(param_1,0);
      if (iVar1 == 0) {
        param_1->field_0x120 = 2;
      }
    }
  }
  return iVar1;
}

/* @k10d return_1_stub_10447b5c @ 0x10447b5c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after sdhc_transfer_blocks 0x10447ac4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_1_stub_10447b5c(void)

{
  return 1;
}

/* @k10d layout_wait_ready @ 0x10447b60
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed wait_for_pointer_flag_then_ack)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Busy-waits until layout_ready_chk returns true for the object at offset 0x110, then
 *   calls layout_ready_chk2 on it.
 * summary:
 *   Reads a pointer from param_1+0x110 and polls layout_ready_chk on that pointer in a
 *   tight loop until it returns non-zero. Once the condition is met, it invokes
 *   layout_ready_chk2 on the same pointer. The specific meaning of the flag and the ack
 *   action is unknown because the callees are unnamed.
 * @end */

void layout_wait_ready(cls_105a1a84 *param_1)

{
  bool bVar1;
  
  bVar1 = sdhc_is_card_state_stable((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110));
  while (!bVar1) {
    bVar1 = sdhc_is_card_state_stable((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110));
  }
  sdhc_is_card_inserted((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110));
  return;
}

/* @k10d wait_for_flag_then_acknowledge @ 0x10447b9e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls a boolean flag via a helper until true, then calls a second helper on the same
 *   object pointer.
 * summary:
 *   Reads a pointer from offset 0x110 of param_1 and repeatedly calls layout_ready_chk on
 *   it until it returns true. Once the condition is met, it calls
 *   check_bit_19_of_nested_ptr on the same pointer. The specific subsystem is unknown
 *   because the callees are unnamed, but the pattern is a wait-for-condition followed by an
 *   action/acknowledge step.
 * @end */

void wait_for_flag_then_acknowledge(cls_105a1a84 *param_1)

{
  bool bVar1;
  
  bVar1 = sdhc_is_card_state_stable((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110));
  while (!bVar1) {
    bVar1 = sdhc_is_card_state_stable((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110));
  }
  sdhc_is_write_protected((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110));
  return;
}

/* @k10d toggle_control_flag_and_notify @ 0x10447bdc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets or clears bits 6-7 of a 16-bit control word at offset 0x100 and calls a handler
 *   with the updated value.
 * summary:
 *   The function branches on param_2. If zero, it clears bits 6 and 7 (mask 0xff3f) of the
 *   ushort at param_1+0x100, then calls clear_flag_in_struct_field with the pointer at
 *   param_1+0x110 and the inverted lower 9 bits. If non-zero, it sets bits 6 and 7 (OR
 *   0xc0) and calls set_flag_in_nested_struct with the pointer and the full updated ushort.
 *   The specific subsystem is not identifiable from the pseudocode alone.
 * @end */

void toggle_control_flag_and_notify(cls_105a1a84 *param_1,int param_2)

{
  ushort uVar1;
  
  if (param_2 == 0) {
    uVar1 = param_1->field_0x100 & 0xff3f;
    param_1->field_0x100 = uVar1;
    sdhc_disable_int_signal((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110),(uVar1 ^ 0xffff) & 0x1ff);
  }
  else {
    uVar1 = param_1->field_0x100 | 0xc0;
    param_1->field_0x100 = uVar1;
    sdhc_enable_int_signal((SdhcRegs *)(void *)(uintptr_t)((char*)(param_1) ->field_0x110),uVar1);
  }
  return;
}

/* @k10d FUN_10447c2e @ 0x10447c2e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 126_companion_spi_driver (address-natural: after toggle_control_flag_and_notify 0x10447bdc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_10447c2e(int param_1)

{
  return *(uint32_t *)(param_1 + 0x120);
}

/* @k10d return_0x200_stub_10447c36 @ 0x10447c36
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after toggle_control_flag_and_notify 0x10447bdc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x200_stub_10447c36(void)

{
  return 0x200;
}

/* @k10d return_0x8000_stub_10447c3c @ 0x10447c3c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after return_0x200_stub_10447c36 0x10447c36)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t return_0x8000_stub_10447c3c(void)

{
  return 0x8000;
}

/* @k10d call_seven_object_methods @ 0x10447c42
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a direct function and six indirect function pointers on a sub-object at offset
 *   0x165.
 * summary:
 *   The function takes a base pointer, adds 0x165 to it, and passes this derived pointer to
 *   a sequence of seven calls. The first call is to read_first_byte_1044ba24, followed by
 *   five indirect calls through function pointers located at 0x1044ba28, 0x1044ba2c,
 *   0x1044ba30, 0x1044ba36, and then two more direct calls to
 *   compute_value_from_high_nibble and get_low_three_bits. This pattern resembles a
 *   constructor or initialization routine that sets up or activates a specific component
 *   within a larger structure.
 * @end */

void call_seven_object_methods(uint8_t *param_1)

{
  uint8_t *puVar1;
  
  puVar1 = param_1 + 0x165;
  sd_cid_get_mid(puVar1);
  sd_cid_get_oid_ptr((int)(puVar1));
  sd_cid_get_pnm_ptr((int)(puVar1));
  sd_cid_get_prv((int)(puVar1));
  sd_cid_get_psn_ptr((int)(puVar1));
  sd_cid_get_mfg_year((int)puVar1);
  sd_cid_get_mfg_month((int)puVar1);
  return;
}

/* @k10d sdhc_command_transfer_sequence @ 0x10447c98
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Executes a multi-step SDHCI command and data transfer sequence with error handling.
 * summary:
 *   The function wraps a complex SD card operation, starting with a state change via
 *   set_flag_and_notify_object. It performs a series of checks and calls to lower-level
 *   SDHCI functions (build_two_string_concat_buffer, check_mode_condition,
 *   sdhc_send_command_check_status, sdhc_init_card, sdhc_send_cmd_0xd1a) to manage the
 *   transfer. It specifically checks for SDHCI error interrupts using
 *   sdhc_error_interrupt_pending and calls rearui_draw_active_screen to handle errors or
 *   reset state if the transfer fails or an error is pending. The function returns 1 on
 *   success and 0 on failure.
 * @end */

int sdhc_command_transfer_sequence(void *param_1,int param_2,uint8_t *param_3,uint8_t *param_4)

{
  int iVar1;
  uint32_t uVar2;
  bool bVar3;
  int iVar4;
  
  sdhc_set_sd_clock(param_1,1);
  iVar4 = 0;
  if ((param_3 != (uint8_t *)0x0) &&
     (iVar1 = FUN_1044c03a((uint32_t *)((int)param_1 + 0x15c)), iVar1 == 0)) {
    FUN_1044bf2a((uint8_t *)(param_3));
  }
  iVar1 = FUN_1044bfc8((int *)((int)param_1 + 0x15c), (uint32_t)(param_2));
  if ((iVar1 != 0) && (param_3 != (uint8_t *)0x0)) {
    iVar1 = build_two_string_concat_buffer((uint8_t *)((int)param_1 + 0x138),param_2,param_3,param_4);
    if ((iVar1 != 0) && (iVar1 = sdhc_supports_cmd_class(param_1,param_2), iVar1 == 0)) {
      uVar2 = FUN_1044bfc2((int)((uint8_t *)((int)param_1 + 0x138)));
      iVar1 = sdhc_send_cmd16_set_blklen(param_1,uVar2);
      if ((iVar1 != 0) &&
         (((iVar1 = sdhc_init_card(param_1), iVar1 != 0 &&
           (iVar1 = sdhc_send_cmd13_send_status(param_1,*(uint16_t *)((int)param_1 + 0xe0)), iVar1 != 0)) &&
          ((*(uint *)((int)param_1 + 0x3c8) & 0x1000000) == 0)))) {
        FUN_1044c03e((uint32_t *)((int)param_1 + 0x15c), (int)(param_2));
        iVar1 = sdhc_send_cmd16_set_blklen(param_1,0x200);
        if (iVar1 != 0) {
          iVar4 = 1;
        }
      }
      if ((param_2 == 8) && (iVar4 == 1)) {
        iVar4 = sdhc_reread_csd_deselect_reselect(param_1);
      }
      bVar3 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if ((bVar3) || (iVar4 == 0)) {
        rearui_draw_active_screen(param_1);
        iVar4 = 0;
      }
    }
  }
  sdhc_set_sd_clock(param_1,0);
  return iVar4;
}

/* @k10d repeat_toggle_and_delay_199_times @ 0x10447db4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Loops 199 times, alternating two calls on an object at param_1+0x108 and inserting a
 *   1000-unit delay after each.
 * summary:
 *   Iterates 199 times. Each iteration calls clear_flag_with_notify and
 *   set_flag_with_notify on the pointer stored at offset 0x108 of param_1, and calls
 *   write_buffer_via_virtual_io(param_1,1000) after each of the four calls per iteration.
 *   The callees are unnamed, so the specific subsystem (e.g. SR/DR actuator toggling)
 *   cannot be confirmed from this code alone.
 * @end */

void repeat_toggle_and_delay_199_times(void *param_1)

{
  int iVar1;
  
  iVar1 = 199;
  do {
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x108)));
    sdhc_delay_ms(param_1,1000);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x108)));
    sdhc_delay_ms(param_1,1000);
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x108)));
    sdhc_delay_ms(param_1,1000);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x108)));
    sdhc_delay_ms(param_1,1000);
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x108)));
    sdhc_delay_ms(param_1,1000);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x108)));
    sdhc_delay_ms(param_1,1000);
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x108)));
    sdhc_delay_ms(param_1,1000);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x108)));
    sdhc_delay_ms(param_1,1000);
    gpio_pin_driver_clear_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x108)));
    sdhc_delay_ms(param_1,1000);
    gpio_pin_driver_set_data((GpioPinDriver *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x108)));
    sdhc_delay_ms(param_1,1000);
    iVar1 = iVar1 + -1;
  } while (-1 < iVar1);
  return;
}

/* @k10d sdhc_send_command_183a @ 0x1044834e
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends SD command 0x183a via sdhc_send_command and returns 1 on success with a clean
 *   status word.
 * summary:
 *   Calls sdhc_send_command with a fixed command code 0x183a, passing param_2 as the
 *   argument and a boolean derived from byte param_1+0x160 as the transfer-mode flag. It
 *   then checks the host status word at param_1+0x3c8 against mask 0xfdf90008; if the
 *   command succeeded and those status bits are clear, it returns 1, otherwise 0. The
 *   specific SD command 0x183a is not identified in the brief, so the higher-level camera
 *   role is not determinable.
 * @end */

uint32_t sdhc_send_command_183a(void *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_command(param_1,0x183a,param_2,(uint)(*(char *)((int)param_1 + 0x160) != '\0'));
  uVar2 = 0;
  if ((iVar1 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d sdhc_send_command_with_flag_10448392 @ 0x10448392
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Wraps sdhc_send_command with a specific command index and a conditional flag derived
 *   from host state.
 * summary:
 *   Selects a command index (0x26 or 0x22) based on param_3, stores it in a global if
 *   uninitialized, and calls sdhc_send_command with a fixed argument 0x193a. The final flag
 *   passed to sdhc_send_command is the OR of the stored index and a bit from the host
 *   structure at offset 0x160. Returns 1 if the command succeeded and a specific status
 *   mask at host+0x3c8 is clear.
 * @end */

uint32_t sdhc_send_command_with_flag_10448392(void *param_1,uint32_t param_2,int param_3)

{
  ushort uVar1;
  int iVar2;
  uint32_t uVar3;
  
  if (param_3 == 0) {
    uVar1 = 0x26;
  }
  else {
    uVar1 = 0x22;
  }
  if (iRam8002efe0 == 0) {
    iRam8002efe0 = 1;
    uRam8002efda = uVar1;
  }
  iVar2 = sdhc_send_command(param_1,0x193a,param_2,
                       (uint)(ushort)(uRam8002efda | *(char *)((int)param_1 + 0x160) != '\0'));
  uVar3 = 0;
  if ((iVar2 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) {
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d sdhc_init_card @ 0x10448406
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Configures the SDHCI host block size and issues initialization commands to prepare an
 *   SD card for data transfer.
 * summary:
 *   The function reads the block size from the host structure and applies it via
 *   sdhc_set_block_size. It then calls sdhc_virtual_write and sdhc_send_command with a
 *   specific command code (0x2a3a) to initialize the card. Finally, it calls
 *   wait_for_sdhc_data_ready, likely to perform further setup or verification, returning 1
 *   on success.
 * @end */

uint32_t sdhc_init_card(void *param_1)

{
  ushort uVar3;
  uint32_t uVar1;
  int iVar2;
  void *pvVar4;
  
  pvVar4 = *(void **)((int)param_1 + 0x110);
  uVar3 = FUN_1044bfc2((int)param_1 + 0x138);
  sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)(pvVar4),uVar3);
  *(uint32_t *)((int)param_1 + 0x11c) = *(uint32_t *)((int)param_1 + 0x118);
  uVar1 = empty_stub_1044bfc0((uint32_t)((int)param_1 + 0x138));
  iVar2 = sdhc_virtual_write(param_1,uVar1,1);
  uVar1 = 0;
  if ((((iVar2 != 0) && (iVar2 = sdhc_send_command(param_1,0x2a3a,0,1), iVar2 != 0)) &&
      ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) &&
     (iVar2 = sdhc_wait_data_ready(param_1,*(int *)((int)param_1 + 0x104)), iVar2 != 0)) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d sdhc_send_cmd_258 @ 0x1044863e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends SD command 0x102 via sdhc_send_command and copies the latched response word to
 *   host offset 0x190.
 * summary:
 *   Calls sdhc_send_command(param_1, 0x102, param_2, 0). If the command fails (non-zero
 *   return), it reads the response word from host+0x3b4; on success it uses 0. It stores
 *   that value into host+0x190 (400) and returns whether the command failed. The specific
 *   SD command 0x102 is not identified in the brief, so the role is limited to issuing that
 *   command and capturing its response.
 * @end */

bool sdhc_send_cmd_258(void *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = sdhc_send_command(param_1,0x102,param_2,0);
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = *(uint32_t *)((int)param_1 + 0x3b4);
  }
  *(uint32_t *)((int)param_1 + 400) = uVar1;
  return iVar2 != 0;
}

/* @k10d sdhc_send_cmd_790 @ 0x1044866e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Wraps sdhc_send_command to issue SD command 0x31a with the argument shifted left by 16
 *   bits.
 * summary:
 *   Calls sdhc_send_command with a fixed command index 0x31a, an argument of param_2 <<
 *   0x10, and a zero transfer-mode/flags field. Returns the callee's status directly. No
 *   other side effects are visible in this function.
 * @end */

uint32_t sdhc_send_cmd_790(void *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = sdhc_send_command(param_1,0x31a,param_2 << 0x10,0);
  return uVar1;
}

/* @k10d sdhc_send_cmd_0x61b @ 0x10448680
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends SD command 0x61b via sdhc_send_command and conditionally calls
 *   poll_event_until_timeout on success.
 * summary:
 *   Invokes sdhc_send_command with command index 0x61b and argument param_2. If the command
 *   succeeds (return 0) and a specific bit pattern in the host state at offset 0x3c8 is
 *   clear, it calls poll_event_until_timeout with parameters 2 and 100. Returns 0 or the
 *   result of poll_event_until_timeout.
 * @end */

uint32_t sdhc_send_cmd_0x61b(void *param_1,uint32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_command(param_1,0x61b,param_2,0);
  uVar2 = 0;
  if ((iVar1 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) {
    uVar2 = poll_event_until_timeout(param_1,2,100);
  }
  return uVar2;
}

/* @k10d sdhc_read_512_byte_block @ 0x104486ba
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a single 512-byte block from an SD card via the SDHCI host controller.
 * summary:
 *   Configures the SDHCI block size to 0x200 (512 bytes) and issues command 0x83a (likely
 *   CMD17 Read Single Block) with a 16-bit response. It verifies no error interrupt is
 *   pending, reads 512 bytes from the data port into param_2, and calls
 *   wait_for_sdhc_data_ready (likely a timeout or completion check). Returns 1 on success,
 *   0 on failure.
 * @end */

uint32_t sdhc_read_512_byte_block(int param_1,uint32_t *param_2)

{
  int iVar1;
  bool bVar2;
  uint32_t uVar3;
  
  sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)(*(void **)(param_1 + 0x110)),0x200);
  iVar1 = sdhc_send_command((void *)param_1,0x83a,0,0x10);
  uVar3 = 0;
  if ((((iVar1 != 0) && ((*(uint *)(param_1 + 0x3c8) & 0xfdf90008) == 0)) &&
      (bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)(param_1 + 0x110))), !bVar2)) &&
     ((iVar1 = sdhc_read_buffer((void *)param_1,param_2,0x200), iVar1 != 0 &&
      (iVar1 = sdhc_wait_data_ready((void *)param_1,100), iVar1 != 0)))) {
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d sdhc_read_block_with_retry @ 0x10448732
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sdhc_read_block_with_retry(int param_1,uint32_t *param_2,uint param_3)

{
  int iVar1;
  bool bVar2;
  uint32_t uVar3;
  
  sdhc_disable_err_int_status((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x110))), (ushort)(0x20));
  sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)(*(void **)(param_1 + 0x110)),0x200);
  iVar1 = sdhc_send_command((void *)param_1,0xe3a,0,0x10);
  uVar3 = 0;
  if ((((iVar1 != 0) && ((*(uint *)(param_1 + 0x3c8) & 0xfdf90008) == 0)) &&
      (bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)(param_1 + 0x110))), !bVar2)) &&
     ((iVar1 = sdhc_read_buffer((void *)param_1,param_2,param_3), iVar1 != 0 &&
      (iVar1 = sdhc_wait_data_ready((void *)param_1,100), iVar1 != 0)))) {
    uVar3 = 1;
  }
  sdhc_enable_err_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)(param_1 + 0x110)),0x20);
  return uVar3;
}

/* @k10d sdhc_transfer_32_bytes @ 0x104487d0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a 32-byte SDHC data transfer after sending command 0x133a and configuring the
 *   block size.
 * summary:
 *   The function configures the SDHC host for a 32-byte transfer by calling an unknown
 *   setup routine and sdhc_set_block_size with 0x10. It then issues command 0x133a via
 *   sdhc_send_command and checks for errors. If the command succeeds and no error interrupt
 *   is pending, it calls sdhc_write_buffer_data to perform the actual data transfer and
 *   wait_for_sdhc_data_ready to wait or verify completion. Finally, it calls
 *   set_flag_bits_in_struct_1044b47e to clean up or reset the host state, returning 1 on
 *   success.
 * @end */

uint32_t sdhc_transfer_32_bytes(void *param_1,uint *param_2)

{
  int iVar1;
  bool bVar2;
  uint32_t uVar3;
  
  sdhc_disable_err_int_status((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (ushort)(0x20));
  sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0x10);
  iVar1 = sdhc_send_command(param_1,0x133a,0,0);
  uVar3 = 0;
  if ((((iVar1 != 0) && ((*(uint *)((int)param_1 + 0x3c8) & 0xfdf90008) == 0)) &&
      (bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110))), !bVar2)) &&
     ((iVar1 = sdhc_write_buffer_data(param_1,param_2,0x20), iVar1 != 0 &&
      (iVar1 = sdhc_wait_data_ready(param_1,100), iVar1 != 0)))) {
    uVar3 = 1;
  }
  sdhc_enable_err_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0x20);
  return uVar3;
}

/* @k10d send_sdhc_command_170a @ 0x1044886a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t send_sdhc_command_170a(void *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = sdhc_send_command(param_1,0x170a,param_2,0);
  return uVar1;
}

/* @k10d poll_until_two_flags_set @ 0x10448880
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls two status checks on an object until both return true, with a retry limit.
 * summary:
 *   The function loops, calling check_bit1_of_nested_ptr and
 *   check_flag_bit_in_nested_struct on the object at offset 0x110. It exits successfully
 *   (return 1) when both checks return true. If either check fails, it calls layout_pump
 *   (likely a wait/yield) and increments a counter. If the counter exceeds 69999, it
 *   returns 0 indicating timeout. The specific subsystem is not identifiable from the
 *   pseudocode alone.
 * @end */

uint32_t poll_until_two_flags_set(void *param_1)

{
  bool bVar1;
  uint uVar2;
  
  uVar2 = 0;
  while ((bVar1 = sdhc_is_dat_ready((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110))), !bVar1 ||
         (bVar1 = sdhc_is_cmd_ready((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110))), !bVar1))) {
    sdhc_delay_10us(param_1);
    uVar2 = uVar2 + 1;
    if (69999 < uVar2) {
      return 0;
    }
  }
  return 1;
}

/* @k10d poll_event_until_timeout @ 0x10448ae8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls a status word in a loop, invoking a handler while a condition bit is set, until a
 *   timeout count or a flag change occurs.
 * summary:
 *   The function checks if a timeout value (param_3) is non-zero and a flag at offset 0xdc
 *   is clear. It repeatedly calls an unknown function at 0x1044ad6e to read a status word
 *   from offset 0x110. If the status word matches a mask (param_2), it calls layout_pump
 *   and increments a counter. The loop exits if the counter exceeds the timeout or if the
 *   flag at 0xdc becomes non-zero. It returns 1 if the loop completed without the flag
 *   changing, otherwise 0.
 * @end */

uint32_t poll_event_until_timeout(void *param_1,uint param_2,int param_3)

{
  uint uVar1;
  uint uVar2;
  uint32_t uStack_c;
  
  uStack_c = 0;
  uVar2 = 0;
  if ((param_3 * 0x46 != 0) && (*(char *)((int)param_1 + 0xdc) == '\0')) {
    while (uVar1 = sdhc_read_present_state((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110)))),
          (uVar1 & param_2) != 0) {
      sdhc_delay_10us(param_1);
      uVar2 = uVar2 + 1;
      if ((uint)(param_3 * 0x46) <= uVar2) {
        return 0;
      }
      if (*(char *)((int)param_1 + 0xdc) != '\0') {
        return 0;
      }
    }
    uStack_c = 1;
  }
  return uStack_c;
}

/* @k10d rearui_draw_active_screen @ 0x10448b44
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed draw_active_screen_frame)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Renders the active UI screen by dispatching to virtual draw methods and updating state
 *   flags.
 * summary:
 *   Reads a status word from a sub-object at offset 0x110. Based on bits 0-3 and 4-6, it
 *   calls helper functions wait_for_flag_clear and wait_for_flag_at_offset_0x110. It then
 *   performs a virtual call on an object at offset 0x11c (slot 9) and, if successful,
 *   another virtual call (slot 8). If a flag at offset 0xdc is set, it calls three
 *   cleanup/update functions and clears the flag. Finally, it calls
 *   process_object_state_transition_10448bfc and updates the status word in the sub-object.
 * @end */

uint32_t rearui_draw_active_screen(void *param_1)

{
  ushort uVar2;
  uint32_t uVar1;
  int iVar3;
  
  uVar2 = sdhc_read_err_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  if ((uVar2 & 0xf) != 0) {
    sdhc_reset_cmd_line(param_1);
  }
  if ((uVar2 & 0x70) != 0) {
    sdhc_reset_dat_line(param_1);
  }
  iVar3 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
  iVar3 = (((vtbl_entry*)(iVar3))[9].fn)
                    (*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar3))[9].adj);
  if (iVar3 != 0) {
    iVar3 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
    (((vtbl_entry*)(iVar3))[8].fn)(*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar3))[8].adj);
  }
  if (*(char *)((int)param_1 + 0xdc) != '\0') {
    sdhc_set_internal_clock(param_1,0);
    sdhc_set_bus_power_auto(param_1,0);
    sdhc_reset_all(param_1);
    *(uint8_t *)((int)param_1 + 0xdc) = 0;
  }
  uVar1 = process_object_state_transition_10448bfc(param_1);
  sdhc_ack_err_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),uVar2);
  return uVar1;
}

/* @k10d process_object_state_transition_10448bfc @ 0x10448bfc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t process_object_state_transition_10448bfc(void *param_1)

{
  int iVar1;
  ushort uVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  if ((*(char *)((int)param_1 + 0xde) != '\0') && (iVar1 = poll_until_two_flags_set(param_1), iVar1 != 0)) {
    uVar2 = sdhc_read_err_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    if ((uVar2 & 0x15) == 0) {
      iVar1 = sdhc_dat_lines_nonzero((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))));
      if (iVar1 == 0) {
        uVar3 = 0;
        *(uint8_t *)((int)param_1 + 0xdd) = 0;
      }
      else {
        uVar3 = 1;
        if ((uVar2 & 0x2a) == 0) {
          *(uint8_t *)((int)param_1 + 0xdd) = 0;
        }
        else {
          *(uint8_t *)((int)param_1 + 0xdd) = 0;
          sdhc_set_sd_clock(param_1,0);
          if (*(char *)((int)param_1 + 0xf8) != '\0') {
            if (*(int *)((int)param_1 + 0x3c4) == 0) {
              *(uint8_t *)((int)param_1 + 0xf8) = 0;
              sdhc_set_high_speed((SdhcRegs *)(void *)(uintptr_t)((uint32_t *)(*(uint32_t *)((int)param_1 + 0x110))),(int)(0));
              sdhc_set_bus_clock_khz(param_1,*(uint *)((int)param_1 + 0xec) >> 1);
            }
            else if (*(int *)((int)param_1 + 0x3c4) == 1) {
              sdhc_set_bus_clock_khz(param_1,26000);
            }
          }
        }
      }
    }
    else {
      uVar3 = 0;
      *(uint8_t *)((int)param_1 + 0xdd) = 0;
    }
    sdhc_ack_err_int_status((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),uVar2);
  }
  return uVar3;
}

/* @k10d select_and_call_based_on_param3 @ 0x10448cd4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Stores a boolean derived from param_3 into the object, copies one of two fields, and
 *   calls one of two helpers.
 * summary:
 *   The function checks if the lower two bits of param_3 are zero. It stores this result at
 *   offset 0x160 of the object pointed to by param_1. If true, it copies the value at
 *   offset 0x118 to offset 0x11c and calls sdhc_command_transfer. If false, it copies the
 *   value at offset 0x114 to offset 0x11c and calls sdhc_command_transfer_with_retry. The
 *   return value is passed through from the called helper.
 * @end */

uint32_t select_and_call_based_on_param3(int param_1,uint32_t param_2,uint param_3)

{
  uint32_t uVar1;
  bool bVar2;
  
  bVar2 = (param_3 & 3) == 0;
  *(bool *)(param_1 + 0x160) = bVar2;
  if (bVar2) {
    *(uint32_t *)(param_1 + 0x11c) = *(uint32_t *)(param_1 + 0x118);
    uVar1 = sdhc_command_transfer((void *)(uint32_t)param_1,(uint32_t)param_2,(uint32_t)param_3);
  }
  else {
    *(uint32_t *)(param_1 + 0x11c) = *(uint32_t *)(param_1 + 0x114);
    uVar1 = sdhc_command_transfer_with_retry((void *)(uint32_t)param_1,(uint32_t)param_2,(uint32_t)param_3);
  }
  return uVar1;
}

/* @k10d sdhc_command_transfer_with_retry @ 0x10448d0a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Executes an SDHC command sequence, checks for error interrupts, and returns success or
 *   failure.
 * summary:
 *   The function orchestrates an SD card operation by calling a sequence of helpers
 *   (shift_value_if_flag_clear, sdhc_send_command_183a, widget_frame_pump,
 *   wait_for_sdhc_data_ready) likely representing command preparation, transmission, and
 *   waiting. It explicitly checks `sdhc_error_interrupt_pending` to detect hardware errors.
 *   If an error is detected or the operation fails, it calls rearui_draw_active_screen
 *   (likely cleanup/reset) and returns 0; otherwise, it returns 1.
 * @end */

int sdhc_command_transfer_with_retry(void *param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = sdhc_block_to_card_addr(param_1,param_2);
  iVar1 = sdhc_send_command_183a(param_1,iVar1);
  if ((((iVar1 != 0) && (bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110))), !bVar2)) &&
      (iVar1 = widget_frame_pump(param_1,param_3), iVar1 != 0)) &&
     (iVar1 = sdhc_wait_data_ready(param_1,1000), iVar1 != 0)) {
    iVar3 = 1;
  }
  bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  if ((bVar2) || (iVar3 == 0)) {
    rearui_draw_active_screen(param_1);
    iVar3 = 0;
  }
  return iVar3;
}

/* @k10d sdhc_command_transfer @ 0x10448d7a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Executes an SDHC command sequence and returns success if no error interrupt is pending.
 * summary:
 *   Calls a chain of SDHC helper functions (sdhc_virtual_write, shift_value_if_flag_clear,
 *   sdhc_send_command_183a, wait_for_sdhc_data_ready) to perform a transfer. It checks the
 *   SDHC error interrupt status via sdhc_error_interrupt_pending; if an error is pending or
 *   the transfer chain failed, it calls rearui_draw_active_screen (likely cleanup/reset)
 *   and returns 0. Returns 1 on success.
 * @end */

int sdhc_command_transfer(void *param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  iVar1 = sdhc_virtual_write(param_1,param_3,1);
  iVar3 = 0;
  if (iVar1 != 0) {
    iVar1 = sdhc_block_to_card_addr(param_1,param_2);
    iVar1 = sdhc_send_command_183a(param_1,iVar1);
    if ((iVar1 != 0) && (iVar1 = sdhc_wait_data_ready(param_1,1000), iVar1 != 0)) {
      iVar3 = 1;
    }
  }
  bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  if ((bVar2) || (iVar3 == 0)) {
    rearui_draw_active_screen(param_1);
    iVar3 = 0;
  }
  return iVar3;
}

/* @k10d dispatch_state_transition_10448ddc @ 0x10448ddc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of four state handlers based on a status field and a flag bit.
 * summary:
 *   The function first calls compute_and_store_timeout_value and sets a boolean flag at
 *   offset 0x160 based on the lower two bits of param_4. It then checks a status integer at
 *   offset 0x3c4 and the result of a call to 0x104470d8. Depending on whether this status
 *   is less than 3 and the value of the flag at 0x160, it copies a value from either offset
 *   0x114 or 0x118 to offset 0x11c and calls one of four distinct handler functions
 *   (sdhc_write_blocks_with_retry, process_sdhc_error_interrupt_10448f52,
 *   sdhc_transfer_blocks_with_retry_10449004, or process_sdhc_error_interrupt_104490c2).
 * @end */

int dispatch_state_transition_10448ddc(void *param_1,int param_2,uint param_3,uint param_4)

{
  int iVar1;
  int *piVar2;
  uint32_t auStack_18[1];
  
  piVar2 = (int *)auStack_18;
  compute_and_store_timeout_value(param_1,1,param_3);
  *(bool *)((int)param_1 + 0x160) = (param_4 & 3) == 0;
  if ((*(int *)((int)param_1 + 0x3c4) == 0) ||
     (iVar1 = FUN_104470d8((byte *)((int)param_1 + 0x1a4)), iVar1 < 3)) {
    if (*(char *)((int)param_1 + 0x160) == '\0') {
      *(uint32_t *)((int)param_1 + 0x11c) = *(uint32_t *)((int)param_1 + 0x114);
      *piVar2 = 0;
      iVar1 = sdhc_write_blocks_with_retry(param_1,param_2,param_3,param_4,*piVar2);
    }
    else {
      *(uint32_t *)((int)param_1 + 0x11c) = *(uint32_t *)((int)param_1 + 0x118);
      *piVar2 = 0;
      iVar1 = process_sdhc_error_interrupt_10448f52(param_1,param_2,param_3,param_4,*piVar2);
    }
  }
  else if (*(char *)((int)param_1 + 0x160) == '\0') {
    *(uint32_t *)((int)param_1 + 0x11c) = *(uint32_t *)((int)param_1 + 0x114);
    iVar1 = sdhc_transfer_blocks_with_retry_10449004(param_1,param_2,param_3,param_4);
  }
  else {
    *(uint32_t *)((int)param_1 + 0x11c) = *(uint32_t *)((int)param_1 + 0x118);
    iVar1 = process_sdhc_error_interrupt_104490c2((void *)(uint32_t)param_1,(uint32_t)param_2,(uint32_t)param_3,(uint32_t)param_4);
  }
  return iVar1;
}

/* @k10d sdhc_write_blocks_with_retry @ 0x10448e8a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

int sdhc_write_blocks_with_retry(void *param_1,int param_2,uint param_3,int param_4,int param_5)

{
  int iVar1;
  bool bVar3;
  int iVar2;
  
  sdhc_set_block_count((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (uint16_t)(param_3 & 0xffff));
  iVar1 = sdhc_block_to_card_addr(param_1,param_2);
  iVar1 = sdhc_send_command_with_flag_10448392(param_1,iVar1,param_5);
  if (iVar1 == 0) {
LAB_10448ef8:
    iVar1 = 0;
    if (param_3 != 0) {
      sdhc_send_cmd12_stop_tx(param_1);
      bVar3 = true;
      goto LAB_10448f42;
    }
  }
  else {
    do {
      bVar3 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if ((bVar3) || (iVar1 = widget_frame_pump(param_1,param_4), iVar1 == 0)) goto LAB_10448ef8;
      param_4 = param_4 + 0x200;
      param_3 = param_3 - 1;
    } while (param_3 != 0);
  }
  iVar1 = 0;
  iVar2 = sdhc_wait_data_ready(param_1,*(int *)((int)param_1 + 0x104));
  if (iVar2 == 0) {
    sdhc_send_cmd12_stop_tx(param_1);
  }
  else {
    if (param_5 == 1) {
      sdhc_send_cmd12_stop_tx(param_1);
    }
    iVar1 = poll_object_until_flag_set(param_1);
  }
  bVar3 = iVar1 == 0;
LAB_10448f42:
  if (bVar3) {
    rearui_draw_active_screen(param_1);
  }
  return iVar1;
}

/* @k10d process_sdhc_error_interrupt_10448f52 @ 0x10448f52
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Handles an SDHCI error interrupt by checking status, clearing the interrupt, and
 *   updating the controller state.
 * summary:
 *   The function first writes a value to an offset in the SDHCI controller structure
 *   (param_1 + 0x110). It then calls a sequence of helper functions (sdhc_virtual_write,
 *   shift_value_if_flag_clear, sdhc_send_command_with_flag_10448392) to process the error
 *   context. If an error interrupt is still pending (checked via
 *   sdhc_error_interrupt_pending), it calls check_sdhc_command_success to clear it.
 *   Otherwise, it attempts to recover or update state via wait_for_sdhc_data_ready and
 *   poll_object_until_flag_set. Finally, if the operation failed or an error was cleared,
 *   it calls rearui_draw_active_screen to finalize the state.
 * @end */

int process_sdhc_error_interrupt_10448f52(void *param_1,int param_2,uint param_3,uint32_t param_4,int param_5)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  sdhc_set_block_count((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (uint16_t)(param_3 & 0xffff));
  iVar1 = sdhc_virtual_write(param_1,param_4,param_3);
  iVar3 = 0;
  if (iVar1 != 0) {
    iVar1 = sdhc_block_to_card_addr(param_1,param_2);
    iVar1 = sdhc_send_command_with_flag_10448392(param_1,iVar1,param_5);
    if (iVar1 != 0) {
      bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if (bVar2) {
        sdhc_send_cmd12_stop_tx((void *)(uint32_t)param_1);
        bVar2 = true;
        goto LAB_10448ff4;
      }
      iVar1 = sdhc_wait_data_ready(param_1,*(int *)((int)param_1 + 0x104));
      if (iVar1 == 0) {
        sdhc_send_cmd12_stop_tx(param_1);
      }
      else {
        if (param_5 == 1) {
          sdhc_send_cmd12_stop_tx(param_1);
        }
        iVar3 = poll_object_until_flag_set(param_1);
      }
    }
  }
  bVar2 = iVar3 == 0;
LAB_10448ff4:
  if (bVar2) {
    rearui_draw_active_screen(param_1);
  }
  return iVar3;
}

/* @k10d sdhc_transfer_blocks_with_retry_10449004 @ 0x10449004
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

int sdhc_transfer_blocks_with_retry_10449004(void *param_1,int param_2,uint param_3,int param_4)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  sdhc_set_block_count((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (uint16_t)(param_3 & 0xffff));
  iVar1 = send_sdhc_command_170a(param_1,param_3);
  iVar3 = 0;
  if (iVar1 == 0) {
LAB_1044907a:
    if (param_3 != 0) {
      sdhc_send_cmd12_stop_tx(param_1);
      bVar2 = true;
      goto LAB_104490b2;
    }
  }
  else {
    iVar1 = sdhc_block_to_card_addr(param_1,param_2);
    iVar1 = sdhc_send_command_with_flag_10448392(param_1,iVar1,2);
    if (iVar1 == 0) goto LAB_1044907a;
    do {
      bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if ((bVar2) || (iVar1 = widget_frame_pump(param_1,param_4), iVar1 == 0)) goto LAB_1044907a;
      param_4 = param_4 + 0x200;
      param_3 = param_3 - 1;
    } while (param_3 != 0);
  }
  iVar1 = sdhc_wait_data_ready(param_1,*(int *)((int)param_1 + 0x104));
  if (iVar1 == 0) {
    sdhc_send_cmd12_stop_tx(param_1);
  }
  else {
    iVar3 = poll_object_until_flag_set(param_1);
  }
  bVar2 = iVar3 == 0;
LAB_104490b2:
  if (bVar2) {
    rearui_draw_active_screen(param_1);
  }
  return iVar3;
}

/* @k10d process_sdhc_error_interrupt_104490c2 @ 0x104490c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Handles an SDHCI error interrupt by checking status, clearing the interrupt, and
 *   recovering or reporting the error.
 * summary:
 *   The function first updates a field at offset 0x110 in the object and calls
 *   send_sdhc_command_170a. It then checks a condition via sdhc_virtual_write. If active,
 *   it processes the error state using shift_value_if_flag_clear and
 *   sdhc_send_command_with_flag_10448392. It explicitly checks if an SDHCI error interrupt
 *   is pending using sdhc_error_interrupt_pending. If pending, it calls
 *   check_sdhc_command_success to likely clear the interrupt and sets a success flag.
 *   Otherwise, it attempts recovery via wait_for_sdhc_data_ready or
 *   poll_object_until_flag_set. Finally, it calls rearui_draw_active_screen if the
 *   operation was successful or the interrupt was handled.
 * @end */

int process_sdhc_error_interrupt_104490c2(void *param_1,int param_2,uint param_3,uint32_t param_4)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  sdhc_set_block_count((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (uint16_t)(param_3 & 0xffff));
  send_sdhc_command_170a(param_1,param_3);
  iVar1 = sdhc_virtual_write(param_1,param_4,param_3);
  iVar3 = 0;
  if (iVar1 != 0) {
    iVar1 = sdhc_block_to_card_addr(param_1,param_2);
    iVar1 = sdhc_send_command_with_flag_10448392(param_1,iVar1,2);
    if (iVar1 != 0) {
      bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if (bVar2) {
        sdhc_send_cmd12_stop_tx((void *)(uint32_t)param_1);
        bVar2 = true;
        goto LAB_1044915e;
      }
      iVar1 = sdhc_wait_data_ready(param_1,*(int *)((int)param_1 + 0x104));
      if (iVar1 == 0) {
        sdhc_send_cmd12_stop_tx(param_1);
      }
      else {
        iVar3 = poll_object_until_flag_set(param_1);
      }
    }
  }
  bVar2 = iVar3 == 0;
LAB_1044915e:
  if (bVar2) {
    rearui_draw_active_screen(param_1);
  }
  return iVar3;
}

/* @k10d widget_frame_pump @ 0x1044916e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed sdhc_read_block_data)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads a 512-byte block from SD card via DMA and copies it to a user buffer if
 *   requested.
 * summary:
 *   Waits for the SDHCI data-end interrupt (bit 0x10) with a 500ms timeout. If param_2 is
 *   non-zero, it copies 512 bytes from the SDHCI buffer (at host+0xfc) to param_2. It then
 *   triggers a DMA transfer via a virtual call on the object at host+0x11c (slot 5) and
 *   polls the DMA status (slot 9) until completion or an error flag (host+0xdc) is set.
 *   Returns 0 on success or the DMA status/error code.
 * @end */

uint32_t widget_frame_pump(void *param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  bool bVar5;
  
  uVar3 = 0;
  iVar1 = sdhc_wait_int_status(param_1,0x10,500);
  iVar2 = 0;
  if (iVar1 != 0) {
    bVar5 = (param_2 & 3) != 0;
    if (bVar5) {
      iVar1 = *(int *)((int)param_1 + 0xfc);
      iVar4 = 0x200;
      do {
        iVar4 = iVar4 + -1;
        *(uint8_t *)(iVar4 + iVar1) = *(uint8_t *)(iVar4 + param_2);
      } while (iVar4 != 0);
    }
    if (bVar5) {
      param_2 = *(uint *)((int)param_1 + 0xfc);
    }
    iVar1 = sdhc_buffer_port_addr((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    iVar4 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
    (((vtbl_entry*)(iVar4))[5].fn)
              (*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar4))[5].adj,param_2,iVar1,1);
    iVar1 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
    for (iVar1 = (((vtbl_entry*)(iVar1))[9].fn)
                           (*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar1))[9].adj);
        iVar1 != 0;
        iVar1 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].fn)
                          (iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].adj)) {
      iVar1 = *(int *)((int)param_1 + 0x11c);
      if (*(char *)((int)param_1 + 0xdc) != '\0') {
        iVar2 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[8].fn)
                          (iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 4)))[8].adj);
        break;
      }
    }
    if (iVar2 == 0) {
      iVar1 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
      uVar3 = (((vtbl_entry*)(iVar1))[7].fn)
                        (*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar1))[7].adj);
    }
  }
  return uVar3;
}

/* @k10d sdhc_virtual_write @ 0x10449252
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an SDHCI object to perform a write operation if the device
 *   is active.
 * summary:
 *   Checks a flag at offset 0xf0 in the object structure. If set, it retrieves the buffer
 *   port address via sdhc_buffer_port_addr and calls virtual slot 5 (offset 0x2c) on the
 *   vtable found at offset 0x11c. The call passes the adjusted object pointer, param_2, the
 *   buffer address, and param_3. Returns the result of the virtual call or 0 if inactive.
 * @end */

uint32_t sdhc_virtual_write(void *param_1,uint32_t param_2,uint32_t param_3)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = 0;
  if (*(char *)((int)param_1 + 0xf0) != '\0') {
    iVar2 = sdhc_buffer_port_addr((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    iVar3 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
    uVar1 = (((vtbl_entry*)(iVar3))[5].fn)
                      (*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar3))[5].adj,param_2,iVar2,
                       param_3);
  }
  return uVar1;
}

/* @k10d sdhc_write_buffer_data @ 0x10449298
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sdhc_write_buffer_data(void *param_1,uint *param_2,uint param_3)

{
  uint *puVar1;
  int iVar2;
  bool bVar3;
  
  puVar1 = (uint *)sdhc_buffer_port_addr((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  param_3 = param_3 >> 2;
  iVar2 = sdhc_wait_int_status(param_1,0x10,500);
  if (iVar2 != 0) {
    if (((uint)param_2 & 3) == 0) {
      for (; param_3 != 0; param_3 = param_3 - 1) {
        *puVar1 = *param_2;
        param_2 = param_2 + 1;
      }
    }
    else {
      bVar3 = param_3 != 0;
      if (((uint)param_2 & 1) == 0) {
        while (bVar3) {
          param_3 = param_3 - 1;
          bVar3 = param_3 != 0;
          *puVar1 = (uint)(ushort)*param_2;
          param_2 = param_2 + 1;
        }
      }
      else {
        while (bVar3) {
          param_3 = param_3 - 1;
          bVar3 = param_3 != 0;
          *puVar1 = (uint)(byte)*param_2;
          param_2 = param_2 + 1;
        }
      }
    }
  }
  return 1;
}

/* @k10d dispatch_two_phase_write @ 0x10449340
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a two-step write operation by calling a helper for the first part and a second
 *   helper for the remainder if the first succeeds.
 * summary:
 *   The function takes a base pointer and three integer parameters. It calculates an offset
 *   (param_2 + param_3 - 1) and a scaled value ((param_3 - 1) * 0x200 + param_4). If
 *   param_3 is 2, it calls dispatch_mode_based_on_flag with the original parameters;
 *   otherwise, it calls dispatch_mode_state_update_104494dc with param_3 decremented. In
 *   both cases, if the first call returns non-zero, it calls dispatch_mode_based_on_flag
 *   again with the calculated offset and scaled value. The return value is the result of
 *   the second call (or 0 if not reached).
 * @end */

uint32_t dispatch_two_phase_write(void *param_1,int param_2,int param_3,uint param_4)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  
  uVar2 = 0;
  iVar4 = param_2 + -1 + param_3;
  uVar3 = (param_3 - 1U) * 0x200 + param_4;
  if (param_3 == 2) {
    iVar1 = dispatch_mode_based_on_flag(param_1,param_2,param_4);
    if (iVar1 != 0) {
      uVar2 = dispatch_mode_based_on_flag(param_1,iVar4,uVar3);
    }
  }
  else {
    iVar1 = dispatch_mode_state_update_104494dc(param_1,param_2,param_3 - 1U,param_4);
    if (iVar1 != 0) {
      uVar2 = dispatch_mode_based_on_flag(param_1,iVar4,uVar3);
    }
  }
  return uVar2;
}

/* @k10d dispatch_mode_based_on_flag @ 0x1044938a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets a boolean flag at offset 0x160 based on param_3, then branches to one of two
 *   handlers based on that flag.
 * summary:
 *   The function writes a boolean to param_1+0x160 derived from the lower two bits of
 *   param_3. If param_1+0x3c4 is 1, it calls sdhc_send_cmd_0xd1a. It then checks the flag
 *   at 0x160: if false, it copies a value from 0x114 to 0x11c and calls
 *   sdhc_command_transfer_with_timeout; if true, it copies from 0x118 to 0x11c and calls
 *   sdhc_wait_error_interrupt. The return value comes from the final callee.
 * @end */

int dispatch_mode_based_on_flag(void *param_1,uint32_t param_2,uint param_3)

{
  int iVar1;
  
  *(bool *)((int)param_1 + 0x160) = (param_3 & 3) == 0;
  if (*(int *)((int)param_1 + 0x3c4) == 1) {
    sdhc_send_cmd13_send_status(param_1,*(uint16_t *)((int)param_1 + 0xe0));
  }
  if (*(char *)((int)param_1 + 0x160) == '\0') {
    *(uint32_t *)((int)param_1 + 0x11c) = *(uint32_t *)((int)param_1 + 0x114);
    iVar1 = sdhc_command_transfer_with_timeout((void *)(uint32_t)param_1,(uint32_t)param_2,(uint32_t)param_3);
  }
  else {
    *(uint32_t *)((int)param_1 + 0x11c) = *(uint32_t *)((int)param_1 + 0x118);
    iVar1 = sdhc_wait_error_interrupt(param_1,param_2,param_3);
  }
  return iVar1;
}

/* @k10d sdhc_command_transfer_with_timeout @ 0x104493ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Executes an SDHC command sequence with a timeout and error check, returning success
 *   status.
 * summary:
 *   The function initiates an SDHC operation by calling shift_value_if_flag_clear and
 *   sdhc_send_command_with_flag_10448290. It checks for pending error interrupts via
 *   sdhc_error_interrupt_pending. If no error is pending, it proceeds with
 *   sdhc_transfer_block and a timeout wait (wait_for_sdhc_data_ready with 1000). On failure
 *   or error, it calls rearui_draw_active_screen for cleanup/reset. Returns 1 on success, 0
 *   on failure.
 * @end */

int sdhc_command_transfer_with_timeout(void *param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  iVar3 = 0;
  iVar1 = sdhc_block_to_card_addr(param_1,param_2);
  iVar1 = sdhc_send_cmd17_read_single(param_1,iVar1);
  if ((((iVar1 != 0) && (bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110))), !bVar2)) &&
      (iVar1 = sdhc_transfer_block(param_1,param_3), iVar1 != 0)) &&
     (iVar1 = sdhc_wait_data_ready(param_1,1000), iVar1 != 0)) {
    iVar3 = 1;
  }
  bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  if ((bVar2) || (iVar3 == 0)) {
    rearui_draw_active_screen(param_1);
    iVar3 = 0;
  }
  return iVar3;
}

/* @k10d sdhc_wait_error_interrupt @ 0x10449462
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls the SDHCI controller for an error interrupt after initiating a command sequence.
 * summary:
 *   The function initiates a sequence of SDHCI operations via invoke_sdhc_buffer_write,
 *   shift_value_if_flag_clear, and sdhc_send_command_with_flag_10448290. It then checks if
 *   an error interrupt is pending using sdhc_error_interrupt_pending. If no error is
 *   immediately present, it calls wait_for_sdhc_data_ready (likely a wait/delay function)
 *   and re-checks. If an error interrupt is detected or the wait fails, it calls
 *   rearui_draw_active_screen (likely cleanup/reset) and returns 0; otherwise, it returns
 *   1.
 * @end */

int sdhc_wait_error_interrupt(void *param_1,int param_2,uint32_t param_3)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  iVar1 = sdhc_dma_transfer_buffer(param_1,param_3,1);
  iVar3 = 0;
  if (iVar1 != 0) {
    iVar1 = sdhc_block_to_card_addr(param_1,param_2);
    iVar1 = sdhc_send_cmd17_read_single(param_1,iVar1);
    if (((iVar1 != 0) && (bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110))), !bVar2)) &&
       (iVar1 = sdhc_wait_data_ready(param_1,1000), iVar1 != 0)) {
      iVar3 = 1;
    }
  }
  bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  if ((bVar2) || (iVar3 == 0)) {
    rearui_draw_active_screen(param_1);
    iVar3 = 0;
  }
  return iVar3;
}

/* @k10d dispatch_mode_state_update_104494dc @ 0x104494dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dispatches to one of four helper functions based on object state flags and a counter
 *   value.
 * summary:
 *   The function first calls compute_and_store_timeout_value with the first argument and
 *   param_3. It sets a boolean flag at offset 0x160 based on the lower two bits of param_4.
 *   It then checks a counter at offset 0x3c4 and calls a function at 0x104470d8 to get a
 *   value. Depending on whether this value is less than 3 and the state of the flag at
 *   0x160, it copies a 4-byte value from either offset 0x114 or 0x118 to offset 0x11c and
 *   calls one of four different helper functions (sdhc_transfer_blocks_with_retry_1044958a,
 *   sdhc_transfer_with_error_recovery, sdhc_transfer_blocks_with_retry_10449710, or
 *   process_sdhc_transfer_request) with the original parameters. The return value is passed
 *   through from the called helper.
 * @end */

int dispatch_mode_state_update_104494dc(void *param_1,int param_2,uint param_3,uint param_4)

{
  int iVar1;
  int *piVar2;
  uint32_t auStack_18[1];
  
  piVar2 = (int *)auStack_18;
  compute_and_store_timeout_value(param_1,0,param_3);
  *(bool *)((int)param_1 + 0x160) = (param_4 & 3) == 0;
  if ((*(int *)((int)param_1 + 0x3c4) == 0) ||
     (iVar1 = FUN_104470d8((byte *)((int)param_1 + 0x1a4)), iVar1 < 3)) {
    if (*(char *)((int)param_1 + 0x160) == '\0') {
      *(uint32_t *)((int)param_1 + 0x11c) = *(uint32_t *)((int)param_1 + 0x114);
      *piVar2 = 0;
      iVar1 = sdhc_transfer_blocks_with_retry_1044958a(param_1,param_2,param_3,param_4,*piVar2);
    }
    else {
      *(uint32_t *)((int)param_1 + 0x11c) = *(uint32_t *)((int)param_1 + 0x118);
      *piVar2 = 0;
      iVar1 = sdhc_transfer_with_error_recovery(param_1,param_2,param_3,param_4,*piVar2);
    }
  }
  else if (*(char *)((int)param_1 + 0x160) == '\0') {
    *(uint32_t *)((int)param_1 + 0x11c) = *(uint32_t *)((int)param_1 + 0x114);
    iVar1 = sdhc_transfer_blocks_with_retry_10449710(param_1,param_2,param_3,param_4);
  }
  else {
    *(uint32_t *)((int)param_1 + 0x11c) = *(uint32_t *)((int)param_1 + 0x118);
    iVar1 = process_sdhc_transfer_request((void *)(uint32_t)param_1,(uint32_t)param_2,(uint32_t)param_3,(uint32_t)param_4);
  }
  return iVar1;
}

/* @k10d sdhc_transfer_blocks_with_retry_1044958a @ 0x1044958a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

int sdhc_transfer_blocks_with_retry_1044958a(void *param_1,int param_2,uint param_3,int param_4,int param_5)

{
  int iVar1;
  bool bVar3;
  int iVar2;
  
  sdhc_set_block_count((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (uint16_t)(param_3 & 0xffff));
  iVar1 = sdhc_block_to_card_addr(param_1,param_2);
  iVar1 = sdhc_send_cmd18_read_multi(param_1,iVar1,param_5);
  if (iVar1 == 0) {
LAB_104495f2:
    iVar1 = 0;
    if (param_3 != 0) {
      sdhc_send_cmd12_stop_tx(param_1);
      bVar3 = true;
      goto LAB_10449642;
    }
  }
  else {
    do {
      bVar3 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if ((bVar3) || (iVar1 = sdhc_transfer_block(param_1,param_4), iVar1 == 0)) goto LAB_104495f2;
      param_4 = param_4 + 0x200;
      param_3 = param_3 - 1;
    } while (param_3 != 0);
  }
  iVar1 = 0;
  iVar2 = sdhc_wait_data_ready(param_1,*(int *)((int)param_1 + 0x104));
  if (iVar2 == 0) {
    sdhc_send_cmd12_stop_tx(param_1);
  }
  else {
    if (param_5 == 1) {
      sdhc_send_cmd12_stop_tx(param_1);
    }
    iVar1 = poll_object_until_flag_set(param_1);
  }
  bVar3 = iVar1 == 0;
LAB_10449642:
  if (bVar3) {
    rearui_draw_active_screen(param_1);
  }
  return iVar1;
}

/* @k10d sdhc_transfer_with_error_recovery @ 0x10449658
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Executes an SDHC data transfer sequence, handling error interrupts and cleanup on
 *   failure.
 * summary:
 *   The function initiates a transfer by writing a 16-bit value to an offset in the SDHC
 *   context (param_1+0x110). It then calls a sequence of helper functions
 *   (invoke_sdhc_buffer_write, shift_value_if_flag_clear, sdhc_send_cmd_123a) to process
 *   the transfer. If an error interrupt is pending (checked via
 *   sdhc_error_interrupt_pending), it triggers a cleanup routine
 *   (check_sdhc_command_success). On success or specific error conditions, it calls
 *   poll_object_until_flag_set and finally rearui_draw_active_screen for post-transfer
 *   cleanup. The return value indicates the status of the operation.
 * @end */

int sdhc_transfer_with_error_recovery(void *param_1,int param_2,uint param_3,uint32_t param_4,int param_5)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  sdhc_set_block_count((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (uint16_t)(param_3 & 0xffff));
  iVar1 = sdhc_dma_transfer_buffer(param_1,param_4,param_3);
  iVar3 = 0;
  if (iVar1 != 0) {
    iVar1 = sdhc_block_to_card_addr(param_1,param_2);
    iVar1 = sdhc_send_cmd18_read_multi(param_1,iVar1,param_5);
    if (iVar1 != 0) {
      bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if (bVar2) {
        sdhc_send_cmd12_stop_tx((void *)(uint32_t)param_1);
        bVar2 = true;
        goto LAB_104496fa;
      }
      iVar1 = sdhc_wait_data_ready(param_1,*(int *)((int)param_1 + 0x104));
      if (iVar1 == 0) {
        sdhc_send_cmd12_stop_tx(param_1);
      }
      else {
        if (param_5 == 1) {
          sdhc_send_cmd12_stop_tx(param_1);
        }
        iVar3 = poll_object_until_flag_set(param_1);
      }
    }
  }
  bVar2 = iVar3 == 0;
LAB_104496fa:
  if (bVar2) {
    rearui_draw_active_screen(param_1);
  }
  return iVar3;
}

/* @k10d sdhc_transfer_blocks_with_retry_10449710 @ 0x10449710
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

int sdhc_transfer_blocks_with_retry_10449710(void *param_1,int param_2,uint param_3,int param_4)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  sdhc_set_block_count((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (uint16_t)(param_3 & 0xffff));
  iVar1 = send_sdhc_command_170a(param_1,param_3);
  iVar3 = 0;
  if (iVar1 == 0) {
LAB_10449786:
    if (param_3 != 0) {
      sdhc_send_cmd12_stop_tx(param_1);
      bVar2 = true;
      goto LAB_104497c4;
    }
  }
  else {
    iVar1 = sdhc_block_to_card_addr(param_1,param_2);
    iVar1 = sdhc_send_cmd18_read_multi(param_1,iVar1,2);
    if (iVar1 == 0) goto LAB_10449786;
    do {
      bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if ((bVar2) || (iVar1 = sdhc_transfer_block(param_1,param_4), iVar1 == 0)) goto LAB_10449786;
      param_4 = param_4 + 0x200;
      param_3 = param_3 - 1;
    } while (param_3 != 0);
  }
  iVar1 = sdhc_wait_data_ready(param_1,*(int *)((int)param_1 + 0x104));
  if (iVar1 == 0) {
    sdhc_send_cmd12_stop_tx(param_1);
  }
  else {
    iVar3 = poll_object_until_flag_set(param_1);
  }
  bVar2 = iVar3 == 0;
LAB_104497c4:
  if (bVar2) {
    rearui_draw_active_screen(param_1);
  }
  return iVar3;
}

/* @k10d process_sdhc_transfer_request @ 0x104497da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Executes a multi-step SDHCI transfer sequence, handling error interrupts and finalizing
 *   the operation.
 * summary:
 *   The function initiates a transfer by writing a command to an object at offset 0x110,
 *   then calls a series of unverified helper functions (send_sdhc_command_170a,
 *   invoke_sdhc_buffer_write, shift_value_if_flag_clear, sdhc_send_cmd_123a) to configure
 *   and start the operation. It checks for a pending SDHCI error interrupt; if found, it
 *   calls check_sdhc_command_success and skips the finalization step. Otherwise, it calls
 *   wait_for_sdhc_data_ready and poll_object_until_flag_set to complete the transfer,
 *   returning the result of the final step.
 * @end */

int process_sdhc_transfer_request(void *param_1,int param_2,uint param_3,uint32_t param_4)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  
  sdhc_set_block_count((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (uint16_t)(param_3 & 0xffff));
  iVar1 = send_sdhc_command_170a(param_1,param_3);
  iVar3 = 0;
  if ((iVar1 != 0) && (iVar1 = sdhc_dma_transfer_buffer(param_1,param_4,param_3), iVar1 != 0)) {
    iVar1 = sdhc_block_to_card_addr(param_1,param_2);
    iVar1 = sdhc_send_cmd18_read_multi(param_1,iVar1,2);
    if (iVar1 != 0) {
      bVar2 = sdhc_error_interrupt_pending((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if (bVar2) {
        sdhc_send_cmd12_stop_tx((void *)(uint32_t)param_1);
        bVar2 = true;
        goto LAB_1044987a;
      }
      iVar1 = sdhc_wait_data_ready(param_1,*(int *)((int)param_1 + 0x104));
      if (iVar1 == 0) {
        sdhc_send_cmd12_stop_tx(param_1);
      }
      else {
        iVar3 = poll_object_until_flag_set(param_1);
      }
    }
  }
  bVar2 = iVar3 == 0;
LAB_1044987a:
  if (bVar2) {
    rearui_draw_active_screen(param_1);
  }
  return iVar3;
}

/* @k10d sdhc_transfer_block @ 0x10449890
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sdhc_transfer_block(void *param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  uint32_t uStack_c;
  
  uStack_c = 0;
  iVar1 = sdhc_wait_int_status(param_1,0x20,500);
  iVar3 = 0;
  if (iVar1 != 0) {
    bVar5 = (param_2 & 3) != 0;
    iVar1 = sdhc_buffer_port_addr((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    uVar2 = param_2;
    if (bVar5) {
      uVar2 = *(uint *)((int)param_1 + 0xfc);
    }
    iVar4 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
    (((vtbl_entry*)(iVar4))[6].fn)
              (*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar4))[6].adj,iVar1,uVar2,1);
    iVar1 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
    for (iVar1 = (((vtbl_entry*)(iVar1))[9].fn)
                           (*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar1))[9].adj);
        iVar1 != 0;
        iVar1 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].fn)
                          (iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 4)))[9].adj)) {
      iVar1 = *(int *)((int)param_1 + 0x11c);
      if (*(char *)((int)param_1 + 0xdc) != '\0') {
        iVar3 = (((vtbl_entry*)(*(int *)(iVar1 + 4)))[8].fn)
                          (iVar1 + ((vtbl_entry*)(*(int *)(iVar1 + 4)))[8].adj);
        break;
      }
    }
    if (iVar3 == 0) {
      iVar1 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
      uStack_c = (((vtbl_entry*)(iVar1))[7].fn)
                           (*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar1))[7].adj);
    }
    if (bVar5) {
      iVar1 = *(int *)((int)param_1 + 0xfc);
      iVar3 = 0x200;
      do {
        iVar3 = iVar3 + -1;
        *(uint8_t *)(iVar3 + param_2) = *(uint8_t *)(iVar3 + iVar1);
      } while (iVar3 != 0);
    }
  }
  return uStack_c;
}

/* @k10d menu_build_path_A @ 0x1044a516
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed run_sd_init_step_table)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Executes a sequence of SD/MMC initialization steps from a descriptor table until one
 *   fails or the table ends.
 * summary:
 *   Sets a flag at offset 0x3c4 in the host structure to 1. Iterates through an array of 8
 *   step descriptors starting at offset 0x7c, resolving function pointers (handling both
 *   direct and indirect references) and calling them with the host structure as an
 *   argument. Continues execution as long as the step function returns 1 and the step index
 *   is less than 0x40. Returns the result of the last executed step function.
 * @end */

int menu_build_path_A(int param_1)

{
  struct { int16_t adj; int16_t idx; uint32_t fn_or_off; } *pmf1;
  vtbl_entry *ve1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  
  *(uint32_t *)(param_1 + 0x3c4) = 1;
  iVar4 = 0;
  do {
    pmf1 = (void *)(param_1 + 0x7c + iVar4);
    iVar3 = pmf1->adj + param_1;
    if (pmf1->idx < 0) {
      pcVar2 = (code *)(uintptr_t)pmf1->fn_or_off;
    }
    else {
      ve1 = (vtbl_entry *)(*(int *)((short)pmf1->fn_or_off + iVar3) + pmf1->idx * 8);
      iVar3 = ve1->adj + iVar3;
      pcVar2 = (code *)ve1->fn;
    }
    iVar3 = (*pcVar2)(iVar3);
    iVar4 = iVar4 + 8;
  } while ((iVar4 < 0x40) && (iVar3 == 1));
  return iVar3;
}

/* @k10d poll_status_with_retry_1044a574 @ 0x1044a574
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls a status function up to 200 times, breaking on success or a specific flag, and
 *   sets a timeout or state byte on exit.
 * summary:
 *   The function enters a loop that calls sdhc_send_cmd_258 with a constant argument
 *   0x40ff8000. It checks the return value and bit 7 of the byte at offset 0x190 (400) in
 *   the object pointed to by param_1. If the condition is met, it exits the loop early.
 *   Otherwise, it calls write_buffer_via_virtual_io with argument 5 and decrements the
 *   counter. If the counter reaches 0, it writes 3 to offset 0x120. If it exits early, it
 *   checks bits 6-7 of the status byte and sets offset 0xf6 to 1 if the value is 2. Returns
 *   true if the loop exited early (success), false if it timed out.
 * @end */

bool poll_status_with_retry_1044a574(void *param_1)

{
  short sVar1;
  int iVar2;
  
  sVar1 = 200;
  do {
    iVar2 = sdhc_send_cmd_258(param_1,0x40ff8000);
    if ((iVar2 != 0) && ((*(byte *)((int)param_1 + 400) & 0x80) != 0)) break;
    sdhc_delay_ms(param_1,5);
    sVar1 = sVar1 + -1;
  } while (sVar1 != 0);
  if (sVar1 == 0) {
    *(uint32_t *)((int)param_1 + 0x120) = 3;
  }
  else if ((((*(byte *)((int)param_1 + 400) & 0x7f) >> 6) << 1 |
           (*(byte *)((int)param_1 + 400) & 0x3f) >> 5) == 2) {
    *(uint8_t *)((int)param_1 + 0xf6) = 1;
  }
  return sVar1 != 0;
}

/* @k10d check_and_get_value @ 0x1044a5ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns 0 if a check function returns 0, otherwise returns the result of a second
 *   function.
 * summary:
 *   The function calls sdhc_send_command_209 with param_1. If the result is 0, it returns
 *   0. Otherwise, it calls return_constant_one_1044a7ee with param_1 and returns that
 *   result. This is a simple conditional dispatch or guard pattern.
 * @end */

uint32_t check_and_get_value(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_cmd2_all_send_cid(param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = return_constant_one_1044a7ee((int)param_1);
  }
  return uVar2;
}

/* @k10d set_field_and_call_helper_1044a60e @ 0x1044a60e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sets a 16-bit field at offset 0xe0 to 2, calls a helper with the object and 2, and
 *   clears the field if the helper returns 0.
 * summary:
 *   The function writes the constant 2 to the 16-bit value at param_1 + 0xe0. It then calls
 *   sdhc_send_cmd_790 with param_1 and the argument 2. If the callee returns 0, the field
 *   at 0xe0 is reset to 0. The function returns true if the callee returned non-zero, false
 *   otherwise. The role of the field and the callee is not determinable from the provided
 *   information.
 * @end */

bool set_field_and_call_helper_1044a60e(void *param_1)

{
  int iVar1;
  
  *(uint16_t *)((int)param_1 + 0xe0) = 2;
  iVar1 = sdhc_send_cmd_790(param_1,2);
  if (iVar1 == 0) {
    *(uint16_t *)((int)param_1 + 0xe0) = 0;
  }
  return iVar1 != 0;
}

/* @k10d call_helper_then_followup @ 0x1044a638
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a field at offset 0xe0, and if it returns non-zero, calls a second
 *   helper.
 * summary:
 *   The function reads a 16-bit value from param_1 at offset 0xe0 and passes it as the
 *   second argument to sdhc_send_command_0x909. If sdhc_send_command_0x909 returns 0, this
 *   function returns 0. Otherwise, it calls populate_card_capacity_fields with param_1 and
 *   returns that result. The specific roles of the callees are unknown, so the behavior is
 *   described mechanically.
 * @end */

uint32_t call_helper_then_followup(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_cmd9_send_csd(param_1,(uint)*(ushort *)((int)param_1 + 0xe0));
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = populate_card_capacity_fields(param_1);
  }
  return uVar2;
}

/* @k10d iterate_virtual_method_table @ 0x1044a65e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Iterates through a table of virtual method descriptors and calls each one until one
 *   returns a value other than 1.
 * summary:
 *   The function reads a count from a helper at 0x104470d8. If the count is greater than 3,
 *   it loops through entries in a table starting at param_1 + 0xbc. Each entry is a 16-byte
 *   structure containing a this-pointer offset and a virtual method pointer. The function
 *   resolves the method pointer (handling a sign bit check for potential this-adjustment)
 *   and calls it with the resolved object pointer. The loop continues as long as the called
 *   method returns 1 and the table index is less than 0x20. It returns the result of the
 *   last method call.
 * @end */

int iterate_virtual_method_table(int param_1)

{
  struct { int16_t adj; int16_t idx; uint32_t fn_or_off; } *pmf1;
  vtbl_entry *ve1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = FUN_104470d8((byte *)(param_1 + 0x1a4));
  iVar4 = 1;
  if (3 < iVar3) {
    iVar3 = 0;
    do {
      pmf1 = (void *)(param_1 + 0xbc + iVar3);
      iVar4 = pmf1->adj + param_1;
      if (pmf1->idx < 0) {
        pcVar2 = (code *)(uintptr_t)pmf1->fn_or_off;
      }
      else {
        ve1 = (vtbl_entry *)(*(int *)((short)pmf1->fn_or_off + iVar4) + pmf1->idx * 8);
        iVar4 = ve1->adj + iVar4;
        pcVar2 = (code *)ve1->fn;
      }
      iVar4 = (*pcVar2)(iVar4);
      iVar3 = iVar3 + 8;
    } while ((iVar3 < 0x20) && (iVar4 == 1));
  }
  return iVar4;
}

/* @k10d check_sd_card_csd_valid @ 0x1044a6cc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Validates SD card CSD data and extracts capacity if the card is present and C_SIZE is
 *   valid.
 * summary:
 *   Calls an unknown function (0x104486ba) to check card status. If successful and a flag
 *   at offset 0xf6 is set, it calls sd_csd_c_size to extract the C_SIZE field. If C_SIZE is
 *   not 0xfff (invalid), it retrieves a value via a function pointer at 0x10447378 and
 *   stores it at offset 0x14. Returns 1 on success, 0 on failure.
 * @end */

uint32_t check_sd_card_csd_valid(int param_1)

{
  uint32_t *puVar1;
  int iVar2;
  uint32_t uVar3;
  
  puVar1 = (uint32_t *)empty_stub_1044736e((uint32_t)(param_1 + 0x1b4));
  iVar2 = sdhc_read_512_byte_block(param_1,puVar1);
  uVar3 = 0;
  if (iVar2 != 0) {
    if ((*(char *)(param_1 + 0xf6) == '\x01') &&
       (iVar2 = sd_csd_c_size(param_1 + 0x1a4), iVar2 == 0xfff)) {
      uVar3 = FUN_10447378((int)(param_1 + 0x1b4));
      *(uint32_t *)(param_1 + 0x14) = uVar3;
    }
    uVar3 = 1;
  }
  return uVar3;
}

/* @k10d init_object_with_two_ids_1044a72c @ 0x1044a72c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling a helper with a constant ID and setting internal
 *   fields based on subsequent virtual calls.
 * summary:
 *   Calls sdhc_send_cmd_0x61b with param_1 and constant 0x3b90100. If successful, sets a
 *   byte at offset 0xf8 to 1. Then invokes two virtual functions via pointers at 0x104473ec
 *   and 0x104473da using the object pointer at offset 0x1b4. Sets a 32-bit value at offset
 *   0xec to 26000 or 52000 depending on the results of these calls. Returns 1 if the first
 *   virtual call succeeded, otherwise 0.
 * @end */

uint32_t init_object_with_two_ids_1044a72c(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_cmd_0x61b(param_1,0x3b90100);
  uVar2 = 0;
  if (iVar1 != 0) {
    *(uint8_t *)((int)param_1 + 0xf8) = 1;
    iVar1 = FUN_104473ec((int)param_1 + 0x1b4);
    if (iVar1 != 0) {
      *(uint32_t *)((int)param_1 + 0xec) = 26000;
      iVar1 = FUN_104473da((int)param_1 + 0x1b4);
      if (iVar1 != 0) {
        *(uint32_t *)((int)param_1 + 0xec) = 52000;
      }
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* @k10d init_sdhc_data_width @ 0x1044a788
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes SDHC data width to 4-bit if a prior setup call succeeds.
 * summary:
 *   Calls sdhc_send_cmd_0x61b with a constant argument 0x3b70100. If the return value is
 *   non-zero, it reads a value from offset 0x110 of the object pointer and passes it to
 *   sdhc_set_data_width with a width argument of 2. Returns true if the initial call
 *   succeeded.
 * @end */

bool init_sdhc_data_width(void *param_1)

{
  int iVar1;
  
  iVar1 = sdhc_send_cmd_0x61b(param_1,0x3b70100);
  if (iVar1 != 0) {
    sdhc_set_data_width((SdhcRegs *)(void *)(uintptr_t)((uint32_t *)(*(uint32_t *)((int)param_1 + 0x110))),2);
  }
  return iVar1 != 0;
}

/* @k10d populate_card_capacity_fields @ 0x1044a7bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t populate_card_capacity_fields(void *param_1)

{
  uint32_t uVar1;
  
  uVar1 = sd_csd_capacity_sectors((int)param_1 + 0x1a4);
  *(uint32_t *)((int)param_1 + 0x14) = uVar1;
  uVar1 = compute_scaled_table_lookup((int)param_1 + 0x1a4);
  *(uint32_t *)((int)param_1 + 0xec) = uVar1;
  return 1;
}

/* @k10d return_constant_one_1044a7ee @ 0x1044a7ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t return_constant_one_1044a7ee(uint32_t param_x0)

{
  return 1;
}

/* @k10d check_and_set_state_flag @ 0x1044a7f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t check_and_set_state_flag(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_select_card(param_1,*(uint16_t *)((int)param_1 + 0xe0));
  uVar2 = 0;
  if (iVar1 != 0) {
    if ((*(uint *)((int)param_1 + 0x3c8) & 0x2000000) == 0) {
      store_value_to_pointer_1044c036((uint32_t *)((int)param_1 + 0x15c),0);
      uVar2 = 1;
    }
    else {
      store_value_to_pointer_1044c036((uint32_t *)((int)param_1 + 0x15c),2);
      *(uint32_t *)((int)param_1 + 0x120) = 5;
    }
  }
  return uVar2;
}

/* @k10d set_sdhc_block_size_512 @ 0x1044a84a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

bool set_sdhc_block_size_512(void *param_1)

{
  int iVar1;
  
  iVar1 = sdhc_send_cmd16_set_blklen(param_1,0x200);
  if (iVar1 != 0) {
    sdhc_set_block_size((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0x200);
  }
  return iVar1 != 0;
}

/* @k10d call_two_helpers_with_struct_fields_1044a87e @ 0x1044a87e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads two fields from a struct and passes them to two helper functions, then returns 1.
 * summary:
 *   The function takes a pointer to a struct, extracts a byte at offset 0xf8 and a word at
 *   offset 0x110 to call set_object_flag_bit2_1044ad88, then extracts a word at offset 0xec
 *   to call update_object_field_with_guard with the struct pointer. It unconditionally
 *   returns 1. The specific roles of the callees and struct fields are unknown.
 * @end */

uint32_t call_two_helpers_with_struct_fields_1044a87e(void *param_1)

{
  sdhc_set_high_speed((SdhcRegs *)(void *)(uintptr_t)((uint32_t *)(*(uint32_t *)((int)param_1 + 0x110))),(int)(*(uint8_t *)((int)param_1 + 0xf8)));
  sdhc_set_bus_clock_khz(param_1,*(uint *)((int)param_1 + 0xec));
  return 1;
}

/* @k10d poll_object_until_flag_set @ 0x1044a8ae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Repeatedly calls a helper on an object until it returns zero or a specific flag bit is
 *   set.
 * summary:
 *   The function enters a loop calling sdhc_send_cmd_0xd1a with the object pointer and a
 *   16-bit value at offset 0xe0. If the helper returns 0, the function returns 0. If a byte
 *   at offset 0xdc is non-zero, it breaks and returns 0. Otherwise, if bits 11-13 of the
 *   32-bit value at offset 0x3c8 equal 0x800 (bit 11 set, bits 12-13 clear), it returns 1.
 *   The loop continues until one of these conditions is met.
 * @end */

uint32_t poll_object_until_flag_set(void *param_1)

{
  int iVar1;
  
  while( true ) {
    iVar1 = sdhc_send_cmd13_send_status(param_1,*(uint16_t *)((int)param_1 + 0xe0));
    if (iVar1 == 0) {
      return 0;
    }
    if (*(char *)((int)param_1 + 0xdc) != '\0') break;
    if ((*(uint *)((int)param_1 + 0x3c8) & 0x1e00) == 0x800) {
      return 1;
    }
  }
  return 0;
}

/* @k10d compute_and_store_timeout_value @ 0x1044a8f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void compute_and_store_timeout_value(void *param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    *(int *)((int)param_1 + 0x104) = param_3 * 100 + 1000;
  }
  else {
    *(int *)((int)param_1 + 0x104) = param_3 * 0xfa + 2000;
  }
  uVar1 = clamp_value_to_max_1044742e(*(uint32_t *)((int)param_1 + 0x104),300000);
  *(uint32_t *)((int)param_1 + 0x104) = uVar1;
  return;
}

/* @k10d initialize_36_byte_struct @ 0x1044a940
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a 36-byte structure with specific default values, allocating it if the
 *   input pointer is null.
 * summary:
 *   The function accepts a pointer to a 36-byte structure. If the pointer is null, it
 *   allocates 0x24 bytes using heap_alloc. It then sets the first two 32-bit words to 0,
 *   sets two specific bytes at offsets 0x0C and 0x0D to 1, and zeroes the remaining fields.
 *   The caller is initialize_camera_mode_context_10446ad4, but the specific camera
 *   subsystem role is not determinable from the pseudocode alone.
 * @end */

void initialize_36_byte_struct(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x24), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    *(uint16_t *)(param_1 + 2) = 0;
    *(uint16_t *)((int)param_1 + 10) = 0;
    *(uint8_t *)(param_1 + 3) = 1;
    *(uint8_t *)((int)param_1 + 0xd) = 1;
    param_1[4] = 0;
    param_1[5] = 0;
    param_1[6] = 0;
    param_1[7] = 0;
    param_1[8] = 0;
  }
  return;
}

/* @k10d free_if_flag_set_1044a988 @ 0x1044a988
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_if_flag_set_1044a988(void *param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d get_or_init_sram_block_1044b676 @ 0x1044b676
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns a fixed SDRAM address, initializing it once via two helper calls if a flag is
 *   unset.
 * summary:
 *   Checks the global flag iRam8002efe8; if zero, sets it to 1 and calls
 *   alloc_one_byte_if_null_1044b6a8 with the target address 0x8002efe4 and
 *   prepend_to_singly_linked_list with 0x8000fdf8. Always returns the constant SDRAM
 *   address 0x8002efe4. The callees are unnamed, so the specific initialization behavior is
 *   unknown, but the pattern is a lazy one-time setup returning a static buffer pointer.
 * @end */

uint32_t get_or_init_sram_block_1044b676(void)

{
  if (iRam8002efe8 == 0) {
    iRam8002efe8 = 1;
    alloc_one_byte_if_null_1044b6a8(0x8002efe4/*SDRAM*/);
    prepend_to_singly_linked_list((void*)0x8000fdf8/*SDRAM*/);
  }
  return 0x8002efe4/*SDRAM*/;
}

/* @k10d alloc_one_byte_if_null_1044b6a8 @ 0x1044b6a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void alloc_one_byte_if_null_1044b6a8(int param_1)

{
  if (param_1 == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d free_heap_if_flag_set_1044b6bc @ 0x1044b6bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void free_heap_if_flag_set_1044b6bc(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}

/* @k10d read_first_byte_1044bf22 @ 0x1044bf22
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint8_t read_first_byte_1044bf22(uint8_t *param_1)

{
  return *param_1;
}

/* @k10d increment_value @ 0x1044bf26
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the input parameter incremented by one.
 * summary:
 *   The function takes a single integer argument and returns its value plus one. It has no
 *   callees and performs no side effects. The caller at 0x1044bf30 is not named, so the
 *   specific context of this increment is unknown.
 * @end */

int increment_value(int param_1)

{
  return param_1 + 1;
}

/* @k10d FUN_1044bf2a @ 0x1044bf2a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after increment_value 0x1044bf26)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1044bf2a(uint8_t *param_1)

{
  *param_1 = 0;
  return;
}

/* @k10d build_two_string_concat_buffer @ 0x1044bf30
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Concatenates two null-terminated strings into a buffer with a length prefix and a
 *   computed checksum byte.
 * summary:
 *   The function writes the length of the first string into param_1[0], copies the first
 *   string starting at offset 1, and appends the second string immediately after. It stores
 *   a value derived from the lengths of both strings plus 2 at offset 0x22, likely as a
 *   checksum or total-length field. The special case where param_2 is 8 sets the length to
 *   8 and the checksum to 1, bypassing the string copy logic. The callees
 *   read_first_byte_1044bf22 and increment_value appear to be string length and base-
 *   address helpers, respectively.
 * @end */

uint32_t build_two_string_concat_buffer(uint8_t *param_1,int param_2,uint8_t *param_3,uint8_t *param_4)

{
  char cVar4;
  char cVar5;
  int iVar1;
  int iVar2;
  int iVar3;
  
  cVar4 = read_first_byte_1044bf22(param_3);
  cVar5 = read_first_byte_1044bf22(param_4);
  param_1[0x22] = cVar4 + cVar5 + '\x02';
  if (param_2 == 8) {
    param_1[0x22] = 1;
    *param_1 = 8;
  }
  else {
    *param_1 = (char)param_2;
    cVar4 = read_first_byte_1044bf22(param_3);
    cVar5 = read_first_byte_1044bf22(param_4);
    param_1[1] = cVar4 + cVar5;
    iVar1 = increment_value((int)param_3);
    iVar2 = read_first_byte_1044bf22(param_3);
    while (iVar2 != 0) {
      param_1[iVar2 + 1] = *(uint8_t *)(iVar2 + -1 + iVar1);
      iVar2 = iVar2 + -1;
    }
    iVar1 = read_first_byte_1044bf22(param_3);
    iVar3 = increment_value((int)param_4);
    iVar2 = read_first_byte_1044bf22(param_4);
    while (iVar2 != 0) {
      iVar2 = iVar2 + -1;
      param_1[iVar2 + iVar1 + 2] = *(uint8_t *)(iVar2 + iVar3);
    }
  }
  return 1;
}

/* @k10d empty_stub_1044bfc0 @ 0x1044bfc0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 126_companion_spi_driver (address-natural: after build_two_string_concat_buffer 0x1044bf30)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t empty_stub_1044bfc0(uint32_t param_1)

{
  /* a bare ret: r4 comes back unchanged, and stock callers read it */
  return param_1;
}

/* @k10d FUN_1044bfc2 @ 0x1044bfc2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 126_companion_spi_driver (address-natural: after build_two_string_concat_buffer 0x1044bf30)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t FUN_1044bfc2(int param_1)

{
  return *(uint8_t *)(param_1 + 0x22);
}

/* @k10d FUN_1044bfc8 @ 0x1044bfc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 110 bytes)
 * unit: 126_companion_spi_driver (address-natural: after build_two_string_concat_buffer 0x1044bf30)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1044bfc8(int *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
    uVar1 = 1;
    if (*param_1 != 2) {
      uVar1 = 0;
    }
    break;
  case 1:
    uVar1 = 0;
    if ((*param_1 == 2) || (*param_1 == 0)) {
      uVar1 = 1;
    }
    break;
  case 2:
    uVar1 = 0;
    if ((*param_1 == 2) || (*param_1 == 1)) {
      uVar1 = 1;
    }
    break;
  case 4:
    uVar1 = 1;
    if (*param_1 != 1) {
      uVar1 = 0;
    }
    break;
  case 5:
    uVar1 = 0;
    if ((*param_1 == 1) || (*param_1 == 0)) {
      uVar1 = 1;
    }
    break;
  case 8:
    uVar1 = 1;
    if (*param_1 != 2) {
      uVar1 = 0;
    }
  default:
    break;
  }
  return uVar1;
}

/* @k10d store_value_to_pointer_1044c036 @ 0x1044c036
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void store_value_to_pointer_1044c036(uint32_t *param_1,uint32_t param_2)

{
  *param_1 = param_2;
  return;
}

/* @k10d FUN_1044c03a @ 0x1044c03a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_value_to_pointer_1044c036 0x1044c036)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t FUN_1044c03a(uint32_t *param_1)

{
  return *param_1;
}

/* @k10d FUN_1044c03e @ 0x1044c03e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_value_to_pointer_1044c036 0x1044c036)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void FUN_1044c03e(uint32_t *param_1,int param_2)

{
  if ((param_2 == 4) || (param_2 == 5)) {
    *param_1 = 2;
  }
  if ((param_2 == 1) || (param_2 == 0)) {
    *param_1 = 1;
  }
  if ((param_2 == 2) || (param_2 == 8)) {
    *param_1 = 0;
  }
  return;
}
