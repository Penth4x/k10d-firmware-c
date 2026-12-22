/* ---------------------------------------------------------------------------
 * rtc_clock_mgr.c — RtcClockMgr singleton (vtable 0x105a9000, 0x08 bytes, 6 methods)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtc_clock_mgr.h"

/* @k10d rtc_clock_mgr_get_instance @ 0x1046d20c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 155_settings_manager (unit names are model-proposed)
 * @end */
RtcClockMgr *rtc_clock_mgr_get_instance(void)
{
  if (_DAT_80048774/*SDRAM*/ == 0) {
    _DAT_80048774/*SDRAM*/ = 1;
    rtc_clock_mgr_new((RtcClockMgr *)0x8004876c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x8000fec8/*SDRAM*/);
  }
  return (RtcClockMgr *)0x8004876c/*SDRAM*/;
}

/* @k10d rtc_clock_mgr_init @ 0x1046d23e
 * name: model (proposed by the local model from the decompile, confidence 0.72)
 * unit: 155_settings_manager (unit names are model-proposed)
 * purpose:
 *   Heap-allocates a 12-byte sub-object, constructs it, stores it at offset 4 of the
 *   parent, and invokes its virtual slot 2 with argument 0.
 * summary:
 *   Allocates 0xc bytes via heap_alloc and calls rtc_clock_new on the block. Stores the
 *   pointer at *(param_1+4). Then performs a virtual call to slot 2 of the new object
 *   (vtable offset 0x14) with this-adjustment from *(piVar1+0x10) and argument 0. This is
 *   virtual method slot 2 of cls_105a9000, likely an initialization routine for a lazily-
 *   created sub-component.
 * @end */
void rtc_clock_mgr_init(RtcClockMgr *self)
{
  int *clk = (int *)heap_alloc((void *)sizeof(RtcClock));
  self->clock = (RtcClock *)clk;
  if (clk != (int *)0x0) {
    rtc_clock_new((RtcClock *)clk);
    (((vtbl_entry *)(*clk))[2].fn)((int)((vtbl_entry *)(*clk))[2].adj + (int)clk, 0);
  }
}

/* @k10d rtc_clock_mgr_start @ 0x1046d280
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 155_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dereferences a child pointer at offset 4 of the object and calls its virtual slot 3
 *   with argument 0.
 * summary:
 *   The function reads a pointer from offset 4 of the input object. If the pointer is non-
 *   null, it performs a virtual call to slot 3 (offset 0x1c) of the child object, passing
 *   the this-adjustment from offset 0x18 and the constant 0. It returns the result of that
 *   call, or 0 if the child pointer is null. No specific camera subsystem behavior is
 *   evident from the code alone.
 * @end */
uint32_t rtc_clock_mgr_start(RtcClockMgr *self)
{
  int *clk = (int *)self->clock;
  if (clk == (int *)0x0) {
    return 0;
  }
  return (((vtbl_entry *)(*clk))[3].fn)
                  ((void *)((int)((vtbl_entry *)(*clk))[3].adj + (int)clk), 0);
}

/* @k10d rtc_clock_mgr_shutdown @ 0x1046d2a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 155_settings_manager (unit names are model-proposed)
 * purpose:
 *   Destroys the object stored in the second member of the class and nulls the pointer.
 * summary:
 *   Reads the pointer at offset 4 of the object. If non-null, it invokes virtual slot 5
 *   (offset 0x24) and then virtual slot 1 (offset 0xc) with an argument of 3 on that owned
 *   object. Finally, it sets the pointer at offset 4 to null. This is virtual method slot 4
 *   of cls_105a9000.
 * @end */
void rtc_clock_mgr_shutdown(RtcClockMgr *self)
{
  int *clk = (int *)self->clock;

  if (clk != (int *)0x0) {
    (((vtbl_entry *)(*clk))[4].fn)((void *)((int)((vtbl_entry *)(*clk))[4].adj + (int)clk));
    clk = (int *)self->clock;
    if (clk != (int *)0x0) {
      (((vtbl_entry *)(*clk))[1].fn)((void *)((int)*(short *)(*clk + 8) + (int)clk), 3);
    }
  }
  self->clock = (RtcClock *)0x0;
}

/* @k10d rtc_clock_mgr_new @ 0x1046d2ee
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a9000; returns param_1)
 * unit: 156_settings_context_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a9000 (vtable 0x105a9000, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a9000; returns param_1
 * @end */
RtcClockMgr *rtc_clock_mgr_new(RtcClockMgr *self)
{
  if ((self != (RtcClockMgr *)0x0) ||
      (self = (RtcClockMgr *)heap_alloc((void *)sizeof(RtcClockMgr)),
       self != (RtcClockMgr *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)&DAT_105a9000/*ROM*/;
    self->clock = (RtcClock *)0x0;
  }
  return self;
}

/* @k10d rtc_clock_mgr_delete @ 0x1046d328
 * name: verified (structural evidence: stores vtable 0x105a9000 to *this; heap_free(this) under (param_2 & 1))
 * unit: 156_settings_context_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a9000 (vtable 0x105a9000): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a9000 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void rtc_clock_mgr_delete(RtcClockMgr *self, uint flags)
{
  if (self != (RtcClockMgr *)0x0) {
    self->vtable = (uint32_t)&DAT_105a9000/*ROM*/;
    rtc_clock_mgr_shutdown(self);
    object_base_delete((ObjectBase *)(void *)((void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}
