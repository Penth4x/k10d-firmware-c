#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"

/* @k10d alloc_and_zero_two_words_1045bc0e @ 0x1045bc0e
 * name: verified (GuiPoint default constructor; zero-initializes x and y)
 * unit: gui
 * @end */
void gui_point_new_default(GuiPoint *self)
{
    if ((self != (GuiPoint *)0) ||
        (self = (GuiPoint *)heap_alloc((void *)sizeof(GuiPoint)), self != (GuiPoint *)0)) {
        self->x = 0;
        self->y = 0;
    }
}

/* @k10d alloc_two_word_pair_1045bc2e @ 0x1045bc2e
 * name: verified (GuiPoint value constructor; sets x and y)
 * unit: gui
 * @end */
GuiPoint *gui_point_new(GuiPoint *self, int32_t x, int32_t y)
{
    if ((self != (GuiPoint *)0) ||
        (self = (GuiPoint *)heap_alloc((void *)sizeof(GuiPoint)), self != (GuiPoint *)0)) {
        self->x = x;
        self->y = y;
    }
    return self;
}

/* @k10d free_heap_block_if_flagged_1045bc54 @ 0x1045bc54
 * name: verified (GuiPoint deleting destructor)
 * unit: gui
 * @end */
void gui_point_delete(GuiPoint *self, uint32_t flags)
{
    if ((self != (GuiPoint *)0) && ((flags & 1U) != 0U)) {
        heap_free((void *)self);
    }
}

/* @k10d compare_first_integers @ 0x1045bc6c
 * name: verified (GuiPoint::operator==; preserves stock quirk comparing x twice)
 * unit: gui
 * @end */
uint32_t gui_point_equals(const GuiPoint *self, const GuiPoint *other)
{
    /* Preserve stock 0x1045bc6c quirk: stock compares self->x == other->x twice
     * instead of checking y (original C++ copy-paste bug in FWDC162B). */
    if (self->x != other->x) {
        return 0U;
    }
    return 1U;
}

/* @k10d check_call_result_is_zero_1045bc7e @ 0x1045bc7e
 * name: verified (GuiPoint::operator!=)
 * unit: gui
 * @end */
bool gui_point_not_equals(const GuiPoint *self, const GuiPoint *other)
{
    return gui_point_equals(self, other) == 0U;
}

/* @k10d add_two_point_structs @ 0x1045bc90
 * name: verified (GuiPoint::operator+; hidden-pointer return of a + b)
 * unit: gui
 * @end */
void gui_point_add(GuiPoint *out, const GuiPoint *a, const GuiPoint *b)
{
    GuiPoint tmp;
    GuiPoint save;

    gui_point_new_default(&tmp);
    tmp.x = a->x + b->x;
    tmp.y = a->y + b->y;
    save = tmp;
    gui_point_delete(&tmp, 2U);
    *out = save;
}

/* @k10d compute_and_store_vector_delta @ 0x1045bce8
 * name: verified (GuiPoint::operator-; hidden-pointer return of a - b)
 * unit: gui
 * @end */
void gui_point_sub(GuiPoint *out, const GuiPoint *a, const GuiPoint *b)
{
    GuiPoint tmp;
    GuiPoint save;

    gui_point_new_default(&tmp);
    tmp.x = a->x - b->x;
    tmp.y = a->y - b->y;
    save = tmp;
    gui_point_delete(&tmp, 2U);
    *out = save;
}

/* @k10d store_two_words_to_memory @ 0x1045bd40
 * name: verified (GuiPoint::set)
 * unit: gui
 * @end */
void gui_point_set(GuiPoint *self, int32_t x, int32_t y)
{
    self->x = x;
    self->y = y;
}

/* @k10d store_word_to_pointer_1045bd48 @ 0x1045bd48
 * name: verified (GuiPoint::set_x)
 * unit: gui
 * @end */
void gui_point_set_x(GuiPoint *self, int32_t x)
{
    self->x = x;
}

/* @k10d read_first_word_1045bd4c @ 0x1045bd4c
 * name: verified (GuiPoint::get_x)
 * unit: gui
 * @end */
int32_t gui_point_get_x(const GuiPoint *self)
{
    return self->x;
}

/* @k10d write_field_at_offset_four_1045bd50 @ 0x1045bd50
 * name: verified (GuiPoint::set_y)
 * unit: gui
 * @end */
void gui_point_set_y(GuiPoint *self, int32_t y)
{
    self->y = y;
}

/* @k10d get_second_word_of_struct @ 0x1045bd56
 * name: verified (GuiPoint::get_y)
 * unit: gui
 * @end */
int32_t gui_point_get_y(const GuiPoint *self)
{
    return self->y;
}
