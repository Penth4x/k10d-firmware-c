#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "battery_monitor.h"
#include "top_lcd_ctrl.h"
#include "top_lcd_subsystem.h"

/* @k10d get_or_init_singleton_104aa272 @ 0x104aa272
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 208_settings_manager (unit names are model-proposed)
 * @end */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

TopLcdSubsystem * top_lcd_subsystem_get_instance(void)

{
  if (_DAT_800490a0/*SDRAM*/ == 0) {
    _DAT_800490a0/*SDRAM*/ = 1;
    top_lcd_subsystem_new((TopLcdSubsystem *)0x80049094/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x80010600/*SDRAM*/);
  }
  return (TopLcdSubsystem *)0x80049094/*SDRAM*/;
}

/* @k10d init_two_child_objects @ 0x104aa2a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 208_settings_manager (unit names are model-proposed)
 * @end */
void top_lcd_subsystem_init(TopLcdSubsystem *self)

{
  int *piVar1;
  
  piVar1 = (int *)heap_alloc((void *)0x4c);
  self->top_lcd = (TopLcdCtrl *)piVar1;
  if (piVar1 != (int *)0x0) {
    top_lcd_ctrl_new((TopLcdCtrl *)piVar1);
    (((vtbl_entry*)(*piVar1))[2].fn)((void *)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1),0);
  }
  piVar1 = (int *)heap_alloc((void *)0x24);
  self->batt_mon = (BatteryMonitor *)piVar1;
  if (piVar1 != (int *)0x0) {
    battery_monitor_new((BatteryMonitor *)(uintptr_t)(piVar1));
    (((vtbl_entry*)(*piVar1))[2].fn)((void *)((int)((vtbl_entry*)(*piVar1))[2].adj + (int)piVar1),0);
  }
  return;
}

/* @k10d invoke_virtual_slot_3_on_children_104aa31c @ 0x104aa31c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 208_settings_manager (unit names are model-proposed)
 * @end */
uint32_t top_lcd_subsystem_start(TopLcdSubsystem *self)

{
  int *piVar1;
  uint32_t uVar2;
  
  piVar1 = (int *)self->top_lcd;
  if (piVar1 == (int *)0x0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(*piVar1))[3].fn)
                      ((void *)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1),0);
  }
  piVar1 = (int *)self->batt_mon;
  if (piVar1 != (int *)0x0) {
    uVar2 = (((vtbl_entry*)(*piVar1))[3].fn)
                      ((void *)((int)((vtbl_entry*)(*piVar1))[3].adj + (int)piVar1),0);
  }
  return uVar2;
}

/* @k10d release_two_member_objects_104aa366 @ 0x104aa366
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 208_settings_manager (unit names are model-proposed)
 * purpose:
 *   Destroys and nulls the two object pointers stored at offsets 4 and 8 of the class
 *   instance.
 * summary:
 *   This function is virtual slot 4 of cls_105b6e2c. It retrieves the pointers at offsets 4
 *   and 8, calls virtual slot 2 (offset 0x24) on each to perform cleanup, then calls
 *   virtual slot 1 (offset 0xc) with argument 3 on each. Finally, it sets both pointers to
 *   NULL. The caller is the deleting destructor of the class, indicating this is a member
 *   cleanup routine.
 * @end */
void top_lcd_subsystem_stop(TopLcdSubsystem *self)

{
  int *piVar1;
  
  piVar1 = (int *)self->top_lcd;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[4].fn)((void *)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1));
    piVar1 = (int *)self->top_lcd;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  self->top_lcd = (TopLcdCtrl *)0x0;
  piVar1 = (int *)self->batt_mon;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[4].fn)((void *)((int)((vtbl_entry*)(*piVar1))[4].adj + (int)piVar1));
    piVar1 = (int *)self->batt_mon;
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((void *)((int)*(short *)(*piVar1 + 8) + (int)piVar1),3);
    }
  }
  self->batt_mon = (BatteryMonitor *)0x0;
  return;
}

/* @k10d empty_virtual_slot5_104aa3e4 @ 0x104aa3e4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 208_settings_manager (unit names are model-proposed)
 * purpose:
 *   Empty virtual method (slot 5) that returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It is virtual slot 5 of class
 *   cls_105b6e2c (vtable 0x105b6e2c), which derives from cls_1059e380. No callees are
 *   present and no memory or MMIO operations are performed, so no camera subsystem role can
 *   be inferred from the code itself.
 * @end */
uint32_t top_lcd_subsystem_noop(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d cls_105b6e2c_new @ 0x104aa3e6
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b6e2c; returns param_1)
 * unit: 208_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6e2c (vtable 0x105b6e2c, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b6e2c; returns param_1
 * @end */
TopLcdSubsystem * top_lcd_subsystem_new(TopLcdSubsystem *self)

{
  if ((self != (TopLcdSubsystem *)0x0) ||
     (self = (TopLcdSubsystem *)heap_alloc((void *)0xc), self != (TopLcdSubsystem *)0x0)) {
    object_base_new((ObjectBase *)(void *)((cls_1059e380 *)self));
    self->vtable = (uint32_t)&DAT_105b6e2c/*ROM*/;
    self->top_lcd = (TopLcdCtrl *)0x0;
    self->batt_mon = (BatteryMonitor *)0x0;
  }
  return self;
}

/* @k10d cls_105b6e2c_delete @ 0x104aa424
 * name: verified (structural evidence: stores vtable 0x105b6e2c to *this; heap_free(this) under (param_2 & 1))
 * unit: 208_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6e2c (vtable 0x105b6e2c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6e2c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void top_lcd_subsystem_delete(TopLcdSubsystem *self,uint param_2)

{
  if (self != (TopLcdSubsystem *)0x0) {
    self->vtable = (uint32_t)&DAT_105b6e2c/*ROM*/;
    top_lcd_subsystem_stop(self);
    object_base_delete((ObjectBase *)(void *)((void *)self), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
