#include "test_runner.h"
#include "gui_point.h"
#include "gui_size.h"
#include "gui_bounds.h"

static void test_gui_point(void)
{
    GuiPoint a, b, sum, diff;
    gui_point_new_default(&a);
    ASSERT_EQ_I32(gui_point_get_x(&a), 0);
    ASSERT_EQ_I32(gui_point_get_y(&a), 0);

    gui_point_new(&a, 10, -20);
    gui_point_new(&b, 5, 35);
    gui_point_add(&sum, &a, &b);
    ASSERT_EQ_I32(sum.x, 15);
    ASSERT_EQ_I32(sum.y, 15);

    gui_point_sub(&diff, &a, &b);
    ASSERT_EQ_I32(diff.x, 5);
    ASSERT_EQ_I32(diff.y, -55);

    /* Documented stock FWDC162B quirk: gui_point_equals compares x only */
    GuiPoint same_x_diff_y;
    gui_point_new(&same_x_diff_y, 10, 999);
    ASSERT_EQ_U32(gui_point_equals(&a, &same_x_diff_y), 1);
    ASSERT_TRUE(!gui_point_not_equals(&a, &same_x_diff_y));
    ASSERT_EQ_U32(gui_point_equals(&a, &b), 0);
    ASSERT_TRUE(gui_point_not_equals(&a, &b));

    GuiPoint *hp = gui_point_new(NULL, 42, 84);
    ASSERT_TRUE(hp != NULL);
    ASSERT_EQ_I32(hp->x, 42);
    ASSERT_EQ_I32(hp->y, 84);
    gui_point_delete(hp, 1);
}

static void test_gui_size(void)
{
    GuiSize a, b, sum, diff;
    gui_size_new(&a, 320, 240);
    gui_size_new(&b, 100, 300);

    gui_size_add(&sum, &a, &b);
    ASSERT_EQ_U32(sum.width, 420);
    ASSERT_EQ_U32(sum.height, 540);

    /* Saturating unsigned difference: 320-100=220, 240-300 clamps to 0 */
    gui_size_sub_clamped(&diff, &a, &b);
    ASSERT_EQ_U32(diff.width, 220);
    ASSERT_EQ_U32(diff.height, 0);

    ASSERT_EQ_U32(gui_size_equals(&a, &a), 1);
    ASSERT_EQ_U32(gui_size_equals(&a, &b), 0);
    ASSERT_TRUE(gui_size_not_equals(&a, &b));

    GuiSize *hs = gui_size_new(NULL, 640, 480);
    ASSERT_TRUE(hs != NULL);
    gui_size_delete(hs, 1);
}

static void test_gui_bounds(void)
{
    GuiBounds r;
    gui_bounds_new_ltrb(&r, 10, 20, 319, 239);
    ASSERT_EQ_I32(r.origin.x, 10);
    ASSERT_EQ_I32(r.origin.y, 20);
    ASSERT_EQ_U32(r.extent.width, 309);
    ASSERT_EQ_U32(r.extent.height, 219);

    /* Inclusive extent convention: get_size = extent + (1,1) */
    GuiSize sz;
    gui_bounds_get_size(&sz, &r);
    ASSERT_EQ_U32(sz.width, 310);
    ASSERT_EQ_U32(sz.height, 220);

    /* set_size stores clamped(size - (1,1)) into extent */
    GuiSize zero_sz = {0, 0};
    gui_bounds_set_size(&r, &zero_sz);
    ASSERT_EQ_U32(r.extent.width, 0);
    ASSERT_EQ_U32(r.extent.height, 0);

    GuiSize vga = {320, 240};
    gui_bounds_set_size(&r, &vga);
    ASSERT_EQ_U32(r.extent.width, 319);
    ASSERT_EQ_U32(r.extent.height, 239);
    gui_bounds_get_size(&sz, &r);
    ASSERT_EQ_U32(sz.width, 320);
    ASSERT_EQ_U32(sz.height, 240);

    GuiPoint tl = {5, 6}, br = {25, 46};
    GuiBounds *hb = gui_bounds_new_pts(NULL, &tl, &br);
    ASSERT_TRUE(hb != NULL);
    ASSERT_EQ_I32(hb->origin.x, 5);
    ASSERT_EQ_I32(hb->origin.y, 6);
    ASSERT_EQ_U32(hb->extent.width, 20);
    ASSERT_EQ_U32(hb->extent.height, 40);
    gui_bounds_delete(hb, 1);
}

int main(void)
{
    RUN_TEST(test_gui_point);
    RUN_TEST(test_gui_size);
    RUN_TEST(test_gui_bounds);
    TEST_SUITE_SUMMARY("GuiGeometry");
}
