/* @k10d initialize_object_with_params_10369510 @ 0x10369510
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 014_io_settings_control (unit names are model-proposed)
 * purpose:
 *   Initializes an object by setting internal fields, calling a setup routine with a
 *   parameter block, and invoking a virtual method.
 * summary:
 *   The function first calls read_field_at_offset_eight_1036ba06 with -1, then constructs a
 *   20-byte parameter block on the stack with specific SDRAM pointers and flags. It passes
 *   this block to retry_operation_five_times_1036a7ce, followed by calls to
 *   compute_exposure_compensation and init_object_state_from_ram_flags. It then calls
 *   dispatch_state_update with 0, invokes virtual slot 8 of the object, calls
 *   ui_screen_request_sync_code4 on a sub-object, and finally calls dispatch_state_update again
 *   with a value returned from check_setting_0x72_enabled.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void initialize_object_with_params_10369510(cls_10557b38 *obj)

{
  int setting_0x72;
  uint32_t *param_block;
  uint8_t param_block_buf[20];

  param_block = (uint32_t *)param_block_buf;
  read_field_at_offset_eight_1036ba06((int *)obj, 0xffffffff);
  *param_block = 0x80015af0/*SDRAM*/;
  param_block[1] = 0x800158dc/*SDRAM*/;
  param_block[2] = 0xffffffff;
  param_block[3] = 3;
  *(uint8_t *)((int)param_block + 0x13) = 1;
  retry_operation_five_times_1036a7ce((int)obj, (uint32_t)0, (void *)(0x80018058/*SDRAM*/),
    (uint32_t)(0x80015d04/*SDRAM*/), (uint32_t)(*param_block), (uint32_t)(param_block[1]),
    (uint32_t)(param_block[2]), (uint32_t)(param_block[3]),
    (uint8_t)(*(uint8_t *)((int)param_block + 0x13)));
  compute_exposure_compensation((void *)obj);
  init_object_state_from_ram_flags((cls_105b9458 *)obj);
  dispatch_state_update((void *)obj, 0);
  ((vtbl_entry *)obj->field_0x0)[8].fn((int)((vtbl_entry *)obj->field_0x0)[8].adj + (int)obj);
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&obj->field_0x14);
  setting_0x72 = check_setting_0x72_enabled((int *)0x800158d4/*SDRAM*/);
  dispatch_state_update((void *)obj, setting_0x72);
  return;
}
