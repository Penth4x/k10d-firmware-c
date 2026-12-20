/* ---------------------------------------------------------------------------
 * cpucom_camera_channel.h — CpucomCameraChannel (cls_105a7640, 0x48 B, 85 methods)
 *
 * Companion CPUCOM Camera/Shooting/Lens/Strobe/AE/AF Command Channel (0x80..0xd6).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_CAMERA_CHANNEL_H
#define CPUCOM_CAMERA_CHANNEL_H

#include "cpucom_channel.h"

typedef struct CpucomCameraChannel {
  uint32_t vtable;                          /* +0x00: 0x105a7640 */
  union {                                  /* +0x04..+0x17 */
    uint32_t reply_vtable;                  /*        0x105a76d0 */
    uint8_t  reply_ctx[0x14];
  };
  void     *tx_msg;                         /* +0x18 */
  int       lock_obj[6];                    /* +0x1c..+0x33 */
  uint32_t  event_flg[5];                   /* +0x34..+0x47 */
} CpucomCameraChannel;

typedef char _cam_ch_size_check[(sizeof(CpucomCameraChannel) == 0x48) ? 1 : -1];
typedef char _cam_ch_off_vtable_check[(offsetof(CpucomCameraChannel, vtable) == 0x00) ? 1 : -1];
typedef char _cam_ch_off_reply_vtable_check[(offsetof(CpucomCameraChannel, reply_vtable) == 0x04) ? 1 : -1];
typedef char _cam_ch_off_tx_msg_check[(offsetof(CpucomCameraChannel, tx_msg) == 0x18) ? 1 : -1];
typedef char _cam_ch_off_lock_obj_check[(offsetof(CpucomCameraChannel, lock_obj) == 0x1c) ? 1 : -1];
typedef char _cam_ch_off_event_flg_check[(offsetof(CpucomCameraChannel, event_flg) == 0x34) ? 1 : -1];

CpucomCameraChannel *cpucom_cam_channel_new(CpucomCameraChannel *self);
void cpucom_cam_channel_delete(CpucomCameraChannel *self, uint flags);
void cpucom_cam_register_cmds(CpucomCameraChannel *self);
void cpucom_cam_cmd_0x80(CpucomCameraChannel *self);
void cpucom_cam_cmd_0x81(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x82(CpucomCameraChannel *self,int arg1);
int cpucom_cam_cmd_0x83(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0x84(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0x85_buf(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0x85(CpucomCameraChannel *self,void *arg1);
int cpucom_cam_cmd_0x87(CpucomCameraChannel *self,uint8_t arg1,uint32_t arg2);
int cpucom_cam_cmd_0x88(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0x89(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x8a(CpucomCameraChannel *self,uint8_t arg1,uint8_t arg2);
int cpucom_cam_cmd_0x8b(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0x8c(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0x8d(CpucomCameraChannel *self,int arg1);
int cpucom_cam_cmd_0x8e(CpucomCameraChannel *self,int arg1,uint8_t arg2);
int cpucom_cam_cmd_0x8f(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x90(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x91(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x92(CpucomCameraChannel *self,uint32_t arg1,int arg2);
int cpucom_cam_cmd_0x93(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0x94(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0x95(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0x96(CpucomCameraChannel *self,int arg1);
int cpucom_cam_cmd_0x97(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0x98(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x99(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x9a(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x9b(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x9c(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x9d(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x9e(CpucomCameraChannel *self);
int cpucom_cam_cmd_0x9f(CpucomCameraChannel *self);
int cpucom_cam_cmd_0xa0(CpucomCameraChannel *self,uint32_t arg1);
void cpucom_cam_cmd_0xa1(CpucomCameraChannel *self,uint32_t arg1);
void cpucom_cam_cmd_0xa2(CpucomCameraChannel *self,uint32_t arg1);
void cpucom_cam_cmd_0xa3(CpucomCameraChannel *self);
void cpucom_cam_cmd_0xa4(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0xa5(CpucomCameraChannel *self,uint32_t arg1);
void cpucom_cam_cmd_0xa6(CpucomCameraChannel *self,uint32_t arg1);
void cpucom_cam_cmd_0xa7(CpucomCameraChannel *self,uint32_t arg1);
void cpucom_cam_cmd_0xa8(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0xa9(CpucomCameraChannel *self);
int cpucom_cam_cmd_0xb0(CpucomCameraChannel *self);
int cpucom_cam_cmd_0xb1(CpucomCameraChannel *self,uint32_t arg1,uint32_t arg2,uint32_t arg3);
int cpucom_cam_cmd_0xb2(CpucomCameraChannel *self);
int cpucom_cam_cmd_0xb3(CpucomCameraChannel *self,uint8_t arg1,uint8_t arg2,uint8_t arg3, uint8_t arg4);
int cpucom_cam_cmd_0xb4(CpucomCameraChannel *self);
int cpucom_cam_cmd_0xb5(CpucomCameraChannel *self);
int cpucom_cam_cmd_0xb6(CpucomCameraChannel *self);
int cpucom_cam_cmd_0xb7(CpucomCameraChannel *self);
int cpucom_cam_cmd_0xb8(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0xb9(CpucomCameraChannel *self,uint32_t arg1,uint32_t arg2);
int cpucom_cam_cmd_0xba(CpucomCameraChannel *self,uint32_t arg1,uint32_t arg2,uint32_t arg3);
int cpucom_cam_cmd_0xbb(CpucomCameraChannel *self);
int cpucom_cam_cmd_0xbc(CpucomCameraChannel *self);
int cpucom_cam_cmd_0xbd(CpucomCameraChannel *self);
int cpucom_cam_cmd_0xbe(CpucomCameraChannel *self, uint32_t arg1);
int cpucom_cam_cmd_0xbf(CpucomCameraChannel *self,uint32_t arg1);
int cpucom_cam_cmd_0xc0(CpucomCameraChannel *self,int arg1);
int cpucom_cam_cmd_0xc1(CpucomCameraChannel *self,int arg1);
int cpucom_cam_cmd_0xc2(CpucomCameraChannel *self,int arg1);
int cpucom_cam_cmd_0xc3(CpucomCameraChannel *self,ushort *arg1);
void cpucom_cam_cmd_0xc4(CpucomCameraChannel *self,int *arg1);
void cpucom_cam_cmd_0xc5(CpucomCameraChannel *self,int *arg1);
void cpucom_cam_cmd_0xc6(CpucomCameraChannel *self,int *arg1);
int cpucom_cam_cmd_0xc7(CpucomCameraChannel *self,int arg1);
int cpucom_cam_cmd_0xc8(CpucomCameraChannel *self,uint32_t arg1,int arg2);
int cpucom_cam_cmd_0xc9(CpucomCameraChannel *self,uint32_t arg1,int arg2);
int cpucom_cam_cmd_0xca(CpucomCameraChannel *self,uint32_t arg1,ushort *arg2);
int cpucom_cam_cmd_0xcb(CpucomCameraChannel *self,int arg1,ushort *arg2);
int cpucom_cam_cmd_0xcc(CpucomCameraChannel *self,uint8_t arg1,int arg2);
int cpucom_cam_cmd_0xcf(CpucomCameraChannel *self,uint32_t arg1,int arg2);
int cpucom_cam_cmd_0xd0(CpucomCameraChannel *self,int arg1);
int cpucom_cam_cmd_0xd1(CpucomCameraChannel *self,void *arg1);
int cpucom_cam_cmd_0xd2(CpucomCameraChannel *self,void *arg1,int arg2);
int cpucom_cam_cmd_0xd3(CpucomCameraChannel *self,void *arg1,int arg2);
int cpucom_cam_cmd_0xd4(CpucomCameraChannel *self,void *arg1,int arg2);
int cpucom_cam_cmd_0xd5(CpucomCameraChannel *self,uint32_t arg1,int arg2);
int cpucom_cam_cmd_0xd6(CpucomCameraChannel *self,uint32_t arg1,int arg2);
char cpucom_cam_dispatch_reply(CpucomCameraChannel *self, char cmd_byte);
uint32_t cpucom_cam_noop_stub(uint32_t arg);
int cpucom_cam_send_cmd(CpucomCameraChannel *self, void *reply_ctx, int cmd_idx, void *tx_data, int rx_buf);

#endif /* CPUCOM_CAMERA_CHANNEL_H */
