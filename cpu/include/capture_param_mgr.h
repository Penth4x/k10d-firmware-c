/* ---------------------------------------------------------------------------
 * capture_param_mgr.h — ImgProcTaskWorker, UsbBulkPipeHandler,
 * CpucomAuxListener, ExifExtTagVisitor & capture/settings helpers
 * (Target #190 Phase B, 82 functions in cpu/src/common/capture_param_mgr.c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_CAPTURE_PARAM_MGR_H
#define K10D_CAPTURE_PARAM_MGR_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "object_base.h"
#include "rtos_msg_task.h"
#include "rtos_event_flag.h"
#include "usb_pipe_pair_base.h"
#include "usb_xfer_buf.h"
#include "cpucom_ctrl_channel.h"
#include "exif_makernote_visitor.h"

/* ImgProcTaskWorker (cls_1061e0fc, 0x24 bytes; ctor @ 0x10531234;
 * vtables 0x1061e0fc @ +0x00, 0x1061e12c @ +0x14; owned by ImgProcSubsysMgr) */
typedef struct ImgProcTaskWorker {
    SubsystemBase subsys_base; /* +0x00..+0x03: vtable 0x1061e0fc */
    RtosMsgTask   msg_task;    /* +0x04..+0x1f: vtable 0x1061e12c @ +0x14 */
    uint32_t      worker_ctx;  /* +0x20: ImgProc worker context pointer */
} ImgProcTaskWorker;
_Static_assert(sizeof(ImgProcTaskWorker) == 0x24, "ImgProcTaskWorker size");
_Static_assert(offsetof(ImgProcTaskWorker, subsys_base) == 0x00, "ImgProcTaskWorker.subsys_base");
_Static_assert(offsetof(ImgProcTaskWorker, msg_task)    == 0x04, "ImgProcTaskWorker.msg_task");
_Static_assert(offsetof(ImgProcTaskWorker, worker_ctx)  == 0x20, "ImgProcTaskWorker.worker_ctx");

/* UsbBulkPipeHandler (cls_1061e14c, 0x20 bytes; ctor @ 0x10531614;
 * vtable 0x1061e14c @ +0x00; owned by UsbDeviceMgr) */
typedef struct UsbBulkPipeHandler {
    UsbPipePairBase base;         /* +0x00..+0x03: vtable 0x1061e14c */
    void           *parent_pipe;  /* +0x04: underlying pipe object */
    uint32_t        chunk_limit;  /* +0x08: max chunk size */
    uint32_t        remaining;    /* +0x0c: remaining transfer bytes */
    uint32_t        staging_buf;  /* +0x10: staging buffer address */
    uint32_t        max_transfer; /* +0x14: max transfer size */
    UsbXferBuf     *xfer_buf;     /* +0x18: owned UsbXferBuf */
    void           *active_buf;   /* +0x1c: caller UsbXferBuf during split xfer */
} UsbBulkPipeHandler;
_Static_assert(sizeof(UsbBulkPipeHandler) == 0x20, "UsbBulkPipeHandler size");
_Static_assert(offsetof(UsbBulkPipeHandler, base)         == 0x00, "UsbBulkPipeHandler.base");
_Static_assert(offsetof(UsbBulkPipeHandler, parent_pipe)  == 0x04, "UsbBulkPipeHandler.parent_pipe");
_Static_assert(offsetof(UsbBulkPipeHandler, xfer_buf)     == 0x18, "UsbBulkPipeHandler.xfer_buf");
_Static_assert(offsetof(UsbBulkPipeHandler, active_buf)   == 0x1c, "UsbBulkPipeHandler.active_buf");

/* CpucomAuxListener (cls_1061e19c, 0x14 bytes [was 0x10 in structs.h]; ctor @ 0x105318c4;
 * vtables 0x1061e19c @ +0x00, 0x1061e1cc @ +0x04; owned by CpucomCamCtrlMgr) */
typedef struct CpucomAuxListener {
    SubsystemBase      subsys_base;   /* +0x00..+0x03: vtable 0x1061e19c */
    StateListenerBase  listener_base; /* +0x04..+0x07: vtable 0x1061e1cc */
    CpucomCtrlChannel *ctrl_chan;     /* +0x08..+0x0b: channel from CpucomChannelMgr +0x20 */
    RtosEventFlag      event_flag;    /* +0x0c..+0x13: 8-byte RTOS event flag */
} CpucomAuxListener;
_Static_assert(sizeof(CpucomAuxListener) == 0x14, "CpucomAuxListener size");
_Static_assert(offsetof(CpucomAuxListener, subsys_base)   == 0x00, "CpucomAuxListener.subsys_base");
_Static_assert(offsetof(CpucomAuxListener, listener_base) == 0x04, "CpucomAuxListener.listener_base");
_Static_assert(offsetof(CpucomAuxListener, ctrl_chan)     == 0x08, "CpucomAuxListener.ctrl_chan");
_Static_assert(offsetof(CpucomAuxListener, event_flag)    == 0x0c, "CpucomAuxListener.event_flag");

/* ExifExtTagVisitor (cls_1061e22c, 0x24 bytes; ctor @ 0x10531a6e;
 * vtables 0x1061e22c @ +0x00, 0x1061e25c @ +0x08; owned by ExifFileMgr) */
typedef struct ExifExtTagVisitor {
    ExifTagVisitorBase visitor_base;   /* +0x00..+0x03: vtable 0x1061e22c */
    cls_105b9734       record_handler; /* +0x04..+0x0b: vtable 0x1061e25c @ +0x08 */
    uint32_t           target_buf;     /* +0x0c */
    uint32_t           target_ctx;     /* +0x10 */
    uint32_t           field_14;       /* +0x14 */
    uint32_t           field_18;       /* +0x18 */
    uint32_t           field_1c;       /* +0x1c */
    uint32_t           field_20;       /* +0x20 */
} ExifExtTagVisitor;
_Static_assert(sizeof(ExifExtTagVisitor) == 0x24, "ExifExtTagVisitor size");
_Static_assert(offsetof(ExifExtTagVisitor, visitor_base)   == 0x00, "ExifExtTagVisitor.visitor_base");
_Static_assert(offsetof(ExifExtTagVisitor, record_handler) == 0x04, "ExifExtTagVisitor.record_handler");
_Static_assert(offsetof(ExifExtTagVisitor, target_buf)     == 0x0c, "ExifExtTagVisitor.target_buf");
_Static_assert(offsetof(ExifExtTagVisitor, field_20)       == 0x20, "ExifExtTagVisitor.field_20");

/* ImgProcTaskWorker (5 methods) */
ImgProcTaskWorker *img_proc_task_worker_new(ImgProcTaskWorker *self);
void               img_proc_task_worker_delete(ImgProcTaskWorker *self, uint32_t flags);
uint32_t           img_proc_task_worker_start_task(ImgProcTaskWorker *self);
uint32_t           img_proc_task_worker_is_ready(void);
void               img_proc_task_worker_on_msg(ImgProcTaskWorker *self, int *msg);

/* UsbBulkPipeHandler (7 methods) */
UsbPipePairBase *usb_bulk_pipe_handler_new(UsbBulkPipeHandler *self, uint32_t chunk_limit,
                                           uint32_t staging_buf, uint32_t max_transfer);
void             usb_bulk_pipe_handler_delete(UsbBulkPipeHandler *self, uint32_t flags);
uint32_t         usb_bulk_pipe_handler_reset(UsbBulkPipeHandler *self);
void             usb_bulk_pipe_handler_vslot8(UsbBulkPipeHandler *self);
void             usb_bulk_pipe_handler_vslot9(UsbBulkPipeHandler *self);
void             usb_bulk_pipe_handler_prepare_xfer(UsbBulkPipeHandler *self, int dir, void *buf);
int              usb_bulk_pipe_handler_poll_xfer(UsbBulkPipeHandler *self);

/* CpucomAuxListener (5 methods) */
CpucomAuxListener *cpucom_aux_listener_new(CpucomAuxListener *self);
void               cpucom_aux_listener_delete(CpucomAuxListener *self, uint32_t flags);
uint32_t           cpucom_aux_listener_init(CpucomAuxListener *self);
uint32_t           cpucom_aux_listener_is_ready(void);
uint32_t           cpucom_aux_listener_on_event(CpucomAuxListener *self, int event_id);

/* ExifExtTagVisitor (3 methods) */
ExifExtTagVisitor *exif_ext_tag_visitor_new(ExifExtTagVisitor *self);
void               exif_ext_tag_visitor_delete(ExifExtTagVisitor *self, uint32_t flags);
void               exif_ext_tag_visitor_visit(ExifExtTagVisitor *self, uint32_t buf, uint32_t ctx);

/* Buffer encryption, tag visiting & settings helpers (62 functions) */
void copy_structured_buffer_blocks(void *param_1,ushort *param_2,ushort *param_3);
uint32_t call_subroutine_and_return_0x2026(uint32_t param_x0);
void xor_encrypt_buffer_block(uint *param_1,int param_2,int param_3,void *param_4);
int init_and_check_object(int param_1);
int init_and_start_timer_object(int param_1);
uint32_t dispatch_event_by_code_10531b9c(uint32_t param_1,ushort *param_2,int param_3);
void store_callee_result_at_offset_0x4d4(int param_1,void *param_2);
void write_four_fields_to_object(int param_1,int param_2);
void write_three_bytes_to_object(int param_1,int param_2);
void store_scaled_value_at_offset(int param_1,void *param_2);
void dispatch_three_param_calls(int param_1,int param_2);
void store_result_at_offset_0x20(int param_1,int param_2);
void set_flag_from_query_result_10532232(int param_1,int param_2);
void check_and_report_status_byte(int param_1,int param_2);
void check_and_log_value(int param_1,int param_2);
void set_flag_from_lookup_result(int param_1,int param_2);
void set_flag_from_query_result_10532316(int param_1,int param_2);
void write_inverted_pair_to_buffer(int param_1,int param_2);
void read_and_invert_four_bytes(int param_1,int param_2);
void write_flag_from_lookup(int param_1,int param_2);
void store_result_at_object_offset(int param_1,int param_2);
void dispatch_virtual_call_with_param_1053248a(int param_1,uint32_t param_2);
void check_and_log_state_11(int param_1,int param_2);
void store_query_result_as_bool(int param_1,int param_2);
void compute_and_send_checksum(int param_1,int param_2);
void store_four_values_from_param2(int param_1,int param_2);
void store_four_shifted_values(int param_1,int param_2);
void invoke_virtual_method_on_object_1053270c(int param_1,uint32_t param_2);
void dispatch_virtual_call_via_offset(int param_1,uint32_t param_2);
void dispatch_virtual_call_via_object_10532772(int param_1,uint32_t param_2);
void invoke_virtual_method_on_nested_object_105327a6(int param_1,uint32_t param_2);
void dispatch_virtual_call_via_object_105327da(int param_1,uint32_t param_2);
void dispatch_virtual_call_with_param_1053280e(int param_1,uint32_t param_2);
void invoke_virtual_method_on_nested_object_10532842(int param_1,uint32_t param_2);
void dispatch_virtual_call_with_param_10532876(int param_1,uint32_t param_2);
void scale_four_channel_values(int param_1,int param_2);
void write_five_values_to_object(int param_1,void *param_2);
void invoke_virtual_method_on_object_10532b3e(int param_1,uint32_t param_2);
void copy_four_bytes_to_struct(int param_1,int param_2);
void invoke_virtual_method_on_object_10532c1a(int param_1,uint32_t param_2);
void copy_bytes_from_buffer_10532c4e(int param_1,uint32_t param_2);
void write_two_indexed_values(int param_1,int param_2);
void send_three_status_values(int param_1,int param_2);
void copy_32_bytes_from_callback(int param_1,uint32_t param_2);
void copy_buffer_from_callback_10532da6(int param_1,uint32_t param_2);
void copy_buffer_from_callback_10532de2(int param_1,uint32_t param_2);
uint32_t map_mode_index_to_value(int param_1);
uint32_t map_mode_index_to_code_10532e66(int param_1);
uint32_t map_index_to_offset_10532eae(uint32_t param_1,uint32_t param_2);
void FUN_1053109c(uint32_t param_1,uint8_t *param_2,int param_3);
uint32_t FUN_10532efe(uint32_t param_1,uint param_2);
uint32_t FUN_10532f34(uint32_t param_1,uint param_2);
uint32_t FUN_1053386c(uint32_t param_1,int param_2);
uint32_t empty_stub_105312f0(uint32_t param_1);
uint32_t return_1_stub_105316ca(void);
uint32_t empty_stub_10531714(uint32_t param_1);
void FUN_10531716(int param_1,uint32_t param_2);
uint32_t empty_stub_105319ac(uint32_t param_1);
uint32_t FUN_10531b4a(int param_1);
uint32_t return_0_stub_10532034(void);
uint32_t FUN_10532f92(uint32_t param_1,int param_2);
void empty_stub_1053160e(void);

#endif /* K10D_CAPTURE_PARAM_MGR_H */
