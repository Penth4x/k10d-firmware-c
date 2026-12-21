/* MediaDriveMgr.h - Unit 200 Batch 2 Phase B (typed)
 * Stock-verified layout: 0x0c bytes, vtable 0x105b55d4 @ +0x08.
 */

#ifndef __UNIT200_MEDIADRIVEMGR__
#define __UNIT200_MEDIADRIVEMGR__

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

/* Forward declaration */
struct MediaDriveClient;

typedef struct MediaDriveMgr {
    struct MediaDriveClient *slots[2]; /* +0x00, +0x04: drive 0 & drive 1 clients */
    uint32_t                 vtable;   /* +0x08: 0x105b55d4 */
} MediaDriveMgr;

_Static_assert(sizeof(MediaDriveMgr) == 0x0c, "MediaDriveMgr size");
_Static_assert(offsetof(MediaDriveMgr, slots) == 0x00, "slots");
_Static_assert(offsetof(MediaDriveMgr, vtable) == 0x08, "vtable");

/* Method prototypes (Phase B: real typed self) */
MediaDriveMgr *media_drive_mgr_new(MediaDriveMgr *self, int param_2);
void media_drive_mgr_delete(MediaDriveMgr *self, uint flags);
void media_drive_mgr_dispatch_cmd1(MediaDriveMgr *self, int param_2, uint32_t param_3);
void media_drive_mgr_dispatch_cmd2(MediaDriveMgr *self, int param_2, uint32_t param_3);
void media_drive_mgr_dispatch_cmd34(MediaDriveMgr *self, int param_2, uint32_t param_3);
uint32_t media_drive_mgr_check_slots_ready(MediaDriveMgr *self, int param_2);
uint32_t media_drive_mgr_check_all_ready(MediaDriveMgr *self, int param_2);
uint32_t media_drive_mgr_acquire_drive(MediaDriveMgr *self, int param_2);
uint32_t media_drive_mgr_query_slot(MediaDriveMgr *self, int param_2, uint32_t param_3, uint32_t param_4);
uint32_t media_drive_mgr_get_slot_info(MediaDriveMgr *self, int param_2, uint32_t *out_a, uint32_t *out_b, uint32_t *out_c);
void media_drive_mgr_send_cmd(MediaDriveMgr *self, int param_2, uint32_t param_3);

#endif /* __UNIT200_MEDIADRIVEMGR__ */