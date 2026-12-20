/* @k10d exif_ifd_fill_datetime_digitized @ 0x104a20c8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Reads a field from an object and copies it into a local buffer via helper calls.
 * summary:
 *   Calls exif_datetime_codec_get_instance to obtain a handle, then passes that handle, the
 *   value at param_1+0x28, and a local stack buffer to exif_datetime_codec_format. Finally, it
 *   passes param_2, the local buffer, and the constant 0x14 to copy_bytes_to_struct_field.
 *   The specific roles of the callees and the data being manipulated are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_datetime_codec.h"

void exif_ifd_fill_datetime_digitized(int param_1,int param_2)

{
  uint32_t uVar1;
  char acStack_1c [20];
  
  uVar1 = (uint32_t)(uintptr_t)exif_datetime_codec_get_instance();
  exif_datetime_codec_format((ExifDatetimeCodec *)(uintptr_t)(uVar1),*(void **)(param_1 + 0x28),acStack_1c);
  copy_bytes_to_struct_field(param_2,acStack_1c,0x14);
  return;
}
