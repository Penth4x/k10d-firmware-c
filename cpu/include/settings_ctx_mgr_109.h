/* Target #211 Phase B: settings_ctx_mgr_109 (cpu/src/common/settings_ctx_mgr_109.c) declarations.
 * 14 prototypes moved verbatim from cpu/include/funcs.h.
 */
#ifndef K10D_SETTINGS_CTX_MGR_109_H
#define K10D_SETTINGS_CTX_MGR_109_H

#include "frv_intrinsics.h"

#include "structs.h"

uint32_t read_two_values_from_object_1042d8a4(int param_1,int *param_2);
void free_object_if_flag_set_1042d8fe(int param_1,uint param_2);
uint32_t initialize_singleton_object_1042d920(void);
uint32_t init_composite_object_members_1042d952(int param_1);
uint32_t release_ten_pointers(cls_1059ebd0 *param_1);
void release_virtual_members(cls_1059ebd0 *param_1);
cls_1059e380 * cls_1059ebd0_new(cls_1059ebd0 *param_1);
void cls_1059ebd0_delete(cls_1059ebd0 *param_1,uint param_2);
uint32_t * cls_1059ec78_new(uint32_t *param_1);
void cls_1059ec78_delete(cls_1059ec78 *param_1, uint param_2);
uint32_t initialize_object_fields_1042e1f4(int param_1, uint32_t param_x1);
uint32_t empty_stub_1042e070(uint32_t param_1);
uint32_t return_1_stub_1042e240(uint32_t param_x0, uint32_t param_x1);
uint32_t empty_stub_1042e244(uint32_t param_1);

#endif /* K10D_SETTINGS_CTX_MGR_109_H */
