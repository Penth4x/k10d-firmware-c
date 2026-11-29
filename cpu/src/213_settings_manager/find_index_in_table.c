/* @k10d find_index_in_table @ 0x104ac8d4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

byte find_index_in_table(int search_value)
{
    byte index;
    int *table = (int *)&DAT_105b7324;

    for (index = 0; index < 0x20; index++) {
        if (table[index] == search_value) {
            return index;
        }
    }
    return 0;
}
