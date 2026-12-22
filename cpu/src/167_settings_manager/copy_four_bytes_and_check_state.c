/* @k10d copy_four_bytes_and_check_state @ 0x1047b59c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 167_settings_manager (unit names are model-proposed)
 * purpose:
 *   Copies four bytes from a pointer derived from an object field and conditionally calls a
 *   handler if a stack value differs.
 * summary:
 *   The function first calls fat_drive_desc_is_valid with an offset (param_1 + 0x48) and
 *   proceeds only if the result is non-zero. It then dereferences a nested pointer
 *   structure starting at param_1 + 0x70 to obtain a source address, copies four bytes from
 *   that address to the stack, and calls forward_field_at_offset_0x10 with the value at
 *   param_1 + 0x50. If that call returns non-zero and the first copied byte differs from a
 *   stack variable, it calls create_and_configure_object_1047c484 and clears the 32-bit
 *   value at param_1 + 0x34.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_mgr_168.h"
#include "fat_drive_desc.h"
#include "settings_core_ops_d.h"

/* Refresh the current request's 4-byte value pair through the object at +0x50, and if its first
 * halfword changed, reconfigure for the new value (stock 0x1047b59c: the old pair is copied to a frame
 * local before the refresh and compared after it). */
void copy_four_bytes_and_check_state(int param_1, uint32_t param_2)
{
  uint8_t old[4];
  uint8_t *pair;
  uint32_t key;
  int i;

  (void)param_2;
  if (fat_drive_desc_is_valid((FatDriveDesc *)(uintptr_t)((char *)(param_1 + 0x48))) == 0) {
    return;
  }
  key = **(uint32_t **)(*(int *)(param_1 + 0x70) + 0xc);
  pair = *(uint8_t **)(*(int *)(*(int *)(param_1 + 0x70) + 0xc) + 4);
  i = 4;
  do {
    i = i - 1;
    old[i] = pair[i];
  } while (i != 0);
  if (forward_field_at_offset_0x10(*(int *)(param_1 + 0x50),key,(void *)pair) == 0) {
    return;
  }
  if (*(uint16_t *)old != *(uint16_t *)pair) {
    create_and_configure_object_1047c484(param_1,(uint32_t)*(uint16_t *)pair);
  }
  *(uint32_t *)(param_1 + 0x34) = 0;
}
