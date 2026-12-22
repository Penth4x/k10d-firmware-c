/* ---------------------------------------------------------------------------
 * cpucom_mgr.c — CpucomMgr singleton (vtable 0x105a7db4, 0x1c bytes, 7 methods)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "object_base.h"
#include "rtos_task.h"
#include "cpucom_ctrl_channel.h"
#include "cpucom_channel_mgr.h"
#include "cpucom_irq15_task.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"
#include "cpucom_task6.h"
#include "cpucom_mgr.h"

/* @k10d cpucom_mgr_get_instance @ 0x10466626
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Lazily constructs and returns a singleton instance of class cls_105a7db4.
 * summary:
 *   Checks the global flag _DAT_8004873c; if zero, sets it to 1, constructs a cls_105a7db4
 *   object at 0x80048720, and calls prepend_to_singly_linked_list with 0x8000fe78. Returns
 *   the pointer to the instance at 0x80048720. This is a standard lazy-initialization
 *   singleton accessor for the class defined by vtable 0x105a7db4.
 * @end */
CpucomMgr *cpucom_mgr_get_instance(void)
{
  /* Lazy-init: first caller constructs the SPI driver manager and links it into the module list. */
  if (_DAT_8004873c == 0) {
    _DAT_8004873c = 1;
    cpucom_mgr_new((CpucomMgr *)0x80048720);
    prepend_to_singly_linked_list((void *)0x8000fe78);
  }
  return (CpucomMgr *)0x80048720;
}

/* @k10d cpucom_mgr_init @ 0x10466658
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
void cpucom_mgr_init(CpucomMgr *self)
{
  CpucomSpiDriver *spi;
  CpucomPollTimeout *poll;
  CpucomTask6 *t6;
  CpucomIrq15Task *irq15;
  CpucomChannelMgr *ch_mgr;
  CpucomCtrlChannel *ctrl_ch;
  int listener_ptr;
  int vtbl;
  uint32_t *lock_ptr;

  lock_ptr = (uint32_t *)&self->lock;
  rtos_mutex_create_auto((RtosMutex *)(void *)lock_ptr, 1, 0x1f);

  spi = (CpucomSpiDriver *)heap_alloc((void *)sizeof(CpucomSpiDriver));
  if (spi != (CpucomSpiDriver *)0x0) {
    cpucom_spi_driver_new(spi);
    self->spi_driver = spi;
    spi->lock = lock_ptr;
    vtbl = *(int *)spi;
    (((vtbl_entry *)vtbl)[2].fn)((int)spi + (int)((vtbl_entry *)vtbl)[2].adj, 0);
  }
  else {
    self->spi_driver = (CpucomSpiDriver *)0x0;
  }

  poll = (CpucomPollTimeout *)heap_alloc((void *)sizeof(CpucomPollTimeout));
  if (poll != (CpucomPollTimeout *)0x0) {
    cpucom_poll_timeout_new(poll);
    self->poll_timeout = poll;
    poll->lock = lock_ptr;
    poll->spi_driver = self->spi_driver;
  }
  else {
    self->poll_timeout = (CpucomPollTimeout *)0x0;
  }

  ch_mgr = (CpucomChannelMgr *)(uintptr_t)cpucom_channel_mgr_get_instance();
  ctrl_ch = ch_mgr->ctrl_ch;
  if (self->poll_timeout == (CpucomPollTimeout *)0x0) {
    listener_ptr = 0;
  }
  else {
    listener_ptr = (int)(uintptr_t)&self->poll_timeout->listener_vtbl;
  }
  cpucom_listener_alloc_slot(ctrl_ch, 6, listener_ptr);
  if (self->poll_timeout != (CpucomPollTimeout *)0x0) {
    self->poll_timeout->ctrl_ch = ctrl_ch;
    vtbl = *(int *)self->poll_timeout;
    (((vtbl_entry *)vtbl)[2].fn)((int)self->poll_timeout + (int)((vtbl_entry *)vtbl)[2].adj, 0);
  }

  t6 = (CpucomTask6 *)heap_alloc((void *)sizeof(CpucomTask6));
  if (t6 != (CpucomTask6 *)0x0) {
    cpucom_task6_new(t6);
    self->task6 = t6;
    t6->spi_driver = self->spi_driver;
    t6->poll_timeout = self->poll_timeout;
  }
  else {
    self->task6 = (CpucomTask6 *)0x0;
  }

  irq15 = (CpucomIrq15Task *)heap_alloc((void *)0x54);
  if (irq15 != (CpucomIrq15Task *)0x0) {
    cpucom_irq15_task_new(irq15);
    self->irq15_task = irq15;
    *(uint32_t *)((char *)irq15 + 0x30) = (uint32_t)(uintptr_t)ch_mgr->status_ctx;
    *(uint32_t *)((char *)irq15 + 0x34) = (uint32_t)(uintptr_t)self->spi_driver;
    *(uint32_t *)((char *)irq15 + 0x38) = (uint32_t)(uintptr_t)self->task6;
    vtbl = *(int *)irq15;
    (((vtbl_entry *)vtbl)[2].fn)((int)irq15 + (int)((vtbl_entry *)vtbl)[2].adj, 0);
  }
  else {
    self->irq15_task = (CpucomIrq15Task *)0x0;
  }

  if (self->task6 != (CpucomTask6 *)0x0) {
    self->task6->irq15_task = self->irq15_task;
    vtbl = *(int *)self->task6;
    (((vtbl_entry *)vtbl)[2].fn)((int)self->task6 + (int)((vtbl_entry *)vtbl)[2].adj, 0);
  }
}

/* @k10d cpucom_mgr_start @ 0x104667f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint32_t cpucom_mgr_start(CpucomMgr *self)
{
  int *obj;
  uint32_t ret;

  obj = (int *)self->task6;
  if (obj == (int *)0x0) {
    ret = 0;
  }
  else {
    ret = (((vtbl_entry *)(*obj))[3].fn)
                    ((void *)((int)((vtbl_entry *)(*obj))[3].adj + (int)obj), 0);
  }
  obj = (int *)self->poll_timeout;
  if (obj != (int *)0x0) {
    ret = (((vtbl_entry *)(*obj))[3].fn)
                    ((void *)((int)((vtbl_entry *)(*obj))[3].adj + (int)obj), 0);
  }
  obj = (int *)self->spi_driver;
  if (obj != (int *)0x0) {
    ret = (((vtbl_entry *)(*obj))[3].fn)
                    ((void *)((int)((vtbl_entry *)(*obj))[3].adj + (int)obj), 0);
  }
  obj = (int *)self->irq15_task;
  if (obj != (int *)0x0) {
    ret = (((vtbl_entry *)(*obj))[3].fn)
                    ((void *)((int)((vtbl_entry *)(*obj))[3].adj + (int)obj), 0);
  }
  return ret;
}

/* @k10d cpucom_mgr_shutdown @ 0x10466872
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Destroys the four object pointers stored at offsets 4, 8, 0xc, and 0x10 of the class
 *   instance.
 * summary:
 *   Iterates over four member pointers in the cls_105a7db4 object. For each non-null
 *   pointer, it invokes virtual slot 3 (offset 0x24) and then virtual slot 1 (offset 0xc)
 *   with an argument of 3, before nulling the member pointer. This pattern is consistent
 *   with a cleanup or destructor routine for a container of four sub-objects.
 * @end */
void cpucom_mgr_shutdown(CpucomMgr *self)
{
  int *obj;

  obj = (int *)self->task6;
  if (obj != (int *)0x0) {
    (((vtbl_entry *)(*obj))[4].fn)((void *)((int)((vtbl_entry *)(*obj))[4].adj + (int)obj));
    obj = (int *)self->task6;
    if (obj != (int *)0x0) {
      (((vtbl_entry *)(*obj))[1].fn)((void *)((int)*(short *)(*obj + 8) + (int)obj), 3);
    }
  }
  self->task6 = (CpucomTask6 *)0x0;

  obj = (int *)self->poll_timeout;
  if (obj != (int *)0x0) {
    (((vtbl_entry *)(*obj))[4].fn)((void *)((int)((vtbl_entry *)(*obj))[4].adj + (int)obj));
    obj = (int *)self->poll_timeout;
    if (obj != (int *)0x0) {
      (((vtbl_entry *)(*obj))[1].fn)((void *)((int)*(short *)(*obj + 8) + (int)obj), 3);
    }
  }
  self->poll_timeout = (CpucomPollTimeout *)0x0;

  obj = (int *)self->spi_driver;
  if (obj != (int *)0x0) {
    (((vtbl_entry *)(*obj))[4].fn)((void *)((int)((vtbl_entry *)(*obj))[4].adj + (int)obj));
    obj = (int *)self->spi_driver;
    if (obj != (int *)0x0) {
      (((vtbl_entry *)(*obj))[1].fn)((void *)((int)*(short *)(*obj + 8) + (int)obj), 3);
    }
  }
  self->spi_driver = (CpucomSpiDriver *)0x0;

  obj = (int *)self->irq15_task;
  if (obj != (int *)0x0) {
    (((vtbl_entry *)(*obj))[4].fn)((void *)((int)((vtbl_entry *)(*obj))[4].adj + (int)obj));
    obj = (int *)self->irq15_task;
    if (obj != (int *)0x0) {
      (((vtbl_entry *)(*obj))[1].fn)((void *)((int)*(short *)(*obj + 8) + (int)obj), 3);
    }
  }
  self->irq15_task = (CpucomIrq15Task *)0x0;
}

/* @k10d cpucom_mgr_diag_stacks @ 0x10466960
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Releases the two sub-objects referenced by fields at offsets 0x4 and 0x10 of a class
 *   instance.
 * summary:
 *   This is virtual slot 5 of class cls_105a7db4. It checks the pointers at offsets 0x4 and
 *   0x10; if non-null, it calls rtos_task_start on the address of the next field
 *   (offset+4 and offset+0xc respectively). The callee's role is unknown, but the pattern
 *   suggests releasing or resetting associated member structures. The function does not
 *   free the object itself.
 * @end */
void cpucom_mgr_diag_stacks(CpucomMgr *self)
{
  if (self->task6 != (CpucomTask6 *)0x0) {
    rtos_task_start((RtosTask *)self->task6->task_ctx);
  }
  if (self->irq15_task != (CpucomIrq15Task *)0x0) {
    rtos_task_start((RtosTask *)((char *)self->irq15_task + 0xc));
  }
}

/* @k10d cpucom_mgr_new @ 0x10466990
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105a7db4; returns param_1)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a7db4 (vtable 0x105a7db4, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105a7db4; returns param_1
 * @end */
CpucomMgr *cpucom_mgr_new(CpucomMgr *self)
{
  if ((self != (CpucomMgr *)0x0) ||
      (self = (CpucomMgr *)heap_alloc((void *)sizeof(CpucomMgr)),
       self != (CpucomMgr *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)&DAT_105a7db4/*ROM*/;
    self->task6 = (CpucomTask6 *)0x0;
    self->poll_timeout = (CpucomPollTimeout *)0x0;
    self->spi_driver = (CpucomSpiDriver *)0x0;
    self->irq15_task = (CpucomIrq15Task *)0x0;
    rtos_mutex_new((RtosMutex *)(void *)&self->lock);
  }
  return self;
}

/* @k10d cpucom_mgr_delete @ 0x104669e2
 * name: verified (structural evidence: stores vtable 0x105a7db4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7db4 (vtable 0x105a7db4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7db4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_mgr_delete(CpucomMgr *self, uint flags)
{
  if (self != (CpucomMgr *)0x0) {
    self->vtable = (uint32_t)&DAT_105a7db4/*ROM*/;
    cpucom_mgr_shutdown(self);
    rtos_mutex_delete((RtosMutex *)(void *)&self->lock, 2);
    object_base_delete((ObjectBase *)(void *)((void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}
