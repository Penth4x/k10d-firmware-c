/* ---------------------------------------------------------------------------
 * path_str_utils.h — PathStrUtils (13 flat C path/string/version utility funcs)
 * Unit 294: cpu/src/294_runtime_lib_fatfs_lens_update/ consolidated into cpu/src/common/
 *
 * ZERO inheritance, ZERO vtables, ZERO cpu/gen refs. All 13 keep their existing
 * clean semantic names (no renames needed). Preserve every @k10d block verbatim.
 * ------------------------------------------------------------------------- */
#ifndef K10D_PATH_STR_UTILS_H
#define K10D_PATH_STR_UTILS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/* PathStrUtils (13 functions, consolidated from 294_runtime_lib_fatfs_lens_update) */
int        find_last_path_separator(char *str);              /* @ 0x1053eac8 */
char      *find_colon_in_string(char *str);                  /* @ 0x1053eb0e */
uint32_t   validate_hex_string(byte *str);                   /* @ 0x1053eb4a */
int        validate_filename_string(char *str);              /* @ 0x1053ec06 */
uint32_t   validate_alphanumeric_string(char *str);          /* @ 0x1053ecf2 */
int        build_backslash_separated_path(int param_1, int param_2, char *param_3, uint param_4); /* @ 0x1053ed6c */
int        parse_delimited_token(char *param_1, void *param_2, int *param_3, int *param_4);      /* @ 0x1053ee92 */
uint32_t   parse_and_validate_short_token(char *param_1, uint8_t *param_2, int *param_3);        /* @ 0x1053ef60 */
int        parse_dotted_version_string(char *param_1, byte *param_2, byte *param_3, uint32_t *param_4); /* @ 0x1053efde */
uint       copy_string_with_escape(void *param_1, uint param_2, void *param_3, uint param_4);    /* @ 0x1053f108 */
void       format_lens_fw_info_line(char *param_1, int param_2, uint8_t *param_3);               /* @ 0x1053f188 */
int        copy_lens_fw_field(int param_1, char *param_2);    /* @ 0x1053f1f2 */
void       copy_three_char_field(int param_1, int param_2);   /* @ 0x1053f222 */

#endif /* K10D_PATH_STR_UTILS_H */
