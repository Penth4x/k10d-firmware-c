/* @k10d test_flag_clear_if_active @ 0x1043d7e2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_pointer_at_offset_0x10c)
 * unit: 126_companion_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns false if the pointer at offset 0x10c is null, otherwise returns the result of
 *   calling test_flag_clear on that pointer.
 * summary:
 *   The function dereferences param_1 at offset 0x10c. If the value is NULL, it returns
 *   false. If non-NULL, it passes that pointer to test_flag_clear and returns the boolean
 *   result. The specific role of the object at 0x10c and the check performed by
 *   test_flag_clear are not determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gpio_pin_driver.h"

bool test_flag_clear_if_active(void *obj)

{
    void *sub_obj = *(void **)((int)obj + 0x10c);
    bool result;

    if (sub_obj == 0) {
        result = false;
    }
    else {
        result = gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)sub_obj);
    }
    return result;
}
