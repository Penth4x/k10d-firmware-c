/* @k10d raw_tiff_reader_validate_subimages @ 0x10499c5e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Invokes four sequential helper functions with the same parameter and returns 1.
 * summary:
 *   The function takes a single integer argument and passes it unchanged to four callees
 *   (raw_tiff_reader_check_subimage0, raw_tiff_reader_check_subimage1,
 *   raw_tiff_reader_check_subimage2, raw_tiff_reader_check_subimage3) in order. It
 *   then returns the constant value 1. No other operations or side effects are visible in
 *   the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t raw_tiff_reader_validate_subimages(int param_1)

{
  raw_tiff_reader_check_subimage0(param_1);
  raw_tiff_reader_check_subimage1(param_1);
  raw_tiff_reader_check_subimage2(param_1);
  raw_tiff_reader_check_subimage3(param_1);
  return 1;
}
