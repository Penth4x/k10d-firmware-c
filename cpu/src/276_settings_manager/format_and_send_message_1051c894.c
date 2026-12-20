/* @k10d format_and_send_message_1051c894 @ 0x1051c894
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 276_settings_manager (unit names are model-proposed)
 * purpose:
 *   Formats a message into a local buffer based on a flag and sends it to a destination.
 * summary:
 *   Checks a byte at offset 0x50c in a structure pointed to by param_1+8. If zero, it calls
 *   exif_datetime_codec_format to format data from param_1+0xc into a stack buffer. Otherwise,
 *   it initializes a structure via alloc_and_init_small_struct_1045c524, retrieves a
 *   pointer via rtc_clock_mgr_get_instance, copies data via
 *   rtc_clock_get_local_time, formats it via exif_datetime_codec_format, and cleans up
 *   via free_heap_if_flag_set_1045c56c. Finally, it calls copy_bytes_to_struct_field to
 *   send the formatted buffer (length 0x14) to param_2.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"
#include "exif_datetime_codec.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void format_and_send_message_1051c894(int param_1,int param_2)

{
  int iVar1;
  uint32_t uVar2;
  /* stock frame offsets 0x24..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    char acStack_24[20];
    uint16_t auStack_10[4];
  } frame_;
  if (*(char *)(*(int *)(param_1 + 8) + 0x50c) == '\0') {
    uVar2 = (uint32_t)(uintptr_t)exif_datetime_codec_get_instance();
    exif_datetime_codec_format((ExifDatetimeCodec *)(uintptr_t)(uVar2),*(void **)(param_1 + 0xc),frame_.acStack_24);
  }
  else {
    alloc_and_init_small_struct_1045c524(frame_.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,0,0,0,0);
    iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
    rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)), frame_.auStack_10);
    uVar2 = (uint32_t)(uintptr_t)exif_datetime_codec_get_instance();
    exif_datetime_codec_format((ExifDatetimeCodec *)(uintptr_t)(uVar2),frame_.auStack_10,frame_.acStack_24);
    free_heap_if_flag_set_1045c56c(frame_.auStack_10,2);
  }
  exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),frame_.acStack_24,0x14);
  return;
}
