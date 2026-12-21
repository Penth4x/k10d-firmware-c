#ifndef K10D_SCRIPT_FILE_LOADER_H
#define K10D_SCRIPT_FILE_LOADER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "sdfs_locked.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct ScriptFileLoader {
    SdFsLocked *sdfs;             /* +0x00 (media_root_mgr + 0x0c) */
    char script_path[80];         /* +0x04..+0x53 */
    char log_path[80];            /* +0x54..+0xa3 */
} ScriptFileLoader;

_Static_assert(sizeof(ScriptFileLoader) == 0xa4, "ScriptFileLoader size");
_Static_assert(offsetof(ScriptFileLoader, sdfs) == 0x00, "ScriptFileLoader.sdfs");
_Static_assert(offsetof(ScriptFileLoader, script_path) == 0x04, "ScriptFileLoader.script_path");
_Static_assert(offsetof(ScriptFileLoader, log_path) == 0x54, "ScriptFileLoader.log_path");

ScriptFileLoader *script_file_loader_get_instance(void);
bool script_file_loader_has_script(ScriptFileLoader *self);
bool script_file_loader_file_exists(ScriptFileLoader *self, void *path);
void script_file_loader_append_log(ScriptFileLoader *self, char *text);
uint32_t script_file_loader_get_script_size(ScriptFileLoader *self, uint32_t *out_size);
uint32_t script_file_loader_read_script(ScriptFileLoader *self, int buf, int len);
ScriptFileLoader *script_file_loader_new(ScriptFileLoader *self, uint32_t param_2, uint32_t param_3, void *param_4);
void script_file_loader_delete(ScriptFileLoader *self, uint param_2);

#endif /* K10D_SCRIPT_FILE_LOADER_H */
