/* @k10d get_value_from_struct_by_index @ 0x100f1fd6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t get_value_from_struct_by_index(int index)
{
    uint32_t *param_ptr;
    uint32_t value;

    if (index == 0) {
        param_ptr = (uint32_t *)_DAT_800482d4;
        value = param_ptr[4];
    }
    else if (index == 1) {
        param_ptr = (uint32_t *)_DAT_800482d4;
        value = param_ptr[5];
    }
    else if (index == 2) {
        param_ptr = (uint32_t *)_DAT_800482d4;
        value = param_ptr[6];
    }
    else if (index == 3) {
        param_ptr = (uint32_t *)_DAT_800482d4;
        value = param_ptr[7];
    }
    else {
        value = 0;
    }
    return value;
}
