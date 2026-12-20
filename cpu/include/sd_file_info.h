/* ---------------------------------------------------------------------------
 * sd_file_info.h — SdFileInfo (vtable 0x105ab468, 0x20 bytes, 6 methods + 2 helpers)
 *
 * SD/FAT directory entry metadata descriptor (Unit 174).
 * --------------------------------------------------------------------------- */
#ifndef SD_FILE_INFO_H
#define SD_FILE_INFO_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

typedef struct SdFileInfo {
  char     name[13];    /* +0x00..+0x0c: NUL-terminated 8.3 filename */
  uint8_t  attr;        /* +0x0d: FAT attribute flags */
  uint8_t  _pad_0e[2];  /* +0x0e..+0x0f */
  uint32_t file_size;   /* +0x10: file size in bytes */
  uint16_t mtime[4];    /* +0x14..+0x1b: embedded 8-byte timestamp struct */
  uint32_t vtable;      /* +0x1c: &DAT_105ab468 */
} SdFileInfo;

_Static_assert(offsetof(SdFileInfo, name)      == 0x00, "SdFileInfo.name");
_Static_assert(offsetof(SdFileInfo, attr)      == 0x0d, "SdFileInfo.attr");
_Static_assert(offsetof(SdFileInfo, file_size) == 0x10, "SdFileInfo.file_size");
_Static_assert(offsetof(SdFileInfo, mtime)     == 0x14, "SdFileInfo.mtime");
_Static_assert(offsetof(SdFileInfo, vtable)    == 0x1c, "SdFileInfo.vtable");
_Static_assert(sizeof(SdFileInfo)              == 0x20, "SdFileInfo size");

SdFileInfo *sd_file_info_new(SdFileInfo *self);
void        sd_file_info_delete(SdFileInfo *self, uint flags);
void        sd_file_info_set_name(SdFileInfo *self, char *name);
void        sd_file_info_set_mtime(SdFileInfo *self, uint32_t year, int month, uint32_t day,
                                   byte hour, byte min, byte sec);
void        sd_file_info_copy_new(SdFileInfo *self, SdFileInfo *src);
SdFileInfo *sd_file_info_assign(SdFileInfo *self, SdFileInfo *src);
uint        sd_ascii_toupper(uint ch);
int         sd_int_min(int a, int b);

#endif /* SD_FILE_INFO_H */
