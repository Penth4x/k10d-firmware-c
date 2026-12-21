#ifndef K10D_SCRIPT_SHUTTER_CTRL_H
#define K10D_SCRIPT_SHUTTER_CTRL_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "settings_snapshot.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct ScriptShutterCtrl {
    uint32_t vtable;              /* +0x000 (DAT_105b8a04) */
    cls_105a2af8 evt_flag;        /* +0x004..+0x00b */
    void *disp_client;            /* +0x00c (settings_disp_mgr + 4) */
    SettingsSnapshot snap;        /* +0x010..+0x86b (slot_id@+0x868, flags@+0x869) */
    uint32_t last_status;         /* +0x86c */
    uint32_t arg_count;           /* +0x870 */
} ScriptShutterCtrl;

_Static_assert(sizeof(ScriptShutterCtrl) == 0x874, "ScriptShutterCtrl size");
_Static_assert(offsetof(ScriptShutterCtrl, vtable) == 0x000, "ScriptShutterCtrl.vtable");
_Static_assert(offsetof(ScriptShutterCtrl, evt_flag) == 0x004, "ScriptShutterCtrl.evt_flag");
_Static_assert(offsetof(ScriptShutterCtrl, disp_client) == 0x00c, "ScriptShutterCtrl.disp_client");
_Static_assert(offsetof(ScriptShutterCtrl, snap) == 0x010, "ScriptShutterCtrl.snap");
_Static_assert(offsetof(ScriptShutterCtrl, last_status) == 0x86c, "ScriptShutterCtrl.last_status");
_Static_assert(offsetof(ScriptShutterCtrl, arg_count) == 0x870, "ScriptShutterCtrl.arg_count");

ScriptShutterCtrl *script_shutter_ctrl_get_instance(void);
void script_shutter_ctrl_clear_words(ScriptShutterCtrl *self);
void script_shutter_ctrl_set_word(ScriptShutterCtrl *self, uint32_t val, int idx);
uint32_t script_shutter_ctrl_get_word(ScriptShutterCtrl *self, int idx);
uint32_t *script_shutter_ctrl_data_ptr(ScriptShutterCtrl *self);
bool script_shutter_ctrl_dispatch(ScriptShutterCtrl *self, uint32_t slot_id, uint32_t flags);
void script_shutter_ctrl_set_arg_count(ScriptShutterCtrl *self, uint32_t count);
uint32_t script_shutter_ctrl_get_last_status(ScriptShutterCtrl *self);
uint32_t script_shutter_ctrl_on_event(ScriptShutterCtrl *self, int ev_id, uint32_t code);
uint32_t script_shutter_ctrl_flag_to_code(ScriptShutterCtrl *self, uint32_t flag_bits);
uint32_t script_shutter_ctrl_code_to_flag(ScriptShutterCtrl *self, int code);
ScriptShutterCtrl *script_shutter_ctrl_new(ScriptShutterCtrl *self);
void script_shutter_ctrl_delete(ScriptShutterCtrl *self, uint param_2);

#endif /* K10D_SCRIPT_SHUTTER_CTRL_H */
