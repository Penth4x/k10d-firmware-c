/* @k10d send_message_if_valid_id @ 0x104d0412
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 242_event_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs and sends a message to a target if the provided ID is non-zero.
 * summary:
 *   Checks if param_2 is non-zero. If so, it initializes a local structure via
 *   alloc_and_init_small_struct_1045c524, retrieves a context pointer from
 *   rtc_clock_mgr_get_instance, and passes the structure to
 *   rtc_clock_get_local_time. It then calls exif_datetime_codec_get_instance and
 *   exif_datetime_codec_format to process the structure into a buffer, and finally calls
 *   copy_bytes_to_struct_field with param_2 and the buffer. Returns true if param_2 was
 *   non-zero.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"
#include "exif_datetime_codec.h"
#include "rtc_clock_mgr.h"
#include "rtc_clock.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool send_message_if_valid_id(uint32_t param_1, int param_2, uint32_t param_x2)

{
  int iVar1;
  uint32_t uVar2;
  /* stock frame offsets 0x24..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    char acStack_24[20];
    uint16_t auStack_10[4];
  } frame_;
  if (param_2 != 0) {
    alloc_and_init_small_struct_1045c524(frame_.auStack_10,(uint)_DAT_105a5c18/*ROM*/,1,1,0,0,0,0);
    iVar1 = (uint32_t)(uintptr_t)rtc_clock_mgr_get_instance();
    rtc_clock_get_local_time((RtcClock *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)), frame_.auStack_10);
    uVar2 = (uint32_t)(uintptr_t)exif_datetime_codec_get_instance();
    exif_datetime_codec_format((ExifDatetimeCodec *)(uintptr_t)(uVar2),frame_.auStack_10,frame_.acStack_24);
    exif_tag_entry_set_bytes((ExifTagEntry *)(uintptr_t)(param_2),frame_.acStack_24,0x14);
    free_heap_if_flag_set_1045c56c(frame_.auStack_10,2);
  }
  return param_2 != 0;
}
