/* @k10d destroy_text_widget @ 0x1045bea0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Destroys a text widget by releasing its string buffer and optionally freeing the widget
 *   object.
 * summary:
 *   Takes a widget pointer and a flag. If the pointer is non-null, it calls
 *   free_heap_if_flagged_1045c402 on the member at offset 8 (likely the string buffer) and
 *   free_heap_block_if_flagged_1045bc54 on the widget itself. If the low bit of the second
 *   parameter is set, it frees the widget object via heap_free. The caller
 *   gui_text_label_get_bounds suggests this is part of the UI widget lifecycle.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"

void destroy_text_widget(void *text_widget, uint destroy_flags)
{
    if (text_widget != 0) {
        /* offset 0x8: string-buffer / heap-block pointer inside the widget */
        void *string_buffer = (void *)((int)text_widget + 8);
        gui_size_delete((GuiSize *)(void *)string_buffer, 2);
        gui_point_delete((GuiPoint *)(void *)text_widget, 2);
        if ((destroy_flags & 1) != 0) {
            heap_free((void *)text_widget);
        }
    }
    return;
}
