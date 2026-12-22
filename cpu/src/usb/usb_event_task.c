#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "shooting_param_mgr.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"
#include "usb_event_cb_base.h"
#include "usb_buf_util.h"
#include "usb_event_task.h"

/* @k10d cls_105b7994_new @ 0x104af9d0
 * name: verified (structural evidence: heap_alloc(0x6c) when NULL; stores vtable 0x105b7994; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7994 (vtable 0x105b7994, 0x6c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x6c) when NULL; stores vtable 0x105b7994; returns param_1
 * @end */
UsbEventTask *usb_event_task_new(UsbEventTask *self, uint8_t max_modes)
{
  int iVar1;
  uint32_t uVar2;

  if ((self != (UsbEventTask *)0x0) ||
     (self = (UsbEventTask *)heap_alloc((void *)sizeof(UsbEventTask)), self != (UsbEventTask *)0x0)) {
    rtos_task_new((RtosTask *)self);
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)(&self->vtable_14));
    usb_event_cb_base_new((UsbEventCbBase *)(uintptr_t)((cls_105b827c *)&self->vtable_18));
    cls_105d8ae4_new((cls_105d8ae4 *)&self->vtable_1c);
    self->vtable = 0x105b7994/*ROM*/;
    self->vtable_14 = 0x105b7a3c/*ROM*/;
    self->vtable_18 = 0x105b7a64/*ROM*/;
    self->vtable_1c = 0x105b7ae4/*ROM*/;
    self->active_mode = 0;
    self->pending_mode = 0;
    self->connected = 0;
    self->transport_cb = (void *)0x0;
    self->status_cb = (void *)0x0;
    self->evt_flag = (void *)0x0;
    self->max_modes = max_modes;
    self->mode_ids = (uint32_t *)0x0;
    self->mode_fsms = (UsbFsmBase **)0x0;
    self->mode_hooks = (void **)0x0;
    self->active_fsm = (UsbFsmBase *)0x0;
    self->active_hook = (void *)0x0;
    self->xfer_arg = 0;
    self->ep_num = 0;
    self->ep_arg = 0;
    iVar1 = usb_buf_div_pow2(0x200, 4, 1);
    uVar2 = heap_alloc_2(iVar1 << 2);
    self->rx_buf = (uint32_t *)(uintptr_t)uVar2;
    self->rx_len = 0;
    iVar1 = usb_buf_div_pow2(0x200, 4, 1);
    uVar2 = heap_alloc_2(iVar1 << 2);
    self->ctrl_buf = (uint32_t *)(uintptr_t)uVar2;
    self->ctrl_len = 0;
  }
  return self;
}

/* @k10d cls_105b7994_delete @ 0x104afad0
 * name: verified (structural evidence: stores vtable 0x105b7994 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7994 (vtable 0x105b7994): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7994 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_event_task_delete(UsbEventTask *self, uint param_2)
{
  if (self != (UsbEventTask *)0x0) {
    self->vtable = 0x105b7994/*ROM*/;
    self->vtable_14 = 0x105b7a3c/*ROM*/;
    self->vtable_18 = 0x105b7a64/*ROM*/;
    self->vtable_1c = 0x105b7ae4/*ROM*/;
    cls_105d8ae4_delete(&self->vtable_1c, 0);
    usb_event_cb_base_delete((UsbEventCbBase *)(uintptr_t)((cls_105b827c *)&self->vtable_18), 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)&self->vtable_14), 0);
    rtos_task_delete((RtosTask *)((cls_105b7994 *)self), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d init_three_byte_arrays @ 0x104afb50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_event_task_alloc_slots(UsbEventTask *self)
{
  uint uVar1;
  uint32_t *puVar2;
  int iVar3;

  puVar2 = (uint32_t *)rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)0x0));
  self->evt_flag = (void *)puVar2;
  if (puVar2 != (uint32_t *)0x0) {
    rtos_event_flag_create_auto((RtosEventFlag *)(void *)(puVar2), 0);
    iVar3 = (int)heap_alloc_2((uint)self->max_modes << 2);
    self->mode_ids = (uint32_t *)(uintptr_t)iVar3;
    if (iVar3 != 0) {
      iVar3 = (int)heap_alloc_2((uint)self->max_modes << 2);
      self->mode_fsms = (UsbFsmBase **)(uintptr_t)iVar3;
      if (iVar3 != 0) {
        iVar3 = (int)heap_alloc_2((uint)self->max_modes << 2);
        self->mode_hooks = (void **)(uintptr_t)iVar3;
        if (iVar3 != 0) {
          uVar1 = 0;
          if (self->max_modes != 0) {
            do {
              self->mode_ids[uVar1] = 0;
              self->mode_fsms[uVar1] = (UsbFsmBase *)0x0;
              self->mode_hooks[uVar1] = (void *)0x0;
              uVar1 = uVar1 + 1 & 0xff;
            } while (uVar1 < self->max_modes);
          }
          rtos_task_alloc_and_create((RtosTask *)self, 0x12, 0x2000, 4);
          return 1;
        }
      }
    }
  }
  return 0;
}

/* @k10d iterate_and_call_virtual_slot_two @ 0x104afc04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t usb_event_task_start_all(UsbEventTask *self)
{
  int *piVar1;
  int iVar2;
  uint uVar3;

  self->xfer_arg = 0;
  self->ep_arg = 0;
  self->rx_len = 0;
  self->ctrl_len = 0;
  uVar3 = 0;
  if (self->max_modes != 0) {
    do {
      if (self->mode_fsms[uVar3] == (UsbFsmBase *)0x0) {
        return 0;
      }
      usb_fsm_base_reset_and_start(self->mode_fsms[uVar3]);
      piVar1 = (int *)self->mode_hooks[uVar3];
      if ((piVar1 != (int *)0x0) &&
         (iVar2 = (((vtbl_entry *)(*piVar1))[2].fn)((int)((vtbl_entry *)(*piVar1))[2].adj + (int)(uintptr_t)piVar1),
         iVar2 == 0)) {
        return 0;
      }
      uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < self->max_modes);
  }
  return 1;
}

/* @k10d release_two_object_members @ 0x104afc7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_teardown(UsbEventTask *self)
{
  uint32_t *puVar1;

  if (self->mode_fsms != (UsbFsmBase **)0x0) {
    heap_free_2((cls_105c0074 *)self->mode_fsms);
  }
  puVar1 = (uint32_t *)self->evt_flag;
  if (puVar1 != (uint32_t *)0x0) {
    (((vtbl_entry *)(puVar1[1]))[1].fn)((int)*(short *)(puVar1[1] + 8) + (int)(uintptr_t)puVar1, 3);
  }
  return;
}

/* @k10d FUN_104afcb2 @ 0x104afcb2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 84 bytes)
 * unit: 213_settings_manager (address-natural: after release_two_object_members 0x104afc7c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_event_task_register_mode(UsbEventTask *self, uint32_t mode_id, UsbFsmBase *fsm, void *hook)
{
  uint uVar1;
  uint32_t *puVar3;

  puVar3 = self->mode_ids;
  uVar1 = 0;
  if (self->max_modes != 0) {
    do {
      if (*puVar3 == 0) {
        self->mode_ids[uVar1] = mode_id;
        self->mode_fsms[uVar1] = fsm;
        self->mode_hooks[uVar1] = hook;
        if (self->active_mode == 0) {
          self->active_mode = mode_id;
          self->active_fsm = fsm;
          self->active_hook = hook;
        }
        return 1;
      }
      uVar1 = uVar1 + 1 & 0xff;
      puVar3 = puVar3 + 1;
    } while (uVar1 < self->max_modes);
  }
  return 0;
}

/* @k10d set_flag_on_nested_object_104afd06 @ 0x104afd06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0001(UsbEventTask *self)
{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x1);
  return;
}

/* @k10d set_flag_on_nested_object_104afd1a @ 0x104afd1a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0002(UsbEventTask *self)
{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x2);
  return;
}

/* @k10d store_value_and_set_flag_104afd2e @ 0x104afd2e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0004(UsbEventTask *self, uint32_t mode)
{
  self->pending_mode = mode;
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x4);
  return;
}

/* @k10d set_flag_on_nested_object_104afd46 @ 0x104afd46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0008(UsbEventTask *self)
{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x8);
  return;
}

/* @k10d store_value_and_set_flag_104afd5a @ 0x104afd5a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0010(UsbEventTask *self, uint32_t arg)
{
  self->xfer_arg = arg;
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x10);
  return;
}

/* @k10d store_value_and_set_flag_104afd72 @ 0x104afd72
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0020(UsbEventTask *self, uint32_t arg)
{
  self->xfer_arg = arg;
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x20);
  return;
}

/* @k10d set_flag_on_nested_object_104afd8a @ 0x104afd8a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0040(UsbEventTask *self)
{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x40);
  return;
}

/* @k10d set_flag_on_nested_object_104afd9e @ 0x104afd9e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0080(UsbEventTask *self)
{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x80);
  return;
}

/* @k10d store_result_and_set_flag_104afdb2 @ 0x104afdb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0100(UsbEventTask *self, uint32_t *buf, uint32_t len)
{
  uint32_t uVar1;

  uVar1 = usb_buf_copy_words32((void *)self->rx_buf, buf, len, 0x200);
  self->rx_len = uVar1;
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x100);
  return;
}

/* @k10d set_object_fields_and_flag_104afde2 @ 0x104afde2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0200(UsbEventTask *self, uint8_t ep, uint32_t arg)
{
  self->ep_num = ep;
  self->ep_arg = arg;
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x200);
  return;
}

/* @k10d set_object_fields_and_flag_104afe00 @ 0x104afe00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0400(UsbEventTask *self, uint8_t ep, uint32_t arg)
{
  self->ep_num = ep;
  self->ep_arg = arg;
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x400);
  return;
}

/* @k10d store_result_and_set_flag_104afe1e @ 0x104afe1e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_0800(UsbEventTask *self, uint32_t *buf, uint32_t len)
{
  uint32_t uVar1;

  uVar1 = usb_buf_copy_words32(self->ctrl_buf, buf, len, 0x200);
  self->ctrl_len = uVar1;
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)self->evt_flag), 0x800);
  return;
}

/* @k10d FUN_104afe4e @ 0x104afe4e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 214_settings_manager (address-natural: after store_result_and_set_flag_104afe1e 0x104afe1e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_event_task_get_bus_state(UsbEventTask *self)
{
  uint32_t uVar1;
  int iVar2;

  uVar1 = 0;
  if (self->active_fsm != (UsbFsmBase *)0x0) {
    iVar2 = self->active_fsm->state;
    if (iVar2 == 1) {
      uVar1 = 1;
    }
    else if ((iVar2 == 2) || (iVar2 == 3)) {
      uVar1 = 2;
    }
    else {
      uVar1 = 0;
    }
  }
  return uVar1;
}

/* @k10d return_0_stub_104afe78 @ 0x104afe78
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 214_settings_manager (address-natural: after store_result_and_set_flag_104afe1e 0x104afe1e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t usb_event_task_stub_zero(void)
{
  return 0;
}

/* @k10d set_flag_on_object_field_104afe7c @ 0x104afe7c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_sig_1000(UsbEventTask *self)
{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->evt_flag), 0x1000);
  return;
}

/* @k10d poll_event_flags_and_dispatch_104afe92 @ 0x104afe92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_event_task_run(UsbEventTask *self)
{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uStack_c;

  iVar2 = 0;
  iVar3 = _DAT_105a2af0/*ROM*/;
LAB_104afed8:
  uStack_c = 0;
  bVar1 = usb_event_task_wait_flags(self, &uStack_c, iVar3);
  if (bVar1) goto LAB_104afeea;
  iVar2 = 0;
  goto LAB_104b0190;
LAB_104afeea:
  if (uStack_c == 0) {
    bVar1 = iVar2 == 0;
  }
  else {
    do {
      if ((uStack_c & 8) == 0) {
        if ((uStack_c & 2) == 0) {
          if ((uStack_c & 0x10) == 0) {
            if ((uStack_c & 0x20) == 0) {
              if ((uStack_c & 0x40) == 0) {
                if ((uStack_c & 0x80) == 0) {
                  if ((uStack_c & 0x100) == 0) {
                    if ((uStack_c & 4) == 0) {
                      if ((uStack_c & 0x200) == 0) {
                        if ((uStack_c & 0x400) == 0) {
                          if ((uStack_c & 0x800) == 0) {
                            if ((uStack_c & 0x1000) == 0) {
                              if ((((uStack_c & 1) != 0) &&
                                  (uStack_c = uStack_c & 0xfffffffe, self->connected == 0))
                                 && (iVar2 = (int)self->active_fsm->vtable,
                                    iVar2 = (((vtbl_entry *)iVar2)[3].fn)
                                                      ((int)(uintptr_t)self->active_fsm +
                                                       (int)((vtbl_entry *)iVar2)[3].adj), iVar2 == 1))
                              {
                                self->connected = 1;
                                iVar4 = *(uint32_t *)self->transport_cb;
                                (((vtbl_entry *)iVar4)[5].fn)
                                          ((int)(uintptr_t)self->transport_cb + (int)((vtbl_entry *)iVar4)[5].adj);
                                uStack_c = 0;
                                bVar1 = false;
                                goto LAB_104b018e;
                              }
                            }
                            else {
                              iVar4 = *(uint32_t *)self->active_hook;
                              (((vtbl_entry *)iVar4)[5].fn)
                                        ((int)(uintptr_t)self->active_hook + (int)((vtbl_entry *)iVar4)[5].adj);
                              uStack_c = uStack_c & 0xffffefff;
                            }
                          }
                          else {
                            uStack_c = uStack_c & 0xfffff7ff;
                            iVar2 = *(uint32_t *)self->active_hook;
                            iVar2 = (((vtbl_entry *)iVar2)[6].fn)
                                              ((int)(uintptr_t)self->active_hook +
                                               (int)((vtbl_entry *)iVar2)[6].adj, self->ctrl_buf,
                                               self->ctrl_len);
                          }
                        }
                        else {
                          iVar4 = *(uint32_t *)self->active_hook;
                          (((vtbl_entry *)iVar4)[4].fn)
                                    ((int)(uintptr_t)self->active_hook + (int)((vtbl_entry *)iVar4)[4].adj,
                                     self->ep_arg);
                          uStack_c = uStack_c & 0xfffffbff;
                        }
                      }
                      else {
                        iVar4 = *(uint32_t *)self->active_hook;
                        (((vtbl_entry *)iVar4)[3].fn)
                                  ((int)(uintptr_t)self->active_hook + (int)((vtbl_entry *)iVar4)[3].adj,
                                   self->ep_arg);
                        uStack_c = uStack_c & 0xfffffdff;
                      }
                    }
                    else {
                      uStack_c = 0;
                      usb_event_task_select_mode(self, self->pending_mode);
                    }
                  }
                  else {
                    uStack_c = uStack_c & 0xfffffeff;
                    iVar2 = (int)self->active_fsm->vtable;
                    iVar2 = (((vtbl_entry *)iVar2)[6].fn)
                                      ((int)(uintptr_t)self->active_fsm + (int)((vtbl_entry *)iVar2)[6].adj,
                                       self->rx_buf, self->rx_len);
                  }
                }
                else {
                  uStack_c = uStack_c & 0xffffff7f;
                  iVar2 = (int)self->active_fsm->vtable;
                  iVar2 = (((vtbl_entry *)iVar2)[10].fn)
                                    ((int)(uintptr_t)self->active_fsm + (int)((vtbl_entry *)iVar2)[10].adj);
                }
              }
              else {
                uStack_c = uStack_c & 0xffffffbf;
                iVar2 = (int)self->active_fsm->vtable;
                iVar2 = (((vtbl_entry *)iVar2)[9].fn)
                                  ((int)(uintptr_t)self->active_fsm + (int)((vtbl_entry *)iVar2)[9].adj);
              }
            }
            else {
              uStack_c = uStack_c & 0xffffffdf;
              iVar2 = (int)self->active_fsm->vtable;
              iVar2 = (((vtbl_entry *)iVar2)[8].fn)
                                ((int)(uintptr_t)self->active_fsm + (int)((vtbl_entry *)iVar2)[8].adj,
                                 self->xfer_arg);
            }
          }
          else {
            uStack_c = uStack_c & 0xffffffef;
            iVar2 = (int)self->active_fsm->vtable;
            iVar2 = (((vtbl_entry *)iVar2)[7].fn)
                              ((int)(uintptr_t)self->active_fsm + (int)((vtbl_entry *)iVar2)[7].adj,
                               self->xfer_arg);
          }
        }
        else {
          uStack_c = uStack_c & 0xfffffffd;
          iVar3 = (int)self->active_fsm->vtable;
          (((vtbl_entry *)iVar3)[4].fn)((int)(uintptr_t)self->active_fsm + (int)((vtbl_entry *)iVar3)[4].adj);
          iVar3 = 500;
        }
      }
      else {
        uStack_c = 0;
        iVar2 = (int)self->active_fsm->vtable;
        iVar2 = (((vtbl_entry *)iVar2)[5].fn)((int)(uintptr_t)self->active_fsm + (int)((vtbl_entry *)iVar2)[5].adj);
      }
    } while (uStack_c != 0);
    bVar1 = iVar2 == 0;
  }
LAB_104b018e:
  if (bVar1) {
LAB_104b0190:
    (((vtbl_entry *)(uintptr_t)self->vtable)[4].fn)
              (((uint8_t *)self) + ((vtbl_entry *)(uintptr_t)self->vtable)[4].adj, 0);
    self->connected = 0;
    iVar3 = *(uint32_t *)self->transport_cb;
    (((vtbl_entry *)iVar3)[6].fn)((int)(uintptr_t)self->transport_cb + (int)((vtbl_entry *)iVar3)[6].adj);
    iVar3 = _DAT_105a2af0/*ROM*/;
  }
  goto LAB_104afed8;
}

/* @k10d call_subobject_method_and_reset @ 0x104b01d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on the object at offset 0x34 with a -1 sentinel, then calls a reset
 *   helper on the same object.
 * summary:
 *   Reads the pointer stored at param_1 + 0x34 and passes it, along with 0xffffffff,
 *   param_2, and param_3, to eventflag_wai_flg. It then calls eventflag_clr_flg with the
 *   same sub-object pointer and the 0xffffffff constant. The return value of the first call
 *   is propagated to the caller. The specific roles of the sub-object and the two callees
 *   are not determinable from the provided information.
 * @end */
bool usb_event_task_wait_flags(UsbEventTask *self, void *out_flags, int timeout)
{
  bool bVar1;

  bVar1 = rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)self->evt_flag), 0xffffffff, (uint32_t *)(void *)(out_flags), timeout);
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)self->evt_flag), 0xffffffff);
  return bVar1;
}

/* @k10d update_cached_value_and_notify @ 0x104b020e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Searches a table for a matching key, updates cached fields if found, and invokes a
 *   virtual method with the current key.
 * summary:
 *   The function checks if the value at offset 0x20 differs from param_2 and if a count at
 *   0x38 is non-zero. It iterates through a table pointed to by 0x3c, comparing entries to
 *   param_2. On a match, it copies values from tables at 0x40 and 0x44 into offsets 0x48
 *   and 0x4c, updates the key at 0x20, and breaks. Finally, it calls virtual slot 7 (offset
 *   0x3c) on the object at 0x2c, passing the updated key. The specific camera subsystem is
 *   not identifiable from the code alone.
 * @end */
void usb_event_task_select_mode(UsbEventTask *self, uint32_t mode)
{
  uint uVar1;
  int iVar2;

  if ((self->active_mode != mode) && (uVar1 = 0, self->max_modes != 0)) {
    do {
      if (self->mode_ids[uVar1] == mode) {
        self->active_fsm = self->mode_fsms[uVar1];
        self->active_hook = self->mode_hooks[uVar1];
        self->active_mode = mode;
        break;
      }
      uVar1 = uVar1 + 1 & 0xff;
    } while (uVar1 < self->max_modes);
  }
  iVar2 = *(int *)self->transport_cb;
  (((vtbl_entry *)iVar2)[7].fn)
            ((int)(uintptr_t)self->transport_cb + (int)((vtbl_entry *)iVar2)[7].adj,
             self->active_mode);
  return;
}
