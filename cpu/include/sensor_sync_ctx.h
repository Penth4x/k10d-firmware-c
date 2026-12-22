/* ---------------------------------------------------------------------------
 * sensor_sync_ctx.h — CpucomLinePollSubsys, PrimeSensorSyncSched & sensor
 * readout sync helpers (Target #193 Phase B, 29 functions in
 * cpu/src/common/sensor_sync_ctx.c)
 * --------------------------------------------------------------------------- */
#ifndef K10D_SENSOR_SYNC_CTX_H
#define K10D_SENSOR_SYNC_CTX_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"
#include "object_base.h"
#include "cpucom_poll_timeout.h"
#include "irq_dispatcher.h"
#include "async_listener_slot.h"

/* CpucomLinePollSubsys (cls_105d4ce8, 0x08 bytes [was 0x04 in structs.h];
 * ctor @ 0x105016ec, vtable 0x105d4ce8; owned by ImgProcSubsysMgr) */
typedef struct CpucomLinePollSubsys {
    SubsystemBase      base;         /* +0x00..+0x03: vtable 0x105d4ce8 */
    CpucomPollTimeout *poll_timeout; /* +0x04..+0x07: CPUCOM poll/timeout controller */
} CpucomLinePollSubsys;
_Static_assert(sizeof(CpucomLinePollSubsys) == 0x08, "CpucomLinePollSubsys size");
_Static_assert(offsetof(CpucomLinePollSubsys, base)         == 0x00, "CpucomLinePollSubsys.base");
_Static_assert(offsetof(CpucomLinePollSubsys, poll_timeout) == 0x04, "CpucomLinePollSubsys.poll_timeout");

/* PrimeSensorSyncSched (cls_105d4d10, 0x2c bytes; ctor @ 0x105017ea,
 * vtables 0x105d4d10 @ +0x00, 0x105d4d40 @ +0x04; owned by ImgProcSubsysMgr) */
typedef struct PrimeSensorSyncSched {
    SubsystemBase     subsys_base; /* +0x00..+0x03: vtable 0x105d4d10 */
    IrqSourceSlot     irq_slot;    /* +0x04..+0x0b: vtable 0x105d4d40 @ +0x04 */
    void             *service_c9;  /* +0x0c: service 0xc9 from ServiceRegistry */
    void             *irq_driver;  /* +0x10: IRQ driver bound by ImgProcSubsysMgr */
    AsyncListenerSlot async_slot;  /* +0x14..+0x2b: async listener + semaphore */
} PrimeSensorSyncSched;
_Static_assert(sizeof(PrimeSensorSyncSched) == 0x2c, "PrimeSensorSyncSched size");
_Static_assert(offsetof(PrimeSensorSyncSched, subsys_base) == 0x00, "PrimeSensorSyncSched.subsys_base");
_Static_assert(offsetof(PrimeSensorSyncSched, irq_slot)    == 0x04, "PrimeSensorSyncSched.irq_slot");
_Static_assert(offsetof(PrimeSensorSyncSched, service_c9)  == 0x0c, "PrimeSensorSyncSched.service_c9");
_Static_assert(offsetof(PrimeSensorSyncSched, irq_driver)  == 0x10, "PrimeSensorSyncSched.irq_driver");
_Static_assert(offsetof(PrimeSensorSyncSched, async_slot)  == 0x14, "PrimeSensorSyncSched.async_slot");

/* CpucomLinePollSubsys (4 methods) */
CpucomLinePollSubsys *cpucom_line_poll_subsys_new(CpucomLinePollSubsys *self);
void                  cpucom_line_poll_subsys_delete(CpucomLinePollSubsys *self, uint32_t flags);
uint32_t              cpucom_line_poll_subsys_init(void);
uint32_t              cpucom_line_poll_subsys_is_ready(void);

/* PrimeSensorSyncSched (4 methods) */
PrimeSensorSyncSched *prime_sensor_sync_sched_new(PrimeSensorSyncSched *self);
void                  prime_sensor_sync_sched_delete(PrimeSensorSyncSched *self, uint32_t flags);
uint32_t              prime_sensor_sync_sched_init(PrimeSensorSyncSched *self);
uint32_t              prime_sensor_sync_sched_is_ready(void);

/* Sensor readout sequencing & CPUCOM line helpers (21 functions) */
uint32_t configure_sensor_readout_sequence(int param_1,void *param_2,uint32_t *param_3);
uint32_t init_object_and_dispatch_mode(int param_1,int param_2,void *param_3);
void configure_and_start_sensor_readout(int param_1,uint32_t *param_2);
uint32_t call_virtual_slot_2_with_offset(int param_1);
void call_function_with_offset_0x14(int param_1);
uint32_t map_status_code_to_index(int param_1);
uint32_t clamp_index_to_fifteen_105015dc(int param_1);
void reset_object_fields_and_call_vtable(int param_1);
void release_object_at_offset_four_10501766(int param_1);
void wait_cpucom_line_clear_10501778(int param_1);
void call_helper_with_global_arg(int param_1);
void release_object_at_offset_four_105017ac(int param_1);
void wait_cpucom_line_clear_105017be(int param_1);
uint32_t call_with_second_field(int param_1);
void configure_object_via_pointer_table(int param_1,void *param_2,uint8_t *param_3);
void collect_fourteen_property_values(int param_1,uint8_t *param_2);
void invoke_callback_and_process_field(int param_1);
void FUN_1050166a(int param_1,uint16_t *param_2,uint16_t *param_3,uint32_t *param_4);
uint32_t empty_stub_10501764(uint32_t param_1);
uint32_t empty_stub_10501902(uint32_t param_1);
uint32_t return_0_stub_10501904(void);

#endif /* K10D_SENSOR_SYNC_CTX_H */
