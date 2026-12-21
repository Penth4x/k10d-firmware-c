#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_bounds.h"

/* @k10d allocate_and_init_widget @ 0x1045bd5c
 * name: verified (GuiBounds default constructor; 0x10 B = GuiPoint + GuiSize)
 * unit: gui
 * @end */
GuiBounds *gui_bounds_new_default(GuiBounds *self)
{
    if ((self != (GuiBounds *)0) ||
        (self = (GuiBounds *)heap_alloc((void *)sizeof(GuiBounds)), self != (GuiBounds *)0)) {
        gui_point_new_default(&self->origin);
        gui_size_new_default(&self->extent);
    }
    return self;
}

/* @k10d allocate_and_init_object_1045bd94 @ 0x1045bd94
 * name: verified (GuiBounds(left, top, right, bottom) constructor)
 * unit: gui
 * @end */
GuiBounds *gui_bounds_new_ltrb(GuiBounds *self, int32_t left, int32_t top, int32_t right, int32_t bottom)
{
    if ((self != (GuiBounds *)0) ||
        (self = (GuiBounds *)heap_alloc((void *)sizeof(GuiBounds)), self != (GuiBounds *)0)) {
        gui_point_new_default(&self->origin);
        gui_size_new_default(&self->extent);
        gui_point_set_x(&self->origin, left);
        gui_point_set_y(&self->origin, top);
        gui_size_set_width(&self->extent, (uint32_t)(right - left));
        gui_size_set_height(&self->extent, (uint32_t)(bottom - top));
    }
    return self;
}

/* @k10d construct_object_from_source @ 0x1045be0c
 * name: verified (GuiBounds(tl, br) constructor)
 * unit: gui
 * @end */
GuiBounds *gui_bounds_new_pts(GuiBounds *self, const GuiPoint *tl, const GuiPoint *br)
{
    if ((self != (GuiBounds *)0) ||
        (self = (GuiBounds *)heap_alloc((void *)sizeof(GuiBounds)), self != (GuiBounds *)0)) {
        int32_t br_x;
        int32_t tl_x;
        int32_t br_y;
        int32_t tl_y;

        gui_point_new_default(&self->origin);
        gui_size_new_default(&self->extent);
        self->origin = *tl;
        br_x = gui_point_get_x(br);
        tl_x = gui_point_get_x(tl);
        gui_size_set_width(&self->extent, (uint32_t)(br_x - tl_x));
        br_y = gui_point_get_y(br);
        tl_y = gui_point_get_y(tl);
        gui_size_set_height(&self->extent, (uint32_t)(br_y - tl_y));
    }
    return self;
}

/* @k10d destroy_text_widget @ 0x1045bea0
 * name: verified (GuiBounds deleting destructor)
 * unit: gui
 * @end */
void gui_bounds_delete(GuiBounds *self, uint32_t flags)
{
    if (self != (GuiBounds *)0) {
        gui_size_delete(&self->extent, 2U);
        gui_point_delete(&self->origin, 2U);
        if ((flags & 1U) != 0U) {
            heap_free((void *)self);
        }
    }
}

/* @k10d compare_two_struct_fields @ 0x1045bedc
 * name: verified (GuiBounds::operator==)
 * unit: gui
 * @end */
uint32_t gui_bounds_equals(const GuiBounds *self, const GuiBounds *other)
{
    if ((gui_point_equals(&self->origin, &other->origin) != 0U) &&
        (gui_size_equals(&self->extent, &other->extent) != 0U)) {
        return 1U;
    }
    return 0U;
}

/* @k10d check_call_result_is_zero_1045bf0e @ 0x1045bf0e
 * name: verified (GuiBounds::operator!=)
 * unit: gui
 * @end */
bool gui_bounds_not_equals(const GuiBounds *self, const GuiBounds *other)
{
    return gui_bounds_equals(self, other) == 0U;
}

/* @k10d set_two_point_deltas @ 0x1045bf20
 * name: verified (GuiBounds::set(left, top, right, bottom))
 * unit: gui
 * @end */
void gui_bounds_set_ltrb(GuiBounds *self, int32_t left, int32_t top, int32_t right, int32_t bottom)
{
    gui_point_set_x(&self->origin, left);
    gui_point_set_y(&self->origin, top);
    gui_size_set_width(&self->extent, (uint32_t)(right - left));
    gui_size_set_height(&self->extent, (uint32_t)(bottom - top));
}

/* @k10d copy_eight_bytes_1045bf68 @ 0x1045bf68
 * name: verified (GuiBounds::set_origin)
 * unit: gui
 * @end */
void gui_bounds_set_origin(GuiBounds *self, const GuiPoint *origin)
{
    self->origin = *origin;
}

/* @k10d copy_four_words @ 0x1045bf74
 * name: verified (GuiBounds::set_extent)
 * unit: gui
 * @end */
void gui_bounds_set_extent(GuiBounds *self, const GuiSize *extent)
{
    self->extent = *extent;
}

/* @k10d copy_and_dispatch_two_params @ 0x1045bf82
 * name: verified (GuiBounds::set_size — stores clamped(size - (1,1)) into extent)
 * unit: gui
 * @end */
void gui_bounds_set_size(GuiBounds *self, const GuiSize *size)
{
    GuiSize one;
    GuiSize clamped;
    GuiSize ext;

    gui_size_new(&one, 1U, 1U);
    gui_size_sub_clamped(&clamped, size, &one);
    ext = clamped;
    gui_bounds_set_extent(self, &ext);
    gui_size_delete(&ext, 2U);
    gui_size_delete(&one, 2U);
}

/* @k10d copy_four_words_from_source_1045bfe8 @ 0x1045bfe8
 * name: verified (GuiBounds::get_extent — hidden-pointer return of extent)
 * unit: gui
 * @end */
void gui_bounds_get_extent(GuiSize *out, const GuiBounds *self)
{
    *out = self->extent;
}

/* @k10d copy_struct_via_stack @ 0x1045bffe
 * name: verified (GuiBounds::get_size — hidden-pointer return of extent + (1,1))
 * unit: gui
 * @end */
void gui_bounds_get_size(GuiSize *out, const GuiBounds *self)
{
    GuiSize one;
    GuiSize ext;
    GuiSize sum;
    GuiSize result;

    gui_size_new(&one, 1U, 1U);
    gui_bounds_get_extent(&ext, self);
    gui_size_add(&sum, &ext, &one);
    result = sum;
    gui_size_delete(&sum, 2U);
    gui_size_delete(&ext, 2U);
    gui_size_delete(&one, 2U);
    *out = result;
}
