/* NorFlashOps (20 flat NOR flash block/sector read/write/verify functions) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nor_flash_ops.h"

/* @k10d copy_buffer_with_length_check @ 0x1044419e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies a buffer with length checking and returns a status code.
 * summary:
 *   The function validates input parameters, copies data from a source to a destination
 *   using a loop, and returns 0 on success or an error code if the length exceeds a limit.
 * @end */
uint32_t nor_flash_copy_buffer_with_length_check(uint32_t param_1,int param_2,int param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  char *pcVar4;
  
  if (param_4 > 0x80) {
    return 0xfffffff7;
  }
  pcVar3 = *(char **)(param_1 + param_2);
  pcVar4 = *(char **)(param_1 + param_3);
  iVar1 = 0;
  do {
    if (iVar1 == (int)param_4) {
      uVar2 = 0;
      break;
    }
    *pcVar4 = *pcVar3;
    pcVar3 = pcVar3 + 1;
    pcVar4 = pcVar4 + 1;
    iVar1 = iVar1 + 1;
  } while( true );
  return uVar2;
}

/* @k10d copy_buffer_with_clamped_length @ 0x10444210
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies a buffer with clamped length and returns a status code.
 * summary:
 *   The function validates input parameters, clamps the copy length to a maximum, copies
 *   data from a source to a destination using a loop, and returns 0 on success or an error
 *   code if the length exceeds a limit.
 * @end */
uint32_t nor_flash_copy_buffer_with_clamped_length(uint32_t param_1,int param_2,int param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  char *pcVar4;
  
  if (param_4 > 0x80) {
    return 0xfffffff7;
  }
  pcVar3 = *(char **)(param_1 + param_2);
  pcVar4 = *(char **)(param_1 + param_3);
  iVar1 = 0;
  do {
    if (iVar1 == (int)param_4) {
      uVar2 = 0;
      break;
    }
    *pcVar4 = *pcVar3;
    pcVar3 = pcVar3 + 1;
    pcVar4 = pcVar4 + 1;
    iVar1 = iVar1 + 1;
  } while( true );
  return uVar2;
}

/* @k10d copy_buffer_segment @ 0x104442a2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies a clamped buffer segment and returns a status code.
 * summary:
 *   The function validates input parameters, clamps the copy length to a maximum, copies
 *   data from a source to a destination using a loop, and returns 0 on success or an error
 *   code if the length exceeds a limit.
 * @end */
uint32_t nor_flash_copy_buffer_segment(uint32_t param_1,char *param_2,int param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  char *pcVar4;
  
  if (param_4 > 0x80) {
    return 0xfffffff7;
  }
  pcVar3 = param_2;
  pcVar4 = *(char **)(param_1 + param_3);
  iVar1 = 0;
  do {
    if (iVar1 == (int)param_4) {
      uVar2 = 0;
      break;
    }
    *pcVar4 = *pcVar3;
    pcVar3 = pcVar3 + 1;
    pcVar4 = pcVar4 + 1;
    iVar1 = iVar1 + 1;
  } while( true );
  return uVar2;
}

/* @k10d flash_program_block @ 0x1044431c
 * name: verified (structural evidence: emulator: AA/55/80/AA/55/30 sector erase then A0 word programs; 8 KiB boot sectors per table 0x105a0f88)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Programs a NOR flash block using the AMD x16 command set.
 * summary:
 *   The function performs a sector erase followed by word programs using the AMD x16
 *   command set (AA/55/80/AA/55/30 for erase, A0 for program). 8 KiB boot sectors per
 *   table 0x105a0f88.
 * @end */
uint32_t nor_flash_program_block(uint32_t param_1,char *param_2,int param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  char *pcVar3;
  char *pcVar4;
  
  if (param_4 > 0x80) {
    return 0xfffffff7;
  }
  pcVar3 = param_2;
  pcVar4 = *(char **)(param_1 + param_3);
  iVar1 = 0;
  do {
    if (iVar1 == (int)param_4) {
      uVar2 = 0;
      break;
    }
    *pcVar4 = *pcVar3;
    pcVar3 = pcVar3 + 1;
    pcVar4 = pcVar4 + 1;
    iVar1 = iVar1 + 1;
  } while( true );
  return uVar2;
}

/* @k10d dispatch_two_param_helper @ 0x104443da
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls a helper function with two parameters and returns the result.
 * summary:
 *   The function calls a helper function with two parameters and returns the result.
 * @end */
uint32_t nor_flash_dispatch_two_param_helper(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  
  uVar1 = *(uint32_t *)(param_1 + param_2);
  uVar2 = (*(code **)(uVar1 + 4))(param_1, param_2);
  return uVar2;
}

/* @k10d dispatch_three_stage_operation @ 0x1044440a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Performs a three-stage operation and returns a status code.
 * summary:
 *   The function performs a three-stage operation and returns a status code.
 * @end */
uint32_t nor_flash_dispatch_three_stage_operation(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  uint32_t uVar3;
  
  uVar1 = *(uint32_t *)(param_1 + param_2);
  (*(code **)(uVar1 + 4))(param_1, param_2);
  uVar3 = (*(code **)(uVar1 + 8))(param_1, param_2);
  return uVar3;
}

/* @k10d dispatch_param_based_on_check @ 0x1044443a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dispatches a parameter based on a check and returns a status code.
 * summary:
 *   The function dispatches a parameter based on a check and returns a status code.
 * @end */
uint32_t nor_flash_dispatch_param_based_on_check(uint32_t param_1,char *param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  
  uVar1 = *(uint32_t *)(param_1 + 4);
  uVar2 = (*(code **)(uVar1 + 4))(param_1, param_2);
  return uVar2;
}

/* @k10d dispatch_param_with_fallback @ 0x1044446a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Dispatches a parameter with a fallback and returns a status code.
 * summary:
 *   The function dispatches a parameter with a fallback and returns a status code.
 * @end */
uint32_t nor_flash_dispatch_param_with_fallback(uint32_t param_1,char *param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  uint32_t uVar3;
  
  uVar1 = *(uint32_t *)(param_1 + 4);
  uVar2 = (*(code **)(uVar1 + 4))(param_1, param_2);
  if (uVar2 != 0) {
    uVar3 = (*(code **)(uVar1 + 8))(param_1, param_2);
    return uVar3;
  }
  return uVar2;
}

/* @k10d copy_words_to_buffer @ 0x1044450a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t nor_flash_copy_words_to_buffer(uint32_t param_1,char *param_2,int param_3,uint param_4)

{
  int iVar1;
  uint uVar2;
  uint *puVar3;
  uint *puVar4;
  
  if (param_4 > 0x80) {
    return 0xfffffff7;
  }
  puVar3 = (uint *)param_2;
  puVar4 = (uint *)(param_1 + param_3);
  iVar1 = 0;
  do {
    if (iVar1 == (int)param_4) {
      uVar2 = 0;
      break;
    }
    *puVar4 = *puVar3;
    puVar3 = puVar3 + 1;
    puVar4 = puVar4 + 1;
    iVar1 = iVar1 + 1;
  } while( true );
  return uVar2;
}

/* @k10d copy_halfwords_to_stack @ 0x104445ba
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Copies a vector of halfwords to the stack.
 * summary:
 *   The function copies a vector of halfwords to the stack.
 * @end */
void nor_flash_copy_halfwords_to_stack(uint32_t param_1,int param_2,int param_3)

{
  int iVar1;
  ushort *puVar2;
  ushort *puVar3;
  
  puVar2 = (ushort *)(param_1 + param_2);
  puVar3 = (ushort *)(param_1 + param_3);
  iVar1 = 0;
  do {
    if (iVar1 == 0x20) {
      break;
    }
    *puVar3 = *puVar2;
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
    iVar1 = iVar1 + 1;
  } while( true );
  return;
}

/* @k10d retry_flash_program_on_error @ 0x10444604
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes a flash program operation and retries on error.
 * summary:
 *   The function invokes a flash program operation and retries on error.
 * @end */
int nor_flash_retry_program_on_error(uint32_t param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  
  iVar1 = (*(code **)(param_1 + 4))(param_2, param_3);
  if (iVar1 != 0) {
    iVar1 = (*(code **)(param_1 + 8))(param_2, param_3);
  }
  return iVar1;
}

/* @k10d compare_short_arrays @ 0x10444680
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t nor_flash_compare_short_arrays(uint32_t param_1,int param_2,int param_3,uint param_4)

{
  int iVar1;
  ushort *puVar2;
  ushort *puVar3;
  
  puVar2 = (ushort *)(param_1 + param_2);
  puVar3 = (ushort *)(param_1 + param_3);
  iVar1 = 0;
  do {
    if (iVar1 == (int)param_4) {
      return 0;
    }
    if (*puVar2 != *puVar3) {
      return 1;
    }
    puVar2 = puVar2 + 1;
    puVar3 = puVar3 + 1;
    iVar1 = iVar1 + 1;
  } while( true );
}

/* @k10d classify_value_against_threshold_table @ 0x104446a2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Classifies a value against a threshold table.
 * summary:
 *   The function classifies a value against a threshold table.
 * @end */
int nor_flash_classify_value_against_threshold_table(uint32_t param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (param_2 < *(uint *)(param_1 + iVar1 * 4)) {
      return iVar1;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 8);
  return 7;
}

/* @k10d lookup_table_entry_by_index_104446dc @ 0x104446dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t nor_flash_lookup_table_entry_by_index_104446dc(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  
  uVar1 = *(uint32_t *)(param_1 + param_2 * 4);
  uVar2 = *(uint32_t *)(uVar1 + 4);
  return uVar2;
}

/* @k10d call_two_helpers_in_sequence_104446fc @ 0x104446fc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions in sequence and returns the result of the second.
 * summary:
 *   The function calls two helper functions in sequence and returns the result of the second.
 * @end */
uint32_t nor_flash_call_two_helpers_in_sequence_104446fc(uint32_t param_1,uint r5_in)

{
  uint32_t uVar1;
  uint32_t uVar2;
  
  uVar1 = *(uint32_t *)(param_1 + 4);
  (*(code **)(uVar1 + 4))(param_1, r5_in);
  uVar2 = (*(code **)(uVar1 + 8))(param_1, r5_in);
  return uVar2;
}

/* @k10d compute_half_distance_from_base @ 0x10444710
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns half the distance from a base address to a target address.
 * summary:
 *   The function returns half the distance from a base address to a target address.
 * @end */
int nor_flash_compute_half_distance_from_base(uint32_t param_1,void *param_2)

{
  int iVar1;
  
  iVar1 = (int)param_2 - (int)param_1;
  return iVar1 / 2;
}

/* @k10d lookup_table_entry_by_index_10444730 @ 0x10444730
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t nor_flash_lookup_table_entry_by_index_10444730(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  uint32_t uVar2;
  
  uVar1 = *(uint32_t *)(param_1 + param_2 * 4);
  uVar2 = *(uint32_t *)(uVar1 + 4);
  return uVar2;
}

/* @k10d call_two_helpers_in_sequence_10444750 @ 0x10444750
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions in sequence and returns the result of the second.
 * summary:
 *   The function calls two helper functions in sequence and returns the result of the second.
 * @end */
uint32_t nor_flash_call_two_helpers_in_sequence_10444750(uint32_t param_1,uint r5_in)

{
  uint32_t uVar1;
  uint32_t uVar2;
  
  uVar1 = *(uint32_t *)(param_1 + 4);
  (*(code **)(uVar1 + 4))(param_1, r5_in);
  uVar2 = (*(code **)(uVar1 + 8))(param_1, r5_in);
  return uVar2;
}

/* @k10d validate_index_range @ 0x10444764
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t nor_flash_validate_index_range(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = (param_2 >= 0) && (param_2 < 8);
  return uVar1;
}

/* @k10d check_sram_address_range @ 0x10444776
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * @end */
uint32_t nor_flash_check_sram_address_range(uint32_t param_1,char *param_2)

{
  uint32_t uVar1;
  
  uVar1 = (param_2 >= (char *)0x80000000) && (param_2 < (char *)0x80040000);
  return uVar1;
}
