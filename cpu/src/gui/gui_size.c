#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"

/* @k10d alloc_and_zero_two_words_1045c3bc @ 0x1045c3bc
 * name: verified (GuiSize default constructor; zero-initializes width and height)
 * unit: gui
 * @end */
void gui_size_new_default(GuiSize *self)
{
    if ((self != (GuiSize *)0) ||
        (self = (GuiSize *)heap_alloc((void *)sizeof(GuiSize)), self != (GuiSize *)0)) {
        self->width = 0U;
        self->height = 0U;
    }
}

/* @k10d alloc_two_word_pair_1045c3dc @ 0x1045c3dc
 * name: verified (GuiSize value constructor; sets width and height)
 * unit: gui
 * @end */
GuiSize *gui_size_new(GuiSize *self, uint32_t width, uint32_t height)
{
    if ((self != (GuiSize *)0) ||
        (self = (GuiSize *)heap_alloc((void *)sizeof(GuiSize)), self != (GuiSize *)0)) {
        self->width = width;
        self->height = height;
    }
    return self;
}

/* @k10d free_heap_if_flagged_1045c402 @ 0x1045c402
 * name: verified (GuiSize deleting destructor)
 * unit: gui
 * @end */
void gui_size_delete(GuiSize *self, uint32_t flags)
{
    if ((self != (GuiSize *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)self);
    }
}

/* @k10d compare_two_int_pairs @ 0x1045c41a
 * name: verified (GuiSize::operator==)
 * unit: gui
 * @end */
uint32_t gui_size_equals(const GuiSize *self, const GuiSize *other)
{
    if ((self->width != other->width) || (self->height != other->height)) {
        return 0U;
    }
    return 1U;
}

/* @k10d check_status_is_zero_1045c432 @ 0x1045c432
 * name: verified (GuiSize::operator!=)
 * unit: gui
 * @end */
bool gui_size_not_equals(const GuiSize *self, const GuiSize *other)
{
    return gui_size_equals(self, other) == 0U;
}

/* @k10d add_two_structs_into_param1 @ 0x1045c444
 * name: verified (GuiSize::operator+; hidden-pointer return of a + b)
 * unit: gui
 * @end */
void gui_size_add(GuiSize *out, const GuiSize *a, const GuiSize *b)
{
    GuiSize tmp;
    GuiSize save;

    gui_size_new_default(&tmp);
    tmp.width = a->width + b->width;
    tmp.height = a->height + b->height;
    save = tmp;
    gui_size_delete(&tmp, 2U);
    *out = save;
}

/* @k10d clamp_difference_to_two_words @ 0x1045c49c
 * name: verified (GuiSize::operator-; unsigned saturating difference a - b)
 * unit: gui
 * @end */
void gui_size_sub_clamped(GuiSize *out, const GuiSize *a, const GuiSize *b)
{
    GuiSize tmp;
    GuiSize save;

    gui_size_new_default(&tmp);
    tmp.width = (b->width < a->width) ? (a->width - b->width) : 0U;
    tmp.height = (b->height < a->height) ? (a->height - b->height) : 0U;
    save = tmp;
    gui_size_delete(&tmp, 2U);
    *out = save;
}

/* @k10d write_two_words_to_memory @ 0x1045c508
 * name: verified (GuiSize::set)
 * unit: gui
 * @end */
void gui_size_set(GuiSize *self, uint32_t width, uint32_t height)
{
    self->width = width;
    self->height = height;
}

/* @k10d store_value_to_pointer_1045c510 @ 0x1045c510
 * name: verified (GuiSize::set_width)
 * unit: gui
 * @end */
void gui_size_set_width(GuiSize *self, uint32_t width)
{
    self->width = width;
}

/* @k10d return_first_word_1045c514 @ 0x1045c514
 * name: verified (GuiSize::get_width)
 * unit: gui
 * @end */
uint32_t gui_size_get_width(const GuiSize *self)
{
    return self->width;
}

/* @k10d write_field_at_offset_four_1045c518 @ 0x1045c518
 * name: verified (GuiSize::set_height)
 * unit: gui
 * @end */
void gui_size_set_height(GuiSize *self, uint32_t height)
{
    self->height = height;
}

/* @k10d read_struct_field_at_offset_4 @ 0x1045c51e
 * name: verified (GuiSize::get_height)
 * unit: gui
 * @end */
uint32_t gui_size_get_height(const GuiSize *self)
{
    return self->height;
}
