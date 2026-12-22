/* Target #95 Phase B: SdhcInitXfer typed consolidation (31 -> 1).
 * 0x10449984..0x1044a4dc from cpu/src/126_companion_spi_driver/.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sd_status_reg.h"
#include "sd_csd_reg.h"
#include "sd_card_csd_base.h"
#include "sd_cid_reg.h"
#include "sdhc_regs.h"
#include "sdhc_core_io.h"
#include "sdhc_cmd_transfer.h"
#include "sdhc_init_xfer.h"
#include "sd_ocr_reg.h"
#include "sd_scr_reg.h"
#include "sdhc_controller_driver.h"

/* @k10d invoke_sdhc_buffer_write @ 0x10449984
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sdhc_dma_transfer_buffer(void *param_1,uint32_t param_2,uint32_t param_3)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = 0;
  if (*(char *)((int)param_1 + 0xf0) != '\0') {
    iVar2 = sdhc_buffer_port_addr((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    iVar3 = *(int *)(*(int *)((int)param_1 + 0x11c) + 4);
    uVar1 = (((vtbl_entry*)(iVar3))[6].fn)
                      (*(int *)((int)param_1 + 0x11c) + (int)((vtbl_entry*)(iVar3))[6].adj,iVar2,param_2,
                       param_3);
  }
  return uVar1;
}

/* @k10d sdhc_read_buffer @ 0x104499ca
 * name: verified (structural evidence: decomp: source = sdhc_buffer_port_addr; used by sd_acmd51_read_scr for the 8-byte SCR)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads param_3 bytes from the SDHCI buffer data port (+0x20) into param_2.
 * summary:
 *   VERIFIED: decomp: source = sdhc_buffer_port_addr; used by sd_acmd51_read_scr for the
 *   8-byte SCR
 * @end */

uint32_t sdhc_read_buffer(void *param_1,uint32_t *param_2,uint32_t param_3)

{
  uint32_t uVar1;
  uint32_t *puVar2;
  int iVar3;
  uint uVar4;
  bool bVar5;
  
  puVar2 = (uint32_t *)sdhc_buffer_port_addr((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  uVar4 = param_3 >> 2;
  iVar3 = sdhc_wait_int_status(param_1,0x20,500);
  if (iVar3 != 0) {
    if (((uint)param_2 & 3) == 0) {
      for (; uVar4 != 0; uVar4 = uVar4 - 1) {
        *param_2 = *puVar2;
        param_2 = param_2 + 1;
      }
    }
    else {
      bVar5 = uVar4 != 0;
      if (((uint)param_2 & 1) == 0) {
        while (bVar5) {
          uVar4 = uVar4 - 1;
          uVar1 = *puVar2;
          *(short *)param_2 = (short)((uint)uVar1 >> 0x10);
          *(short *)((int)param_2 + 2) = (short)uVar1;
          bVar5 = uVar4 != 0;
          param_2 = param_2 + 1;
        }
      }
      else {
        while (bVar5) {
          uVar4 = uVar4 - 1;
          uVar1 = *puVar2;
          *(char *)param_2 = (char)((uint)uVar1 >> 0x18);
          *(char *)((int)param_2 + 1) = (char)((uint)uVar1 >> 0x10);
          *(char *)((int)param_2 + 2) = (char)((uint)uVar1 >> 8);
          *(char *)((int)param_2 + 3) = (char)uVar1;
          bVar5 = uVar4 != 0;
          param_2 = param_2 + 1;
        }
      }
    }
  }
  return 1;
}

/* @k10d shift_value_if_flag_clear @ 0x10449a62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

int32_t sdhc_block_to_card_addr(void *param_1,int32_t param_2)

{
  if (*(char *)((int)param_1 + 0xf6) == '\0') {
    param_2 = param_2 << 9;
  }
  return param_2;
}

/* @k10d wait_for_flag_clear @ 0x10449a70
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sdhc_reset_cmd_line(void *param_1)

{
  int iVar1;
  
  sdhc_set_reset_cmd((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (int)(1));
  iVar1 = sdhc_is_reset_cmd_active((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))));
  while (iVar1 != 0) {
    iVar1 = sdhc_is_reset_cmd_active((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))));
  }
  return;
}

/* @k10d wait_for_flag_at_offset_0x110 @ 0x10449ab0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sdhc_reset_dat_line(void *param_1)

{
  int iVar1;
  
  sdhc_set_reset_dat((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (int)(1));
  iVar1 = sdhc_is_reset_dat_active((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))));
  while (iVar1 != 0) {
    iVar1 = sdhc_is_reset_dat_active((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))));
  }
  return;
}

/* @k10d wait_for_subobject_flag_clear_10449af0 @ 0x10449af0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sdhc_reset_all(void *param_1)

{
  bool bVar1;
  
  sdhc_set_reset_all((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),1);
  bVar1 = sdhc_is_reset_all_active((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  if (bVar1) {
    do {
      bVar1 = sdhc_is_reset_all_active((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    } while (bVar1);
  }
  return;
}

/* @k10d update_object_field_with_guard @ 0x10449b30
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sdhc_set_bus_clock_khz(void *param_1,uint32_t param_2)

{
  uint uVar1;
  bool bVar2;
  
  uVar1 = sdhc_calc_clock_divider(param_1,param_2);
  bVar2 = sdhc_is_sd_clock_enabled((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  if (bVar2) {
    sdhc_set_sd_clock_enable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0);
  }
  sdhc_set_clock_divider((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),(short)uVar1);
  if (bVar2) {
    sdhc_set_sd_clock_enable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),1);
  }
  return;
}

/* @k10d compute_bit_mask_from_threshold @ 0x10449b88
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

uint32_t sdhc_calc_clock_divider(void *param_1,uint32_t param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if (param_2 < *(uint *)((int)param_1 + 0xe4)) {
    uVar1 = 0;
    do {
      uVar2 = uVar1 + 1;
      uVar1 = uVar2 & 0xff;
    } while (param_2 < *(uint *)((int)param_1 + 0xe4) >> (uVar2 & 0x1f));
    uVar1 = 1 << ((char)uVar2 - 1U & 0x1f) & 0xff;
  }
  return uVar1;
}

/* @k10d toggle_and_wait_for_subsystem @ 0x10449bb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */

void sdhc_set_internal_clock(void *param_1,int32_t param_2)

{
  bool bVar1;
  
  if (param_2 == 0) {
    sdhc_set_internal_clock_enable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0);
  }
  else {
    sdhc_set_internal_clock_enable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),1);
    bVar1 = sdhc_is_internal_clock_stable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    while (!bVar1) {
      bVar1 = sdhc_is_internal_clock_stable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    }
  }
  return;
}

/* @k10d set_flag_and_notify_object @ 0x10449c02
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Conditionally calls a helper with a constant argument and passes a boolean derived from
 *   param_2 to a function via an object field.
 * summary:
 *   The function checks if param_2 is non-zero. If so, it calls
 *   toggle_and_wait_for_subsystem with param_1 and the constant 1. It then dereferences the
 *   pointer at offset 0x110 of the param_1 object and calls toggle_bit2_in_struct_field
 *   with that pointer and a boolean value (1 if param_2 is non-zero, else 0). The specific
 *   roles of the callees and the object at offset 0x110 are unknown.
 * @end */

void sdhc_set_sd_clock(void *param_1,int32_t param_2)

{
  if (param_2 != 0) {
    sdhc_set_internal_clock(param_1,1);
  }
  sdhc_set_sd_clock_enable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),(uint)(param_2 != 0));
  return;
}

/* @k10d select_and_set_mode_value @ 0x10449c2c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Queries three boolean states on an object, selects a priority-based value (14, 12, or
 *   10), and writes it to the object.
 * summary:
 *   The function takes an object pointer and a flag. If the flag is 0, it resets a sub-
 *   object at offset 0x110 and returns 1. Otherwise, it checks three boolean properties
 *   (check_bit_8_of_nested_pointer, check_bit9_of_nested_pointer,
 *   check_bit10_of_nested_struct) in order of priority. It assigns 0xe, 0xc, or 10 to a
 *   local variable based on which check passes first. Finally, it writes this value to the
 *   sub-object via set_bit_3_in_offset_0x29 and sets another state via
 *   toggle_bit0_of_struct_field_1044af4a. The specific camera subsystem (e.g., AF, AE) is
 *   not identifiable from the generic callee names.
 * @end */

uint32_t sdhc_set_bus_power_auto(void *param_1,int32_t param_2)

{
  bool bVar1;
  byte bVar2;
  
  sdhc_set_bus_power((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0);
  if (param_2 == 0) {
    return 1;
  }
  sdhc_set_bus_voltage((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),0);
  bVar1 = sdhc_cap_voltage_3v3((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  bVar2 = 0;
  if (bVar1) {
    bVar2 = 0xe;
  }
  else {
    bVar1 = sdhc_cap_voltage_3v0((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
    if (bVar1) {
      bVar2 = 0xc;
    }
    else {
      bVar1 = sdhc_cap_voltage_1v8((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
      if (bVar1) {
        bVar2 = 10;
        goto LAB_10449ca2;
      }
    }
  }
  if (bVar2 == 0) {
    return 0;
  }
LAB_10449ca2:
  sdhc_set_bus_voltage((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),bVar2);
  sdhc_set_bus_power((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)),1);
  return 1;
}

/* @k10d find_exposure_index_by_value @ 0x10449cd0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Searches a divisor table to find an index where a shifted power-of-two divided by the
 *   divisor falls within a target range.
 * summary:
 *   The function checks a boolean flag at offset 0x110 and a non-zero divisor at offset
 *   0xe8. It iterates through indices 0-14, calculating (1 << (index + 13)) / divisor, and
 *   breaks when the target value (param_2) is greater than or equal to the current value
 *   and less than or equal to the next value. It then calls an unknown function at
 *   0x1044b222 with the found index and returns 1 on success, 0 otherwise.
 * @end */

uint32_t sdhc_set_data_timeout_ms(void *param_1,uint32_t param_2)

{
  byte bVar1;
  bool bVar2;
  byte bVar3;
  uint32_t uVar4;
  
  bVar2 = sdhc_cap_timeout_clk_mhz((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  uVar4 = 0;
  if ((bVar2) && (*(int *)((int)param_1 + 0xe8) != 0)) {
    bVar1 = 0;
    do {
      bVar3 = bVar1;
      if (((uint)(1 << (bVar3 + 0xd & 0x1f)) / *(uint *)((int)param_1 + 0xe8) < param_2) &&
         (param_2 <= (uint)(1 << (bVar3 + 0xe & 0x1f)) / *(uint *)((int)param_1 + 0xe8))) break;
      bVar1 = bVar3 + 1;
    } while ((byte)(bVar3 + 1) < 0xf);
    sdhc_set_timeout_counter((SdhcRegs *)(void *)(uintptr_t)((int)(*(uint32_t *)((int)param_1 + 0x110))), (byte)(bVar3 + 1));
    uVar4 = 1;
  }
  return uVar4;
}

/* @k10d check_mode_condition @ 0x10449dc4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns 1 if a specific condition is met for mode 8, based on two internal state
 *   fields.
 * summary:
 *   The function checks if param_2 is 8. If so, it inspects an integer field at offset
 *   0x3c4 of the object pointed to by param_1. If that field is 0, it calls a helper at
 *   0x1044bd30 with a pointer to offset 0x17d; if the helper returns 1, the function
 *   returns 1. If the field is 1, it calls a helper at 0x10447236 with a pointer to offset
 *   0x1a4; if that helper returns 1, the function returns 1. Otherwise, it returns 0.
 * @end */

uint32_t sdhc_supports_cmd_class(void *param_1,int32_t param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  uVar2 = 0;
  if (param_2 == 8) {
    if (*(int *)((int)param_1 + 0x3c4) == 0) {
      iVar1 = sd_csd_is_write_protected((int)param_1 + 0x17d);
      if (iVar1 == 1) {
        uVar2 = 1;
      }
    }
    else if ((*(int *)((int)param_1 + 0x3c4) == 1) &&
            (iVar1 = mmc_csd_is_write_protected((const MmcCsdReg *)((int)param_1 + 0x1a4)), iVar1 == 1)) {
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* @k10d menu_build_prestep @ 0x10449e18
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed wait_and_configure_layout)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Waits for a layout object to become ready, then applies a series of configuration
 *   parameters.
 * summary:
 *   The function first calls an initialization routine on the object, then busy-waits on a
 *   status check (layout_ready_chk) on a pointer at offset 0x110 until it returns true.
 *   Once ready, it calls four configuration functions with specific integer arguments (400,
 *   1, 1, 2000) and a final cleanup or activation call. The specific subsystem (e.g., OSDC,
 *   display, or sensor) is not identifiable from the provided callee names.
 * @end */

void sdhc_host_hw_init(void *param_1)

{
  bool bVar1;
  
  sdhc_reset_all(param_1);
  bVar1 = sdhc_is_card_state_stable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  while (!bVar1) {
    bVar1 = sdhc_is_card_state_stable((SdhcRegs *)(void *)(uintptr_t)(*(void **)((int)param_1 + 0x110)));
  }
  sdhc_set_bus_clock_khz(param_1,400);
  sdhc_set_internal_clock(param_1,1);
  sdhc_set_bus_power_auto(param_1,1);
  sdhc_set_data_timeout_ms(param_1,2000);
  reset_sdhc_controller_regs(param_1);
  return;
}

/* @k10d screen_submod_reset @ 0x10449e70
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_module_state)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a module structure by zeroing sub-objects and setting a default value of
 *   8000.
 * summary:
 *   The function takes a pointer to a module structure and calls four unnamed
 *   initialization routines on offsets 0x161, 0x165, 0x175, and 0x17d. It then explicitly
 *   zeroes bytes at offsets 0xdc and 0xf8 and writes the integer 8000 to the 4-byte field
 *   at offset 0x104. The callees are not named, so the specific subsystem (e.g., AE, AF, or
 *   display) cannot be determined from the provided information.
 * @end */

void sdhc_reset_card_state(void *param_1)

{
  sd_cid_clear((char *)((int)param_1 + 0x165));
  sd_csd_clear((char *)((int)param_1 + 0x17d));
  sd_ocr_clear((char *)((int)param_1 + 0x161));
  sd_scr_clear((char *)((int)param_1 + 0x175));
  *(uint8_t *)((int)param_1 + 0xf8) = 0;
  *(uint8_t *)((int)param_1 + 0xdc) = 0;
  *(uint32_t *)((int)param_1 + 0x104) = 8000;
  return;
}

/* @k10d sd_card_init_worker @ 0x10449ec8
 * name: verified (structural evidence: decomp: sd_cmd55_app_cmd(host,0) selects FUN_10449f7e (SD table, includes sd_select_bus_width) vs FUN_1044a516 (8-step table))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Card initialisation: probes with CMD55; if it answers, runs the SD init step table
 *   (host+0x1c: CMD8, ACMD41, CID/RCA, CSD, SCR, bus width…), else the MMC step table
 *   (host+0x7c); records the result at host+0xdd.
 * summary:
 *   VERIFIED: decomp: sd_cmd55_app_cmd(host,0) selects menu_build_pathB_substep_driver (SD
 *   table, includes sd_select_bus_width) vs menu_build_path_A (8-step table)
 * @end */

uint32_t sd_card_init_worker(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  sdhc_set_sd_clock(param_1,1);
  sdhc_delay_ms(param_1,1);
  sdhc_send_cmd0(param_1);
  iVar1 = sdhc_probe_cmd8_select_table(param_1);
  uVar2 = 0;
  if (iVar1 != 0) {
    iVar1 = sd_cmd55_app_cmd(param_1,0);
    if (iVar1 == 0) {
      uVar2 = sdhc_ctrl_run_sd_init_path((int)param_1);
    }
    else {
      uVar2 = sdhc_run_sd_init_steps(param_1);
    }
    *(char *)((int)param_1 + 0xdd) = (char)uVar2;
  }
  sdhc_set_sd_clock(param_1,0);
  return uVar2;
}

/* @k10d menu_build_hw_gate @ 0x10449f20
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed sd_cmd8_check_and_fill)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends SD CMD8 and fills a 16-byte buffer with success or failure data based on the
 *   response.
 * summary:
 *   Calls sd_cmd8_send_if_cond with the voltage field from param_1+0xf2. If the command
 *   succeeds (return 0), it copies 16 bytes from 0x105a19d8 to param_1+0x1c and returns 1.
 *   If it fails, it copies 16 bytes from 0x105a1a78 to param_1+0x1c and returns 1 only if
 *   the voltage bits in param_1+0xf2 match the accepted voltage in the output parameter.
 *   This function acts as a gate for SD card initialization, determining if the card
 *   supports the required voltage.
 * @end */

uint32_t sdhc_probe_cmd8_select_table(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  int iVar3;
  ushort uStack_a;
  
  uVar2 = 0;
  uStack_a = 0;
  iVar1 = sd_cmd8_send_if_cond(param_1,(uint)*(ushort *)((int)param_1 + 0xf2),&uStack_a);
  iVar3 = 8;
  if (iVar1 == 0) {
    do {
      iVar1 = iVar3 + -4;
      *(uint32_t *)((int)param_1 + iVar3 + 0x18) = *(uint32_t *)(iVar3 + 0x105a19d8/*ROM*/);
      iVar3 = iVar1;
    } while (iVar1 != 0);
    uVar2 = 1;
  }
  else {
    do {
      iVar1 = iVar3 + -4;
      *(uint32_t *)((int)param_1 + iVar3 + 0x18) = *(uint32_t *)(iVar3 + 0x105a1a78/*ROM*/);
      iVar3 = iVar1;
    } while (iVar1 != 0);
    if ((*(ushort *)((int)param_1 + 0xf2) & uStack_a) != 0) {
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* @k10d menu_build_pathB_substep_driver @ 0x10449f7e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed run_sd_init_step_table)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Iterates through a table of 12 SD/MMC initialization step descriptors, calling each
 *   until one fails or the table ends.
 * summary:
 *   The function walks an array of 12 8-byte descriptors starting at param_1 + 0x1c. Each
 *   descriptor contains a function pointer and a context/argument. It calls the function
 *   pointer with the context as an argument. The loop continues as long as the return value
 *   is 1 (success) and the index is less than 0x60. It clears a status word at param_1 +
 *   0x3c4 before starting. This is a standard state-machine or step-table driver for SD
 *   card initialization sequences (CMD8, ACMD41, etc.).
 * @end */

uint32_t sdhc_run_sd_init_steps(void *param_1)

{
  struct { int16_t adj; int16_t idx; uint32_t fn_or_off; } *pmf1;
  vtbl_entry *ve1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  
  *(uint32_t *)((int)param_1 + 0x3c4) = 0;
  iVar4 = 0;
  do {
    pmf1 = (void *)((int)param_1 + iVar4 + 0x1c);
    iVar3 = (int)pmf1->adj + (int)param_1;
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
  } while ((iVar4 < 0x60) && (iVar3 == 1));
  return iVar3;
}

/* @k10d menu_build_substep0 @ 0x10449fdc
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed retry_sd_card_app_cmd)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Retries an SD card application command up to 200 times until a status check passes.
 * summary:
 *   Gated by bit 0 of the object field at offset 0xf2, the function initializes a local
 *   structure via two helpers, then loops up to 200 times. Each iteration calls a query
 *   function and a check function on the object; if both succeed, it breaks. On failure, it
 *   calls an unknown helper and sends an SD CMD55 APP_CMD with argument 0. If the loop
 *   times out, it sets the object field at offset 0x120 to 3 and returns false; otherwise
 *   it returns true.
 * @end */

bool sdhc_init_acmd41_sd1(void *param_1)

{
  short sVar1;
  uint32_t uVar2;
  int iVar3;
  bool bVar4;
  uint8_t auStack_c [4];
  
  bVar4 = false;
  if ((*(ushort *)((int)param_1 + 0xf2) & 1) != 0) {
    sd_ocr_new(auStack_c);
    sd_ocr_set_vdd_2v7_3v6(auStack_c);
    sVar1 = 200;
    do {
      uVar2 = sd_ocr_raw_ptr((uint)auStack_c);
      iVar3 = sd_acmd41_send_op_cond((void *)(param_1),(byte *)(uVar2));
      if ((iVar3 != 0) && (iVar3 = sd_ocr_is_ready((byte *)((int)param_1 + 0x161)), iVar3 != 0)) break;
      sdhc_delay_ms(param_1,5);
      sd_cmd55_app_cmd(param_1,0);
      sVar1 = sVar1 + -1;
    } while (sVar1 != 0);
    bVar4 = sVar1 != 0;
    if (!bVar4) {
      *(uint32_t *)((int)param_1 + 0x120) = 3;
    }
    sd_ocr_delete(auStack_c,2);
  }
  return bVar4;
}

/* @k10d poll_sd_card_response @ 0x1044a086
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Polls an SD card for a response, retrying up to 200 times and issuing an APP_CMD reset
 *   on failure.
 * summary:
 *   The function initializes a local context via init_four_byte_struct and conditionally
 *   calls setup routines based on flags at param_1+0xf2 and param_1+0xf4. It enters a loop
 *   that calls return_r4_passthrough_1044b8ce and p67_query_check to check for a response;
 *   if not found, it calls write_buffer_via_virtual_io and sd_cmd55_app_cmd(param_1, 0) to
 *   send an APP_CMD (likely ACMD41 or similar initialization) before decrementing a
 *   200-iteration counter. On success or timeout, it updates state at param_1+0xf6 and
 *   param_1+0x120, and calls free_heap_if_flagged_1044b898 to finalize the context.
 * @end */

bool sdhc_init_acmd41_sd2(void *param_1)

{
  short sVar1;
  uint32_t uVar2;
  int iVar3;
  uint8_t uVar4;
  uint8_t auStack_c [4];
  
  sd_ocr_new(auStack_c);
  if ((*(ushort *)((int)param_1 + 0xf2) & 1) != 0) {
    sd_ocr_set_vdd_2v7_3v6(auStack_c);
  }
  if ((*(ushort *)((int)param_1 + 0xf2) & 2) != 0) {
    sd_ocr_set_low_voltage(auStack_c, 1);
  }
  if (*(short *)((int)param_1 + 0xf4) == 1) {
    sd_ocr_set_hcs(auStack_c,1);
  }
  sVar1 = 200;
  while( true ) {
    uVar2 = sd_ocr_raw_ptr((uint)auStack_c);
    iVar3 = sd_acmd41_send_op_cond((void *)(param_1),(byte *)(uVar2));
    if ((iVar3 != 0) && (iVar3 = sd_ocr_is_ready((byte *)((int)param_1 + 0x161)), iVar3 != 0)) break;
    sdhc_delay_ms(param_1,5);
    sd_cmd55_app_cmd(param_1,0);
    sVar1 = sVar1 + -1;
    if (sVar1 == 0) {
LAB_1044a144:
      if (sVar1 == 0) {
        *(uint32_t *)((int)param_1 + 0x120) = 3;
      }
      sd_ocr_delete(auStack_c,2);
      return sVar1 != 0;
    }
  }
  uVar4 = sd_ocr_is_sdhc((byte *)((int)param_1 + 0x161));
  *(uint8_t *)((int)param_1 + 0xf6) = uVar4;
  goto LAB_1044a144;
}

/* @k10d query_value_if_flag_set @ 0x1044a16e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns a value from a helper only if a preceding check function returns non-zero.
 * summary:
 *   The function calls sdhc_send_command_209 with the input pointer. If that call returns
 *   0, it returns 0. Otherwise, it calls init_subobject_at_offset_0x165 with the same
 *   pointer and returns its result. This acts as a conditional wrapper or gate for the
 *   second function.
 * @end */

uint32_t sdhc_init_cmd2_read_cid(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_cmd2_all_send_cid(param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = sdhc_parse_cid_fields(param_1);
  }
  return uVar2;
}

/* @k10d sd_cmd3_get_rca @ 0x1044a190
 * name: verified (structural evidence: decomp: FUN_10448098 (command word 0x31a, index 3); host+0xe0 = response>>16; host+0xe0 is the CMD55 argument)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Card-init step: SD CMD3 SEND_RELATIVE_ADDR; stores the card's RCA (response bits 31:16)
 *   at host+0xe0.
 * summary:
 *   VERIFIED: decomp: sd_cmd12_stop_transfer (command word 0x31a, index 3); host+0xe0 =
 *   response>>16; host+0xe0 is the CMD55 argument
 * @end */

bool sd_cmd3_get_rca(void *param_1)

{
  uint32_t ret;
  
  ret = sdhc_send_cmd3_send_rca(param_1);
  if (ret != 0) {
    *(short *)((int)param_1 + 0xe0) = (short)((uint)*(uint32_t *)((int)param_1 + 0x3b4) >> 0x10);
  }
  return ret != 0;
}

/* @k10d dispatch_on_short_field @ 0x1044a1bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper with a 16-bit field at offset 0xe0 and conditionally calls a second
 *   helper.
 * summary:
 *   Reads a ushort from param_1+0xe0 and passes it to sdhc_send_command_0x909. If that call
 *   returns non-zero, it calls copy_two_fields_from_offset_0x17d and returns its result;
 *   otherwise returns 0. The specific subsystem is not identifiable from the available
 *   information.
 * @end */

uint32_t sdhc_init_cmd9_read_csd(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_send_cmd9_send_csd(param_1,(uint)*(ushort *)((int)param_1 + 0xe0));
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = sdhc_parse_csd_capacity_clock(param_1);
  }
  return uVar2;
}

/* @k10d build_substep_371a @ 0x1044a1e2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed sd_read_scr_register)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Issues SD CMD55/ACMD51 to read the 8-byte SCR register from the card.
 * summary:
 *   Calls sd_cmd55_app_cmd with the RCA stored at param_1+0xe0 to prefix the application
 *   command. If that succeeds, it obtains a buffer pointer from module_method_beac_stub and
 *   calls sd_acmd51_read_scr to fetch the SCR data. Returns 1 on success, 0 otherwise.
 * @end */

uint32_t sdhc_init_acmd51_read_scr(void *param_1)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t uVar3;
  
  iVar1 = sd_cmd55_app_cmd(param_1,(uint)*(ushort *)((int)param_1 + 0xe0));
  uVar3 = 0;
  if (iVar1 != 0) {
    puVar2 = (uint32_t *)sd_scr_raw_ptr((int)param_1 + 0x175);
    iVar1 = sd_acmd51_read_scr(param_1,puVar2);
    if (iVar1 != 0) {
      uVar3 = 1;
    }
  }
  return uVar3;
}

/* @k10d sd_send_acmd_after_app_cmd @ 0x1044a222
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends an SD card ACMD by first issuing APP_CMD with the card's RCA, then calling a
 *   follow-up command routine.
 * summary:
 *   Reads a 16-bit value from offset 0xe0 of the SD card context structure and passes it to
 *   sd_cmd55_app_cmd. If that succeeds, it calls sdhc_check_card_present with the context
 *   and argument 1. Returns 1 if both calls succeed, otherwise 0. The specific ACMD number
 *   is determined by the unknown callee sdhc_check_card_present.
 * @end */

uint32_t sdhc_init_acmd42_set_cd(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sd_cmd55_app_cmd(param_1,(uint)*(ushort *)((int)param_1 + 0xe0));
  uVar2 = 0;
  if ((iVar1 != 0) && (iVar1 = sd_acmd42_set_clr_cd(param_1,1), iVar1 != 0)) {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d send_sd_acmd_after_app_cmd @ 0x1044a256
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Sends an SD card ACMD following a successful APP_CMD (CMD55) and updates a status field
 *   on failure.
 * summary:
 *   The function first calls sd_cmd55_app_cmd with the RCA stored at offset 0xe0 in the
 *   context object. If that succeeds, it initializes a local buffer via
 *   alloc_and_init_65_byte_buffer, obtains a pointer from return_r4_passthrough_1044b752,
 *   and calls sdhc_read_single_block to issue the subsequent ACMD. It then checks a
 *   condition via get_value_if_flag_set_1044b784 and calls free_if_flag_set_1044b716 with
 *   argument 2. If the overall operation fails, it writes the value 4 to offset 0x120 of
 *   the context object. The specific ACMD number is not visible in the pseudocode.
 * @end */

int32_t sdhc_init_acmd13_sd_status(void *param_1)

{
  int iVar1;
  uint32_t *puVar2;
  short sVar3;
  int iVar4;
  uint8_t auStack_49 [65];
  
  iVar1 = sd_cmd55_app_cmd(param_1,(uint)*(ushort *)((int)param_1 + 0xe0));
  iVar4 = 0;
  if (iVar1 != 0) {
    sd_status_new(auStack_49);
    puVar2 = (uint32_t *)sd_status_raw_data((uint)auStack_49);
    iVar1 = sd_acmd13_read_sd_status(param_1,puVar2);
    if ((iVar1 != 0) && (sVar3 = sd_status_get_card_type(auStack_49), sVar3 == 0)) {
      iVar4 = 1;
    }
    sd_status_delete(auStack_49,2);
  }
  if (iVar4 == 0) {
    *(uint32_t *)((int)param_1 + 0x120) = 4;
  }
  return iVar4;
}

/* @k10d sd_select_bus_width @ 0x1044a2cc
 * name: verified (structural evidence: decomp: bit2 -> ACMD6(2) + host control bit 1 set; else bit0 -> ACMD6(0) + bit cleared; returns 0 if the card reports neither)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Card-init step: picks the data bus width from the SCR SD_BUS_WIDTHS nibble (SCR byte 1
 *   low nibble: bit 2 = 4-bit supported, bit 0 = 1-bit); sends CMD55+ACMD6 and sets the
 *   host's 4-bit mode bit to match.
 * summary:
 *   VERIFIED: decomp: bit2 -> ACMD6(2) + host control bit 1 set; else bit0 -> ACMD6(0) +
 *   bit cleared; returns 0 if the card reports neither
 * @end */

uint32_t sd_select_bus_width(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sd_scr_supports_4bit((char *)((int)param_1 + 0x175));
  uVar2 = 0;
  if (iVar1 == 0) {
    iVar1 = sd_scr_supports_1bit((char *)((int)param_1 + 0x175));
    if (((iVar1 != 0) &&
        (iVar1 = sd_cmd55_app_cmd(param_1,(uint)*(ushort *)((int)param_1 + 0xe0)), iVar1 != 0)) &&
       (iVar1 = sd_acmd6_set_bus_width(param_1,0), iVar1 != 0)) {
      sdhc_set_data_width((SdhcRegs *)(void *)(uintptr_t)((uint32_t *)(*(uint32_t *)((int)param_1 + 0x110))),(byte)(0));
      uVar2 = 1;
    }
  }
  else {
    iVar1 = sd_cmd55_app_cmd(param_1,(uint)*(ushort *)((int)param_1 + 0xe0));
    if ((iVar1 != 0) && (iVar1 = sd_acmd6_set_bus_width(param_1,2), iVar1 != 0)) {
      sdhc_set_data_width((SdhcRegs *)(void *)(uintptr_t)((uint32_t *)(*(uint32_t *)((int)param_1 + 0x110))),(byte)(2));
      uVar2 = 1;
    }
  }
  return uVar2;
}

/* @k10d build_substep_lens_query @ 0x1044a368
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_body_control_status)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Queries body control chip status via sdhc_read_one_block and sets a ready flag if
 *   specific bit patterns are detected.
 * summary:
 *   The function first checks a condition at param_1+0x175 and a flag at param_1+0xf7. If
 *   valid, it calls sdhc_read_one_block three times with arguments 0, 1, and 0x80000001,
 *   storing results in a local buffer. It inspects bits 24-27 of the result (checking they
 *   are not 0xf) and bit 17 (0x20000). If conditions are met, it sets param_1+0xf8 to 1.
 *   Finally, it returns 1 if the flag is not set, or calls check_three_conditions_on_object
 *   if it is.
 * @end */

uint32_t sdhc_init_cmd6_high_speed(void *param_1)

{
  struct {
    uint32_t uStack_48;
    uint32_t uStack_44;
    uint32_t uStack_40;
    uint uStack_3c;
    uint uStack_38;
    uint32_t uStack_34;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    uint32_t uStack_28;
    uint32_t uStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_48;
  int iVar1;
  uint32_t uVar2;
  iVar1 = sd_scr_get_sd_spec((byte *)((int)param_1 + 0x175));
  if ((0 < iVar1) && (*(char *)((int)param_1 + 0xf7) != '\0')) {
    _cfg_48.uStack_48 = 0;
    _cfg_48.uStack_44 = 0;
    _cfg_48.uStack_40 = 0;
    _cfg_48.uStack_3c = 0;
    _cfg_48.uStack_38 = 0;
    _cfg_48.uStack_34 = 0;
    _cfg_48.uStack_30 = 0;
    _cfg_48.uStack_2c = 0;
    _cfg_48.uStack_28 = 0;
    _cfg_48.uStack_24 = 0;
    _cfg_48.uStack_20 = 0;
    _cfg_48.uStack_1c = 0;
    _cfg_48.uStack_18 = 0;
    _cfg_48.uStack_14 = 0;
    _cfg_48.uStack_10 = 0;
    _cfg_48.uStack_c = 0;
    iVar1 = sdhc_send_cmd6_switch_func(param_1,0,&_cfg_48.uStack_48);
    if (((iVar1 != 0) &&
        ((((_cfg_48.uStack_38 & 0xfffffff) >> 0x18 != 0xf && ((_cfg_48.uStack_3c & 0x20000) != 0)) &&
         (iVar1 = sdhc_send_cmd6_switch_func(param_1,1,&_cfg_48.uStack_48), iVar1 != 0)))) &&
       ((((_cfg_48.uStack_38 & 0xfffffff) >> 0x18 != 0xf &&
         (iVar1 = sdhc_send_cmd6_switch_func(param_1,0x80000001/*SDRAM*/,&_cfg_48.uStack_48), iVar1 != 0)) &&
        ((_cfg_48.uStack_38 & 0xfffffff) >> 0x18 != 0xf)))) {
      *(uint8_t *)((int)param_1 + 0xf8) = 1;
    }
  }
  if (*(char *)((int)param_1 + 0xf8) == '\0') {
    uVar2 = 1;
  }
  else {
    uVar2 = sdhc_reread_csd_deselect_reselect(param_1);
  }
  return uVar2;
}

/* @k10d copy_two_fields_from_offset_0x17d @ 0x1044a47a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Reads two 32-bit values from param_1+0x17d via two helper calls and stores them at
 *   param_1+0x14 and param_1+0xec.
 * summary:
 *   The function takes a pointer param_1, calls compute_sensor_pixel_count and
 *   compute_scaled_lookup_value with the address param_1+0x17d, and writes the returned
 *   32-bit values into offsets 0x14 and 0xec of the same object. It always returns 1. The
 *   callees are unnamed, so the specific data being copied is unknown.
 * @end */

uint32_t sdhc_parse_csd_capacity_clock(void *param_1)

{
  uint32_t uVar1;
  
  uVar1 = sd_csd_get_sector_count((char *)((int)param_1 + 0x17d));
  *(uint32_t *)((int)param_1 + 0x14) = uVar1;
  uVar1 = sd_csd_get_max_clock_khz((char *)((int)param_1 + 0x17d));
  *(uint32_t *)((int)param_1 + 0xec) = uVar1;
  return 1;
}

/* @k10d init_subobject_at_offset_0x165 @ 0x1044a4ac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object located at offset 0x165 within the structure pointed to by
 *   param_1.
 * summary:
 *   The function calculates the address of a sub-structure at offset 0x165 (357 bytes) from
 *   the base pointer param_1. It then calls three consecutive initialization or setup
 *   functions (read_first_byte_1044ba24, compute_value_from_high_nibble,
 *   get_low_three_bits) on this sub-object. Finally, it returns 1, likely indicating
 *   success. The specific subsystem is not identifiable from the provided information.
 * @end */

uint32_t sdhc_parse_cid_fields(void *param_1)

{
  uint8_t *puVar1;
  
  puVar1 = (uint8_t *)param_1 + 0x165;
  sd_cid_get_mid(puVar1);
  sd_cid_get_mfg_year((int)puVar1);
  sd_cid_get_mfg_month((int)puVar1);
  return 1;
}

/* @k10d check_three_conditions_on_object @ 0x1044a4dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns 1 if three sequential checks on the input object all succeed, otherwise 0.
 * summary:
 *   The function calls sdhc_select_card with the object and 0, then
 *   dispatch_on_short_field, then sdhc_select_card again with a value from offset 0xe0 of
 *   the object. It returns 1 only if all three calls return non-zero. The specific
 *   subsystem is not identifiable from the available information.
 * @end */

uint32_t sdhc_reread_csd_deselect_reselect(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = sdhc_select_card(param_1,0);
  uVar2 = 0;
  if (((iVar1 != 0) && (iVar1 = sdhc_init_cmd9_read_csd(param_1), iVar1 != 0)) &&
     (iVar1 = sdhc_select_card(param_1,*(uint16_t *)((int)param_1 + 0xe0)), iVar1 != 0)) {
    uVar2 = 1;
  }
  return uVar2;
}
