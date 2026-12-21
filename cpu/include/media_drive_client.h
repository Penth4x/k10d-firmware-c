/* MediaDriveClient.h - Unit 200 Batch 2 Phase B (typed)
 * Stock-verified layout: 0x20 bytes, vtable 0x105b55bc @ +0x00.
 */

#ifndef __UNIT200_MEDIADRIVECLIENT__
#define __UNIT200_MEDIADRIVECLIENT__

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct MediaDriveClient {
    uint32_t     vtable;    /* +0x00: 0x105b55bc */
    uint32_t     drive_id;  /* +0x04 */
    cls_105a2af8 evt_flag;  /* +0x08..+0x0f (8 B) */
    cls_105a2bf8 cmd_sem;   /* +0x10..+0x17 (8 B) */
    cls_105a2bf8 io_sem;    /* +0x18..+0x1f (8 B) */
} MediaDriveClient;

_Static_assert(sizeof(MediaDriveClient) == 0x20, "MediaDriveClient size");
_Static_assert(offsetof(MediaDriveClient, vtable) == 0x00, "vtable");
_Static_assert(offsetof(MediaDriveClient, drive_id) == 0x04, "drive_id");
_Static_assert(offsetof(MediaDriveClient, evt_flag) == 0x08, "evt_flag");
_Static_assert(offsetof(MediaDriveClient, cmd_sem) == 0x10, "cmd_sem");
_Static_assert(offsetof(MediaDriveClient, io_sem) == 0x18, "io_sem");

/* Method prototypes (Phase B: real typed self) */
MediaDriveClient *media_drive_client_new(MediaDriveClient *self, uint32_t param_2);
void media_drive_client_delete(MediaDriveClient *self, uint flags);
uint32_t media_drive_client_signal_event(MediaDriveClient *self, int param_2, int *param_3);
int media_drive_client_send_cmd(MediaDriveClient *self, uint32_t param_2);
uint32_t media_drive_client_wait_dispatch(MediaDriveClient *self);
uint8_t media_drive_client_dispatch_event(MediaDriveClient *self);
uint32_t media_drive_client_call_locked(MediaDriveClient *self, uint32_t param_x1, uint32_t param_x2);
char media_drive_client_query_locked(MediaDriveClient *self, uint32_t *out_a, uint32_t *out_b, uint32_t *out_c);
uint32_t media_drive_client_handle_event(MediaDriveClient *self, int param_2);
uint32_t media_drive_client_set_twai_flag(MediaDriveClient *self, int param_2);

#endif /* __UNIT200_MEDIADRIVECLIENT__ */