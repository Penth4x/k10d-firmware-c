/* ---------------------------------------------------------------------------
 * display_settings_init.h — DisplaySettingsInit: exposure ratio/APEX tables
 * & pointer-table initializers (Target #192 Phase B, 37 functions in
 * cpu/src/common/display_settings_init.c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_DISPLAY_SETTINGS_INIT_H
#define K10D_DISPLAY_SETTINGS_INIT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

void compute_exposure_ratio_table(uint *param_1,int param_2,ushort *param_3,uint param_4,uint param_5,
                 uint8_t param_6,byte param_7,byte param_8,byte param_9,char param_10,
                 char param_11);
void compute_exposure_apex_values(uint *param_1,int param_2,ushort *param_3,uint param_4,uint param_5,byte param_6,
                 uint8_t param_7,byte param_8,byte param_9,byte param_10,char param_11,
                 char param_12);
void free_heap_if_flag_set_1052f376(int param_1,uint param_2);
void initialize_pointer_table_array(void);
void free_heap_if_flag_set_1052fa02(int param_1,uint param_2);
void init_five_pointer_arrays(void);
void free_heap_if_flag_set_1052fbf6(int param_1,uint param_2);
void initialize_two_sram_structs(void);
void free_heap_if_flag_set_1052fc6c(int param_1,uint param_2);
void init_four_sram_structs(void);
void free_heap_block_if_flagged_1052fe16(int param_1,uint param_2);
void populate_sdr_table_and_register_entries(void);
void free_object_if_flag_set_105302e8(int param_1,uint param_2);
void free_object_if_flag_set_1053030a(int param_1,uint param_2);
void free_heap_if_flag_set_1053032c(int param_1,uint param_2);
void init_sram_struct_from_rom(void);
void free_heap_if_flag_set_1053038e(int param_1,uint param_2);
void init_twelve_pointer_arrays(void);
void free_heap_if_flag_set_105305ac(int param_1,uint param_2);
void initialize_pointer_table(void);
void free_object_if_flag_set_1053070a(int param_1,uint param_2);
void free_object_if_flag_set_10530896(int param_1,uint param_2);
void init_three_sram_structs(void);
uint32_t get_or_init_singleton_10530978(void);
int iterate_string_table_entries(uint32_t param_1,void *param_2);
void alloc_one_byte_if_null_10530a18(int param_1);
void free_heap_if_flag_set_10530a2c(int param_1,uint param_2);
uint32_t return_constant_0x33(uint32_t param_x0);
void copy_0x32_byte_struct(void *param_1,uint16_t *param_2,uint16_t *param_3);
uint32_t return_constant_0x5468(uint32_t param_x0);
uint32_t FUN_1052fd72(int param_1,int param_2,int param_3);
void FUN_1053072c(int param_1,int param_2,int param_3);
void FUN_1053076c(int param_1,uint32_t param_2,int param_3);
uint32_t FUN_105309aa(uint32_t param_1,int param_2);
bool FUN_105309be(uint32_t param_1,int param_2);
void FUN_10530a48(uint32_t param_1,uint16_t *param_2,uint16_t *param_3);
void FUN_10530c06(uint32_t param_1,ushort *param_2,ushort *param_3);

#endif /* K10D_DISPLAY_SETTINGS_INIT_H */
