/* @k10d fat16_bpb_init_defaults @ 0x1047f74a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 171_settings_registry (unit names are model-proposed)
 * purpose:
 *   Initializes the derived object by calling the base class initializer and setting four
 *   member fields.
 * summary:
 *   This function is virtual slot 2 of cls_105aaf78. It first calls the base class virtual
 *   slot 2 (initialize_object_header) to perform base-class initialization. It then calls
 *   four helper functions (fat16_bpb_set_drv_num, fat16_bpb_set_boot_sig,
 *   fat16_bpb_set_vol_id, fat16_bpb_set_vol_label) passing the object
 *   pointer and specific constants (0x80, 0x29, 0, 0x105aaf54) to configure its state. The
 *   callees are not named, so the specific subsystem role is not determinable.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fat16_bpb_init_defaults(cls_105aaf78 *param_1)

{
  initialize_object_header((cls_105aaf60 *)param_1);
  fat16_bpb_set_drv_num(param_1,0x80);
  fat16_bpb_set_boot_sig(param_1,0x29);
  fat16_bpb_set_vol_id(param_1,0);
  fat16_bpb_set_vol_label(param_1,0x105aaf54/*ROM*/);
  return;
}
