/* ---------------------------------------------------------------------------
 * format_service.h — FormatService (vtable 0x105ab560, 0x30 bytes: dispatches volume format across FatNullFormatter / Fat16Formatter / SdCardFormatter), 10 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef FORMAT_SERVICE_H
#define FORMAT_SERVICE_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "drive_mount_table.h"
#include "fat_null_formatter.h"

typedef struct FormatService {
  uint32_t          vtable;       /* +0x00: primary vtable (0x105ab560) */
  uint32_t          evt_vtable;   /* +0x04: secondary vtable (0x105ab590, cls_1059e478) */
  DriveMountTable  *mount_table;  /* +0x08 */
  FatNullFormatter *null_fmt;     /* +0x0c */
  void             *fat16_fmt;    /* +0x10: Fat16Formatter * */
  void             *sd_fmt;       /* +0x14: SdCardFormatter * */
  void             *listener;     /* +0x18: callback sink */
  uint32_t          reply_buf[5]; /* +0x1c..+0x2f: 20-byte DcfReplyBuf (+0x24 progress, +0x28 total) */
} FormatService;

_Static_assert(offsetof(FormatService, mount_table) == 0x08, "FormatService.mount_table");
_Static_assert(offsetof(FormatService, reply_buf) == 0x1c, "FormatService.reply_buf");
_Static_assert(sizeof(FormatService) == 0x30, "FormatService size");

FormatService *format_service_new(FormatService *self);
void format_service_delete(FormatService *self, uint flags);
uint32_t format_service_init(FormatService *self, uint32_t *mount_table_ptr);
uint32_t format_service_start(void);
void format_service_stop(FormatService *self);
uint32_t format_service_on_event(FormatService *self, int event_id, uint32_t value);
void format_service_run_format(FormatService *self, uint32_t listener, uint32_t drive_key);
uint32_t format_service_format_drive(FormatService *self, uint32_t drive_key);
uint32_t format_service_notify_progress(FormatService *self, int delta);
uint32_t format_service_get_formatter(FormatService *self, int fs_kind);

#endif /* FORMAT_SERVICE_H */
