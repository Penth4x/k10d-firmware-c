/* Target #211 Phase B: event_handler_state_282 (cpu/src/common/event_handler_state_282.c) declarations.
 * 5 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_EVENT_HANDLER_STATE_282_H
#define K10D_EVENT_HANDLER_STATE_282_H

#include "frv_intrinsics.h"

#include "structs.h"

void serialize_state_to_buffer(uint32_t param_1,int param_2);
uint32_t * cls_105d8c08_new(uint32_t *param_1);
void cls_105d8c08_delete(cls_105d8c08 *param_1,uint param_2);
void delete_object_if_flag_set_1052639c(uint32_t *param_1,uint param_2);
void empty_stub_105263bc(void);

#endif /* K10D_EVENT_HANDLER_STATE_282_H */
