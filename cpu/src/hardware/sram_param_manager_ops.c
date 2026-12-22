/* SramParamManagerOps (134 flat C SRAM parameter manager helpers) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sram_param_manager_ops.h"

/* @k10d sram_FUN_100f04fc @ 0x100f04fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 354 bytes)
 * unit: 001_sram_param_manager (address-natural: after sram_write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int sram_FUN_100f04fc(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  code *pcVar5;
  int iStack_10;
  
  sram_FUN_100f0742();
  iVar1 = sram_FUN_100f07dc();
  iVar3 = 8;
  sram_FUN_100f0742();
  pcVar5 = (code *)0x10010000/*ROM: flash past the boot block*/;
  do {
    iVar2 = sram_FUN_100f065e((int)(pcVar5), (uint32_t)(0x8000));
    if (iVar2 != 0) break;
    pcVar5 = (code *)((int)pcVar5 + 0x10000);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x16);
  if (iVar1 == 1) {
    if (iVar2 != 0) {
      iVar1 = (*(code *)0x80000292/*SDRAM*/)();
      return iVar1;
    }
    iVar1 = 0x10100000/*ROM*/;
    iStack_10 = 0x17;
    do {
      if (iStack_10 == 0x86) {
        iVar4 = 0;
        iVar3 = iVar1;
        do {
          iVar2 = sram_FUN_100f065e((int)(iVar3), (uint32_t)(0x1000));
          if (iVar2 != 0) break;
          iVar3 = iVar3 + 0x2000;
          iVar4 = iVar4 + 1;
        } while (iVar4 < 8);
      }
      else if (iStack_10 == 0x85) {
        iVar2 = 0;
      }
      else {
        iVar2 = sram_FUN_100f065e((int)(iVar1), (uint32_t)(0x8000));
      }
      if (iVar2 != 0) break;
      iVar1 = iVar1 + 0x10000;
      iStack_10 = iStack_10 + 1;
    } while (iStack_10 < 0x87);
  }
  else {
    if (iVar2 != 0) goto LAB_100f0652;
    iVar3 = 0x10100000/*ROM*/;
    iVar1 = 0x17;
    do {
      if (iVar1 == 0x85) {
        iVar2 = 0;
      }
      else {
        iVar2 = sram_FUN_100f065e((int)(iVar3), (uint32_t)(0x8000));
      }
      if (iVar2 != 0) break;
      iVar3 = iVar3 + 0x10000;
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x87);
  }
  if ((((iVar2 == 0) && (iVar2 = sram_FUN_100f065e((int)(0x10000000/*ROM*/), (uint32_t)(0x1000)), iVar2 == 0)) &&
      (iVar2 = sram_FUN_100f065e((int)(0x10002000/*ROM*/), (uint32_t)(0x1000)), iVar2 == 0)) &&
     (iVar2 = sram_FUN_100f065e((int)(0x10004000/*ROM*/), (uint32_t)(0x1000)), iVar2 == 0)) {
    pcVar5 = (code *)initialize_rtos_kernel;
    iVar1 = 4;
    do {
      iVar2 = sram_FUN_100f065e((int)(pcVar5), (uint32_t)(0x1000));
      if (iVar2 != 0) break;
      pcVar5 = (code *)((int)pcVar5 + 0x2000);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 8);
    if (iVar2 == 0) {
      iVar2 = sram_FUN_100f065e((int)(0x100f0000/*ROM: flash sector*/), (uint32_t)(0x8000));
    }
  }
LAB_100f0652:
  sram_FUN_100f0742();
  return iVar2;
}

/* @k10d sram_FUN_100f065e @ 0x100f065e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 84 bytes)
 * unit: 001_sram_param_manager (address-natural: after sram_write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int sram_FUN_100f065e(int param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = _DAT_800042c0/*SDRAM*/ + ((param_1 + -0x10000000/*ROM*/) - (param_1 + -0x10000000/*ROM*/ >> 0x1f) & 0xfffffffeU);
  iVar1 = sram_FUN_100f06b2((int)(param_1), (int)(iVar2), (uint)(param_2));
  if (((iVar1 == 3) && (iVar1 = sram_FUN_100f06d6((uint32_t)(param_1)), iVar1 == 0)) &&
     (iVar1 = sram_FUN_100f06f6((int)(param_1), (int)(iVar2), (uint)(param_2)), iVar1 == 0)) {
    iVar1 = sram_FUN_100f06b2((int)(param_1), (int)(iVar2), (uint)(param_2));
  }
  return iVar1;
}

/* @k10d sram_FUN_100f06b2 @ 0x100f06b2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 001_sram_param_manager (address-natural: after sram_write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t sram_FUN_100f06b2(int param_1,int param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (param_3 != 0) {
    iVar1 = 0;
    do {
      if (*(short *)(iVar1 + param_1) != *(short *)(iVar1 + param_2)) {
        return 3;
      }
      uVar2 = uVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (uVar2 < param_3);
  }
  return 0;
}

/* @k10d sram_FUN_100f06d6 @ 0x100f06d6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 001_sram_param_manager (address-natural: after sram_write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool sram_FUN_100f06d6(uint32_t param_1)

{
  int iVar1;
  
  sram_FUN_100f074e((uint16_t *)param_1);
  iVar1 = sram_FUN_100f078c((ushort *)(param_1), (ushort)(0xffff));
  return iVar1 == 0;
}

/* @k10d sram_FUN_100f06f6 @ 0x100f06f6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 76 bytes)
 * unit: 001_sram_param_manager (address-natural: after sram_write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t sram_FUN_100f06f6(int param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (param_3 != 0) {
    iVar2 = 0;
    do {
      sram_FUN_100f0770((uint16_t *)(param_1 + iVar2), (uint16_t)(*(uint16_t *)(param_2 + iVar2)));
      iVar1 = sram_FUN_100f078c((ushort *)(param_1 + iVar2), (ushort)(*(uint16_t *)(param_2 + iVar2)));
      if (iVar1 == 0) {
        return 2;
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 2;
    } while (uVar3 < param_3);
  }
  return 0;
}

/* @k10d sram_FUN_100f0742 @ 0x100f0742
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 001_sram_param_manager (address-natural: after sram_write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void sram_FUN_100f0742(void)

{
  (*(volatile uint16_t *)0x10000aaa) = 0xf0;
  return;
}

/* @k10d sram_FUN_100f074e @ 0x100f074e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 001_sram_param_manager (address-natural: after sram_write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void sram_FUN_100f074e(uint16_t *param_1)

{
  /* Full six-cycle AMD sector erase, matching stock (0x100f074e): AA 55 80 AA 55, then 30 to sector.
   * Ghidra kept only the last write per address, dropping 80 AA 55 (same class as ramflash_800004e6). */
  (*(volatile uint16_t *)0x10000aaa) = 0xaa;
  (*(volatile uint16_t *)0x10000554) = 0x55;
  (*(volatile uint16_t *)0x10000aaa) = 0x80;
  (*(volatile uint16_t *)0x10000aaa) = 0xaa;
  (*(volatile uint16_t *)0x10000554) = 0x55;
  (*(volatile uint16_t *)param_1) = 0x30;
  return;
}

/* @k10d sram_FUN_100f0770 @ 0x100f0770
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 28 bytes)
 * unit: 001_sram_param_manager (address-natural: after sram_write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void sram_FUN_100f0770(uint16_t *param_1,uint16_t param_2)

{
  /* Full AMD word program, matching stock (0x100f0770): AA 55 A0, then data.
   * Ghidra dropped the first AA write to 0x10000aaa (same class as ramflash_80000508). */
  (*(volatile uint16_t *)0x10000aaa) = 0xaa;
  (*(volatile uint16_t *)0x10000554) = 0x55;
  (*(volatile uint16_t *)0x10000aaa) = 0xa0;
  (*(volatile uint16_t *)param_1) = param_2;
  return;
}

/* @k10d sram_FUN_100f078c @ 0x100f078c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 80 bytes)
 * unit: 001_sram_param_manager (address-natural: after sram_write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t sram_FUN_100f078c(volatile ushort *param_1,ushort param_2)

{
  uint32_t uVar1;
  uint16_t uStack_a;
  
  uVar1 = 1;
  do {
    uStack_a = *param_1;
    if ((uStack_a & 0x80) == (param_2 & 0x80)) {
      uStack_a = 0;
      break;
    }
  } while ((uStack_a & 0x20) == 0);
  if (((uStack_a & 0x20) != 0) && ((*param_1 & 0x80) != (param_2 & 0x80))) {
    sram_FUN_100f0742();
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d sram_FUN_100f07dc @ 0x100f07dc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 40 bytes)
 * unit: 001_sram_param_manager (address-natural: after sram_write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint16_t sram_FUN_100f07dc(void)

{
  /* Full AMD autoselect entry + CFI query, matching stock (0x100f07dc): AA 55 90, then 98.
   * Ghidra dropped the first AA write to 0x10000aaa (same class as ramflash_800005e4). */
  (*(volatile uint16_t *)0x10000aaa) = 0xaa;
  (*(volatile uint16_t *)0x10000554) = 0x55;
  (*(volatile uint16_t *)0x10000aaa) = 0x90;
  (*(volatile uint16_t *)0x100000aa) = 0x98;
  return (*(volatile uint16_t *)0x1000009e);
}

/* @k10d sram_calculate_exposure_time_us @ 0x100f0f80
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Computes a shutter or exposure duration in microseconds from two indexed parameters in
 *   a global state word.
 * summary:
 *   Reads two 4-bit fields from _DAT_800480a0 (bits 24-27 and 28-31). The first index
 *   selects a base time from a local table of values ranging from 10 to 80 (likely
 *   milliseconds or a scaled unit), and the second index selects a multiplier from a table
 *   of 10, 100, 1000, and 10000. The product is clamped to a maximum of 25000 and stored as
 *   a short in the output parameter. Returns 0 on success or -1 if the indices are out of
 *   range (first > 15 or second >= 4). The table values and multipliers suggest a
 *   conversion from exposure value steps to time units, consistent with AE/shutter timing
 *   calculations.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_calculate_exposure_time_us(uint16_t *param_1)

{
  uint uVar1;
  uint uVar2;
  uint32_t uVar3;
  ushort auStack_2c [20];
  
  auStack_2c[1] = 10;
  auStack_2c[2] = 0xc;
  auStack_2c[3] = 0xd;
  auStack_2c[4] = 0xf;
  auStack_2c[5] = 0x14;
  auStack_2c[6] = 0x19;
  auStack_2c[7] = 0x1e;
  auStack_2c[8] = 0x23;
  auStack_2c[9] = 0x28;
  auStack_2c[10] = 0x2d;
  auStack_2c[0xb] = 0x32;
  auStack_2c[0xc] = 0x37;
  auStack_2c[0xd] = 0x3c;
  auStack_2c[0xe] = 0x46;
  auStack_2c[0xf] = 0x50;
  auStack_2c[0x11] = 100;
  auStack_2c[0x12] = 1000;
  auStack_2c[0x10] = 10;
  auStack_2c[0x13] = 10000;
  uVar1 = (int)((_DAT_800480a0/*SDRAM*/ >> 0x18) << 0x19) >> 0x1c & 0xff;
  if ((uVar1 == 0) || (0xf < uVar1)) {
    uVar3 = 0xffffffff;
  }
  else {
    uVar2 = (int)((_DAT_800480a0/*SDRAM*/ >> 0x18) << 0x1d) >> 0x1d & 0xff;
    if (uVar2 < 4) {
      uVar1 = (uint)auStack_2c[uVar1] * (uint)auStack_2c[uVar2 + 0x10];
      if (24999 < uVar1) {
        uVar1 = 25000;
      }
      *param_1 = (short)uVar1;
      uVar3 = 0;
    }
    else {
      uVar3 = 0xffffffff;
    }
  }
  return uVar3;
}

/* @k10d sram_call_four_init_helpers @ 0x100f1862
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes four helper functions with fixed integer arguments in sequence.
 * summary:
 *   The function makes five sequential calls to four distinct helpers:
 *   sram_set_bit_2_in_dat_800482d4_100f1ec6(1), sram_set_bit1_in_dat_800482d4_100f1eec(1),
 *   sram_set_status_code_based_on_checks(0), and sram_store_halfword_at_dat_offset called twice with
 *   arguments 2 and 1. No local state is modified or returned. The specific roles of the
 *   callees are unknown, so the overall subsystem cannot be determined.
 * @end */

void sram_call_four_init_helpers(void)

{
  sram_set_bit_2_in_dat_800482d4_100f1ec6(1);
  sram_set_bit1_in_dat_800482d4_100f1eec(1);
  sram_set_status_code_based_on_checks(0);
  sram_store_halfword_at_dat_offset(2);
  sram_store_halfword_at_dat_offset(1);
  return;
}

/* @k10d sram_call_function_pointer_and_delay @ 0x100f0bf2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a function pointer with a normalized 0/1 argument, then calls a helper with a
 *   constant 200.
 * summary:
 *   The function normalizes param_1 to either 0 or 1 and passes it to the function pointer
 *   stored at DAT_800482d8. It then unconditionally calls sram_set_flag_and_halt with the
 *   constant argument 200. The specific roles of the function pointer and the helper are
 *   not determinable from the provided context.
 * @end */

void sram_call_function_pointer_and_delay(int handler_flag)

{
  if (handler_flag == 0) {
    (*_DAT_800482d8)(0);
  }
  else {
    (*_DAT_800482d8)(1);
  }
  sram_set_flag_and_halt(200);
  return;
}

/* @k10d sram_call_handler_with_two_state_toggles @ 0x100f170c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a handler function between two calls to a state-setting function with arguments
 *   0 and 1.
 * summary:
 *   The function calls sram_set_bit_2_in_dat_800482d4_100f1d40 with argument 0, then calls
 *   sram_select_divisor_for_limit with the input parameter, and finally calls
 *   sram_set_bit_2_in_dat_800482d4_100f1d40 with argument 1. This pattern suggests setting a
 *   state to 0, performing an operation, and then setting the state to 1, possibly for
 *   disabling/enabling interrupts or a similar mechanism. The specific roles of the callees
 *   are unknown.
 * @end */

void sram_call_handler_with_two_state_toggles(uint32_t handler_arg)

{
  sram_set_bit_2_in_dat_800482d4_100f1d40(0);
  sram_select_divisor_for_limit(handler_arg);
  sram_set_bit_2_in_dat_800482d4_100f1d40(1);
  return;
}

/* @k10d sram_call_helper_with_0x80 @ 0x100f17f6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the constant argument 0x80.
 * summary:
 *   This function is a thin wrapper that invokes sram_store_halfword_at_dat_offset with the
 *   immediate value 0x80. It has no other logic, local variables, or side effects beyond
 *   the call. The role of sram_store_halfword_at_dat_offset is unknown, so the specific
 *   subsystem cannot be determined.
 * @end */

void sram_call_helper_with_0x80(void)

{
  sram_store_halfword_at_dat_offset(0x80);
  return;
}

/* @k10d sram_call_helper_with_256 @ 0x100f17ea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a single helper function with the constant argument 0x100.
 * summary:
 *   This function is a thin wrapper that invokes sram_store_halfword_at_dat_offset with the
 *   immediate value 0x100 (256). It performs no other operations and returns immediately.
 *   The specific role of the callee is unknown, so the behavior is described mechanically.
 * @end */

void sram_call_helper_with_256(void)
{
  sram_store_halfword_at_dat_offset(0x100);
  return;
}

/* @k10d sram_call_helper_with_zero_arg_100f19a0 @ 0x100f19a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls sram_get_value_from_struct_by_index with argument 0 and returns its result.
 * summary:
 *   A one-line wrapper that invokes sram_get_value_from_struct_by_index passing 0 and returns
 *   the callee's return value in r4. No other operations, globals, or side effects are
 *   visible. The role of sram_get_value_from_struct_by_index is unknown, so the wrapper's
 *   subsystem cannot be determined.
 * @end */

uint32_t sram_call_helper_with_zero_arg_100f19a0(void)

{
  uint32_t param_value;

  param_value = sram_get_value_from_struct_by_index(0);
  return param_value;
}

/* @k10d sram_call_subroutine_twelve_times @ 0x100f0f1c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes sram_get_sram_field_at_offset_0x20 twelve times in a loop.
 * summary:
 *   The function executes a do-while loop that runs three times, calling
 *   sram_get_sram_field_at_offset_0x20 four times per iteration for a total of twelve calls. It
 *   returns 0 upon completion. The specific role of sram_get_sram_field_at_offset_0x20 is
 *   unknown, so the overall purpose cannot be determined beyond the repetition pattern.
 * @end */

uint32_t sram_call_subroutine_twelve_times(void)

{
  int remaining;

  remaining = 3;
  do {
    sram_get_sram_field_at_offset_0x20();
    sram_get_sram_field_at_offset_0x20();
    sram_get_sram_field_at_offset_0x20();
    sram_get_sram_field_at_offset_0x20();
    remaining--;
  } while (-1 < remaining);
  return 0;
}

/* @k10d sram_call_two_helpers_with_one @ 0x100f1854
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, each passing the constant 1 as an argument.
 * summary:
 *   The function makes two sequential calls: sram_set_bit1_in_dat_800482d4_100f1eec(1) followed
 *   by sram_store_halfword_at_dat_offset(1). It has no local variables, no return value, and no
 *   other logic. The specific roles of the callees are unknown, so the camera subsystem
 *   cannot be determined.
 * @end */

void sram_call_two_helpers_with_one(void)

{
  sram_set_bit1_in_dat_800482d4_100f1eec(1);
  sram_store_halfword_at_dat_offset(1);
}

/* @k10d sram_call_two_init_helpers_100f1800 @ 0x100f1800
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with fixed arguments 1 and 0x40.
 * summary:
 *   The function makes two sequential calls: sram_set_bit_2_in_dat_800482d4_100f1ec6 with
 *   argument 1, then sram_store_halfword_at_dat_offset with argument 0x40. No local state is
 *   modified and no return value is produced. The specific subsystem roles of the callees
 *   are not established from the provided information.
 * @end */

void sram_call_two_init_helpers_100f1800(void)

{
  // First init helper, fixed argument 1 (sets bit 2 of the word at 0x800482d4).
  sram_set_bit_2_in_dat_800482d4_100f1ec6(1);
  // Second init helper, fixed argument 0x40 (stored halfword).
  sram_store_halfword_at_dat_offset(0x40);
  return;
}

/* @k10d sram_call_two_init_helpers_100f180e @ 0x100f180e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with fixed arguments 1 and 0x20.
 * summary:
 *   The function makes two sequential calls: sram_set_bit_2_in_dat_800482d4_100f1ec6(1) and
 *   sram_store_halfword_at_dat_offset(0x20). No local state is modified and no return value is
 *   used. The specific roles of the callees are unknown, so the behavior is described
 *   mechanically as invoking two initialization-like helpers with constant parameters.
 * @end */

void sram_call_two_init_helpers_100f180e(void)

{
  // Invoke the two SRAM-parameter init helpers with their fixed constants (1, then 0x20).
  sram_set_bit_2_in_dat_800482d4_100f1ec6(1);
  sram_store_halfword_at_dat_offset(0x20);
  return;
}

/* @k10d sram_call_two_init_helpers_100f181c @ 0x100f181c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with fixed arguments 1 and 0x10.
 * summary:
 *   The function makes two sequential calls: sram_set_bit_2_in_dat_800482d4_100f1ec6(1) and
 *   sram_store_halfword_at_dat_offset(0x10). No local state is modified and no return value is
 *   used. The specific roles of the callees are unknown, so the behavior is described
 *   mechanically as invoking two initialization or configuration routines with constant
 *   parameters.
 * @end */

void sram_call_two_init_helpers_100f181c(void)

{
  // Set bit 2 of the DAT word at 0x800482d4, then store halfword 0x10 at the DAT offset.
  sram_set_bit_2_in_dat_800482d4_100f1ec6(1);
  sram_store_halfword_at_dat_offset(0x10);
  return;
}

/* @k10d sram_call_two_init_helpers_100f182a @ 0x100f182a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with fixed arguments 1 and 8.
 * summary:
 *   The function makes two sequential calls: sram_set_bit1_in_dat_800482d4_100f1eec(1) and
 *   sram_store_halfword_at_dat_offset(8). No local state is modified and no return value is
 *   used. The specific roles of the callees are unknown, so the behavior is described
 *   mechanically as invoking two initialization or configuration routines with constant
 *   parameters.
 * @end */

void sram_call_two_init_helpers_100f182a(void)

{
  sram_set_bit1_in_dat_800482d4_100f1eec(1);
  sram_store_halfword_at_dat_offset(8);
  return;
}

/* @k10d sram_call_two_init_helpers_100f1838 @ 0x100f1838
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with fixed integer arguments 1 and 4.
 * summary:
 *   The function makes two sequential calls: sram_set_bit1_in_dat_800482d4_100f1eec with
 *   argument 1 and sram_store_halfword_at_dat_offset with argument 4. No local state is modified
 *   and no return value is produced. The specific roles of the callees are unknown, so the
 *   subsystem cannot be determined.
 * @end */

void sram_call_two_init_helpers_100f1838(void)

{
  sram_set_bit1_in_dat_800482d4_100f1eec(1);
  sram_store_halfword_at_dat_offset(4);
  return;
}

/* @k10d sram_call_two_init_routines_100f1846 @ 0x100f1846
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions with constant arguments 1 and 2 in sequence.
 * summary:
 *   The function has no local logic and simply calls sram_set_bit1_in_dat_800482d4_100f1eec with
 *   argument 1, then calls sram_store_halfword_at_dat_offset with argument 2. The roles of the
 *   callees are unknown, so the specific subsystem cannot be determined. It is called from
 *   sram_dispatch_nine_bit_flags.
 * @end */

void sram_call_two_init_routines_100f1846(void)

{
  /* Init step 1: constant argument 1 (loaded into r4 in the call's delay slot). */
  sram_set_bit1_in_dat_800482d4_100f1eec(1);
  /* Init step 2: constant argument 2 (loaded into r4 in the call's delay slot). */
  sram_store_halfword_at_dat_offset(2);
  return;
}

/* @k10d sram_check_and_apply_param_if_idle @ 0x100f0c8a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks two status functions and calls a third with param_3 if both return zero,
 *   returning 0 on success or -1 on failure.
 * summary:
 *   The function first calls sram_set_bit_2_in_dat_800482d4_100f1d40(1), likely to disable
 *   interrupts or enter a critical section. It then checks the return value of
 *   sram_wait_for_event_and_acknowledge(param_1). If that is zero, it checks
 *   sram_poll_status_until_bit_set(). If both are zero, it calls
 *   sram_fill_buffer_with_repeated_word(param_3) and sets the return value to 0. Finally, it
 *   calls sram_set_bit_2_in_dat_800482d4_100f1d40(0) to restore the previous state and returns
 *   the result.
 * @end */

uint32_t sram_check_and_apply_param_if_idle(uint32_t event_id, uint32_t unused_param, uint32_t fill_word)

{
  int status;
  uint32_t result;

  sram_set_bit_2_in_dat_800482d4_100f1d40(1);
  status = sram_wait_for_event_and_acknowledge(event_id);
  result = 0xffffffff;
  if ((status == 0) && (status = sram_poll_status_until_bit_set(), status == 0)) {
    sram_fill_buffer_with_repeated_word(fill_word);
    result = 0;
  }
  sram_set_bit_2_in_dat_800482d4_100f1d40(0);
  return result;
}

/* @k10d sram_check_and_clear_error_flags @ 0x100f14f6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status word for specific error bits and clears a related flag if the check
 *   passes.
 * summary:
 *   First calls sram_test_bit_16_of_status_word to check a condition. If non-zero, it enters a
 *   loop (max 2 iterations) that calls sram_check_two_status_flags with constant 0x2a1a. If that
 *   returns -1, it exits with error. Otherwise, it calls sram_store_value_at_dat_offset_8 with
 *   the input parameter, clears a flag via sram_dispatch_event_with_retry, and reads a status
 *   word via sram_call_helper_with_zero_arg_100f19a0. It returns an error if bits 12, 13, 14,
 *   15, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, or 31 are set in the status
 *   word (mask 0xf3f0000), otherwise returns success.
 * @end */

uint32_t sram_check_and_clear_error_flags(int clear_flag)

{
  int status_result;
  uint status_word;
  char retry_count;
  bool retry_again;

  status_result = sram_test_bit_16_of_status_word();
  if (status_result != 0) {
    retry_count = '\x01';
    do {
      status_result = sram_check_two_status_flags(0x2a1a);
      if (status_result != -1) {
        sram_store_value_at_dat_offset_8(clear_flag != 0);
        sram_dispatch_event_with_retry(0x2a1a, 0);
        status_word = sram_call_helper_with_zero_arg_100f19a0();
        if ((status_word & 0xf3f0000) != 0) {
          return 0xffffffff;
        }
        return 0;
      }
      retry_again = retry_count != '\0';
      retry_count = retry_count + -1;
    } while (retry_again);
  }
  return 0xffffffff;
}

/* @k10d sram_check_and_init_state_flag @ 0x100f10b8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks bit 1 of a global state flag and conditionally calls initialization helpers,
 *   returning a status code.
 * summary:
 *   Reads DAT_800480cc and tests bit 1. If clear, calls
 *   sram_set_bit1_in_dat_800482d4_100f1d98(0) and returns 0. If set, calls
 *   sram_poll_status_until_bit5_set and sram_wait_for_event_0x61a_once(2); if both return 0, calls
 *   sram_set_bit1_in_dat_800482d4_100f1d98(1) and returns 0. Otherwise returns -1 (0xffffffff).
 *   The specific subsystem is not identifiable from the pseudocode or callees.
 * @end */

uint32_t sram_check_and_init_state_flag(void)

{
  int check_result;
  uint32_t return_code;

  return_code = 0xffffffff;
  if ((DAT_800480cc/*SDRAM*/ & 2) == 0) {
    return_code = 0;
    sram_set_bit1_in_dat_800482d4_100f1d98(0);
  }
  else {
    check_result = sram_poll_status_until_bit5_set();
    if ((check_result == 0) && (check_result = sram_wait_for_event_0x61a_once(2), check_result == 0)) {
      sram_set_bit1_in_dat_800482d4_100f1d98(1);
      return_code = 0;
    }
  }
  return return_code;
}

/* @k10d sram_check_and_init_subsystem @ 0x100f10fe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status via sram_test_bit_16_of_status_word and initializes two components if the
 *   status is non-zero.
 * summary:
 *   Calls sram_test_bit_16_of_status_word to retrieve a status value. If the value is zero,
 *   returns -1 (0xffffffff). If non-zero, calls sram_store_value_at_dat_offset_8(0) and
 *   sram_dispatch_event_with_retry(0,0) to perform initialization, then returns 0. The specific
 *   subsystem is not identifiable from the provided callees.
 * @end */

uint32_t sram_check_and_init_subsystem(void)

{
  int status;
  uint32_t result;

  status = sram_test_bit_16_of_status_word();
  if (status == 0) {
    result = 0xffffffff;
  }
  else {
    sram_store_value_at_dat_offset_8(0);
    sram_dispatch_event_with_retry(0, 0);
    result = 0;
  }
  return result;
}

/* @k10d sram_check_bit0_of_dat_800482f0 @ 0x100f1e76
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 0 of the 32-bit value at DAT_800482d4+0x24 is set.
 * summary:
 *   Reads a 32-bit word from the SDRAM address DAT_800482d4 + 0x24 and tests its least
 *   significant bit. Returns a boolean indicating whether that bit is 1. No other side
 *   effects or callees are involved.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sram_check_bit0_of_dat_800482f0(void)

{
  uint32_t status_word = *(uint32_t *)(_DAT_800482d4 + 0x24);
  return (status_word & 1) == 1;
}

/* @k10d sram_check_bit3_after_call @ 0x100f08c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unknown helper with argument 0x14, then returns whether bit 3 of DAT_50000106
 *   is set.
 * summary:
 *   The function invokes sram_set_error_flag_and_halt with the constant 0x14 as its sole
 *   argument. It then reads the global DAT_50000106 and tests bit 3 (mask 0x8). The result
 *   of that bit test is returned as a boolean. The role of DAT_50000106 and the helper is
 *   not determinable from the provided context.
 * @end */

bool sram_check_bit3_after_call(void)

{
  sram_set_error_flag_and_halt(0x14);
  return (DAT_50000106 & 0x8) != 0;  /* bit 3 of the 0x50000106 status byte */
}

/* @k10d sram_check_bit6_after_call @ 0x100f08a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unknown function with argument 10, then returns whether bit 6 of a global flag
 *   is clear.
 * summary:
 *   The function invokes sram_set_error_flag_and_halt with the constant 10. It then reads the
 *   global variable DAT_50000107 and tests bit 6 (mask 0x40). The function returns true if
 *   that bit is 0, false otherwise. The specific role of the global flag and the callee is
 *   not determinable from the provided context.
 * @end */

bool sram_check_bit6_after_call(void)

{
  sram_set_error_flag_and_halt(10);
  /* bit 6 (0x40) of the global flag: return true when clear */
  return (DAT_50000107 & 0x40) == 0;
}

/* @k10d sram_check_five_conditions @ 0x100f0ea4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls five helper functions in sequence and returns -1 if any returns -1, otherwise 0.
 * summary:
 *   The function invokes sram_check_status_flag_once, sram_poll_status_until_bit5_set(twice),
 *   sram_check_and_clear_error_flags, sram_poll_status_with_retry_100f142a, and
 *   sram_retry_single_operation_with_status_check. It checks the return value of each call; if
 *   any call returns -1, the function immediately returns -1 (0xffffffff). If all calls
 *   succeed (return non-negative values), it returns 0. The specific roles of the callees
 *   are unknown, so the overall purpose is a generic multi-step validation or
 *   initialization sequence.
 * @end */

uint32_t sram_check_five_conditions(void)

{
  int status;
  uint32_t result;

  status = sram_check_status_flag_once();
  if ((((status == -1) || (status = sram_poll_status_until_bit5_set(), status == -1)) ||
      (status = sram_check_and_clear_error_flags(0), status == -1)) ||
     (((status = sram_poll_status_until_bit5_set(), status == -1 || (status = sram_poll_status_with_retry_100f142a(), status == -1)) ||
      (status = sram_retry_single_operation_with_status_check(), status == -1)))) {
    result = 0xffffffff;
  }
  else {
    result = 0;
  }
  return result;
}

/* @k10d sram_check_sram_block_magic @ 0x100f08e0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Verifies that a block at SDRAM offset 0x10 matches a specific magic value and contains
 *   a repeating pattern.
 * summary:
 *   The function checks if the integer at _DAT_800042c0 + 0x10 equals DAT_10000010. If so,
 *   it iterates through a number of offsets (1 or 3 based on param_1) defined in a table at
 *   0x100f2024. For each offset, it checks if the 64-bit value at that SDRAM location
 *   equals a specific pattern (DAT_10000010 in the high 32 bits and 0xffffffa5 in the low
 *   32 bits). It returns 1 if all checks pass, 0 otherwise.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_check_sram_block_magic(int param_1)

{
  uint32_t uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  
  uVar1 = 0;
  if (*(int *)(_DAT_800042c0/*SDRAM*/ + 0x10) == (int)DAT_10000010/*ROM*/) {
    uVar1 = 1;
    if (param_1 == 0) {
      iVar4 = 1;
    }
    else {
      iVar4 = 3;
    }
    if (iVar4 != 0) {
      iVar3 = 0;
      do {
        piVar2 = (int *)(*(int *)(DAT_100f2024/*ROM*/ + iVar3) * 2 + _DAT_800042c0/*SDRAM*/);
        if (*piVar2 != (int)(DAT_10000010/*ROM*/ * 0x10001)) {
          return 0;
        }
        if (piVar2[1] != -0x5aa5a55b) {
          return 0;
        }
        iVar3 = iVar3 + 4;
      } while (iVar3 < iVar4 * 4);
    }
  }
  return uVar1;
}

/* @k10d sram_check_status_bit_condition @ 0x100f1942
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

uint32_t sram_check_status_bit_condition(uint status_mask)

{
  uint status_word;
  uint32_t result;

  status_word = sram_read_byte_at_offset_0x2f();
  if ((((status_word & 6) != 0) ||
       (status_word = sram_read_word_at_dat_offset_100f1f66(), (status_word & 0x8000) != 0)) ||
      (result = 0, (status_word & status_mask) == 0)) {
    result = 0xffffffff;
  }
  return result;
}

/* @k10d sram_check_status_flag_once @ 0x100f11ea
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status value from sram_call_helper_with_zero_arg_100f19a0 for specific bits after a
 *   conditional initialization sequence.
 * summary:
 *   Calls sram_test_bit_16_of_status_word to check a precondition. If non-zero, it executes a
 *   single iteration of a loop (sVar3=1) where it calls sram_check_two_status_flags(0x71b), and
 *   if that returns non-negative, it calls sram_store_value_at_dat_offset_8 and
 *   sram_dispatch_event_with_retry before reading a value from
 *   sram_call_helper_with_zero_arg_100f19a0. It returns 0 if the read value has none of the bits
 *   0xf3f0000 set, otherwise it returns -1. The specific subsystem is not identifiable from
 *   the provided callees.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_check_status_flag_once(void)

{
  int flag_result;
  uint status_word;
  short retry_count;
  bool keep_polling;

  flag_result = sram_test_bit_16_of_status_word();
  if (flag_result != 0) {
    retry_count = 1;
    do {
      flag_result = sram_check_two_status_flags(0x71b);
      if (flag_result != -1) {
        sram_store_value_at_dat_offset_8(_DAT_80048098/*SDRAM*/);
        sram_dispatch_event_with_retry(0x71b, 0);
        status_word = sram_call_helper_with_zero_arg_100f19a0();
        if ((status_word & 0xf3f0000) == 0) {
          return 0;
        }
      }
      keep_polling = retry_count != 0;
      retry_count = retry_count + -1;
    } while (keep_polling);
  }
  return 0xffffffff;
}

/* @k10d sram_check_status_is_zero_100f0b4e @ 0x100f0b4e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

bool sram_check_status_is_zero_100f0b4e(void)

{
  int status_value;

  status_value = sram_check_status_then_get_value();
  return status_value == 0;
}

/* @k10d sram_check_status_then_get_value @ 0x100f0b60
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a status check function and returns a value from another function if the status
 *   is zero, otherwise returns -1.
 * summary:
 *   The function first calls sram_call_function_pointer_and_delay with argument 1. It then calls
 *   sram_run_nine_step_init_sequence to get a status code. If the status is 0, it calls and
 *   returns the result of sram_init_state_and_wait_for_ready. If the status is non-zero, it
 *   returns 0xffffffff (-1). The specific roles of the callees are unknown.
 * @end */

uint32_t sram_check_status_then_get_value(void)

{
  int init_status;
  uint32_t result;

  sram_call_function_pointer_and_delay(1);
  init_status = sram_run_nine_step_init_sequence();
  if (init_status == 0) {
    result = sram_init_state_and_wait_for_ready();
  }
  else {
    result = 0xffffffff;
  }
  return result;
}

/* @k10d sram_check_then_fetch_value @ 0x100f0e8e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a check function and returns a value from a second function if the check passes,
 *   otherwise returns -1.
 * summary:
 *   The function calls sram_retry_acquire_resource_0x31a and checks if the result is zero. If
 *   the result is zero, it calls sram_wait_for_event_then_cleanup and returns its result. If the
 *   result is non-zero, it returns 0xffffffff (-1). This pattern suggests a conditional
 *   retrieval or status check followed by data fetch.
 * @end */

uint32_t sram_check_then_fetch_value(void)

{
  int check_result;
  uint32_t result;

  check_result = sram_retry_acquire_resource_0x31a();
  if (check_result == 0) {
    result = sram_wait_for_event_then_cleanup();
  }
  else {
    result = 0xffffffff;
  }
  return result;
}

/* @k10d sram_check_two_calls_for_error @ 0x100f0e0c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls sram_check_and_init_subsystem twice and returns -1 if either call returns -1,
 *   otherwise returns 0.
 * summary:
 *   The function invokes sram_check_and_init_subsystem sequentially. If the first call returns
 *   -1, it immediately returns -1. Otherwise, it calls sram_check_and_init_subsystem again; if
 *   this second call returns -1, it returns -1. If both calls succeed (return non-negative
 *   values), it returns 0. This pattern suggests a validation or readiness check requiring
 *   two successful operations.
 * @end */

uint32_t sram_check_two_calls_for_error(void)

{
  int subsystem_status;

  subsystem_status = sram_check_and_init_subsystem();
  if (subsystem_status == -1) {
    return 0xffffffff;
  }
  subsystem_status = sram_check_and_init_subsystem();
  if (subsystem_status == -1) {
    return 0xffffffff;
  }
  return 0;
}

/* @k10d sram_check_two_conditions_sequentially @ 0x100f1098
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

uint32_t sram_check_two_conditions_sequentially(void)

{
  int poll_result;
  uint32_t result;

  poll_result = sram_poll_status_until_bit5_set();
  if (poll_result == -1) {
    result = 0xffffffff;
  }
  else {
    poll_result = sram_poll_status_word_twice();
    if (poll_result == -1) {
      result = 0xffffffff;
    }
    else {
      result = 0;
    }
  }
  return result;
}

/* @k10d sram_check_two_status_flags @ 0x100f196a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

uint32_t sram_check_two_status_flags(uint flag_mask)

{
  int bit_result;
  uint32_t result;

  bit_result = sram_check_bit0_of_dat_800482f0();
  if ((bit_result == 1) || (((flag_mask & 3) == 3) && ((flag_mask & 0xc0) != 0xc0) &&
          (bit_result = sram_test_bit_1_of_dat_800482d4(), bit_result == 1))) {
    result = 0xffffffff;
  }
  else {
    result = 0;
  }
  return result;
}

/* @k10d sram_clear_two_bitmasks @ 0x100f19da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

void sram_clear_two_bitmasks(ushort mask_a, ushort mask_b)

{
  ushort word_val;

  word_val = sram_read_word_at_dat_offset_100f1f90();
  sram_store_word_at_dat_offset_100f1f82(word_val & (mask_a ^ 0xffff));
  word_val = sram_read_word_at_dat_offset_100f1fc8();
  sram_store_word_at_dat_offset_100f1fba(word_val & (mask_b ^ 0xffff));
  return;
}

/* @k10d sram_copy_1096_bytes_to_sram @ 0x100f0066
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

void sram_copy_1096_bytes_to_sram(void)
{
  int i;
  uint8_t *dst = (uint8_t *)0x80000000;
  const uint8_t *src = (const uint8_t *)0x100f03c0/*ROM*/;

  for (i = 0x447; i >= 0; i--) {
    dst[i] = src[i];
  }
}

/* @k10d sram_copy_128_bytes @ 0x100f1c32
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

void sram_copy_128_bytes(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  iVar3 = 0x7f;
  do {
    *(uint8_t *)(iVar1 + param_1) = *(uint8_t *)(iVar1 + param_2);
    *(uint8_t *)(iVar1 + 1 + param_1) = *(uint8_t *)(iVar1 + 1 + param_2);
    iVar2 = iVar1 + 3;
    *(uint8_t *)(iVar1 + 2 + param_1) = *(uint8_t *)(iVar1 + 2 + param_2);
    iVar1 = iVar1 + 4;
    iVar3 = iVar3 + -1;
    *(uint8_t *)(iVar2 + param_1) = *(uint8_t *)(iVar2 + param_2);
  } while (-1 < iVar3);
  return;
}

/* @k10d sram_disp_cfg_40080000 @ 0x100f0302
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed write_four_bytes_to_mmio_block)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes four 16-bit values (0, 0x30, 0, 0) to consecutive MMIO addresses starting at
 *   0x40080000.
 * summary:
 *   The function performs four direct memory-mapped I/O writes to the 0x40080000 region. It
 *   sets the first word to 0, the second to 0x30, and the third and fourth to 0. No callees
 *   are invoked, and the specific hardware block at 0x40080000 is not identified in the
 *   project brief.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_disp_cfg_40080000(void)

{
  _DAT_40080000 = 0;
  _DAT_40080002 = 0x30;
  _DAT_40080004 = 0;
  _DAT_40080006 = 0;
  return;
}

/* @k10d sram_dispatch_aligned_or_copy @ 0x100f1bf2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Routes a pointer to a direct handler if 4-byte aligned, otherwise copies it to a fixed
 *   buffer first.
 * summary:
 *   Checks if param_1 is a multiple of 4. If aligned, it calls sram_initialize_control_block
 *   directly with the pointer. If not aligned, it calls sram_initialize_control_block with a
 *   fixed SDRAM address (0x800480d0) and then calls sram_copy_128_bytes to copy data from
 *   param_1 to that buffer. This pattern suggests handling unaligned data by staging it
 *   into a known location before processing.
 * @end */

/* WARNING: Removing unreachable block (ram,0x100f1c1a) */
/* WARNING: Removing unreachable block (ram,0x100f1c0e) */

void sram_dispatch_aligned_or_copy(uint param_1)

{
  if ((param_1 & 3) == 0) {
    sram_initialize_control_block(param_1);
  }
  else {
    sram_initialize_control_block(0x800480d0/*SDRAM*/);
    sram_copy_128_bytes(param_1,0x800480d0/*SDRAM*/);
  }
  return;
}

/* @k10d sram_dispatch_event_with_retry @ 0x100f187c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Modifies a parameter based on event type and state, calls two handlers, and optionally
 *   polls a helper up to 100 times.
 * summary:
 *   The function checks if the high byte of param_1 is 0x12 or 0x19 to adjust param_2 based
 *   on the state of DAT_80048094. It calls sram_set_two_register_bits if the low two bits of
 *   param_1 are non-zero, then invokes sram_store_value_at_dat_offset_100f1f4a and
 *   sram_store_value_at_dat_offset_100f1f58 with the parameters. If the low two bits were set,
 *   it enters a loop calling sram_poll_status_and_dispatch up to 100 times until it returns
 *   zero.
 * @end */

void sram_dispatch_event_with_retry(uint event_code, uint reg_value)

{
  int poll_result;
  int retry_count;
  bool needs_dispatch;

  if (((int)event_code >> 8 == 0x12) || ((int)event_code >> 8 == 0x19)) {
    if (DAT_80048094/*SDRAM*/ == '\x01') {
      reg_value = reg_value & 0xffff | 6;
    }
    else {
      reg_value = reg_value & 0xfff9;
    }
  }
  needs_dispatch = (event_code & 3) != 0;
  if (needs_dispatch) {
    sram_set_two_register_bits(1, 0xf);
  }
  sram_store_value_at_dat_offset_100f1f4a(reg_value);
  sram_store_value_at_dat_offset_100f1f58(event_code);
  if (needs_dispatch) {
    retry_count = 0;
    do {
      /* original passes (reg_value & 0xffff) - 2 in r4; cast satisfies the
         prototype while producing the identical register value */
      poll_result = sram_poll_status_and_dispatch((ushort *)((reg_value & 0xffff) - 2));
      if (poll_result == 0) {
        return;
      }
      retry_count = retry_count + 1;
    } while (retry_count < 100);
  }
  return;
}

/* @k10d sram_dispatch_nine_bit_flags @ 0x100f1794
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

void sram_dispatch_nine_bit_flags(uint flags)

{
  if ((flags & 0x100) != 0) {
    sram_call_helper_with_256();
  }
  if ((flags & 0x80) != 0) {
    sram_call_helper_with_0x80();
  }
  if ((flags & 0x40) != 0) {
    sram_call_two_init_helpers_100f1800();
  }
  if ((flags & 0x20) != 0) {
    sram_call_two_init_helpers_100f180e();
  }
  if ((flags & 0x10) != 0) {
    sram_call_two_init_helpers_100f181c();
  }
  if ((flags & 8) != 0) {
    sram_call_two_init_helpers_100f182a();
  }
  if ((flags & 4) != 0) {
    sram_call_two_init_helpers_100f1838();
  }
  if ((flags & 2) != 0) {
    sram_call_two_init_routines_100f1846();
  }
  if ((flags & 1) != 0) {
    sram_call_two_helpers_with_one();
  }
  return;
}

/* @k10d sram_empty_stub_100f0086 @ 0x100f0086
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

void sram_empty_stub_100f0086(void)
{
  return;
}

/* @k10d sram_empty_stub_100f0f1a @ 0x100f0f1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

uint32_t sram_empty_stub_100f0f1a(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d sram_fill_buffer_with_repeated_word @ 0x100f1aa6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_fill_buffer_with_repeated_word(uint dest_addr)

{
  int iVar1;
  uint32_t src_word;
  int iVar3;
  int byte_offset;
  uint32_t *src_ptr;
  int iVar6;
  int iVar7;
  int byte_group_off;

  if (DAT_800480cd/*SDRAM*/ == '\x01') {
    sram_dispatch_aligned_or_copy(dest_addr);
  }
  else {
    src_ptr = (uint32_t *)(_DAT_800482d4/*SDRAM*/ + 0x20);
    if ((dest_addr & 3) == 0) {
      iVar1 = 0x1f;
      iVar7 = 0;
      do {
        *(uint32_t *)(iVar7 + dest_addr) = *src_ptr;
        *(uint32_t *)(iVar7 + 4 + dest_addr) = *src_ptr;
        *(uint32_t *)(iVar7 + 8 + dest_addr) = *src_ptr;
        *(uint32_t *)(iVar7 + 0xc + dest_addr) = *src_ptr;
        iVar1 = iVar1 + -1;
        iVar7 = iVar7 + 0x10;
      } while (-1 < iVar1);
    }
    else if ((dest_addr & 1) == 0) {
      iVar1 = 0;
      iVar7 = 0x1f;
      do {
        src_word = *src_ptr;
        *(short *)(iVar1 * 4 + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(iVar1 * 4 + dest_addr + 2) = (short)src_word;
        src_word = *src_ptr;
        iVar3 = (iVar1 + 1) * 4;
        *(short *)(iVar3 + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(iVar3 + dest_addr + 2) = (short)src_word;
        src_word = *src_ptr;
        iVar3 = (iVar1 + 2) * 4;
        *(short *)(iVar3 + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(iVar3 + dest_addr + 2) = (short)src_word;
        src_word = *src_ptr;
        iVar3 = (iVar1 + 3) * 4;
        *(short *)(iVar3 + dest_addr) = (short)((uint)src_word >> 0x10);
        *(short *)(iVar3 + dest_addr + 2) = (short)src_word;
        iVar7 = iVar7 + -1;
        iVar1 = iVar1 + 4;
      } while (-1 < iVar7);
    }
    else {
      /* Byte-aligned: copy 32 x 4 bytes (512 bytes), big-endian byte order */
      byte_offset = 0;
      iVar6 = 0x1f;
      iVar7 = dest_addr + 1;
      iVar1 = dest_addr + 2;
      iVar3 = dest_addr + 3;
      do {
        src_word = *src_ptr;
        byte_group_off = byte_offset * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + iVar7) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + iVar1) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + iVar3) = (char)src_word;
        src_word = *src_ptr;
        byte_group_off = (byte_offset + 1) * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + iVar7) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + iVar1) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + iVar3) = (char)src_word;
        src_word = *src_ptr;
        byte_group_off = (byte_offset + 2) * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + iVar7) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + iVar1) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + iVar3) = (char)src_word;
        src_word = *src_ptr;
        byte_group_off = (byte_offset + 3) * 4;
        *(char *)(byte_group_off + dest_addr) = (char)((uint)src_word >> 0x18);
        *(char *)(byte_group_off + iVar7) = (char)((uint)src_word >> 0x10);
        *(char *)(byte_group_off + iVar1) = (char)((uint)src_word >> 8);
        *(char *)(byte_group_off + iVar3) = (char)src_word;
        iVar6 = iVar6 + -1;
        byte_offset = byte_offset + 4;
      } while (-1 < iVar6);
    }
  }
  return;
}

/* @k10d sram_fill_four_word_array @ 0x100f0ed8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Populates a 4-element array by calling sram_get_value_from_struct_by_index with indices 3,
 *   2, 1, 0 in reverse order.
 * summary:
 *   The function takes a pointer to an array of four 32-bit words. It calls the single
 *   callee sram_get_value_from_struct_by_index four times, passing arguments 3, 2, 1, and 0
 *   respectively. The return values are stored into the array elements in the order
 *   param_1[0] through param_1[3]. The specific role of sram_get_value_from_struct_by_index is
 *   unknown, so the semantic meaning of the data being retrieved is indeterminate.
 * @end */

void sram_fill_four_word_array(uint32_t *dest)

{
  uint32_t value;

  value = sram_get_value_from_struct_by_index(3);
  *dest = value;
  value = sram_get_value_from_struct_by_index(2);
  dest[1] = value;
  value = sram_get_value_from_struct_by_index(1);
  dest[2] = value;
  value = sram_get_value_from_struct_by_index(0);
  dest[3] = value;
  return;
}

/* @k10d sram_find_first_divisor_threshold @ 0x100f1724
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Finds the smallest index where a shifted 0x2000 value divided by 66000 exceeds 999,
 *   then passes that index to a callee.
 * summary:
 *   The function iterates uVar1 from 0 to 15, computing (0x2000 << (uVar1 & 0xf)) / 66000
 *   and checking if the result is greater than 999. It stores the first matching index in
 *   uVar2 and calls sram_set_low_nibble_of_byte with that value. The specific meaning of the
 *   constant 66000 and the callee's role are not determinable from the provided pseudocode
 *   and brief.
 * @end */

void sram_find_first_divisor_threshold(void)

{
  uint shift_index;
  uint matched_index;

  matched_index = 0;
  shift_index = 0;
  do {
    if (999 < (uint)(0x2000 << ((byte)shift_index & 0x1f)) / 66000) {
      matched_index = shift_index & 0xff;
      break;
    }
    shift_index = shift_index + 1;
  } while ((int)shift_index < 0xf);
  sram_set_low_nibble_of_byte(matched_index);
  return;
}

/* @k10d sram_get_sram_field_at_offset_0x20 @ 0x100f1e06
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value stored at offset 0x20 from the base pointer in DAT_800482d4.
 * summary:
 *   The function performs a single memory read from SDRAM (0x80000000 region) using the
 *   global pointer DAT_800482d4. It returns the value at offset 0x20. No other operations
 *   or side effects are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_get_sram_field_at_offset_0x20(void)

{
  /* _DAT_800482d4 holds the base address of an SDRAM block; read the word at
   * base + 0x20 (integer offset, not pointer-scaled). */
  return *(uint32_t *)(_DAT_800482d4/*SDRAM*/ + 0x20);
}

/* @k10d sram_get_sram_field_at_offset_0x24 @ 0x100f1f20
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Returns the 32-bit value stored at offset 0x24 from the base pointer in DAT_800482d4.
 * summary:
 *   The function performs a single memory read from SDRAM (0x80000000 region) using the
 *   global pointer DAT_800482d4. It returns the value at offset 0x24. No other operations
 *   or side effects are present.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t __attribute__((noinline)) sram_get_sram_field_at_offset_0x24(void)

{
  /* _DAT_800482d4 holds a base pointer into SDRAM; add 0x24 (unscaled byte offset) and read the word */
  return *(volatile uint32_t *)(_DAT_800482d4 + 0x24);
}

/* @k10d sram_get_value_from_struct_by_index @ 0x100f1fd6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_get_value_from_struct_by_index(int index)
{
    uint32_t *param_ptr;
    uint32_t value;

    if (index == 0) {
        param_ptr = (uint32_t *)_DAT_800482d4;
        value = param_ptr[4];
    }
    else if (index == 1) {
        param_ptr = (uint32_t *)_DAT_800482d4;
        value = param_ptr[5];
    }
    else if (index == 2) {
        param_ptr = (uint32_t *)_DAT_800482d4;
        value = param_ptr[6];
    }
    else if (index == 3) {
        param_ptr = (uint32_t *)_DAT_800482d4;
        value = param_ptr[7];
    }
    else {
        value = 0;
    }
    return value;
}

/* @k10d sram_infinite_loop_100f031c @ 0x100f031c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * note: B-7 misnomer — byte-identical to halt_loop_infinite (0x10439594). The decompiler
 *   collapsed the companion-SPI completion poll into __halt() and dropped the body. It programs
 *   the SPI block at 0x40070000, starts (bit7 of +0x0e), waits for ready (bit7 of +0x0c), returns.
 * @end */

void sram_infinite_loop_100f031c(void)

{
  volatile unsigned short *spi16 = (volatile unsigned short *)0x40070000;
  volatile unsigned int   *spi32 = (volatile unsigned int *)0x40070000;

  spi16[0x10] = 0x405;      /* +0x20 */
  spi16[1]    = 0x43a;      /* +0x02 */
  spi16[2]    = 0x400;      /* +0x04 */
  spi16[3]    = 0;          /* +0x06 */
  spi16[4]    = 0;          /* +0x08 */
  spi16[5]    = 0x90;       /* +0x0a */
  spi16[6]    = 0;          /* +0x0c */
  spi32[5]    = 0x07ffffff; /* +0x14 */
  spi16[0xd]  = 0x554d;     /* +0x1a */
  spi16[0xe]  = 0x554f;     /* +0x1c */
  spi16[0xf]  = 0x8888;     /* +0x1e */
  spi16[0x11] = 0x8888;     /* +0x22 */
  spi16[8]    = 0x6a80;     /* +0x10 */
  spi16[7]    = 0x80;       /* +0x0e */
  while ((spi16[6] & 0x80) != 0x80)
    ; /* wait for companion-SPI ready (bit7 of +0x0c) */
}

/* @k10d sram_infinite_loop_100f1cb0 @ 0x100f1cb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * note: B-7 misnomer — a coprocessor command+single-ack handshake. Writes cmd 0x672->*0x58,
 *   0x213->*0x5e, waits once for *0x5e & 4 (ack from the vec31 IRQ), then clears *0x5e. The
 *   decompiler collapsed the ack poll into __halt() and dropped the continuation.
 * @end */

void sram_infinite_loop_100f1cb0(void)

{
  volatile unsigned short *coproc_cmd_reg = (volatile unsigned short *)0x58;
  volatile unsigned short *coproc_status_reg = (volatile unsigned short *)0x5e;

  *coproc_status_reg = 0;
  *coproc_cmd_reg = 0x672;
  *coproc_status_reg = 0x213;
  while ((*coproc_status_reg & 4) == 0) {
    /* wait for coprocessor ack (bit 2 of 0x5e) */
  }
  *coproc_status_reg = 0;
}

/* @k10d sram_init_p67_base_and_vectors @ 0x100f0a70
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

void sram_init_p67_base_and_vectors(void)

{
  /* P67 descriptor in SDRAM: base address followed by two interrupt-vector entry points */
  _DAT_800482dc/*SDRAM*/ = &LAB_100f1d00;
  _DAT_800482d8/*SDRAM*/ = &LAB_100f1ce4;
  _DAT_800482d4/*SDRAM*/ = 0x67000000/*P67*/;
  return;
}

/* @k10d sram_init_state_and_wait_for_ready @ 0x100f0cd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t __attribute__((noinline)) sram_init_state_and_wait_for_ready(void)

{
  int zero_offset;
  int loop_count;
  uint32_t result;

  DAT_80048094/*SDRAM*/ = 1;
  _DAT_80048098/*SDRAM*/ = 0;
  _DAT_800480bc/*SDRAM*/ = 0;
  _DAT_800480c0/*SDRAM*/ = 0x200;
  DAT_800480cc/*SDRAM*/ = 0;
  DAT_800480cd/*SDRAM*/ = 1;
  _DAT_8004809c/*SDRAM*/ = 0;
  _DAT_800480ac/*SDRAM*/ = 0;
  _DAT_800480a0/*SDRAM*/ = 0;
  _DAT_800480b0/*SDRAM*/ = 0;
  _DAT_800480a4/*SDRAM*/ = 0;
  _DAT_800480b4/*SDRAM*/ = 0;
  _DAT_800480a8/*SDRAM*/ = 0;
  _DAT_800480b8/*SDRAM*/ = 0;
  _DAT_800480c4/*SDRAM*/ = 0;
  _DAT_800480c8/*SDRAM*/ = 0;

  zero_offset = 0;
  loop_count = 0x66;
  do {
    *(uint8_t *)(zero_offset + -0x7ffb7f32) = 0;
    *(uint8_t *)(zero_offset + -0x7ffb7f31) = 0;
    *(uint8_t *)(zero_offset + -0x7ffb7f30) = 0;
    *(uint8_t *)(zero_offset + -0x7ffb7f2f) = 0;
    *(uint8_t *)(zero_offset + -0x7ffb7f2e) = 0;
    loop_count = loop_count + -1;
    zero_offset = zero_offset + 5;
  } while (-1 < loop_count);

  zero_offset = sram_test_bit_13_of_dat_800482d4();
  while (zero_offset == 0) {
    zero_offset = sram_test_bit_13_of_dat_800482d4();
  }
  zero_offset = sram_test_bit_16_of_status_word();
  if (zero_offset == 0) {
    sram_set_status_code_based_on_checks(0);
    result = 0xffffffff;
  }
  else {
    result = sram_run_sequential_init_checks();
  }
  sram_set_bit_2_in_dat_800482d4_100f1d40(0);
  return result;
}

/* @k10d sram_init_subsystem_and_enter_loop @ 0x100f0808
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Performs a multi-stage initialization sequence with error checks, sets a global
 *   pointer, and enters an infinite loop.
 * summary:
 *   The function calls two initial check functions (sram_check_bit6_after_call,
 *   sram_check_bit3_after_call). If they pass, it initializes a global pointer _DAT_800042c0 to
 *   0x84000000 and calls sram_write_buffer_in_chunks_100f0a94. It then performs a second stage
 *   of initialization (sram_check_sram_block_magic, sram_write_three_config_bytes_and_call_helper,
 *   sram_write_buffer_in_chunks_100f0a94, sram_check_sram_block_magic). Upon success, it sets bit 0
 *   of pdr_e (the SD access LED), calls a series of setup functions (sram_write_byte_and_call_helper_100f098c
 *   through sram_empty_stub_100f0086), invokes a function pointer, and finally enters an
 *   infinite loop after calling sram_write_byte_to_dat_50000106. The structure suggests a main
 *   initialization routine for a specific module or task.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_init_subsystem_and_enter_loop(void)

{
  int status;

  status = sram_check_bit6_after_call();
  if ((status != 0) && (status = sram_check_bit3_after_call(), status != 0)) {
    sram_initialize_subsystem_modules();
    sram_empty_stub_100f0086();
    _DAT_800042c0/*SDRAM*/ = 0x84000000/*SDRAM*/;
    status = sram_write_buffer_in_chunks_100f0a94(0x84000000/*SDRAM*/, 0);
    if ((status != 0) && (status = sram_check_sram_block_magic(0), status != 0)) {
      sram_write_three_config_bytes_and_call_helper();
      status = sram_write_buffer_in_chunks_100f0a94(_DAT_800042c0/*SDRAM*/, 1);
      if ((status != 0) && (status = sram_check_sram_block_magic(1), status != 0)) {
        pdr_e |= PDR_E_SD_LED;   /* SD access LED on while the recovery flasher runs */
        sram_write_byte_and_call_helper_100f098c();
        sram_write_byte_and_call_helper_100f09a6();
        sram_wait_for_bit16_clear();
        sram_set_flag_and_call_helper_100f09ba();
        sram_write_e0_to_50000106_and_call_helper();
        sram_copy_1096_bytes_to_sram();
        sram_empty_stub_100f0086();
        (*(code *)&SUB_80000002)();
      }
      sram_write_byte_to_dat_50000106();
      __halt();
    }
  }
  return 0;
}

/* @k10d sram_initialize_6b000000_block @ 0x100f02bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Clears four low-address globals and writes specific 32-bit constants to the 0x6b000000
 *   memory region.
 * summary:
 *   The function sets DAT_00000038 through DAT_00000041 to zero. It then writes a sequence
 *   of values (0x7000000, 0x3000000, 0x3000000, 0x7000000, 0x1f000000, 0x7000000) to
 *   consecutive 32-bit offsets starting at 0x6b000000. The role of the 0x6b000000 region is
 *   not defined in the project brief, and the specific constants do not clearly map to a
 *   known camera subsystem without further context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_initialize_6b000000_block(void)

{
  DAT_00000041 = 0;
  DAT_00000040 = 0;
  DAT_00000039 = 0;
  DAT_00000038 = 0;
  _DAT_6b000000 = 0x7000000;
  _DAT_6b000004 = 0x3000000;
  _DAT_6b000008 = 0x3000000;
  _DAT_6b00000c = 0x7000000;
  _DAT_6b000010 = 0x1f000000;
  _DAT_6b000014 = 0x7000000;
  return;
}

/* @k10d sram_initialize_control_block @ 0x100f1a20
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a 10-word control block at 0xd60 with default values and a pointer offset.
 * summary:
 *   The function writes a fixed set of constants to the global memory region starting at
 *   0xd60. It sets _DAT_00000d68 to the value of _DAT_800482d4 plus 0x20 and stores the
 *   input parameter param_1 into _DAT_00000d6c. Other fields are set to zero or specific
 *   constants like 0x400, 0x200, and 0x804a. No other functions are called.
 * @end */

/* Stock 0x100f1a20..0x100f1aa4: DMAC channel init + start (0xd64 |= 0x8000) +
 * busy-wait poll on status bit 15 (_DAT_00000d62 & 0x8000) + final status read.
 * Ghidra had removed the poll loop at 0x100f1a86 because 0x00000d60..0x00000d7c
 * were not declared volatile. */

void sram_initialize_control_block(uint32_t param_1)

{
  _DAT_00000d62 = 0;
  _DAT_00000d60 = 0x400;
  _DAT_00000d64 = 0x4a;
  _DAT_00000d68 = _DAT_800482d4/*SDRAM*/ + 0x20;
  _DAT_00000d6c = param_1;
  _DAT_00000d70 = 0;
  _DAT_00000d74 = 0;
  _DAT_00000d78 = 0x200;
  _DAT_00000d7c = 0;
  _DAT_00000d64 = (uint16_t)(_DAT_00000d64 | 0x8000);
  while ((_DAT_00000d62 & 0x8000) != 0) {
  }
  (void)_DAT_00000d62;
  return;
}

/* @k10d sram_initialize_four_config_blocks @ 0x100f018e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes a fixed set of 16 constants and pointers into four adjacent memory regions.
 * summary:
 *   The function performs a series of direct stores to globals at 0x600-0x610, 0x640-0x650,
 *   0x680-0x690, and 0x6f8. It sets 0x40 into four consecutive 4-byte slots in the 0x640
 *   block, writes distinct 24-bit values into the 0x680 block, and stores a pointer to
 *   0x10000165 along with three 32-bit values in the 0x600 block. No callees are invoked,
 *   and the specific role of these memory regions is not determinable from the pseudocode
 *   alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_initialize_four_config_blocks(void)

{
  /* Block at 0x640: offsets 0, 8, 12, 16 */
  _DAT_00000640 = 0x40;
  _DAT_00000680 = 0x5504400;
  _DAT_00000600 = (uintptr_t)(&DAT_10000165/*ROM*/);  /* stores ROM address 0x10000165 as a data value */
  _DAT_00000648 = 0x40;
  _DAT_00000688 = 0x5504400;
  _DAT_00000608 = 0x20000165;
  _DAT_000006f8 = 4;
  _DAT_0000064c = 0x40;
  _DAT_0000068c = 0x1105502;
  _DAT_0000060c = 0x400001bd;
  _DAT_00000650 = 0x40;
  _DAT_00000690 = 0x2205506;
  _DAT_00000610 = 0x500001bd;
  return;
}

/* @k10d sram_initialize_four_dat_globals @ 0x100f022c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_initialize_four_dat_globals(void)

{
  _DAT_00000518 = 0x20000000;
  _DAT_0000051c = 0x1fc0000;
  _DAT_00000520 = 0x1f000000;
  _DAT_00000530 = 0x73200000;
  return;
}

/* @k10d sram_initialize_peripheral_register_block @ 0x100f00a6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

void sram_initialize_peripheral_register_block(void)
{
  byte strap;

  /* Block 1 (0x50000100): offset 9 = 0 */
  DAT_50000109 = 0;

  /* Block 2 (0x50000200): offset 9 = 5 */
  DAT_50000209 = 5;

  /* Block 3 (0x50000300): offset 9 = 4 */
  DAT_50000309 = 4;

  /* Offset 0: all three blocks zeroed */
  DAT_50000100 = 0;
  DAT_50000200 = 0;

  /* Read hardware board-revision strap pins (bits 4-7 of PDR9; DDR9=0x05 -> inputs).
     Stock 0x100f00dc..0x100f0102 checks (strap == 0xf0 || strap == 0x10) before offset 1
     (both branches write identical values 0/0x70/0xf) and again at offset 13 (0x40 vs 0). */
  strap = DAT_50000109 & 0xf0;
  DAT_50000301 = 0xf;
  DAT_50000201 = 0x70;
  DAT_50000101 = 0;

  /* Offset 2 */
  DAT_50000102 = 0;
  DAT_50000202 = 0xef;
  DAT_50000302 = 0xf7;

  /* Offset 3 */
  DAT_50000103 = 0;
  DAT_50000203 = 0xff;
  DAT_50000303 = 0;

  /* Offset 4 */
  DAT_50000104 = 0;
  DAT_50000204 = 0x7f;
  DAT_50000304 = 0;

  /* Offset 5 */
  DAT_50000105 = 0;
  DAT_50000205 = 0xfe;
  DAT_50000305 = 0xec;

  /* Offset 6 */
  DAT_50000106 = 0;
  DAT_50000206 = 0xe0;
  DAT_50000306 = 0x10;

  /* Offset 7 */
  DAT_50000107 = 0;
  DAT_50000207 = 0x1f;

  /* Offset 8 */
  DAT_50000108 = 0;
  DAT_50000208 = 0x7e;
  DAT_50000308 = 0xfe;

  /* Offset 10 (0x0a) */
  DAT_5000010a = 0;
  DAT_5000020a = 0xff;

  /* Offset 11 (0x0b) */
  DAT_5000010b = 0;
  DAT_5000020b = 0xff;

  /* Offset 12 (0x0c) */
  DAT_5000010c = 0;
  DAT_5000020c = 0xf3;

  /* Offset 13 (0x0d): board-revision strap check (stock 0x100f0162..0x100f017a). */
  DAT_5000030c = 0;
  if ((strap == 0xf0) || (strap == 0x10)) {
    DAT_5000010d = 0x40;
  }
  else {
    DAT_5000010d = 0;
  }
  DAT_5000020d = 0xff;

  /* Offset 14 (0x0e) */
  pdr_e = 4;
  ddr_e = 0xff;

  /* Offset 15 (0x0f) */
  DAT_5000010f = 0;
  DAT_5000020f = 1;
}

/* @k10d sram_initialize_subsystem_modules @ 0x100f0030
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a sequence of six initialization routines in order.
 * summary:
 *   The function acts as a top-level initializer, sequentially invoking
 *   sram_initialize_peripheral_register_block, sram_initialize_four_dat_globals,
 *   sram_initialize_6b000000_block, sram_disp_cfg_40080000, sram_infinite_loop_100f031c, and
 *   sram_write_three_mmio_registers_100f039a. It does not perform any direct memory operations
 *   or return a value. The specific subsystems being initialized are unknown because the
 *   callees are not named.
 * @end */

void sram_initialize_subsystem_modules(void)

{
  sram_initialize_peripheral_register_block();
  sram_initialize_four_dat_globals();
  sram_initialize_6b000000_block();
  sram_disp_cfg_40080000();
  sram_infinite_loop_100f031c();
  sram_write_three_mmio_registers_100f039a();
  return;
}

/* @k10d sram_invoke_function_pointer @ 0x100f1d1c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_invoke_function_pointer(uint32_t unused)

{
  /* Call the function pointer stored in SDRAM at 0x800482dc.
   * The argument is accepted but never used (matches original: no r4 reference). */
  (*_DAT_800482dc/*SDRAM*/)();
  return;
}

/* @k10d sram_loop_call_helper_with_offset @ 0x100f0c20
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper once, then loops param_2 times calling another helper with an
 *   incrementing offset.
 * summary:
 *   First calls sram_validate_index_against_limit with all four parameters. If that returns -1,
 *   returns 0xffffffff. Otherwise, if param_2 is non-zero, enters a loop that calls
 *   sram_check_and_apply_param_if_idle with param_1, 1, and param_3. Each iteration increments
 *   param_3 by 0x200 and param_1 by 1. Returns 0 on success, 0xffffffff if any helper call
 *   fails.
 * @end */

uint32_t sram_loop_call_helper_with_offset(uint start_index, uint count, int base_offset, uint *out_ptr)

{
  int ret;
  uint32_t result;
  uint iter;

  ret = sram_validate_index_against_limit(start_index, count, base_offset, out_ptr);
  if (ret == -1) {
    result = 0xffffffff;
  }
  else {
    iter = 0;
    if (count != 0) {
      do {
        ret = sram_check_and_apply_param_if_idle(start_index, 1, base_offset);
        if (ret == -1) {
          return 0xffffffff;
        }
        base_offset += 0x200;
        iter++;
        start_index++;
      } while (iter < count);
    }
    result = 0;
  }
  return result;
}

/* @k10d sram_poll_status_and_dispatch @ 0x100f18f4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status flag, reads a state word into the output parameter, and dispatches to
 *   one of two handlers based on its low two bits.
 * summary:
 *   The function first calls sram_check_status_bit_condition(1) to check a condition. If the
 *   condition is false, it calls sram_store_value_at_dat_800482d4_offset_0x34(1). Otherwise, it
 *   reads a value via sram_read_word_at_dat_offset_100f1f9e, stores it in *param_1, and
 *   branches: if the low two bits are 0b11 it calls sram_call_four_init_helpers, else it calls
 *   sram_dispatch_nine_bit_flags with the value. It then enters a loop calling
 *   sram_read_byte_at_offset_0x2f, breaking when bits 1-2 are clear, with a single-iteration
 *   guard. Finally it calls sram_clear_two_bitmasks(1, 0xf) and returns the initial status.
 * @end */

int sram_poll_status_and_dispatch(ushort *state_out)

{
  int status;
  ushort state_word;
  uint poll_byte;
  char loop_guard;
  bool loop_again;

  status = sram_check_status_bit_condition(1);
  loop_guard = 1;
  if (status == 0) {
    sram_store_value_at_dat_800482d4_offset_0x34(1);
  }
  else {
    state_word = sram_read_word_at_dat_offset_100f1f9e();
    *state_out = state_word;
    if ((state_word & 3) == 3) {
      sram_call_four_init_helpers();
    }
    else {
      sram_dispatch_nine_bit_flags(*state_out);
    }
    do {
      poll_byte = sram_read_byte_at_offset_0x2f();
      if ((poll_byte & 6) == 0) break;
      loop_again = (loop_guard != 0);
      loop_guard = loop_guard - 1;
    } while (loop_again);
  }
  sram_clear_two_bitmasks(1, 0xf);
  return status;
}

/* @k10d sram_poll_status_until_bit5_set @ 0x100f136c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Polls a status register via helper functions, returning success if bit 5 is set and
 *   specific high bits are clear.
 * summary:
 *   Checks a condition via sram_test_bit_16_of_status_word. If true, it enters a loop (executed
 *   once) that calls sram_check_two_status_flags with argument 0x371a. If that returns non-
 *   negative, it calls sram_store_value_at_dat_offset_8 and sram_dispatch_event_with_retry, then
 *   reads a status word via sram_call_helper_with_zero_arg_100f19a0. It returns 0 if bit 5
 *   (0x20) is set and bits 28-31 and 12-15 (masked by 0xf3f0000) are clear; otherwise it
 *   returns -1.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_poll_status_until_bit5_set(void)

{
  int status_check_result;
  uint status_word;
  short loop_count;
  bool loop_continue;

  status_check_result = sram_test_bit_16_of_status_word();
  if (status_check_result != 0) {
    loop_count = 1;
    do {
      status_check_result = sram_check_two_status_flags(0x371a);
      if (status_check_result != -1) {
        sram_store_value_at_dat_offset_8(_DAT_80048098/*SDRAM*/);
        sram_dispatch_event_with_retry(0x371a, 0);
        status_word = sram_call_helper_with_zero_arg_100f19a0();
        if (((status_word & 0xf3f0000) == 0) && ((status_word & 0x20) != 0)) {
          return 0;
        }
      }
      loop_continue = loop_count != 0;
      loop_count = loop_count + -1;
    } while (loop_continue);
  }
  return 0xffffffff;
}

/* @k10d sram_poll_status_until_bit_set @ 0x100f19aa
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Polls a status function up to 10000 times until bit 11 is set, calling a handler each
 *   iteration.
 * summary:
 *   The function loops up to 10000 times, calling sram_get_sram_field_at_offset_0x24 to check a
 *   status value. If bit 11 (0x800) is set, it returns 0 (success). Otherwise, it calls
 *   sram_infinite_loop_100f1cb0 and continues. After the loop, it calls
 *   sram_store_value_at_dat_800482d4_offset_0x34 with argument 0x20 and returns 0xffffffff
 *   (failure) if the bit was never set. The specific subsystem (e.g., sensor, flash, lens)
 *   is not identifiable from the pseudocode alone.
 * @end */

uint32_t sram_poll_status_until_bit_set(void)

{
  uint32_t status_word;
  uint32_t result;
  int poll_count;

  result = 0xffffffff;
  poll_count = 0;
  do {
    status_word = sram_get_sram_field_at_offset_0x24();
    if ((status_word & 0x800) != 0) {  /* bit 11: ready/complete flag */
      result = 0;
      break;
    }
    sram_infinite_loop_100f1cb0();
    poll_count = poll_count + 1;
  } while (poll_count < 10000);
  sram_store_value_at_dat_800482d4_offset_0x34(0x20);
  return result;
}

/* @k10d sram_poll_status_with_retry_100f142a @ 0x100f142a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Polls a status source with a two-iteration retry loop, clearing flags and checking a
 *   condition before returning success or failure.
 * summary:
 *   The function first calls sram_test_bit_16_of_status_word to check a precondition. If non-
 *   zero, it enters a loop (max 2 iterations) calling sram_check_two_status_flags(0xd3a). On
 *   success, it calls sram_store_value_at_dat_offset_100f1f2e(0x40) and
 *   sram_store_value_at_dat_offset_8(0), then sram_dispatch_event_with_retry(0xd3a, 0x10). It reads a
 *   value via sram_call_helper_with_zero_arg_100f19a0, checks bits 12-15 and 20-23 are clear,
 *   and calls sram_call_subroutine_twelve_times. If all checks pass, it returns 0 (success);
 *   otherwise it returns 0xffffffff (failure). Finally, it calls
 *   sram_store_value_at_dat_offset_100f1f2e with a global pointer.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_poll_status_with_retry_100f142a(void)

{
  int status;
  uint helper_result;
  uint32_t return_value;
  char retry_count;
  bool has_more_retries;

  status = sram_test_bit_16_of_status_word();
  return_value = 0xffffffff;
  if (status != 0) {
    retry_count = '\x01';
    do {
      status = sram_check_two_status_flags(0xd3a);
      if (status != -1) {
        sram_store_value_at_dat_offset_100f1f2e(0x40);
        sram_store_value_at_dat_offset_8(0);
        sram_dispatch_event_with_retry(0xd3a, 0x10);
        helper_result = sram_call_helper_with_zero_arg_100f19a0();
        if (((helper_result & 0xf3f0000) == 0) &&
            (status = sram_call_subroutine_twelve_times(), status != -1)) {
          return_value = 0;
        }
        break;
      }
      has_more_retries = retry_count != '\0';
      retry_count = retry_count + -1;
    } while (has_more_retries);
    sram_store_value_at_dat_offset_100f1f2e(_DAT_800480c0/*SDRAM*/);
  }
  return return_value;
}

/* @k10d sram_poll_status_word_twice @ 0x100f1556
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Polls a status word up to two times, processing the result if a valid response is
 *   received.
 * summary:
 *   Checks a condition via sram_test_bit_16_of_status_word. If active, it loops up to twice
 *   calling sram_check_two_status_flags with argument 0x333a. If a response is received, it
 *   calls helper functions sram_store_value_at_dat_offset_100f1f2e, sram_store_value_at_dat_offset_8,
 *   and sram_dispatch_event_with_retry, then checks a status word from
 *   sram_call_helper_with_zero_arg_100f19a0 for specific bits. It breaks on error or if
 *   DAT_800480cc equals 2. Finally, it calls sram_store_value_at_dat_offset_100f1f2e with a
 *   value from DAT_800480c0.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_poll_status_word_twice(void)

{
  int status_check_result;
  uint32_t return_value;
  uint helper_status_word;
  short loop_count;
  bool loop_active;

  status_check_result = sram_test_bit_16_of_status_word();
  if (status_check_result == 0) {
    return_value = 0xffffffff;
  }
  else {
    return_value = 0xffffffff;
    loop_count = 1;
    do {
      status_check_result = sram_check_two_status_flags(0x333a);
      if (status_check_result != -1) {
        sram_store_value_at_dat_offset_100f1f2e(8);
        sram_store_value_at_dat_offset_8(0);
        sram_dispatch_event_with_retry(0x333a, 0x10);
        helper_status_word = sram_call_helper_with_zero_arg_100f19a0();
        if (((helper_status_word & 0xf3f0000) != 0) ||
            (status_check_result = sram_store_two_values_from_helper(), status_check_result == -1))
          break;
        sram_set_flag_from_state_bit();
        if (DAT_800480cc/*SDRAM*/ == '\x02') {
          return_value = 0;
          break;
        }
      }
      loop_active = loop_count != 0;
      loop_count = loop_count + -1;
    } while (loop_active);
    sram_store_value_at_dat_offset_100f1f2e(_DAT_800480c0/*SDRAM*/);
  }
  return return_value;
}

/* @k10d sram_read_byte_at_offset_0x2f @ 0x100f1f12
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint8_t sram_read_byte_at_offset_0x2f(void)

{
  /* _DAT_800482d4 holds a pointer to a status/param block in SDRAM;
     return the byte at offset 0x2f within that block. */
  return *(uint8_t *)(_DAT_800482d4 + 0x2f);
}

/* @k10d sram_read_word_at_dat_offset_100f1f66 @ 0x100f1f66
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint16_t sram_read_word_at_dat_offset_100f1f66(void)

{
  uint32_t base_ptr = *(uint32_t *)&_DAT_800482d4;
  return *(uint16_t *)(base_ptr + 0x30);
}

/* @k10d sram_read_word_at_dat_offset_100f1f90 @ 0x100f1f90
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint16_t sram_read_word_at_dat_offset_100f1f90(void)

{
  /* Read uint16 at offset 0x34 from the SRAM parameter block.
   * NOTE: original asm performs an intermediate word load from
   * _DAT_800482d4 before the halfword access; the decompiled
   * expression below omits that dereference (see FINDINGS). */
  return *(uint16_t *)(_DAT_800482d4/*SDRAM*/ + 0x34);
}

/* @k10d sram_read_word_at_dat_offset_100f1f9e @ 0x100f1f9e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint16_t sram_read_word_at_dat_offset_100f1f9e(void)

{
  /* _DAT_800482d4 holds the base pointer to the DAT block;
   * return the 16-bit field at byte offset 0x32 within it. */
  uint32_t dat_base = _DAT_800482d4/*SDRAM*/;
  return *(uint16_t *)(dat_base + 0x32);
}

/* @k10d sram_read_word_at_dat_offset_100f1fc8 @ 0x100f1fc8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint16_t sram_read_word_at_dat_offset_100f1fc8(void)

{
  /* _DAT_800482d4 holds a base pointer into the SRAM parameter table;
     return the 16-bit entry at byte offset 0x36 from that base. */
  return *(uint16_t *)(_DAT_800482d4 + 0x36);
}

/* @k10d sram_retry_acquire_resource_0x209 @ 0x100f1128
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status flag and retries acquiring resource 0x209 up to twice, then initializes
 *   two globals on success.
 * summary:
 *   Calls sram_test_bit_16_of_status_word to check a condition; if non-zero, loops up to 2 times
 *   calling sram_check_two_status_flags(0x209). If that returns -1, it calls
 *   sram_store_value_at_dat_offset_8(0), sram_dispatch_event_with_retry(0x209,0),
 *   sram_fill_four_word_array(&DAT_800480ac), and sram_empty_stub_100f0f1a, then returns 0. Returns
 *   -1 if the initial check fails or retries are exhausted. The resource ID 0x209 and the
 *   specific globals are not identified in the brief.
 * @end */

uint32_t sram_retry_acquire_resource_0x209(void)

{
  int status_result;
  char retry_count;
  bool should_retry;

  status_result = sram_test_bit_16_of_status_word();
  if (status_result != 0) {
    retry_count = 1;
    do {
      status_result = sram_check_two_status_flags(0x209);
      if (status_result != -1) {
        sram_store_value_at_dat_offset_8(0);
        sram_dispatch_event_with_retry(0x209, 0);
        sram_fill_four_word_array(&DAT_800480ac/*SDRAM*/);
        sram_empty_stub_100f0f1a(0);
        return 0;
      }
      should_retry = (retry_count != 0);
      retry_count = retry_count - 1;
    } while (should_retry);
  }
  return 0xffffffff;
}

/* @k10d sram_retry_acquire_resource_0x31a @ 0x100f1184
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Retries acquiring resource 0x31a up to 255 times, then reads a status word and stores
 *   its upper half.
 * summary:
 *   First checks a condition via sram_test_bit_16_of_status_word. If true, loops up to 255 times
 *   calling sram_check_two_status_flags(0x31a) until it returns a value other than -1. On
 *   success it calls sram_store_value_at_dat_offset_8(0) and sram_dispatch_event_with_retry(0x31a,0),
 *   then reads a status word via sram_call_helper_with_zero_arg_100f19a0. If bit 13 (0x2000) is
 *   set it returns -1; otherwise it stores the upper 16 bits of the status word into
 *   DAT_80048098 and returns 0. Returns -1 if the initial check fails or the retry loop
 *   exhausts.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_retry_acquire_resource_0x31a(void)

{
  int check_result;
  uint status_word;
  char retry_count;
  bool has_more_retries;

  check_result = sram_test_bit_16_of_status_word();
  if (check_result != 0) {
    retry_count = 1;
    do {
      check_result = sram_check_two_status_flags(0x31a);
      if (check_result != -1) {
        sram_store_value_at_dat_offset_8(0);
        sram_dispatch_event_with_retry(0x31a, 0);
        status_word = sram_call_helper_with_zero_arg_100f19a0();
        if ((status_word & 0x2000) != 0) {
          return 0xffffffff;
        }
        _DAT_80048098/*SDRAM*/ = status_word & 0xffff0000;
        return 0;
      }
      has_more_retries = retry_count != 0;
      retry_count = retry_count - 1;
    } while (has_more_retries);
  }
  return 0xffffffff;
}

/* @k10d sram_retry_single_operation_with_status_check @ 0x100f12a8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Attempts a single operation with one retry, validating a status word before finalizing.
 * summary:
 *   Checks a precondition via sram_test_bit_16_of_status_word. If true, enters a loop (max 2
 *   iterations) that calls sram_check_two_status_flags(0x101a). On success, it calls
 *   sram_store_value_at_dat_offset_8 and sram_dispatch_event_with_retry, then reads a status word
 *   from sram_call_helper_with_zero_arg_100f19a0. If bits 13-15 or 24-27 are set, it returns an
 *   error. Otherwise, it calls sram_store_value_at_dat_offset_100f1f2e and returns success.
 *   Returns error if the initial check fails or the operation fails twice.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_retry_single_operation_with_status_check(void)

{
  int iVar1;
  uint uVar2;
  short sVar3;
  bool bVar4;
  
  iVar1 = sram_test_bit_16_of_status_word();
  if (iVar1 != 0) {
    sVar3 = 1;
    do {
      iVar1 = sram_check_two_status_flags(0x101a);
      if (iVar1 != -1) {
        sram_store_value_at_dat_offset_8(_DAT_800480c0/*SDRAM*/);
        sram_dispatch_event_with_retry(0x101a,0);
        uVar2 = sram_call_helper_with_zero_arg_100f19a0();
        if ((uVar2 & 0x2f3f0000) != 0) {
          return 0xffffffff;
        }
        sram_store_value_at_dat_offset_100f1f2e(_DAT_800480c0/*SDRAM*/);
        return 0;
      }
      bVar4 = sVar3 != 0;
      sVar3 = sVar3 + -1;
    } while (bVar4);
  }
  return 0xffffffff;
}

/* @k10d sram_run_nine_step_init_sequence @ 0x100f0b7a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Clears bit 23 of a global and calls nine helper functions with fixed parameters in a
 *   fixed order.
 * summary:
 *   The function calls sram_set_flag_and_halt(200), clears bit 23 of _DAT_6b000004, then invokes
 *   sram_set_bit_in_dat_800482d4_100f1eaa(1), sram_select_divisor_for_limit(400),
 *   sram_toggle_two_subsystems_on_param(1), sram_set_status_code_based_on_checks(1),
 *   sram_set_bit1_in_dat_800482d4_100f1d98(0), sram_call_handler_with_two_state_toggles(400),
 *   sram_find_first_divisor_threshold(), and sram_clear_two_bitmasks(0x1f7,0x1ff). The roles of the
 *   callees are unknown, so the subsystem is not identified; the pattern is a fixed-order
 *   initialization or reset sequence.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_run_nine_step_init_sequence(void)

{
  sram_set_flag_and_halt(200);
  _DAT_6b000004 &= 0xfdffffff; // clear bit 23
  sram_set_bit_in_dat_800482d4_100f1eaa(1);
  sram_select_divisor_for_limit(400);
  sram_toggle_two_subsystems_on_param(1);
  sram_set_status_code_based_on_checks(1);
  sram_set_bit1_in_dat_800482d4_100f1d98(0);
  sram_call_handler_with_two_state_toggles(400);
  sram_find_first_divisor_threshold();
  sram_clear_two_bitmasks(0x1f7, 0x1ff);
  return 0;
}

/* @k10d sram_run_sequential_init_checks @ 0x100f0db8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls a sequence of eight initialization functions and returns 0 only if all succeed,
 *   otherwise returns -1.
 * summary:
 *   The function invokes eight callees in a fixed order, checking each return value for -1.
 *   If any callee fails, it immediately returns 0xffffffff. If all eight succeed, it calls
 *   sram_call_handler_with_two_state_toggles with a local stack variable (initialized to 0) as
 *   an argument and returns 0. The pattern suggests a multi-stage initialization or setup
 *   routine where each step must complete successfully before proceeding to the next.
 * @end */

uint32_t sram_run_sequential_init_checks(void)

{
  int check_ret;
  uint32_t result;
  uint16_t init_word;

  init_word = 0;
  check_ret = sram_check_two_calls_for_error();
  if (check_ret == -1) {
    result = 0xffffffff;
  }
  else {
    check_ret = sram_wait_for_flag_with_timeout_100f0e2c();
    if (check_ret == -1) {
      result = 0xffffffff;
    }
    else {
      check_ret = sram_retry_acquire_resource_0x209();
      if (check_ret == -1) {
        result = 0xffffffff;
      }
      else {
        check_ret = sram_check_then_fetch_value();
        if (check_ret == -1) {
          result = 0xffffffff;
        }
        else {
          check_ret = sram_check_five_conditions();
          if (check_ret == -1) {
            result = 0xffffffff;
          }
          else {
            check_ret = sram_check_two_conditions_sequentially();
            if (check_ret == -1) {
              result = 0xffffffff;
            }
            else {
              check_ret = sram_check_and_init_state_flag();
              if (check_ret == -1) {
                result = 0xffffffff;
              }
              else {
                check_ret = sram_calculate_exposure_time_us(&init_word);
                if (check_ret == -1) {
                  result = 0xffffffff;
                }
                else {
                  sram_call_handler_with_two_state_toggles(init_word);
                  result = 0;
                }
              }
            }
          }
        }
      }
    }
  }
  return result;
}

/* @k10d sram_select_divisor_for_limit @ 0x100f15dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

void sram_select_divisor_for_limit(int limit)

{
  uint selected_bit;
  int divisor;
  int shift;

  selected_bit = 0;
  if (25000 < limit) {
    limit = 25000;
  }
  shift = 0;
  do {
    divisor = 2 << ((byte)shift & 0x1f);
    if ((int)(0xc15c / divisor + (uint)(0xc15c % divisor != 0)) <= limit) {
      selected_bit = 1 << ((byte)shift & 0x1f) & 0xff;
      break;
    }
    shift = shift + 1;
  } while (shift < 8);
  sram_set_high_byte_of_word(selected_bit);
  return;
}

/* @k10d sram_set_bit1_in_dat_800482d4_100f1d98 @ 0x100f1d98
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Sets or clears bit 1 of the byte at offset 0x28 in the structure at DAT_800482d4 based
 *   on param_1.
 * summary:
 *   The function performs a read-modify-write on a single byte in SDRAM. It clears bit 1
 *   (mask 0xfd) and sets it if the least significant bit of param_1 is 1. No other bits in
 *   the byte are modified. The role of the structure at DAT_800482d4 is unknown.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_set_bit1_in_dat_800482d4_100f1d98(byte flag)

{
  /* read-modify-write: clear bit 1, set it from LSB of flag, at offset 0x28 in the
   * structure whose pointer is stored in _DAT_800482d4 */
  *(byte *)(_DAT_800482d4/*SDRAM*/ + 0x28) = *(byte *)(_DAT_800482d4/*SDRAM*/ + 0x28) & 0xfd | (flag & 1) << 1;
  return;
}

/* @k10d sram_set_bit1_in_dat_800482d4_100f1eec @ 0x100f1eec
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Sets or clears bit 1 of the byte at offset 0x2f in DAT_800482d4 based on param_1.
 * summary:
 *   The function reads the byte at _DAT_800482d4 + 0x2f, masks out bit 1 (0x02), and sets
 *   it if param_1 is non-zero. It then writes the result back to the same location. No
 *   other side effects or callees are present. The role of DAT_800482d4 is unknown.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_set_bit1_in_dat_800482d4_100f1eec(int set_flag)

{
  /* _DAT_800482d4 holds a 32-bit pointer; dereference it to reach the object */
  uint8_t *obj = (uint8_t *)(_DAT_800482d4);
  obj[0x2f] = obj[0x2f] & 0xfd | (set_flag != 0) << 1;
}

/* @k10d sram_set_bit_2_in_dat_800482d4_100f1d40 @ 0x100f1d40
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Sets or clears bit 2 of a 16-bit field at offset 0x2c in DAT_800482d4 based on the low
 *   bit of param_1.
 * summary:
 *   The function reads a 16-bit value from DAT_800482d4 + 0x2c, masks out bit 2, and sets
 *   it if the least significant bit of param_1 is 1. It then writes the modified value back
 *   to the same location. No other memory locations are accessed and no callees are
 *   invoked. The role of DAT_800482d4 is not determinable from the pseudocode alone.
 * @end */

void sram_set_bit_2_in_dat_800482d4_100f1d40(ushort bit2_enable)
{
  /* The base pointer word at DAT_800482d4 is read once for the field read and once for
   * the field write (two word loads, as in the original); hoisting it into a local
   * would drop one load, so the base is kept in both expressions. */
  *(ushort *)(_DAT_800482d4/*SDRAM*/ + 0x2c) =
       *(ushort *)(_DAT_800482d4/*SDRAM*/ + 0x2c) & 0xfffb | (bit2_enable & 1) << 2;
  return;
}

/* @k10d sram_set_bit_2_in_dat_800482d4_100f1ec6 @ 0x100f1ec6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Sets or clears bit 2 of the byte at offset 0x2f in DAT_800482d4 based on param_1.
 * summary:
 *   The function performs a read-modify-write on a single byte in SDRAM (0x800482d4 +
 *   0x2f). It masks out bit 2 (0x04) and then sets it if param_1 is non-zero. No other bits
 *   in the byte are modified. The role of DAT_800482d4 is unknown, so the specific
 *   subsystem cannot be determined.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_set_bit_2_in_dat_800482d4_100f1ec6(int set_bit)
{
  uint8_t *base = (uint8_t *)_DAT_800482d4;
  base[0x2f] = base[0x2f] & 0xfb | (set_bit != 0) << 2;
  return;
}

/* @k10d sram_set_bit_in_dat_800482d4_100f1d5e @ 0x100f1d5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_set_bit_in_dat_800482d4_100f1d5e(byte bit_value)

{
  /* _DAT_800482d4 holds a base pointer; the flag byte is at base+0x29.
     Both the read and the write must re-dereference the pointer (2 word loads). */
  *(byte *)(_DAT_800482d4 + 0x29) = *(byte *)(_DAT_800482d4 + 0x29) & 0xfe | (bit_value & 1);
}

/* @k10d sram_set_bit_in_dat_800482d4_100f1dce @ 0x100f1dce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Sets or clears bit 0 of the 16-bit value at DAT_800482d4+0x2c based on param_1.
 * summary:
 *   The function performs a read-modify-write on a 16-bit field in SDRAM (0x800482d4+0x2c).
 *   It masks out bit 0 and ORs in the least significant bit of param_1, leaving all other
 *   bits unchanged. No other memory locations are accessed and no callees are invoked.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_set_bit_in_dat_800482d4_100f1dce(ushort bit0)

{
  ushort current = *(ushort *)(_DAT_800482d4/*SDRAM*/ + 0x2c);
  *(ushort *)(_DAT_800482d4/*SDRAM*/ + 0x2c) = current & 0xfffe | bit0 & 1;
  return;
}

/* @k10d sram_set_bit_in_dat_800482d4_100f1eaa @ 0x100f1eaa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Sets or clears bit 0 of the byte at offset 0x2f in the DAT_800482d4 structure.
 * summary:
 *   The function performs a read-modify-write on a single byte located at _DAT_800482d4 +
 *   0x2f. It masks out bit 0 and ORs in the least significant bit of param_1, effectively
 *   setting or clearing that specific flag. No other memory locations are accessed and no
 *   callees are invoked.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_set_bit_in_dat_800482d4_100f1eaa(byte flag_value)

{
  *(byte *)(_DAT_800482d4/*SDRAM*/ + 0x2f) = *(byte *)(_DAT_800482d4/*SDRAM*/ + 0x2f) & 0xfe | flag_value & 1;
  return;
}

/* @k10d sram_set_bits_1_to_3_of_byte @ 0x100f1d7a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Sets bits 1-3 of a byte at a fixed offset in a global structure to the lower 3 bits of
 *   the input parameter.
 * summary:
 *   The function reads a byte from the global structure at _DAT_800482d4 + 0x29, masks out
 *   bits 1, 2, and 3 (using mask 0xf1), and sets them to the lower 3 bits of param_1. It
 *   then writes the result back to the same location. No other side effects or callees are
 *   involved.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_set_bits_1_to_3_of_byte(byte param_1)

{
  *(byte *)(_DAT_800482d4/*SDRAM*/ + 0x29) = *(byte *)(_DAT_800482d4/*SDRAM*/ + 0x29) & 0xf1 | (param_1 & 7) << 1;
  return;
}

/* @k10d sram_set_error_flag_and_halt @ 0x100f0a1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * note: the "halt" name is a decompiler misnomer. This issues a command via the low-memory
 *   coprocessor mailbox (0x48/0x4e) and waits for param_1 hardware acks (bit 2 of 0x4e, raised
 *   by the vec31 coprocessor IRQ), clearing the ack each time, then clears the mailbox. The
 *   decompiler collapsed the ack poll-wait into __halt() and dropped the continuation
 *   ("Removing unreachable block (ram,0x100f0a58)"), which hangs the recompile forever.
 * @end */

void __attribute__((noinline)) sram_set_error_flag_and_halt(int ack_count)

{
  volatile unsigned short *mailbox_reg = (volatile unsigned short *)0x48;
  volatile unsigned short *status_reg  = (volatile unsigned short *)0x4e;
  int ack_idx;

  if (ack_count == 0) {
    return;
  }
  *status_reg  = 0;
  *mailbox_reg = 0x80d;
  *status_reg  = 0x813;
  /* ack_count < 0 falls straight through to the final clear (the loop body never runs). */
  for (ack_idx = 0; ack_idx < ack_count; ack_idx++) {
    while ((*status_reg & 4) == 0) {
      /* spin until the coprocessor sets the ack bit (vec31 IRQ handler) */
    }
    *status_reg = (unsigned short)(*status_reg & 0xfffb);  /* consume the ack */
  }
  *status_reg = 0;
}

/* @k10d sram_set_flag_and_call_helper_100f09ba @ 0x100f09ba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

void sram_set_flag_and_call_helper_100f09ba(void)

{
  DAT_50000106 = 0x80;
  sram_set_error_flag_and_halt(10);
  return;
}

/* @k10d sram_set_flag_and_halt @ 0x100f1c5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * note: B-7 misnomer — a coprocessor command+ack handshake (sibling of sram_set_error_flag_and_halt,
 *   different mailbox offsets/command). Writes cmd 0x80e->*0x58, 0x813->*0x5e, then waits param_1
 *   times for *0x5e & 4 (ack from the vec31 IRQ), clearing it each time, then clears *0x5e. The
 *   decompiler collapsed the ack poll into __halt() and dropped the continuation.
 * @end */

void __attribute__((noinline)) sram_set_flag_and_halt(int ack_count)

{
  volatile unsigned short *cmd_reg    = (volatile unsigned short *)0x58;
  volatile unsigned short *status_reg = (volatile unsigned short *)0x5e;
  uint ack_iter;

  if (ack_count == 0) {
    return;
  }
  *status_reg = 0;
  *cmd_reg    = 0x80e;
  *status_reg = 0x813;
  for (ack_iter = 0; ack_iter < (uint)ack_count; ack_iter++) {
    while ((*status_reg & 4) == 0) {
      /* spin until coprocessor sets ack bit 2 in 0x5e */
    }
    *status_reg = (unsigned short)(*status_reg & 0xfffb); /* clear ack bit 2 */
  }
  *status_reg = 0;
}

/* @k10d sram_set_flag_from_state_bit @ 0x100f1078
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_set_flag_from_state_bit(void)

{
  DAT_800480cc/*SDRAM*/ = 2;
  /* bit 18 of the state word: if clear, clear the flag */
  if (((_DAT_800480c4/*SDRAM*/ & 0xfffff) >> 0x10 & 4) == 0) {
    DAT_800480cc/*SDRAM*/ = 0;
  }
  return;
}

/* @k10d sram_set_high_byte_of_word @ 0x100f1db6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_set_high_byte_of_word(short high_byte)

{
  uint32_t base = *(uint32_t *)_DAT_800482d4/*SDRAM*/;  /* ld @r12,r1 : pointer word */
  ushort *reg = (ushort *)(base + 0x2c);                /* lduh/sth @(r13,r1) */
  *reg = *reg & 0xff | high_byte << 8;
  return;
}

/* @k10d sram_set_low_nibble_of_byte @ 0x100f1dea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_set_low_nibble_of_byte(byte low_nibble)
{
  /* _DAT_800482d4 holds a base pointer; the target byte is at offset 0x2e.
   * Preserve the high nibble, replace the low nibble with (low_nibble & 0xf). */
  *(byte *)(_DAT_800482d4 + 0x2e) =
      (*(byte *)(_DAT_800482d4 + 0x2e) & 0xf0) | (low_nibble & 0xf);
}

/* @k10d sram_set_status_code_based_on_checks @ 0x100f16d6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Resets state, conditionally queries two status functions, and sets a status code (5, 6,
 *   or 7) based on their results.
 * summary:
 *   The function first calls two initialization/reset routines
 *   (sram_set_bit_2_in_dat_800482d4_100f1d40 and sram_set_bit_in_dat_800482d4_100f1d5e with 0). If
 *   the input parameter is 1, it calls a third routine, then evaluates two status-checking
 *   functions (sram_test_bit_10_of_dat_800482d4 and sram_test_bit_in_dat_800482d4). Depending on
 *   which checks return zero, it sets a local variable to 5, 6, or 7. This value is passed
 *   to sram_set_bits_1_to_3_of_byte, and finally sram_set_bit_in_dat_800482d4_100f1d5e is called with
 *   1. The specific subsystem is not identifiable from the available callee names.
 * @end */

void sram_set_status_code_based_on_checks(int enable_status_check)

{
  int check_result;
  uint32_t status_code;

  sram_set_bit_2_in_dat_800482d4_100f1d40(0);
  sram_set_bit_in_dat_800482d4_100f1d5e(0);
  if (enable_status_check == 1) {
    sram_set_bits_1_to_3_of_byte(0);
    check_result = sram_test_bit_10_of_dat_800482d4();
    if (check_result == 0) {
      check_result = sram_test_bit_in_dat_800482d4();
      status_code = 6;
      if (check_result == 0) {
        status_code = 7;
      }
    }
    else {
      status_code = 5;
    }
    sram_set_bits_1_to_3_of_byte(status_code);
    sram_set_bit_in_dat_800482d4_100f1d5e(1);
  }
  return;
}

/* @k10d sram_set_two_register_bits @ 0x100f1a02
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Sets bits in two separate registers by OR-ing input masks with their current values.
 * summary:
 *   Reads the current value of a register via sram_read_word_at_dat_offset_100f1f90 and writes
 *   back the result of OR-ing it with param_1 using sram_store_word_at_dat_offset_100f1f82. It
 *   then reads a second register via sram_read_word_at_dat_offset_100f1fc8 and writes back the
 *   result of OR-ing it with param_2 using sram_store_word_at_dat_offset_100f1fba. The specific
 *   hardware registers and their roles are not identifiable from the provided pseudocode or
 *   callee names.
 * @end */

void sram_set_two_register_bits(ushort mask_a, ushort mask_b)

{
  ushort reg_value;

  reg_value = sram_read_word_at_dat_offset_100f1f90();
  sram_store_word_at_dat_offset_100f1f82(reg_value | mask_a);
  reg_value = sram_read_word_at_dat_offset_100f1fc8();
  sram_store_word_at_dat_offset_100f1fba(reg_value | mask_b);
  return;
}

/* @k10d sram_store_halfword_at_dat_offset @ 0x100f1fac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_store_halfword_at_dat_offset(uint16_t value)
{
    /* _DAT_800482d4 holds a base pointer; store the halfword at offset 0x32 from it */
    *(uint16_t *)(_DAT_800482d4/*SDRAM*/ + 0x32) = value;
    return;
}

/* @k10d sram_store_two_values_from_helper @ 0x100f1050
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Calls an unknown helper twice and stores the results into two adjacent SDRAM globals.
 * summary:
 *   The function invokes sram_get_sram_field_at_offset_0x20 twice, writing the first return
 *   value to _DAT_800480c4 and the second to _DAT_800480c8. It then returns 0. The role of
 *   the helper and the stored values is not determinable from the provided pseudocode and
 *   callee list.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_store_two_values_from_helper(void)
{
  _DAT_800480c4/*SDRAM*/ = sram_get_sram_field_at_offset_0x20();
  _DAT_800480c8/*SDRAM*/ = sram_get_sram_field_at_offset_0x20();
  return 0;
}

/* @k10d sram_store_value_at_dat_800482d4_offset_0x34 @ 0x100f1f74
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_store_value_at_dat_800482d4_offset_0x34(uint16_t value)

{
  /* _DAT_800482d4 holds a base pointer in SDRAM; store value at offset 0x34 from it */
  *(uint16_t *)(_DAT_800482d4 + 0x34) = value;
  return;
}

/* @k10d sram_store_value_at_dat_offset_100f1f2e @ 0x100f1f2e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_store_value_at_dat_offset_100f1f2e(uint16_t value)

{
  /* _DAT_800482d4 holds a 32-bit SDRAM base pointer; store value at base+4 */
  *(uint16_t *)(_DAT_800482d4 + 4) = value;
  return;
}

/* @k10d sram_store_value_at_dat_offset_100f1f4a @ 0x100f1f4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_store_value_at_dat_offset_100f1f4a(uint16_t value)

{
  /* store halfword at offset 0xc of the object pointed to by the global pointer at 0x800482d4 */
  *(uint16_t *)(_DAT_800482d4/*SDRAM*/ + 0xc) = value;
  return;
}

/* @k10d sram_store_value_at_dat_offset_100f1f58 @ 0x100f1f58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_store_value_at_dat_offset_100f1f58(uint16_t event_code)

{
  /* _DAT_800482d4 holds the base of the SDRAM param block; write the
   * 16-bit event code at byte offset 0xe within it. */
  uint32_t sram_param_base = _DAT_800482d4/*SDRAM*/;
  *(uint16_t *)(sram_param_base + 0xe) = event_code;
  return;
}

/* @k10d sram_store_value_at_dat_offset_8 @ 0x100f1f3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_store_value_at_dat_offset_8(uint32_t value)

{
  /* _DAT_800482d4 holds a base pointer; write the value at byte offset 8 of it. */
  uint32_t *base = (uint32_t *)_DAT_800482d4;
  base[2] = value;
  return;
}

/* @k10d sram_store_word_at_dat_offset_100f1f82 @ 0x100f1f82
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_store_word_at_dat_offset_100f1f82(uint16_t value)

{
  uint32_t reg_addr = _DAT_800482d4/*SDRAM*/ + 0x34;
  *(uint16_t *)reg_addr = value;
  return;
}

/* @k10d sram_store_word_at_dat_offset_100f1fba @ 0x100f1fba
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_store_word_at_dat_offset_100f1fba(uint16_t value)
{
  /* _DAT_800482d4 (SDRAM) holds a base address; write the 16-bit value
   * to offset 0x36 of the object it points at. */
  uint16_t *field = (uint16_t *)(_DAT_800482d4 + 0x36);
  *field = value;
}

/* @k10d sram_test_bit_10_of_dat_800482d4 @ 0x100f1e14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sram_test_bit_10_of_dat_800482d4(void)

{
  uint32_t base = _DAT_800482d4;
  uint16_t field = *(uint16_t *)(base + 0x42);
  return (int)((uint)field << 0x15) < 0;
}

/* @k10d sram_test_bit_13_of_dat_800482d4 @ 0x100f1e5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool __attribute__((noinline)) sram_test_bit_13_of_dat_800482d4(void)

{
  volatile int *base = (volatile int *)_DAT_800482d4;
  return (base[9] << 14) < 0; /* bit 17 of the word at offset 0x24 */
}

/* @k10d sram_test_bit_16_of_status_word @ 0x100f1d2c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 16 is set in the value returned by sram_get_sram_field_at_offset_0x24.
 * summary:
 *   Calls sram_get_sram_field_at_offset_0x24 to obtain a 32-bit status or flag word, then masks
 *   it with 0x10000 to test bit 16. The result is returned as a boolean. The specific
 *   meaning of bit 16 and the source of the status word are not determinable from the
 *   provided pseudocode and unknown callee.
 * @end */

bool sram_test_bit_16_of_status_word(void)

{
  uint status_word;

  status_word = sram_get_sram_field_at_offset_0x24();
  return (status_word & 0x10000) != 0;
}

/* @k10d sram_test_bit_1_of_dat_800482d4 @ 0x100f1e90
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Returns true if bit 1 of the integer at DAT_800482d4+0x24 is set.
 * summary:
 *   Reads a 32-bit value from SDRAM at offset 0x24 from DAT_800482d4 and tests bit 1 using
 *   the Ghidra sign-bit idiom (<< 0x1e). No callees are invoked. The role of the underlying
 *   state flag is not determinable from this code alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sram_test_bit_1_of_dat_800482d4(void)
{
  /* _DAT_800482d4 holds a pointer; load the status word at offset 0x24 from it */
  int status_word = *(int *)(_DAT_800482d4 + 0x24);
  /* sign-bit idiom: shift bit 1 into the sign position, test negative */
  return (status_word << 0x1e) < 0;
}

/* @k10d sram_test_bit_1_of_dat_800482d4_2c @ 0x100f1e44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sram_test_bit_1_of_dat_800482d4_2c(void)

{
  uint32_t base = _DAT_800482d4;
  uint16_t field = *(uint16_t *)(base + 0x2c);
  return (int)((uint)field << 0x1e) < 0;
}

/* @k10d sram_test_bit_in_dat_800482d4 @ 0x100f1e2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool sram_test_bit_in_dat_800482d4(void)

{
  uint16_t status_word = *(uint16_t *)(_DAT_800482d4 + 0x42);
  return (int)((uint)status_word << 0x16) < 0; /* bit 9 of the status halfword */
}

/* @k10d sram_toggle_two_subsystems_on_param @ 0x100f16b2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

void sram_toggle_two_subsystems_on_param(int enable)

{
  int bit1_test;

  if (enable == 0) {
    sram_set_bit_2_in_dat_800482d4_100f1d40(0);
    sram_set_bit_in_dat_800482d4_100f1dce(0);
  }
  else {
    sram_set_bit_in_dat_800482d4_100f1dce(1);
    bit1_test = sram_test_bit_1_of_dat_800482d4_2c();
    if (bit1_test != 0) {
      sram_set_bit_2_in_dat_800482d4_100f1d40(1);
    }
  }
  return;
}

/* @k10d sram_update_16bit_counter_field @ 0x100f0f50
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Updates a 16-bit counter field in DAT_800480bc by incrementing a value derived from
 *   DAT_800480a0 and DAT_800480a4.
 * summary:
 *   The function reads two 32-bit globals (DAT_800480a0 and DAT_800480a4), extracts
 *   specific bit fields, combines them into a 16-bit value, increments it, and stores the
 *   result in DAT_800480bc. The bit manipulation involves shifting the lower 2 bits of
 *   DAT_800480a0 left by 10, ORing with the upper 10 bits of DAT_800480a4 (bits 22-31), and
 *   adding 1. The shift amount for the final addition is derived from bits 13-15 of
 *   DAT_800480a4. No callees are present, and the specific camera subsystem role is not
 *   determinable from the pseudocode alone.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_update_16bit_counter_field(void)

{
  uint32_t counter_base = _DAT_800480a0/*SDRAM*/;
  uint32_t counter_ctrl = _DAT_800480a4/*SDRAM*/;
  uint32_t counter_out;

  // bits 0-1 of counter_base shifted to positions 10-11
  uint32_t low_field = (counter_base & 3) << 10;

  // bits 22-31 of counter_ctrl (upper 10 bits)
  uint32_t high_field = counter_ctrl >> 0x16;

  // combine, increment, then shift left by (bits 7-9 of counter_ctrl + 2)
  uint32_t combined = (low_field | high_field) + 1;
  uint32_t shift_amt = (uint32_t)(byte)((counter_ctrl << 0x16) >> 0x1d) + 2;

  counter_out = combined << shift_amt;
  _DAT_800480bc/*SDRAM*/ = counter_out;
  return;
}

/* @k10d sram_validate_index_against_limit @ 0x100f0c66
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks if param_1 is below a global limit and param_2 is a valid non-zero index within
 *   that limit.
 * summary:
 *   The function compares param_1 against the global variable _DAT_800480bc. If param_1 is
 *   less than the limit, param_2 is non-zero and less than or equal to the limit, and
 *   param_3 is non-zero, it returns 0. Otherwise, it stores param_1 into the memory
 *   location pointed to by param_4 and returns 0xffffffff. The role of the global limit and
 *   the specific parameters is not determinable from the provided context.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_validate_index_against_limit(uint start_index, uint count, int base_offset, uint *out_ptr)

{
  uint32_t result;

  if ((((start_index < _DAT_800480bc/*SDRAM*/) && (count != 0)) && (count <= _DAT_800480bc/*SDRAM*/)) &&
      (base_offset != 0)) {
    result = 0;
  }
  else {
    *out_ptr = start_index;
    result = 0xffffffff;
  }
  return result;
}

/* @k10d sram_wait_for_bit16_clear @ 0x100f0b1c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

uint32_t __attribute__((noinline)) sram_wait_for_bit16_clear(void)

{
  uint sram_field;

  sram_field = sram_get_sram_field_at_offset_0x24();
  while ((sram_field & 0x10000) != 0) {
    sram_field = sram_get_sram_field_at_offset_0x24();
  }
  return 1;
}

/* @k10d sram_wait_for_event_0x61a_once @ 0x100f13d0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks a global flag, waits for event 0x61a, processes it, and checks a status word for
 *   error bits.
 * summary:
 *   First calls sram_test_bit_16_of_status_word to check a condition; if non-zero, enters a loop
 *   (max 1 iteration) that calls sram_check_two_status_flags(0x61a) to wait for a specific
 *   event. If the event is available (return != -1), it calls
 *   sram_store_value_at_dat_offset_8(param_1) to process the event,
 *   sram_dispatch_event_with_retry(0x61a, 0) to clear/acknowledge it, and
 *   sram_call_helper_with_zero_arg_100f19a0 to read a status word. It returns 0xffffffff if the
 *   status word has any bits set in the mask 0x8f3f0000, otherwise 0. Returns 0xffffffff if
 *   the initial condition fails or the event is not available.
 * @end */

uint32_t sram_wait_for_event_0x61a_once(uint32_t store_value)

{
  int status_result;
  uint32_t status_word;
  short retry_count;
  bool should_retry;

  status_result = sram_test_bit_16_of_status_word();
  if (status_result != 0) {
    retry_count = 1;
    do {
      status_result = sram_check_two_status_flags(0x61a);
      if (status_result != -1) {
        sram_store_value_at_dat_offset_8(store_value);
        sram_dispatch_event_with_retry(0x61a, 0);
        status_word = sram_call_helper_with_zero_arg_100f19a0();
        if ((status_word & 0x8f3f0000) != 0) {
          return 0xffffffff;
        }
        return 0;
      }
      should_retry = retry_count != 0;
      retry_count = retry_count + -1;
    } while (should_retry);
  }
  return 0xffffffff;
}

/* @k10d sram_wait_for_event_and_acknowledge @ 0x100f1310
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Polls for a specific event ID, acknowledges it, and checks a status word for error
 *   bits.
 * summary:
 *   The function first checks a condition via sram_test_bit_16_of_status_word. If true, it
 *   enters a retry loop (up to 2 times) calling sram_check_two_status_flags with ID 0x113a. If
 *   the event is found (return != -1), it calls sram_store_value_at_dat_offset_8 with a shifted
 *   parameter, acknowledges the event via sram_dispatch_event_with_retry, and reads a status
 *   word via sram_call_helper_with_zero_arg_100f19a0. It returns an error if specific high bits
 *   (0xcf3f0000) are set in the status word, otherwise success. If the event is not found
 *   after retries, it returns an error.
 * @end */

uint32_t sram_wait_for_event_and_acknowledge(int event_id)

{
  int result;
  uint32_t status_word;
  char retry_count;
  bool should_retry;

  result = sram_test_bit_16_of_status_word();
  if (result != 0) {
    retry_count = 1;
    do {
      result = sram_check_two_status_flags(0x113a);
      if (result != -1) {
        sram_store_value_at_dat_offset_8(event_id << 9);
        sram_dispatch_event_with_retry(0x113a, 0x10);
        status_word = sram_call_helper_with_zero_arg_100f19a0();
        if ((status_word & 0xcf3f0000) != 0) {
          return 0xffffffff;
        }
        return 0;
      }
      should_retry = (retry_count != 0);
      retry_count--;
    } while (should_retry);
  }
  return 0xffffffff;
}

/* @k10d sram_wait_for_event_then_cleanup @ 0x100f124c
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks a condition, waits for an event with a single retry, and performs cleanup if the
 *   event is found.
 * summary:
 *   The function first calls sram_test_bit_16_of_status_word to check a condition. If the
 *   condition is non-zero, it enters a loop that calls sram_check_two_status_flags with argument
 *   0x909. If sram_check_two_status_flags returns a value other than -1, the function calls
 *   sram_store_value_at_dat_offset_8, sram_dispatch_event_with_retry, sram_fill_four_word_array, and
 *   sram_update_16bit_counter_field before returning 0. If the event is not found, the loop
 *   retries once (controlled by sVar2) before returning -1. The specific subsystem is not
 *   identifiable from the available information.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t sram_wait_for_event_then_cleanup(void)

{
  int status_result;
  short retry_count;
  bool should_retry;

  status_result = sram_test_bit_16_of_status_word();
  if (status_result != 0) {
    retry_count = 1;
    do {
      status_result = sram_check_two_status_flags(0x909);
      if (status_result != -1) {
        sram_store_value_at_dat_offset_8(_DAT_80048098/*SDRAM*/);
        sram_dispatch_event_with_retry(0x909, 0);
        sram_fill_four_word_array(&DAT_8004809c/*SDRAM*/);
        sram_update_16bit_counter_field();
        return 0;
      }
      should_retry = retry_count != 0;
      retry_count = retry_count + -1;
    } while (should_retry);
  }
  return 0xffffffff;
}

/* @k10d sram_wait_for_event_with_retry @ 0x100f14a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

uint32_t sram_wait_for_event_with_retry(uint32_t event_value)

{
  int bit16_result;
  int flag_check;
  int helper_result;
  char retry_count;
  bool retry_pending;

  bit16_result = sram_test_bit_16_of_status_word();
  if (bit16_result != 0) {
    retry_count = 1;
    do {
      flag_check = sram_check_two_status_flags(0x2902);
      if (flag_check != -1) {
        sram_store_value_at_dat_offset_8(event_value);
        sram_dispatch_event_with_retry(0x2902, 0);
        helper_result = sram_call_helper_with_zero_arg_100f19a0();
        if (helper_result != -1) {
          return 0;
        }
      }
      retry_pending = (retry_count != 0);
      retry_count = retry_count - 1;
    } while (retry_pending);
  }
  return 0xffffffff;
}

/* @k10d sram_wait_for_flag_with_timeout_100f0e2c @ 0x100f0e2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

uint32_t sram_wait_for_flag_with_timeout_100f0e2c(void)

{
  int status;
  uint helper_result;
  short retry_count;
  bool timed_out;

  sram_set_flag_and_halt(100);
  retry_count = 100;
  while (true) {
    status = sram_poll_status_until_bit5_set();
    if (status != 0) {
      return 0xffffffff;
    }
    status = sram_wait_for_event_with_retry(0xff8000);
    if ((status == 0) &&
        (helper_result = sram_call_helper_with_zero_arg_100f19a0(),
         (helper_result & 0x80000000) != 0)) {
      break;
    }
    sram_set_flag_and_halt(1);
    timed_out = (retry_count == 0);
    retry_count = retry_count + -1;
    if (timed_out) {
      return 0xffffffff;
    }
  }
  return 0;
}

/* @k10d sram_write_buffer_in_chunks_100f0a94 @ 0x100f0a94
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes a buffer to a destination in 256-byte chunks, toggling a control flag between
 *   iterations.
 * summary:
 *   Calls sram_init_p67_base_and_vectors and checks a status via sram_check_status_is_zero_100f0b4e.
 *   If param_2 is zero, it performs a single write via sram_loop_call_helper_with_offset.
 *   Otherwise, it loops 64 times (0x4000 / 0x100), calling sram_invoke_function_pointer with a
 *   toggling boolean and sram_loop_call_helper_with_offset with an incrementing offset. Returns
 *   1 on success, 0 on failure.
 * @end */

uint32_t sram_write_buffer_in_chunks_100f0a94(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  bool bVar3;
  uint32_t auStack_c[1];
  
  sram_init_p67_base_and_vectors();
  if (param_2 == 0) {
    iVar1 = sram_check_status_is_zero_100f0b4e();
    if ((iVar1 != 0) && (iVar1 = sram_loop_call_helper_with_offset(0,1,param_1,auStack_c), iVar1 == 0)) {
LAB_100f0b08:
      sram_invoke_function_pointer(0);
      return 1;
    }
  }
  else {
    iVar1 = sram_check_status_is_zero_100f0b4e();
    if (iVar1 != 0) {
      bVar3 = true;
      uVar2 = 0;
      do {
        sram_invoke_function_pointer(bVar3);
        bVar3 = !bVar3;
        iVar1 = sram_loop_call_helper_with_offset(uVar2,0x100,uVar2 * 0x200 + param_1,auStack_c);
        if (iVar1 != 0) {
          return 0;
        }
        uVar2 = uVar2 + 0x100 & 0xffff;
      } while (uVar2 < 0x4000);
      goto LAB_100f0b08;
    }
  }
  return 0;
}

/* @k10d sram_write_byte_and_call_helper_100f098c @ 0x100f098c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes 0x80 to DAT_50000106 and calls sram_set_error_flag_and_halt with argument 10.
 * summary:
 *   The function sets the global DAT_50000106 to the value 0x80. It then invokes the callee
 *   sram_set_error_flag_and_halt, passing the integer constant 10 as the first argument. No
 *   other operations or side effects are visible in the pseudocode.
 * @end */

void sram_write_byte_and_call_helper_100f098c(void)

{
  DAT_50000106 = 0xa0;
  DAT_50000106 = 0x80;
  sram_set_error_flag_and_halt(10);
  return;
}

/* @k10d sram_write_byte_and_call_helper_100f09a6 @ 0x100f09a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes 0xa0 to DAT_50000106 and calls sram_set_error_flag_and_halt with argument 10.
 * summary:
 *   The function sets the global DAT_50000106 to the constant 0xa0. It then invokes the
 *   callee sram_set_error_flag_and_halt, passing the integer 10 as the first argument. No other
 *   operations or side effects are visible in the pseudocode.
 * @end */

void sram_write_byte_and_call_helper_100f09a6(void)

{
  DAT_50000106 = 0xa0;
  sram_set_error_flag_and_halt(10);
  return;
}

/* @k10d sram_write_byte_to_dat_50000106 @ 0x100f09e8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes the constant 0x80 to the global variable DAT_50000106.
 * summary:
 *   The function performs a single store operation, setting DAT_50000106 to 0x80. No other
 *   memory locations are accessed and no functions are called. The role of DAT_50000106 is
 *   not determinable from the provided pseudocode.
 * @end */

void sram_write_byte_to_dat_50000106(void)

{
  byte bVar1;
  
  DAT_50000106 = 0xc0;
  bVar1 = DAT_50000106;
  while ((bVar1 & 1) == 1) {
    bVar1 = DAT_50000106;
  }
  DAT_50000106 = 0x80;
  return;
}

/* @k10d sram_write_e0_to_50000106_and_call_helper @ 0x100f09ce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes 0xe0 to global DAT_50000106 then calls sram_set_error_flag_and_halt with argument 10.
 * summary:
 *   The function performs a single store of the constant 0xe0 into the global DAT_50000106,
 *   then invokes sram_set_error_flag_and_halt passing the integer 10. No other operations,
 *   loops, or side effects are visible in the pseudocode. The role of DAT_50000106 and
 *   sram_set_error_flag_and_halt is not determinable from the provided information.
 * @end */

void sram_write_e0_to_50000106_and_call_helper(void)
{
  DAT_50000106 = 0xc0;
  DAT_50000106 = 0xe0;
  sram_set_error_flag_and_halt(10);
  return;
}

/* @k10d sram_write_initial_config_values @ 0x100f0264
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Sets three bytes to 0xf and writes specific constants to memory addresses
 *   0x50000000-0x50000006.
 * summary:
 *   The function initializes a small block of memory at 0x488-0x48a with the value 0xf. It
 *   then writes the constants 0x3fc7, 0x50, and 0x71d to addresses 0x50000002, 0x50000004,
 *   and 0x50000006 respectively. Finally, it clears bits 4 and 5 of the 16-bit value at
 *   0x50000000 by ANDing it with 0xff7e. No callees are invoked.
 * @end */

void sram_write_initial_config_values(void)

{
  ushort uVar1;
  
  uVar1 = DAT_50000000;
  DAT_50000000 = uVar1 | 1;
  uVar1 = DAT_50000000;
  DAT_50000000 = uVar1 & 0xff7f;
  DAT_00000488 = 0xf;
  DAT_00000489 = 0xf;
  DAT_0000048a = 0xf;
  DAT_50000002 = 0x3fc7;
  DAT_50000004 = 0x50;
  DAT_50000006 = 0x471d;
  uVar1 = DAT_50000006;
  DAT_50000006 = uVar1 & 0xbfff;
  uVar1 = DAT_50000000;
  if ((uVar1 & 1) != 0) {
    uVar1 = DAT_50000000;
    DAT_50000000 = uVar1 & 0xfffe;
  }
  return;
}

/* @k10d sram_write_three_config_bytes_and_call_helper @ 0x100f094a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Writes three specific byte values to consecutive DAT globals and calls a helper with
 *   argument 10.
 * summary:
 *   The function sets DAT_50000306 to 0, DAT_50000206 to 0xf0, and DAT_50000106 to 0xe0. It
 *   then calls sram_set_error_flag_and_halt with the integer argument 10. The roles of the DAT
 *   globals and the callee are not determinable from the provided context.
 * @end */

void sram_write_three_config_bytes_and_call_helper(void)

{
  DAT_50000106 = 0;
  DAT_50000206 = 0xf0;
  DAT_50000306 = 0;
  DAT_50000106 = 0xd0;
  DAT_50000206 = 0xf0;
  DAT_50000106 = 0xe0;
  sram_set_error_flag_and_halt(10);
  return;
}

/* @k10d sram_write_three_mmio_registers_100f039a @ 0x100f039a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void sram_write_three_mmio_registers_100f039a(void)

{
  /* Set bit 15 of the 0x40040000 control register, then clear the
   * 0x400403F2 and 0x40060000 (keypad) registers. */
  _DAT_40040000 = 0x8000;
  _DAT_400403f2 = 0;
  _DAT_40060000 = 0;
  return;
}
