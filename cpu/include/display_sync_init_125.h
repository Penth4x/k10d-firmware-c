/* Target #211 Phase B: display_sync_init_125 (cpu/src/common/display_sync_init_125.c) declarations.
 * 6 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_DISPLAY_SYNC_INIT_125_H
#define K10D_DISPLAY_SYNC_INIT_125_H

#include "structs.h"

int check_and_update_state_flag(uint32_t param_1,int param_2);
void query_two_flags_and_set_bits(int param_1);
void store_value_to_pointer_1043554a(uint32_t *param_1,uint32_t param_2);
void write_field_at_offset_four_1043554e(int param_1,uint32_t param_2);
uint32_t FUN_10435546(uint32_t *param_1);
uint8_t FUN_10435554(int param_1);

#endif /* K10D_DISPLAY_SYNC_INIT_125_H */
