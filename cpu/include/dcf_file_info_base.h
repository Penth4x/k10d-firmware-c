/* ---------------------------------------------------------------------------
 * dcf_file_info_base.h — DcfFileInfoBase (vtable 0x105aae34 @+0x11c, 0x120 bytes: base of DcfFileInfo and FatDevCtx), 3 functions (Unit 169 DCF subsystem)
 * --------------------------------------------------------------------------- */
#ifndef DCF_FILE_INFO_BASE_H
#define DCF_FILE_INFO_BASE_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct DcfFileInfoBase {
  uint32_t field_0x0;         /* +0x000 */
  uint32_t field_0x4;         /* +0x004 (default 0xffffffff) */
  uint16_t field_0x8;         /* +0x008 */
  uint16_t field_0xa;         /* +0x00a */
  uint32_t field_0xc;         /* +0x00c (default 0xffffffff) */
  uint32_t field_0x10;        /* +0x010 */
  uint32_t field_0x14;        /* +0x014 */
  uint8_t  field_0x18;        /* +0x018 */
  uint8_t  field_0x19;        /* +0x019 */
  uint8_t  path_buf[0x102];   /* +0x01a..+0x11b */
  uint32_t vtable;            /* +0x11c: vtable pointer (0x105aae34) */
} DcfFileInfoBase;

_Static_assert(offsetof(DcfFileInfoBase, vtable) == 0x11c, "DcfFileInfoBase.vtable");
_Static_assert(sizeof(DcfFileInfoBase) == 0x120, "DcfFileInfoBase size");

void dcf_file_info_base_new(DcfFileInfoBase *self);
void dcf_file_info_base_delete(DcfFileInfoBase *self, uint flags);
void dcf_file_info_base_reset(DcfFileInfoBase *self);

#endif /* DCF_FILE_INFO_BASE_H */
