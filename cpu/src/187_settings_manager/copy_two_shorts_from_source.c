/* @k10d copy_two_shorts_from_source @ 0x1048cc3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 187_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_two_shorts_from_source(uint16_t *dst, uint32_t *src)
{
    uint32_t first_word;
    uint32_t second_word;

    first_word = read_first_word_1045bd4c(src);
    *dst = (short)first_word;

    second_word = get_second_word_of_struct(src);
    dst[1] = (short)second_word;
}
