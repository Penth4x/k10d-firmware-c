/* Target #211 Phase B: cpucom_dispatch_139 (cpu/src/common/cpucom_dispatch_139.c) declarations.
 * 5 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_CPUCOM_DISPATCH_139_H
#define K10D_CPUCOM_DISPATCH_139_H

#include "frv_intrinsics.h"

#include "structs.h"

uint32_t override_parent_slot2(void *param_1);
void write_byte_to_virtual_object(int *param_1,int param_2,uint param_3);
uint read_field_from_object(int *param_1,int param_2);
void invoke_virtual_two_byte_write(int *param_1,uint param_2);
uint read_two_virtual_values_and_combine(int *param_1);

#endif /* K10D_CPUCOM_DISPATCH_139_H */
