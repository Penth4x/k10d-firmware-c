/* ---------------------------------------------------------------------------
 * fat_codec.c — FatCodec (singleton 0x80048834: FAT date/time + fs-type label tables), 5 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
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
    fat_codec_new(0x80048834/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010020/*SDRAM*/);
  }
  return 0x80048834/*SDRAM*/;
}

/* @k10d fat_codec_fs_type_label @ 0x1047f04e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
uint32_t fat_codec_fs_type_label(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = uRam80010010;
  if (((param_2 != 0xc) && (uVar1 = uRam80010014, param_2 != 0x10)) &&
     (uVar1 = uRam80010018, param_2 != 0x20)) {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d fat_codec_decode_datetime @ 0x1047f082
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_codec_decode_datetime(uint32_t param_1,uint param_2,uint param_3,void *param_4)

{
  store_second_word(param_4,((int)param_2 >> 9) + 0x7bcU & 0xffff);
  set_clamped_byte_field(param_4,(int)param_2 >> 5 & 0xf);
  clamp_and_store_byte_at_offset3(param_4,param_2 & 0x1f,0);
  store_capped_byte_at_offset(param_4,(int)param_3 >> 0xb & 0xff);
  store_clamped_byte_at_offset_6(param_4,(int)param_3 >> 5 & 0x3f);
  store_clamped_byte_at_offset_7(param_4,(param_3 & 0x1f) << 1);
  return;
}

/* @k10d fat_codec_new @ 0x1047f0fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_codec_new(int ptr)

{
  if (ptr == 0) {
    heap_alloc((void *)1);
  }
  return;
}

/* @k10d fat_codec_delete @ 0x1047f112
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void fat_codec_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}
