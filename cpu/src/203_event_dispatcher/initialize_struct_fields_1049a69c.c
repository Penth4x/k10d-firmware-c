/* @k10d initialize_struct_fields_1049a69c @ 0x1049a69c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 203_event_dispatcher (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_photo_info.h"

void initialize_struct_fields_1049a69c(void *param_1)

{
  *(uint32_t *)((int)param_1 + 0x14) = 0;
  *(uint32_t *)((int)param_1 + 0x18) = 0;
  *(uint32_t *)((int)param_1 + 0x1c) = 0;
  *(uint32_t *)((int)param_1 + 0x20) = 0;
  *(uint32_t *)((int)param_1 + 0x24) = 0;
  *(uint32_t *)((int)param_1 + 0x28) = 0;
  *(uint32_t *)((int)param_1 + 0x2c) = 0;
  *(uint32_t *)((int)param_1 + 0x30) = 0xffffffff;
  *(uint32_t *)((int)param_1 + 0x34) = 0xffffffff;
  *(uint16_t *)((int)param_1 + 0x38) = 0;
  *(uint32_t *)((int)param_1 + 0x3c) = 0xffffffff;
  *(uint32_t *)((int)param_1 + 0x40) = 0;
  *(uint32_t *)((int)param_1 + 0x44) = 0;
  *(uint8_t *)((int)param_1 + 0x48) = 0;
  *(uint32_t *)((int)param_1 + 0x4c) = 0;
  *(uint32_t *)((int)param_1 + 0x50) = 0;
  *(uint32_t *)((int)param_1 + 0x54) = 0;
  *(uint32_t *)((int)param_1 + 0x58) = 0;
  *(uint32_t *)((int)param_1 + 0x5c) = 0;
  *(uint32_t *)((int)param_1 + 0x60) = 0;
  *(uint32_t *)((int)param_1 + 100) = 0;
  *(uint32_t *)((int)param_1 + 0x68) = 0xffffffff;
  *(uint32_t *)((int)param_1 + 0x6c) = 0xffffffff;
  *(uint16_t *)((int)param_1 + 0x70) = 0;
  *(uint32_t *)((int)param_1 + 0x74) = 0xffffffff;
  *(uint32_t *)((int)param_1 + 0x78) = 0;
  *(uint32_t *)((int)param_1 + 0x7c) = 0;
  *(uint8_t *)((int)param_1 + 0x80) = 0;
  *(uint32_t *)((int)param_1 + 0x84) = 0;
  *(uint32_t *)((int)param_1 + 0x88) = 0;
  *(uint32_t *)((int)param_1 + 0x8c) = 0;
  *(uint32_t *)((int)param_1 + 0x90) = 0;
  *(uint32_t *)((int)param_1 + 0x94) = 0;
  *(uint32_t *)((int)param_1 + 0x98) = 0;
  *(uint32_t *)((int)param_1 + 0x9c) = 0;
  *(uint32_t *)((int)param_1 + 0xa0) = 0xffffffff;
  *(uint32_t *)((int)param_1 + 0xa4) = 0xffffffff;
  *(uint16_t *)((int)param_1 + 0xa8) = 0;
  *(uint32_t *)((int)param_1 + 0xac) = 0xffffffff;
  *(uint32_t *)((int)param_1 + 0xb0) = 0;
  *(uint32_t *)((int)param_1 + 0xb4) = 0;
  *(uint8_t *)((int)param_1 + 0xb8) = 0;
  *(uint32_t *)((int)param_1 + 0xbc) = 0;
  *(uint32_t *)((int)param_1 + 0xc0) = 0;
  *(uint32_t *)((int)param_1 + 0xc4) = 0;
  *(uint32_t *)((int)param_1 + 200) = 0;
  *(uint32_t *)((int)param_1 + 0xcc) = 0;
  *(uint32_t *)((int)param_1 + 0xd0) = 0;
  *(uint32_t *)((int)param_1 + 0xd4) = 0;
  *(uint32_t *)((int)param_1 + 0xd8) = 0xffffffff;
  *(uint32_t *)((int)param_1 + 0xdc) = 0xffffffff;
  *(uint16_t *)((int)param_1 + 0xe0) = 0;
  *(uint32_t *)((int)param_1 + 0xe4) = 0xffffffff;
  *(uint32_t *)((int)param_1 + 0xe8) = 0;
  *(uint32_t *)((int)param_1 + 0xec) = 0;
  *(uint8_t *)((int)param_1 + 0xf0) = 0;
  exif_photo_info_reset((ExifPhotoInfo *)((int)param_1 + 0xf4));
  return;
}
