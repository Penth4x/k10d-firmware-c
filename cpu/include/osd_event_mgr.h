#ifndef OSD_EVENT_MGR_H
#define OSD_EVENT_MGR_H
#include <stdint.h>
#include "frv_intrinsics.h"
#include "gui_component.h"

/* ── OsdEventEntry (cls_105b41d0, 0xc bytes) ────────────────────────── */
typedef struct OsdEventEntry {
  uint32_t handler_id;      /* +0x00                                    */
  uint32_t callback_ptr;    /* +0x04                                    */
  uint32_t vtable;          /* +0x08: pointer to ROM vtable             */
} OsdEventEntry;

_Static_assert(sizeof(OsdEventEntry) == 0xc, "OsdEventEntry must be 0xc bytes");
_Static_assert(offsetof(OsdEventEntry, handler_id) == 0x00, "handler_id at +0x00");
_Static_assert(offsetof(OsdEventEntry, callback_ptr) == 0x04, "callback_ptr at +0x04");
_Static_assert(offsetof(OsdEventEntry, vtable) == 0x08, "vtable at +0x08");

/* ── OsdEventMgr (cls_105b4188, 0x24 bytes) ─────────────────────────── */
/* Stock layout:
 *   +0x00..+0x0b  OsdEventEntry base (handler_id, callback_ptr, vtable)
 *   +0x0c..+0x13  GuiPtrVec handlers (begin, end, capacity)
 *   +0x14..+0x23  reserved / additional vector state
 */

typedef struct OsdEventMgr {
  OsdEventEntry base;       /* +0x00..+0x0b: embedded entry             */
  GuiPtrVec handlers;       /* +0x0c..+0x23: vector of handler pointers */
} OsdEventMgr;

_Static_assert(sizeof(OsdEventMgr) == 0x24, "OsdEventMgr must be 0x24 bytes");
_Static_assert(offsetof(OsdEventMgr, base) == 0x00, "base at +0x00");
_Static_assert(offsetof(OsdEventMgr, handlers) == 0x0c, "handlers at +0x0c");

/* ── OsdEventEntry methods ──────────────────────────────────────────── */
OsdEventEntry *osd_event_entry_new(OsdEventEntry *self);
void osd_event_entry_delete(OsdEventEntry *self, uint flags);
void osd_event_entry_set_id(OsdEventEntry *self, uint32_t id);
uint32_t osd_event_entry_get_id(OsdEventEntry *self);
void osd_event_entry_set_callback(OsdEventEntry *self, uint32_t callback);
uint32_t osd_event_entry_dispatch(OsdEventEntry *self, int evt);
void osd_event_entry_invoke_slot6(OsdEventEntry *self, uint32_t arg);
void osd_event_entry_invoke_slot7(OsdEventEntry *self, uint32_t arg);
void osd_event_entry_alloc_record(uint32_t *ptr);
void osd_event_entry_destroy(int *self, uint flags);

/* ── OsdEventMgr methods ────────────────────────────────────────────── */
uint32_t osd_event_mgr_get_instance(void);
OsdEventMgr *osd_event_mgr_construct(OsdEventMgr *self);
void osd_event_mgr_register_handler(OsdEventMgr *self, uint32_t entry);
bool osd_event_mgr_iterate_handlers(OsdEventMgr *self, uint32_t arg1, uint32_t arg2);
void osd_event_mgr_dispatch_all(OsdEventMgr *self, uint32_t arg1);
void osd_event_mgr_delete(OsdEventMgr *self, uint flags);

#endif /* OSD_EVENT_MGR_H */
