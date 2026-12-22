/* Target #211 Phase B: mode_event_disp_115 (cpu/src/common/mode_event_disp_115.c) declarations.
 * 7 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_MODE_EVENT_DISP_115_H
#define K10D_MODE_EVENT_DISP_115_H

#include "frv_intrinsics.h"

#include "structs.h"

void initialize_object_state_10430446(cls_1059f088 *obj);
uint32_t return_one_stub_10430528(void);
uint32_t mode_ctrl_on_event(int param_1,int param_2,uint32_t *param_3);
uint32_t dispatch_mode_transition_1043068c(void *param_1,int *param_2);
bool dispatch_mode_event_handler_10430944(void *param_1,int param_2,int param_3);
uint32_t return_1_stub_10430688(void);
uint32_t empty_stub_1043052c(uint32_t param_1);

#endif /* K10D_MODE_EVENT_DISP_115_H */
