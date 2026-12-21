#ifndef __K10D_ALIGNED_POOL_BUF_H__
#define __K10D_ALIGNED_POOL_BUF_H__

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

cls_105b934c * aligned_pool_buf_new(cls_105b934c *self);
uint32_t * aligned_pool_buf_new_alloc(uint32_t *param_1,uint32_t param_2);
void aligned_pool_buf_delete(cls_105b934c *param_1,uint param_2);
uint aligned_pool_buf_alloc(int *param_1,int param_2);
uint aligned_pool_buf_get_ptr(int param_1);
int aligned_pool_buf_get_size(int *param_1);
void aligned_pool_buf_release(cls_105b934c *param_1);

#endif /* __K10D_ALIGNED_POOL_BUF_H__ */
