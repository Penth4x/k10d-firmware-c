/* ---------------------------------------------------------------------------
 * media_root_mgr.h — MediaRootMgr (vtable 0x105ab7d8, 0x14 bytes, singleton 0x10482f6e: top-level storage/DCF/USB/EXIF subsystem coordinator), 7 functions (Unit 176 storage/formatter/USB)
 * --------------------------------------------------------------------------- */
#ifndef MEDIA_ROOT_MGR_H
#define MEDIA_ROOT_MGR_H

#include "frv_intrinsics.h"
#include <stddef.h>
#include <stdint.h>
#include "structs.h"

typedef struct MediaRootMgr {
  uint32_t vtable;          /* +0x00: vtable pointer (0x105ab7d8) */
  void    *dcf_req_router;  /* +0x04: DcfReqRouter from DcfSubsystem+4 */
  void    *exif_mgr;        /* +0x08: EXIF/file manager from 0x104a79b2+4 */
  void    *fs_locked;       /* +0x0c: SdFsLocked from StorageSubsystem+0xc */
  void    *dcf_media_mgr;   /* +0x10: media manager from DcfSubsystem+8 */
} MediaRootMgr;

_Static_assert(offsetof(MediaRootMgr, fs_locked) == 0x0c, "MediaRootMgr.fs_locked");
_Static_assert(sizeof(MediaRootMgr) == 0x14, "MediaRootMgr size");

uint32_t media_root_mgr_get_instance(void);
uint32_t media_root_mgr_init(MediaRootMgr *self);
void media_root_mgr_start(void);
void media_root_mgr_stop(void);
void media_root_mgr_diag_all(void);
MediaRootMgr *media_root_mgr_new(MediaRootMgr *self);
void media_root_mgr_delete(MediaRootMgr *self, uint flags);

#endif /* MEDIA_ROOT_MGR_H */
