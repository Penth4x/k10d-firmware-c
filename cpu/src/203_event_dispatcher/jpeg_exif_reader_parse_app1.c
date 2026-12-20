/* @k10d jpeg_exif_reader_parse_app1 @ 0x1049929c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * purpose:
 *   Validates input, initializes a struct at param_2 with a status code and byte from
 *   param_1, and calls setup helpers.
 * summary:
 *   Checks a global state via jpeg_exif_reader_match_exif_header and validates param_1 via
 *   jpeg_exif_reader_parse_tiff_header. If valid, writes 0xc to offset 0x14 of param_2 and
 *   copies a byte from param_1+0x24 to param_2+0x10. Calls
 *   exif_image_rec_reset on a pointer in param_1, then
 *   jpeg_exif_reader_walk_ifds, and finally jpeg_exif_reader_validate_subimages if the previous
 *   step succeeded. Returns the result of jpeg_exif_reader_validate_subimages or 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t jpeg_exif_reader_parse_app1(int param_1,int param_2)

{
  int iVar1;
  uint8_t uVar2;
  uint32_t uVar3;
  
  uVar3 = 0;
  iVar1 = jpeg_exif_reader_match_exif_header((uint32_t)param_1);
  if ((iVar1 != 0) && (iVar1 = jpeg_exif_reader_parse_tiff_header(param_1), iVar1 != 0)) {
    *(uint32_t *)(param_2 + 0x14) = 0xc;
    uVar2 = read_byte_at_offset_0x20_1051b650((cls_105d677c *)(param_1 + 0x24));
    *(uint8_t *)(param_2 + 0x10) = uVar2;
    exif_image_rec_reset(*(void **)(param_1 + 4));
    iVar1 = jpeg_exif_reader_walk_ifds(param_1,param_2);
    if (iVar1 != 0) {
      uVar3 = jpeg_exif_reader_validate_subimages(param_1);
    }
  }
  return uVar3;
}
