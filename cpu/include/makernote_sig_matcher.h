/* ---------------------------------------------------------------------------
 * makernote_sig_matcher.h — MakernoteSigMatcher (singleton matching Pentax "AOC\0" MakerNote header @0x105b5ac4), 5 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef MAKERNOTE_SIG_MATCHER_H
#define MAKERNOTE_SIG_MATCHER_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t makernote_sig_matcher_get_instance(void);
bool makernote_sig_matcher_match_aoc(uint32_t param_1,void *param_2);
bool makernote_sig_matcher_check_header(int param_1,void *param_2);
uint16_t * makernote_sig_matcher_new(uint16_t *slot);
void makernote_sig_matcher_delete(int param_1,uint param_2);

#endif /* MAKERNOTE_SIG_MATCHER_H */
