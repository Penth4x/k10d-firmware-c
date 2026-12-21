#ifndef K10D_SCRIPT_KEY_MONITOR_H
#define K10D_SCRIPT_KEY_MONITOR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "key_record.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScriptKeyMonitor {
    KeyRecord key_rec;            /* +0x00..+0x3f */
    uint8_t active;               /* +0x40 */
    uint8_t waiting_key;          /* +0x41 */
    uint8_t key_matched;          /* +0x42 */
    uint8_t pad_43;               /* +0x43 */
    uint32_t matched_key_code;    /* +0x44 */
} ScriptKeyMonitor;

_Static_assert(sizeof(ScriptKeyMonitor) == 0x48, "ScriptKeyMonitor size");
_Static_assert(offsetof(ScriptKeyMonitor, key_rec) == 0x00, "ScriptKeyMonitor.key_rec");
_Static_assert(offsetof(ScriptKeyMonitor, active) == 0x40, "ScriptKeyMonitor.active");
_Static_assert(offsetof(ScriptKeyMonitor, waiting_key) == 0x41, "ScriptKeyMonitor.waiting_key");
_Static_assert(offsetof(ScriptKeyMonitor, key_matched) == 0x42, "ScriptKeyMonitor.key_matched");
_Static_assert(offsetof(ScriptKeyMonitor, matched_key_code) == 0x44, "ScriptKeyMonitor.matched_key_code");

ScriptKeyMonitor *script_key_monitor_get_instance(void);
void script_key_monitor_update(ScriptKeyMonitor *self, const KeyRecord *src);
uint32_t script_key_monitor_get_key_code(ScriptKeyMonitor *self);
uint8_t script_key_monitor_is_matched(ScriptKeyMonitor *self);
void script_key_monitor_clear_match(ScriptKeyMonitor *self);
void script_key_monitor_arm(ScriptKeyMonitor *self);
void script_key_monitor_disarm(ScriptKeyMonitor *self);
uint8_t script_key_monitor_is_active(ScriptKeyMonitor *self);
ScriptKeyMonitor *script_key_monitor_new(ScriptKeyMonitor *self);
void script_key_monitor_delete(ScriptKeyMonitor *self, uint param_2);

#endif /* K10D_SCRIPT_KEY_MONITOR_H */
