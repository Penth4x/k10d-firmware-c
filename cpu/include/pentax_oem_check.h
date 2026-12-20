/* ---------------------------------------------------------------------------
 * pentax_oem_check.h — PentaxOemCheck (0x01 bytes: singleton checking if camera Make string is "PENTAX Corporation" @0x105b60c8), 4 functions (Unit 205)
 * --------------------------------------------------------------------------- */
#ifndef PENTAX_OEM_CHECK_H
#define PENTAX_OEM_CHECK_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct PentaxOemCheck {
  uint8_t dummy; /* +0x00: empty C++ singleton class (1 byte) */
} PentaxOemCheck;

_Static_assert(sizeof(PentaxOemCheck) == 0x01, "PentaxOemCheck size");

PentaxOemCheck *pentax_oem_check_get_instance(void);
bool pentax_oem_check_is_pentax_make(void);
void pentax_oem_check_new(PentaxOemCheck *self);
void pentax_oem_check_delete(PentaxOemCheck *self, uint flags);

#endif /* PENTAX_OEM_CHECK_H */
