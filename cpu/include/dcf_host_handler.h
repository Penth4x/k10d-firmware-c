/* ---------------------------------------------------------------------------
 * dcf_host_handler.h — DcfHostHandler (vtable 0x105aaa50, 0x64 bytes, derives DcfReqHandler + Task: tether/host DCF request handler), 23 functions (Unit 168 DCF handlers)
 * --------------------------------------------------------------------------- */
#ifndef DCF_HOST_HANDLER_H
#define DCF_HOST_HANDLER_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t * dcf_host_handler_new(cls_105aaa50 *_self_p1);
void dcf_host_handler_delete(cls_105aaa50 *param_1, uint param_2);
bool dcf_host_handler_init(cls_105aaa50 *param_1,uint32_t *param_2);
uint32_t dcf_host_handler_start(cls_105aaa50 *param_1);
uint32_t dcf_host_handler_stop(uint32_t param_1);
void dcf_host_handler_flush(cls_105aaa50 *param_1);
uint32_t dcf_host_handler_dispatch_write(cls_105aaa50 *param_1,uint32_t param_2,int param_3);
void dcf_host_handler_cmd_open(cls_105aaa50 *param_1,uint32_t param_2,uint32_t param_3);
void dcf_host_handler_cmd_close(cls_105aaa50 *param_1,uint32_t param_2,uint32_t param_3);
void dcf_host_handler_cmd_get_drive(cls_105aaa50 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void dcf_host_handler_cmd_get_vol(cls_105aaa50 *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void dcf_host_handler_lock(cls_105aaa50 *param_1);
void dcf_host_handler_unlock(cls_105aaa50 *param_1);
void dcf_host_handler_on_msg(cls_105aaa50 *param_1,uint32_t param_2);
uint32_t dcf_host_handler_write_header(int param_1,uint32_t param_2,int param_3);
uint32_t dcf_host_handler_write_chunk(int param_1, uint32_t param_2, int param_3);
uint32_t dcf_host_handler_write_tail(int param_1, uint32_t param_2, int param_3);
void dcf_host_handler_do_open(int param_1);
void dcf_host_handler_do_close(int param_1);
void dcf_host_handler_do_get_drive(int param_1);
void dcf_host_handler_do_get_vol(int param_1);
uint32_t dcf_host_handler_map_media_type(int param_1);
uint32_t dcf_host_handler_post_write(uint32_t param_x0, uint32_t param_x1);

#endif /* DCF_HOST_HANDLER_H */
