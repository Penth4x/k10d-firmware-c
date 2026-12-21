#ifndef K10D_EVENT_CTX_SUBSYS_MGR_H
#define K10D_EVENT_CTX_SUBSYS_MGR_H

#include <stdint.h>
#include "media_drive_mgr.h"

/*
 * EventCtxSubsysMgr (cls_1059f284, 0x40 bytes, SDRAM singleton 0x8001e25c).
 * Derives from SubsystemBase (cls_1059e380) and wires the application event-context
 * object graph: event_ctx (cls_1059f088), 5 list nodes (cls_1059ef7c), 4 slot nodes
 * (cls_1059ef8c), dispatcher (cls_1059efac), media_ctrl (cls_1059f3b4),
 * MediaDriveMgr (cls_105b55d4), card_task (cls_105b979c), mode_helper (cls_105c1344).
 */
typedef struct EventCtxSubsysMgr {
    uint32_t       vtable;          /* +0x00: ROM vtable (0x1059f284) */
    void          *event_ctx;       /* +0x04: owned cls_1059f088 (0xa8 B) */
    void          *list_nodes[5];   /* +0x08..+0x18: 5 owned cls_1059ef7c nodes */
    void          *slot_nodes[4];   /* +0x1c..+0x28: 4 owned cls_1059ef8c nodes */
    void          *dispatcher;      /* +0x2c: owned cls_1059efac (0xd0 B) */
    void          *media_ctrl;      /* +0x30: owned cls_1059f3b4 (0x64 B) */
    MediaDriveMgr *media_drive_mgr; /* +0x34: owned MediaDriveMgr (cls_105b55d4) */
    void          *card_task;       /* +0x38: owned cls_105b979c (0x40 B) */
    void          *mode_helper;     /* +0x3c: owned cls_105c1344 (0x40 B) */
} EventCtxSubsysMgr;
_Static_assert(sizeof(EventCtxSubsysMgr) == 0x40, "EventCtxSubsysMgr size");

EventCtxSubsysMgr *event_ctx_subsys_mgr_get_instance(void);
void event_ctx_subsys_mgr_init_graph(EventCtxSubsysMgr *self);
void event_ctx_subsys_mgr_start(EventCtxSubsysMgr *self);
void event_ctx_subsys_mgr_stop(EventCtxSubsysMgr *self);
void event_ctx_subsys_mgr_launch_tasks(EventCtxSubsysMgr *self);
EventCtxSubsysMgr *event_ctx_subsys_mgr_new(EventCtxSubsysMgr *self);
void event_ctx_subsys_mgr_delete(EventCtxSubsysMgr *self, uint32_t flags);

#endif /* K10D_EVENT_CTX_SUBSYS_MGR_H */
