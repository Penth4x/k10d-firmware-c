#ifndef K10D_SCRIPT_RUNNER_MGR_H
#define K10D_SCRIPT_RUNNER_MGR_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

uint32_t script_runner_mgr_get_instance(void);
void script_runner_mgr_start(cls_105b857c *param_1);
uint32_t script_runner_mgr_step(cls_105b857c *param_1);
void script_runner_mgr_stop(cls_105b857c *param_1);
void script_runner_mgr_diag_stack(cls_105b857c *param_1);
cls_1059e380 * script_runner_mgr_new(cls_105b857c *param_1);
void script_runner_mgr_delete(cls_105b857c *param_1,uint param_2);

#endif /* K10D_SCRIPT_RUNNER_MGR_H */
