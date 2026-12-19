/* ---------------------------------------------------------------------------
 * gui_numeric.h — GuiNumeric widget class (0x10 bytes, vtable 0x105b4ff0)
 *
 * Numeric readout leaf widget inheriting from GuiLeaf / GuiComponent.
 * --------------------------------------------------------------------------- */
#ifndef GUI_NUMERIC_H
#define GUI_NUMERIC_H

#include "gui_component.h"

typedef GuiComponent GuiNumeric;

GuiNumeric *gui_numeric_new(GuiNumeric *self);
void        gui_numeric_delete(GuiNumeric *self, uint flags);
void        gui_numeric_set_format(GuiNumeric *self, uint16_t *format_flags,
                                   uint8_t min_digits, uint8_t max_digits);
void        gui_numeric_set_value(GuiNumeric *self, uint16_t value);
void        gui_numeric_set_range(GuiNumeric *self, uint32_t min_value, uint16_t max_value);

#endif /* GUI_NUMERIC_H */
