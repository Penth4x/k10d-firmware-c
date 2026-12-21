#ifndef K10D_SCRIPT_DISPLAY_HELPER_H
#define K10D_SCRIPT_DISPLAY_HELPER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "osd_display_driver.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ScriptDisplayHelper {
    OsdDisplayDriver *osd_driver; /* +0x00 */
    void *text_renderer;          /* +0x04 (singleton 0x105343c4) */
} ScriptDisplayHelper;

_Static_assert(sizeof(ScriptDisplayHelper) == 0x08, "ScriptDisplayHelper size");
_Static_assert(offsetof(ScriptDisplayHelper, osd_driver) == 0x00, "ScriptDisplayHelper.osd_driver");
_Static_assert(offsetof(ScriptDisplayHelper, text_renderer) == 0x04, "ScriptDisplayHelper.text_renderer");

ScriptDisplayHelper *script_display_helper_get_instance(void);
void script_display_helper_init_layers(ScriptDisplayHelper *self, int buf_a, int buf_b);
void script_display_helper_enable(ScriptDisplayHelper *self);
void script_display_helper_disable(ScriptDisplayHelper *self);
void script_display_helper_clear_fb(ScriptDisplayHelper *self);
void script_display_helper_draw_text(ScriptDisplayHelper *self, uint32_t row, uint32_t col, byte *text, uint16_t fg, uint16_t bg, char mode);
void script_display_helper_clear_lines(ScriptDisplayHelper *self, uint start_row, void *count, void *param_4);
void script_display_helper_report_error(ScriptDisplayHelper *self, uint32_t err_code);
ScriptDisplayHelper *script_display_helper_new(ScriptDisplayHelper *self);
void script_display_helper_delete(ScriptDisplayHelper *self, uint param_2);

#endif /* K10D_SCRIPT_DISPLAY_HELPER_H */
