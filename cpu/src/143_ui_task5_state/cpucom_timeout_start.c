/* @k10d cpucom_timeout_start @ 0x10466f8c
 * CpucomPollTimeout: start — clear expired, optionally arm + allocate timer.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel.h"

void cpucom_timeout_start(void *obj, int optional_value)

{
    int o = (int)(uintptr_t)obj;
    cpucom_timeout_clear_expired(obj);
    if (optional_value != -1) {
        cpucom_timeout_write_armed(o, 1);
        check_heap_alloc_success((int *)cpucom_timeout_get_timer_obj(o), optional_value);
    }
}
