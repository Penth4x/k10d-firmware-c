/* @k10d nv_settings_subsystem_get_instance @ 0x10483fc6
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed get_sr_driver_singleton)
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a singleton object at 0x800488fc, initializing it on first call.
 * summary:
 *   Checks the flag at 0x80048904; if zero, sets it to 1, calls nv_settings_subsystem_new to
 *   construct the object at 0x800488fc, and calls prepend_to_singly_linked_list with
 *   0x8001007c. Returns the object pointer 0x800488fc. Prior notes identify this as the SR
 *   (Shake Reduction) driver singleton, which aligns with the camera subsystem context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* Lazily constructs the SR driver object at 0x800488fc on first call,
 * registers it in the linked list at 0x8001007c, and returns its address. */
uint32_t nv_settings_subsystem_get_instance(void)
{
    if (_DAT_80048904 == 0) {
        _DAT_80048904 = 1;
        nv_settings_subsystem_new((cls_105ab8d4 *)0x800488fc);
        prepend_to_singly_linked_list((void *)0x8001007c);
    }
    return 0x800488fc;
}
