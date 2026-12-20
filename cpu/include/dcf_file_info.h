/* ---------------------------------------------------------------------------
 * dcf_file_info.h — DcfFileInfo (vtable 0x105aadf4 @+0x11c, 0x130 bytes, derives DcfFileInfoBase), 3 functions (Unit 169 DCF subsystem)
 * --------------------------------------------------------------------------- */
#ifndef DCF_FILE_INFO_H
#define DCF_FILE_INFO_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"
#include "dcf_file_info_base.h"

typedef struct DcfFileInfo {
  DcfFileInfoBase base;         /* +0x000..+0x11f (vtable @+0x11c = 0x105aadf4) */
  uint32_t        field_0x120;  /* +0x120 */
  uint32_t        timestamp[2]; /* +0x124..+0x12b (8-byte date/time record) */
  uint16_t        field_0x12c;  /* +0x12c */
  uint16_t        field_0x12e;  /* +0x12e */
} DcfFileInfo;

_Static_assert(offsetof(DcfFileInfo, base.vtable) == 0x11c, "DcfFileInfo.vtable");
_Static_assert(offsetof(DcfFileInfo, field_0x120) == 0x120, "DcfFileInfo.field_0x120");
_Static_assert(offsetof(DcfFileInfo, field_0x12e) == 0x12e, "DcfFileInfo.field_0x12e");
_Static_assert(sizeof(DcfFileInfo) == 0x130, "DcfFileInfo size");

DcfFileInfo *dcf_file_info_new(DcfFileInfo *self);
void dcf_file_info_delete(DcfFileInfo *self, uint flags);
void dcf_file_info_reset(DcfFileInfo *self);

#endif /* DCF_FILE_INFO_H */
