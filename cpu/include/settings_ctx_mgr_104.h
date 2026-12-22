/* Target #211 Phase B: settings_ctx_mgr_104 (cpu/src/common/settings_ctx_mgr_104.c) declarations.
 * 9 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_SETTINGS_CTX_MGR_104_H
#define K10D_SETTINGS_CTX_MGR_104_H

#include "frv_intrinsics.h"

#include "structs.h"

int cls_1059e298_new(cls_1059e298 *param_1);
void cls_1059e298_delete(cls_1059e298 *param_1,uint param_2);
uint32_t store_three_values_if_valid(uint32_t *param_1,int param_2,int param_3,uint32_t param_4);
uint32_t release_sem_and_set_flag(uint32_t *param_1);
uint32_t release_sem_and_clear_obj(uint32_t *param_1);
int cls_1059e2a8_new(cls_1059e2a8 *param_1);
void cls_1059e2a8_delete(cls_1059e2a8 *param_1,uint param_2);
bool set_flag_and_wait_semaphore(uint32_t *param_1,int param_2);
uint32_t signal_semaphore_if_pending(uint32_t *param_1);

#endif /* K10D_SETTINGS_CTX_MGR_104_H */
