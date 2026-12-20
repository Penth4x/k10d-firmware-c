/* @k10d jpeg_exif_reader_validate_subimages @ 0x1049918a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Calls three initialization helpers in sequence, passing the input parameter to the last
 *   two, and returns 1.
 * summary:
 *   The function invokes jpeg_exif_reader_check_subimage0 with no arguments, then calls
 *   jpeg_exif_reader_check_subimage1 and jpeg_exif_reader_check_subimage2, both receiving param_1.
 *   It unconditionally returns 1, suggesting a successful initialization or setup routine.
 *   The specific subsystem is not identifiable from the provided pseudocode and unknown
 *   callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t jpeg_exif_reader_validate_subimages(uint32_t param_1)

{
  jpeg_exif_reader_check_subimage0((uint32_t)param_1);
  jpeg_exif_reader_check_subimage1(param_1);
  jpeg_exif_reader_check_subimage2(param_1);
  return 1;
}
