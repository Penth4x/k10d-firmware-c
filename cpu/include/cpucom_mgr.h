/* ---------------------------------------------------------------------------
 * cpucom_mgr.h — CpucomMgr singleton (vtable 0x105a7db4, 0x1c bytes, 7 methods)
 *
 * Top-level CPUCOM driver manager owning CpucomTask6, CpucomPollTimeout,
 * CpucomSpiDriver, CpucomIrq15Task, and the shared bus lock (Unit 142).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_MGR_H
#define CPUCOM_MGR_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "structs.h"

struct CpucomTask6;
struct CpucomPollTimeout;
struct CpucomSpiDriver;
struct CpucomIrq15Task;

typedef struct CpucomMgr {
  uint32_t                  vtable;       /* +0x00: DAT_105a7db4 (cls_1059e380) */
  struct CpucomTask6       *task6;        /* +0x04 */
  struct CpucomPollTimeout *poll_timeout; /* +0x08 */
  struct CpucomSpiDriver   *spi_driver;   /* +0x0c */
  struct CpucomIrq15Task   *irq15_task;   /* +0x10 */
  cls_105a2be0              lock;         /* +0x14..+0x1b: shared bus lock */
} CpucomMgr;

_Static_assert(offsetof(CpucomMgr, vtable)       == 0x00, "CpucomMgr.vtable");
_Static_assert(offsetof(CpucomMgr, task6)        == 0x04, "CpucomMgr.task6");
_Static_assert(offsetof(CpucomMgr, poll_timeout) == 0x08, "CpucomMgr.poll_timeout");
_Static_assert(offsetof(CpucomMgr, spi_driver)   == 0x0c, "CpucomMgr.spi_driver");
_Static_assert(offsetof(CpucomMgr, irq15_task)   == 0x10, "CpucomMgr.irq15_task");
_Static_assert(offsetof(CpucomMgr, lock)         == 0x14, "CpucomMgr.lock");
_Static_assert(sizeof(CpucomMgr)                 == 0x1c, "CpucomMgr size");

CpucomMgr *cpucom_mgr_get_instance(void);
void       cpucom_mgr_init(CpucomMgr *self);
uint32_t   cpucom_mgr_start(CpucomMgr *self);
void       cpucom_mgr_shutdown(CpucomMgr *self);
void       cpucom_mgr_diag_stacks(CpucomMgr *self);
CpucomMgr *cpucom_mgr_new(CpucomMgr *self);
void       cpucom_mgr_delete(CpucomMgr *self, uint flags);

#endif /* CPUCOM_MGR_H */
