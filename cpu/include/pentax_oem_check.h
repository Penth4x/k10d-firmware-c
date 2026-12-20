/* ---------------------------------------------------------------------------
 * pentax_oem_check.h — PentaxOemCheck (0x01 bytes: singleton checking if camera Make string is "PENTAX Corporation" @0x105b60c8), 4 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PENTAX_OEM_CHECK_H
#define PENTAX_OEM_CHECK_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t pentax_oem_check_get_instance(void);
bool pentax_oem_check_is_pentax_make(void);
void pentax_oem_check_new(int param_1);
void pentax_oem_check_delete(int param_1,uint param_2);

#endif /* PENTAX_OEM_CHECK_H */
