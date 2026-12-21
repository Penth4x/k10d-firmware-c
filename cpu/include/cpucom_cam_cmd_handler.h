/* cpucom_cam_cmd_handler.h - Unit 200 Batch 1 Phase B
 * Typed CpucomCamCmdHandler struct (cls_105b5524, 0x10 bytes).
 * Derives cls_1059e87c (8-byte base) at +0x00.
 */

#ifndef __UNIT200_CPUCOM_CAM_CMD_HANDLER__
#define __UNIT200_CPUCOM_CAM_CMD_HANDLER__

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct CpucomCamCmdHandler {
  uint32_t vtable;        /* +0x00: vtable (0x105b5524) */
  uint32_t _pad_04;       /* +0x04: base class field (cls_1059e87c) */
  void *cam_ch;           /* +0x08: camera channel ptr (from *(mgr+0x28)) */
  void *ctrl_ch;          /* +0x0c: control channel ptr (from *(mgr+0x08)) */
} CpucomCamCmdHandler;

_Static_assert(sizeof(CpucomCamCmdHandler) == 0x10, "CpucomCamCmdHandler must be 0x10 bytes");
_Static_assert(offsetof(CpucomCamCmdHandler, vtable) == 0x00, "vtable at +0x00");
_Static_assert(offsetof(CpucomCamCmdHandler, cam_ch) == 0x08, "cam_ch at +0x08");
_Static_assert(offsetof(CpucomCamCmdHandler, ctrl_ch) == 0x0c, "ctrl_ch at +0x0c");

CpucomCamCmdHandler * cpucom_cam_cmd_handler_new(CpucomCamCmdHandler *self);
void cpucom_cam_cmd_handler_delete(CpucomCamCmdHandler *self, uint param_2);
uint32_t cpucom_cam_cmd_handler_init(CpucomCamCmdHandler *self, uint32_t param_x1);
uint32_t cpucom_cam_cmd_handler_start(CpucomCamCmdHandler *self, uint32_t param_x1);
uint32_t cpucom_cam_cmd_handler_stop(CpucomCamCmdHandler *self);
uint32_t cpucom_cam_cmd_handler_dispatch(CpucomCamCmdHandler *self,uint32_t param_2,int param_3);

#endif /* __UNIT200_CPUCOM_CAM_CMD_HANDLER__ */
