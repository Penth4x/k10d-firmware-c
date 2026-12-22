/* ---------------------------------------------------------------------------
 * fat_codec.c — FatCodec (singleton 0x80048834: FAT date/time + fs-type label tables), 5 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "calendar_date.h"
#include "fat_codec.h"

/* @k10d fat_codec_get_instance @ 0x1047f01c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Lazily initializes a global state flag and two associated buffers on first call, then
 *   returns a pointer to the primary buffer.
 * summary:
 *   Checks if the global flag at 0x80048838 is zero. If so, sets it to 1, calls
 *   fat_codec_new with the address of 0x80048834, and calls
 *   prepend_to_singly_linked_list with the address of 0x80010020. Finally, returns the
 *   value stored at 0x80048834. The callees are not named, so the specific subsystem (e.g.,
 *   image pipeline, metering) cannot be determined from the provided context.
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t fat_codec_get_instance(void)

{
  if (_DAT_80048838/*SDRAM*/ == 0) {
    _DAT_80048838/*SDRAM*/ = 1;
    fat_codec_new((FatCodec *)0x80048834/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010020/*SDRAM*/);
  }
  return 0x80048834/*SDRAM*/;
}

/* @k10d fat_codec_fs_type_label @ 0x1047f04e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint32_t fat_codec_fs_type_label(FatCodec *self,int fat_bits)

{
  uint32_t uVar1;
  
  uVar1 = uRam80010010;
  if (((fat_bits != 0xc) && (uVar1 = uRam80010014, fat_bits != 0x10)) &&
     (uVar1 = uRam80010018, fat_bits != 0x20)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d fat_codec_decode_datetime @ 0x1047f082
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_codec_decode_datetime(FatCodec *self,uint fat_date,uint fat_time,void *out)

{
  calendar_date_set_year(out,((int)fat_date >> 9) + 0x7bcU & 0xffff);
  calendar_date_set_month(out,(int)fat_date >> 5 & 0xf);
  calendar_date_set_day(out,fat_date & 0x1f,0);
  calendar_date_set_hour(out,(int)fat_time >> 0xb & 0xff);
  calendar_date_set_minute(out,(int)fat_time >> 5 & 0x3f);
  calendar_date_set_second(out,(fat_time & 0x1f) << 1);
  return;
}

/* @k10d fat_codec_new @ 0x1047f0fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_codec_new(FatCodec *self)

{
  if (self == NULL) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d fat_codec_delete @ 0x1047f112
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_codec_delete(FatCodec *self, uint flags)

{
  if ((self != NULL) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
