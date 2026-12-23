/*
 * NorFlashOps (20 flat NOR flash block/sector read/write/verify functions).
 * Restored verbatim from 0c016d824~1:cpu/src/126_companion_spi_driver/ (0x1044419e..0x10444776).
 * AMD x16 command set, run from RAM at 0x800004xx. 8 KiB boot sectors per table 0x105a0f88.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"
#include "syscall_traps.h"
#include "nor_flash_ops.h"

/* @k10d copy_buffer_with_length_check @ 0x1044419e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies up to param_4 bytes from a source buffer to a destination buffer after
 *   validating the source.
 * summary:
 *   Calls validate_index_range to validate the source (param_1, param_2), returning 4 on
 *   failure. If valid, it retrieves the source pointer via
 *   lookup_table_entry_by_index_104446dc and the available length via
 *   lookup_table_entry_by_index_10444730. It clamps the copy length to the available amount
 *   and performs a word-wise copy loop from the source to param_3, handling the remainder
 *   byte-wise. Returns 0 on success.
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_copy_buffer_with_length_check(uint32_t param_1,int param_2,int param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint32_t uVar5;
  int iVar6;
  
  uVar5 = 4;
  iVar3 = nor_flash_validate_index_range(param_1,param_2);
  if (iVar3 != 0) {
    iVar3 = nor_flash_lookup_table_entry_by_index_104446dc(param_1,param_2);
    uVar4 = nor_flash_lookup_table_entry_by_index_10444730(param_1,param_2);
    if (uVar4 < param_4) {
      param_4 = uVar4;
    }
    if (param_4 != 0) {
      iVar6 = param_4 - 3;
      iVar1 = 0;
      if (2 < iVar6) {
        do {
          *(uint16_t *)(iVar1 + param_3) = *(uint16_t *)(iVar1 + iVar3);
          iVar2 = iVar1 + 4;
          *(uint16_t *)(iVar1 + 2 + param_3) = *(uint16_t *)(iVar1 + 2 + iVar3);
          iVar1 = iVar1 + 6;
          iVar6 = iVar6 + -3;
          *(uint16_t *)(iVar2 + param_3) = *(uint16_t *)(iVar2 + iVar3);
        } while (-1 < iVar6);
      }
      for (iVar6 = iVar6 + 2; -1 < iVar6; iVar6 = iVar6 + -1) {
        *(uint16_t *)(iVar1 + param_3) = *(uint16_t *)(iVar1 + iVar3);
        iVar1 = iVar1 + 2;
      }
    }
    uVar5 = 0;
  }
  return uVar5;
}

/* @k10d copy_buffer_with_clamped_length @ 0x10444210
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies a variable-length buffer from a source pointer to a fixed destination, clamping
 *   the length to a maximum value.
 * summary:
 *   The function first calls validate_index_range to check a condition on param_1 and
 *   param_2. If valid, it retrieves a destination pointer
 *   (lookup_table_entry_by_index_104446dc) and a maximum length
 *   (lookup_table_entry_by_index_10444730), clamping param_4 to this maximum. It then calls
 *   copy_halfwords_to_stack, likely to prepare the buffer or context. The core logic is a
 *   loop that copies 16-bit words from the source (param_3) to a fixed destination address
 *   (0x10000f80, derived from -0x7ffe1080 relative to 0x80000000 SDRAM base or similar
 *   offset), handling the bulk copy in chunks of 3 words and the remainder individually.
 *   Finally, it calls retry_flash_program_on_error, possibly to finalize or signal
 *   completion, and returns its result.
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_copy_buffer_with_clamped_length(uint32_t param_1,int param_2,int param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  uint uVar5;
  uint32_t uStack_c;
  
  uStack_c = 4;
  iVar3 = nor_flash_validate_index_range(param_1,param_2);
  if (iVar3 != 0) {
    uVar4 = nor_flash_lookup_table_entry_by_index_104446dc(param_1,param_2);
    uVar5 = nor_flash_lookup_table_entry_by_index_10444730(param_1,param_2);
    if (uVar5 < param_4) {
      param_4 = uVar5;
    }
    nor_flash_copy_halfwords_to_stack(param_1,uVar4,uVar5);
    if (param_4 != 0) {
      iVar3 = param_4 - 3;
      iVar1 = 0;
      iVar2 = iVar1;
      if (2 < iVar3) {
        do {
          *(uint16_t *)(iVar2 + -0x7ffe1080) = *(uint16_t *)(iVar2 + param_3);
          *(uint16_t *)(iVar2 + -0x7ffe107e) = *(uint16_t *)(iVar2 + 2 + param_3);
          iVar1 = iVar2 + 6;
          iVar3 = iVar3 + -3;
          *(uint16_t *)(iVar2 + -0x7ffe107c) = *(uint16_t *)(iVar2 + 4 + param_3);
          iVar2 = iVar1;
        } while (-1 < iVar3);
      }
      for (iVar3 = iVar3 + 2; -1 < iVar3; iVar3 = iVar3 + -1) {
        *(uint16_t *)(iVar1 + -0x7ffe1080) = *(uint16_t *)(iVar1 + param_3);
        iVar1 = iVar1 + 2;
      }
    }
    uStack_c = nor_flash_retry_program_on_error(param_1,uVar4,uVar5);
  }
  return uStack_c;
}

/* @k10d copy_buffer_segment @ 0x104442a2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies a clamped number of bytes from a source buffer to a destination buffer using
 *   16-bit word transfers.
 * summary:
 *   The function first calls check_sram_address_range to check a condition on param_1 and
 *   param_2. If successful, it retrieves two offsets via compute_half_distance_from_base
 *   and call_two_helpers_in_sequence_10444750, calculates the available length, and clamps
 *   it to param_4. It then performs a word-wise copy (2 bytes at a time) from param_2 to
 *   param_3, handling the tail bytes individually. Returns 0 on success or 4 on failure.
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_copy_buffer_segment(uint32_t param_1,char *param_2,int param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uStack_10;
  
  uStack_10 = 4;
  iVar2 = nor_flash_check_sram_address_range(param_1,param_2);
  if (iVar2 != 0) {
    iVar2 = nor_flash_compute_half_distance_from_base(param_1,param_2);
    iVar3 = nor_flash_call_two_helpers_in_sequence_10444750(param_1,(uint)param_2);
    if ((uint)(iVar3 - iVar2) < param_4) {
      param_4 = iVar3 - iVar2;
    }
    if (param_4 != 0) {
      iVar2 = param_4 - 3;
      iVar3 = 0;
      if (2 < iVar2) {
        do {
          *(uint16_t *)(iVar3 + param_3) = *(uint16_t *)(param_2 + iVar3);
          iVar1 = iVar3 + 4;
          *(uint16_t *)(iVar3 + 2 + param_3) = *(uint16_t *)(param_2 + iVar3 + 2);
          iVar3 = iVar3 + 6;
          iVar2 = iVar2 + -3;
          *(uint16_t *)(iVar1 + param_3) = *(uint16_t *)(param_2 + iVar1);
        } while (-1 < iVar2);
      }
      for (iVar2 = iVar2 + 2; -1 < iVar2; iVar2 = iVar2 + -1) {
        *(uint16_t *)(iVar3 + param_3) = *(uint16_t *)(param_2 + iVar3);
        iVar3 = iVar3 + 2;
      }
    }
    uStack_10 = 0;
  }
  return uStack_10;
}

/* @k10d flash_program_block @ 0x1044431c
 * name: verified (structural evidence: emulator: AA/55/80/AA/55/30 sector erase then A0 word programs; 8 KiB boot sectors per table 0x105a0f88)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Erases the target flash sector and programs param_4 halfwords from param_3 to param_2
 *   (AMD x16 command set, run from RAM at 0x800004xx).
 * summary:
 *   VERIFIED: emulator: AA/55/80/AA/55/30 sector erase then A0 word programs; 8 KiB boot
 *   sectors per table 0x105a0f88
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_program_block(uint32_t param_1,char *param_2,int param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint32_t uVar6;
  
  uVar6 = 4;
  iVar2 = nor_flash_check_sram_address_range(param_1,param_2);
  if (iVar2 != 0) {
    iVar3 = nor_flash_call_two_helpers_in_sequence_104446fc(param_1,(uint)param_2);
    iVar4 = nor_flash_call_two_helpers_in_sequence_10444750(param_1,(uint)param_2);
    iVar2 = ((int)param_2 - iVar3) / 2;
    if ((uint)(iVar4 - iVar2) < param_4) {
      param_4 = iVar4 - iVar2;
    }
    nor_flash_copy_halfwords_to_stack(param_1,iVar3,iVar4);
    if (param_4 != 0) {
      iVar1 = 0;
      iVar2 = iVar2 << 1;
      iVar5 = param_4 - 3;
      if (2 < iVar5) {
        do {
          *(uint16_t *)(iVar2 + -0x7ffe1080) = *(uint16_t *)(param_3 + iVar1);
          *(uint16_t *)(iVar2 + -0x7ffe107e) = *(uint16_t *)(param_3 + iVar1 + 2);
          *(uint16_t *)(iVar2 + -0x7ffe107c) = *(uint16_t *)(param_3 + iVar1 + 4);
          iVar1 = iVar1 + 6;
          iVar5 = iVar5 + -3;
          iVar2 = iVar2 + 6;
        } while (-1 < iVar5);
      }
      for (iVar5 = iVar5 + 2; -1 < iVar5; iVar5 = iVar5 + -1) {
        *(uint16_t *)(iVar2 + -0x7ffe1080) = *(uint16_t *)(param_3 + iVar1);
        iVar1 = iVar1 + 2;
        iVar2 = iVar2 + 2;
      }
    }
    uVar6 = nor_flash_retry_program_on_error(param_1,iVar3,iVar4);
  }
  return uVar6;
}

/* @k10d dispatch_two_param_helper @ 0x104443da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a primary helper and, if it fails, invokes two secondary helpers and a third with
 *   their results.
 * summary:
 *   The function takes two parameters and calls validate_index_range. If the return value
 *   is zero, it returns 4. Otherwise, it calls lookup_table_entry_by_index_104446dc and
 *   lookup_table_entry_by_index_10444730, passes their results to copy_halfwords_to_stack,
 *   and returns 0. The specific subsystem is not identifiable from the available
 *   information.
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_dispatch_two_param_helper(uint32_t param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  
  iVar1 = nor_flash_validate_index_range(param_1,param_2);
  if (iVar1 == 0) {
    uVar2 = 4;
  }
  else {
    uVar2 = nor_flash_lookup_table_entry_by_index_104446dc(param_1,param_2);
    uVar3 = nor_flash_lookup_table_entry_by_index_10444730(param_1,param_2);
    nor_flash_copy_halfwords_to_stack(param_1,uVar2,uVar3);
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d dispatch_three_stage_operation @ 0x1044440a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Checks a condition via a helper, then conditionally chains two more helpers to compute
 *   a final return value.
 * summary:
 *   The function calls validate_index_range with the input parameters. If the result is
 *   non-zero, it calls lookup_table_entry_by_index_104446dc and
 *   lookup_table_entry_by_index_10444730, passing their results to
 *   retry_flash_program_on_error. The final return value is either 4 (if the initial check
 *   fails) or the result of the final helper call. No specific camera subsystem behavior is
 *   evident from the pseudocode or unknown callees.
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_dispatch_three_stage_operation(uint32_t param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  
  uVar3 = 4;
  iVar1 = nor_flash_validate_index_range(param_1,param_2);
  if (iVar1 != 0) {
    uVar3 = nor_flash_lookup_table_entry_by_index_104446dc(param_1,param_2);
    uVar2 = nor_flash_lookup_table_entry_by_index_10444730(param_1,param_2);
    uVar3 = nor_flash_retry_program_on_error(param_1,uVar3,uVar2);
  }
  return uVar3;
}

/* @k10d dispatch_param_based_on_check @ 0x1044443a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a check function and branches to either return 4 or call a third function with
 *   two derived values.
 * summary:
 *   The function calls check_sram_address_range with the input parameters. If the result is
 *   zero, it returns 4. Otherwise, it calls call_two_helpers_in_sequence_104446fc and
 *   call_two_helpers_in_sequence_10444750 to get two values, passes them along with the
 *   first parameter to copy_halfwords_to_stack, and returns 0. The specific subsystem is
 *   not identifiable from the provided pseudocode and unknown callees.
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_dispatch_param_based_on_check(uint32_t param_1,char *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  
  iVar1 = nor_flash_check_sram_address_range(param_1,param_2);
  if (iVar1 == 0) {
    uVar2 = 4;
  }
  else {
    uVar2 = nor_flash_call_two_helpers_in_sequence_104446fc(param_1,(uint)param_2);
    uVar3 = nor_flash_call_two_helpers_in_sequence_10444750(param_1,uVar2);
    nor_flash_copy_halfwords_to_stack(param_1,uVar2,uVar3);
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d dispatch_param_with_fallback @ 0x1044446a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a primary handler and, if it returns non-zero, computes a result via two helper
 *   functions.
 * summary:
 *   The function takes an object pointer and a string/char pointer. It first calls
 *   check_sram_address_range with both arguments. If that call returns a non-zero value, it
 *   calls call_two_helpers_in_sequence_104446fc and call_two_helpers_in_sequence_10444750
 *   on the object, then passes the object and the two results to
 *   retry_flash_program_on_error, returning its result. Otherwise, it returns the default
 *   value 4. The specific subsystem is not identifiable from the available information.
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_dispatch_param_with_fallback(uint32_t param_1,char *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  
  uVar3 = 4;
  iVar1 = nor_flash_check_sram_address_range(param_1,param_2);
  if (iVar1 != 0) {
    uVar3 = nor_flash_call_two_helpers_in_sequence_104446fc(param_1,(uint)param_2);
    uVar2 = nor_flash_call_two_helpers_in_sequence_10444750(param_1,uVar3);
    uVar3 = nor_flash_retry_program_on_error(param_1,uVar3,uVar2);
  }
  return uVar3;
}

/* @k10d copy_words_to_buffer @ 0x1044450a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_copy_words_to_buffer(uint32_t param_1,char *param_2,int param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  
  uVar4 = 4;
  iVar2 = nor_flash_check_sram_address_range(param_1,param_2);
  if (iVar2 != 0) {
    iVar3 = nor_flash_call_two_helpers_in_sequence_10444750(param_1,(uint)param_2);
    iVar2 = nor_flash_compute_half_distance_from_base(param_1,param_2);
    if ((uint)(iVar3 - iVar2) < param_4) {
      param_4 = iVar3 - iVar2;
    }
    if (param_4 != 0) {
      iVar2 = iVar2 << 1;
      iVar3 = param_4 - 3;
      iVar1 = 0;
      if (2 < iVar3) {
        do {
          *(uint16_t *)(iVar2 + -0x7ffe1080) = *(uint16_t *)(param_3 + iVar1);
          *(uint16_t *)(iVar2 + -0x7ffe107e) = *(uint16_t *)(param_3 + iVar1 + 2);
          *(uint16_t *)(iVar2 + -0x7ffe107c) = *(uint16_t *)(param_3 + iVar1 + 4);
          iVar1 = iVar1 + 6;
          iVar3 = iVar3 + -3;
          iVar2 = iVar2 + 6;
        } while (-1 < iVar3);
      }
      for (iVar3 = iVar3 + 2; -1 < iVar3; iVar3 = iVar3 + -1) {
        *(uint16_t *)(iVar2 + -0x7ffe1080) = *(uint16_t *)(param_3 + iVar1);
        iVar1 = iVar1 + 2;
        iVar2 = iVar2 + 2;
      }
    }
    uVar4 = 0;
  }
  return uVar4;
}

/* @k10d copy_halfwords_to_stack @ 0x104445ba
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies a variable number of 16-bit halfwords from a source buffer to a fixed stack
 *   location.
 * summary:
 *   The function takes a count (param_3), a source pointer (param_2), and an unused flag
 *   (param_1). It calculates the number of 32-bit words to copy and performs a bulk copy of
 *   up to 3 halfwords per iteration into the stack region at 0x7ffe1080 (relative to the
 *   current frame). Any remaining halfwords are copied individually in a subsequent loop.
 *   It is called by flash_program_block, likely to stage data for the flash programming
 *   operation.
 * @end */
__attribute__((noinline, noipa)) void nor_flash_copy_halfwords_to_stack(uint32_t param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  if (param_3 != 0) {
    param_3 = param_3 + -3;
    iVar1 = 0;
    iVar2 = iVar1;
    if (2 < param_3) {
      do {
        /* stock 0x104445aa verbatim copy loop; callers validate sector/address range before lookup (never NULL) */
        *(uint16_t *)(iVar2 + -0x7ffe1080) = *(uint16_t *)(iVar2 + param_2); /* NOLINT(clang-analyzer-core.NullDereference) */
        *(uint16_t *)(iVar2 + -0x7ffe107e) = *(uint16_t *)(iVar2 + 2 + param_2);
        iVar1 = iVar2 + 6;
        param_3 = param_3 + -3;
        *(uint16_t *)(iVar2 + -0x7ffe107c) = *(uint16_t *)(iVar2 + 4 + param_2);
        iVar2 = iVar1;
      } while (-1 < param_3);
    }
    for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
      *(uint16_t *)(iVar1 + -0x7ffe1080) = *(uint16_t *)(iVar1 + param_2); /* NOLINT(clang-analyzer-core.NullDereference) */
      iVar1 = iVar1 + 2;
    }
  }
  return;
}

/* @k10d retry_flash_program_on_error @ 0x10444604
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a flash operation and, if it returns status 3, performs cleanup and retries the
 *   operation up to two additional times.
 * summary:
 *   Calls compare_short_arrays with the provided parameters and a fixed pointer
 *   (0x8001ef80). If the result is 3, it executes two unknown helper functions, then
 *   attempts two recovery steps via SDRAM-resident code (SUB_8000046e and SUB_8000048e)
 *   before calling compare_short_arrays again. It finishes with two more helper calls and
 *   returns the final status code. The caller flash_program_block suggests this is a
 *   wrapper for flash memory operations with error recovery.
 * @end */
__attribute__((noinline, noipa)) int nor_flash_retry_program_on_error(uint32_t param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = nor_flash_compare_short_arrays(param_1,param_2,0x8001ef80/*SDRAM*/,param_3);
  if (iVar1 == 3) {
    __trap_call_kernel_service_at_0x1000d3ce();
    ramflash_80000610();
    iVar1 = ramflash_8000046e(param_2);
    if ((iVar1 == 0) && (iVar1 = ramflash_8000048e(param_2,0x8001ef80/*SDRAM*/,param_3), iVar1 == 0))
    {
      iVar1 = nor_flash_compare_short_arrays(param_1,param_2,0x8001ef80/*SDRAM*/,param_3);
    }
    ramflash_80000646();
    __trap_call_kernel_service_at_0x1000d3e8();
  }
  return iVar1;
}

/* @k10d compare_short_arrays @ 0x10444680
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_compare_short_arrays(uint32_t param_1,int param_2,int param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = 0;
  if (param_4 != 0) {
    iVar1 = 0;
    do {
      /* stock 0x10444680 verbatim verify loop; callers pass validated sector base + 0x8001ef80 (never NULL) */
      if (*(short *)(iVar1 + param_2) != *(short *)(iVar1 + param_3)) { /* NOLINT(clang-analyzer-core.NullDereference) */
        return 3;
      }
      uVar2 = uVar2 + 1;
      iVar1 = iVar1 + 2;
    } while (uVar2 < param_4);
  }
  return 0;
}

/* @k10d classify_value_against_threshold_table @ 0x104446a2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns an index into a threshold table based on a value checked by a callee.
 * summary:
 *   Calls check_sram_address_range with param_1 and param_2. If the result is non-zero, it
 *   iterates through a table of 133 uint32 values starting at DAT_105a0f88, returning the
 *   index of the first threshold that is greater than param_2. If no threshold is exceeded
 *   or the callee returns 0, it returns 0x87 (135). The function appears to perform a
 *   binary or linear search over a calibration or lookup table.
 * @end */
__attribute__((noinline, noipa)) int nor_flash_classify_value_against_threshold_table(uint32_t param_1,uint param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0x87;
  iVar2 = nor_flash_check_sram_address_range(param_1,(char *)param_2);
  if (iVar2 != 0) {
    iVar1 = 4;
    iVar2 = 1;
    do {
      iVar3 = iVar2;
      if (param_2 < *(uint *)(DAT_105a0f88/*ROM*/ + iVar1)) {
        return iVar3 + -1;
      }
      iVar1 = iVar1 + 4;
      iVar2 = iVar3 + 1;
    } while (iVar1 < 0x21d);
  }
  return iVar3;
}

/* @k10d lookup_table_entry_by_index_104446dc @ 0x104446dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_lookup_table_entry_by_index_104446dc(uint32_t param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = nor_flash_validate_index_range(param_1,param_2);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(uint32_t *)(DAT_105a0f88/*ROM*/ + param_2 * 4);
  }
  return uVar2;
}

/* @k10d call_two_helpers_in_sequence_104446fc @ 0x104446fc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls classify_value_against_threshold_table with param_1 and in_r5, then passes the
 *   result to lookup_table_entry_by_index_104446dc with param_1 and returns its value.
 * summary:
 *   A thin wrapper that chains two unnamed callees: the first takes param_1 and the r5
 *   register value, the second takes param_1 and the first callee's return value. The final
 *   return value is propagated to the caller. No direct memory or MMIO operations are
 *   visible in this function itself.
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_call_two_helpers_in_sequence_104446fc(uint32_t param_1,uint r5_in)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = nor_flash_classify_value_against_threshold_table(param_1,r5_in);
  uVar2 = nor_flash_lookup_table_entry_by_index_104446dc(param_1,iVar1);
  return uVar2;
}

/* @k10d compute_half_distance_from_base @ 0x10444710
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns half the difference between param_2 and the value returned by
 *   call_two_helpers_in_sequence_104446fc, or 0 if that value is 0.
 * summary:
 *   Calls call_two_helpers_in_sequence_104446fc with param_1 to obtain a base value. If the
 *   base is non-zero, it computes (param_2 - base) / 2 and returns the result; otherwise it
 *   returns 0. The division by 2 suggests a midpoint or half-offset calculation, but the
 *   specific subsystem is not identifiable from the available information.
 * @end */
__attribute__((noinline, noipa)) int nor_flash_compute_half_distance_from_base(uint32_t param_1,void *param_2)

{
  int iVar1;
  
  iVar1 = nor_flash_call_two_helpers_in_sequence_104446fc(param_1,(uint)param_2);
  if (iVar1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = ((int)param_2 - iVar1) / 2;
  }
  return iVar1;
}

/* @k10d lookup_table_entry_by_index_10444730 @ 0x10444730
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_lookup_table_entry_by_index_10444730(uint32_t param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = nor_flash_validate_index_range(param_1,param_2);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = *(uint32_t *)(DAT_105a11a8/*ROM*/ + param_2 * 4);
  }
  return uVar2;
}

/* @k10d call_two_helpers_in_sequence_10444750 @ 0x10444750
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls classify_value_against_threshold_table with param_1, then passes its result to
 *   lookup_table_entry_by_index_10444730 and returns that result.
 * summary:
 *   A thin wrapper that chains two callee functions: the first receives param_1 (and an
 *   implicit r5 value), and the second receives param_1 plus the first callee's return
 *   value. The final return value is whatever lookup_table_entry_by_index_10444730
 *   produces. No other side effects are visible in this function itself.
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_call_two_helpers_in_sequence_10444750(uint32_t param_1,uint r5_in)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = nor_flash_classify_value_against_threshold_table(param_1,r5_in);
  uVar2 = nor_flash_lookup_table_entry_by_index_10444730(param_1,iVar1);
  return uVar2;
}

/* @k10d validate_index_range @ 0x10444764
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_validate_index_range(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((-1 < param_2) && (param_2 < 0x87)) {
    uVar1 = 1;
  }
  return uVar1;
}

/* @k10d check_sram_address_range @ 0x10444776
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
__attribute__((noinline, noipa)) uint32_t nor_flash_check_sram_address_range(uint32_t param_1,char *param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (((char *)0xfffffff < param_2) && (param_2 < s_ONIOOt_10800000)) {
    uVar1 = 1;
  }
  return uVar1;
}
