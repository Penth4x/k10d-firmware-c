#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_device_mgr.h"
#include "usb_ep0_pipe.h"
#include "usb_msc_data_pipe.h"
#include "usb_ptp_data_pipe.h"
#include "usb_mode_config.h"

/* @k10d alloc_and_init_28_byte_struct @ 0x104b3e94
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
UsbModeConfig *usb_mode_config_new(UsbModeConfig *self, uint8_t ep0_count, uint8_t msc_count, uint8_t ptp_count)
{
  if ((self != (UsbModeConfig *)0x0) ||
     (self = (UsbModeConfig *)heap_alloc((void *)0x1c), self != (UsbModeConfig *)0x0)) {
    self->ep0_count = ep0_count;
    self->msc_count = msc_count;
    self->ptp_count = ptp_count;
    self->ep0_pipe = (UsbEp0Pipe *)0x0;
    self->msc_pipe = (UsbMscDataPipe *)0x0;
    self->ptp_pipe = (UsbPtpDataPipe *)0x0;
    self->ep0_eps = (void **)0x0;
    self->msc_eps = (void **)0x0;
    self->ptp_eps = (void **)0x0;
  }
  return self;
}

/* @k10d free_heap_if_flag_set_104b3eda @ 0x104b3eda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_mode_config_delete(UsbModeConfig *self, uint param_2)
{
  if ((self != (UsbModeConfig *)0x0) && ((param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d allocate_struct_buffers @ 0x104b3ef2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
uint32_t usb_mode_config_alloc(UsbModeConfig *self)
{
  void **ppVar1;
  uint32_t uVar2;

  if (self->ep0_count == 0) {
LAB_104b3f10:
    if (self->msc_count != 0) {
      ppVar1 = (void **)heap_alloc_2((uint)self->msc_count << 2);
      self->msc_eps = ppVar1;
      if (ppVar1 == (void **)0x0) goto LAB_104b3f44;
    }
    if (self->ptp_count != 0) {
      ppVar1 = (void **)heap_alloc_2((uint)self->ptp_count << 2);
      self->ptp_eps = ppVar1;
      if (ppVar1 == (void **)0x0) goto LAB_104b3f44;
    }
    uVar2 = 1;
  }
  else {
    ppVar1 = (void **)heap_alloc_2((uint)self->ep0_count << 2);
    self->ep0_eps = ppVar1;
    if (ppVar1 != (void **)0x0) goto LAB_104b3f10;
LAB_104b3f44:
    uVar2 = 0;
  }
  return uVar2;
}

/* @k10d release_three_pointers @ 0x104b3f50
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
void usb_mode_config_teardown(UsbModeConfig *self)
{
  if (self->ptp_eps != (void **)0x0) {
    heap_free_2((void *)self->ptp_eps);
  }
  if (self->msc_eps != (void **)0x0) {
    heap_free_2((void *)self->msc_eps);
  }
  if (self->ep0_eps != (void **)0x0) {
    heap_free_2((void *)self->ep0_eps);
  }
  return;
}

/* @k10d cond_store_field_0x4_104b3f8c @ 0x104b3f8c
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Conditional field setter: if the value is non-zero, store it at offset 4 of the entry and
 *   report success (1); otherwise store nothing and report 0. One of three adjacent helpers (off
 *   0x4/0x8/0xc) invoked per element by configure_parameter_array. Recovered from the original
 *   bytes (cmp #0,r5; bc skip; st r5,@(r4+4); return 1 / return 0) — fidelity verified by asmdiff.
 * @end */
uint32_t usb_mode_config_set_ep0_pipe(UsbModeConfig *self, UsbEp0Pipe *pipe)
{
  if (pipe != (UsbEp0Pipe *)0x0) {
    self->ep0_pipe = pipe;
    return 1;
  }
  return 0;
}

/* @k10d cond_store_field_0x8_104b3f9c @ 0x104b3f9c
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Conditional field setter: if the value is non-zero, store it at offset 8 of the entry and
 *   report success (1); otherwise store nothing and report 0. One of three adjacent helpers (off
 *   0x4/0x8/0xc) invoked per element by configure_parameter_array. Recovered from the original
 *   bytes (cmp #0,r5; bc skip; st r5,@(r4+8); return 1 / return 0) — fidelity verified by asmdiff.
 * @end */
uint32_t usb_mode_config_set_msc_pipe(UsbModeConfig *self, UsbMscDataPipe *pipe)
{
  if (pipe != (UsbMscDataPipe *)0x0) {
    self->msc_pipe = pipe;
    return 1;
  }
  return 0;
}

/* @k10d cond_store_field_0xc_104b3fac @ 0x104b3fac
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Conditional field setter: if the value is non-zero, store it at offset 0xc of the entry and
 *   report success (1); otherwise store nothing and report 0. One of three adjacent helpers (off
 *   0x4/0x8/0xc) invoked per element by configure_parameter_array. Recovered from the original
 *   bytes (cmp #0,r5; bc skip; st r5,@(r4+0xc); return 1 / return 0) — fidelity verified by asmdiff.
 * @end */
uint32_t usb_mode_config_set_ptp_pipe(UsbModeConfig *self, UsbPtpDataPipe *pipe)
{
  if (pipe != (UsbPtpDataPipe *)0x0) {
    self->ptp_pipe = pipe;
    return 1;
  }
  return 0;
}

/* @k10d cond_store_indexed_f10_104b3fbc @ 0x104b3fbc
 * unit: 215_settings_context_manager (model-proposed)
 * purpose: recovered leaf called via raw cond_store_indexed_f10_104b3fbc(); fidelity via asmdiff.
 * @end */
uint32_t usb_mode_config_set_ep0_ep(UsbModeConfig *self, uint32_t idx, void *ep)
{
  if (ep == (void *)0x0) return 0;
  if (idx >= self->ep0_count) return 0;
  self->ep0_eps[idx] = ep;
  return 1;
}

/* @k10d cond_store_indexed_f14_104b3fd8 @ 0x104b3fd8
 * unit: 215_settings_context_manager (model-proposed)
 * purpose: recovered leaf called via raw cond_store_indexed_f14_104b3fd8(); fidelity via asmdiff.
 * @end */
uint32_t usb_mode_config_set_msc_ep(UsbModeConfig *self, uint32_t idx, void *ep)
{
  if (ep == (void *)0x0) return 0;
  if (idx >= self->ep0_count) return 0;
  self->msc_eps[idx] = ep;
  return 1;
}

/* @k10d cond_store_indexed_f18_104b3ff4 @ 0x104b3ff4
 * unit: 215_settings_context_manager (model-proposed)
 * purpose: recovered leaf called via raw cond_store_indexed_f18_104b3ff4(); fidelity via asmdiff.
 * @end */
uint32_t usb_mode_config_set_ptp_ep(UsbModeConfig *self, uint32_t idx, void *ep)
{
  if (ep == (void *)0x0) return 0;
  if (idx >= self->ep0_count) return 0;
  self->ptp_eps[idx] = ep;
  return 1;
}

/* @k10d process_three_object_lists @ 0x104b4010
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * purpose:
 *   Iterates through three separate object lists, invoking virtual methods on each element
 *   and calling a final handler for the last item.
 * summary:
 *   The function takes a structure containing three counts (at offsets 0, 1, 2) and three
 *   pointers to arrays of object pointers (at offsets 0x10, 0x14, 0x18). For each non-empty
 *   list, it iterates through all but the last element, calling a virtual method (slot at
 *   offset 0x2c) on each object. It then calls a specific function pointer (0x104b29ce,
 *   0x104b2b98, or 0x104b2f96) with the list's base pointer (offsets 4, 8, 0xc) and the
 *   last element. Returns 1 if all lists were empty or processed successfully, 0 if a
 *   handler returned non-zero.
 * @end */
uint32_t usb_mode_config_activate(UsbModeConfig *self)
{
  int *piVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;

  if ((self->ep0_pipe == (UsbEp0Pipe *)0x0) || (self->ep0_count == 0)) {
LAB_104b4078:
    if ((self->msc_pipe != (UsbMscDataPipe *)0x0) && (self->msc_count != 0)) {
      uVar3 = 0;
      if (1 < self->msc_count) {
        do {
          piVar1 = (int *)self->msc_eps[uVar3 + 1];
          iVar4 = *piVar1;
          (((vtbl_entry*)(iVar4))[5].fn)
                    ((int)piVar1 + (int)((vtbl_entry*)(iVar4))[5].adj,
                     (uint32_t)(uintptr_t)self->msc_eps[uVar3]);
          uVar3 = uVar3 + 1 & 0xff;
        } while ((int)uVar3 < (int)(self->msc_count - 1));
      }
      iVar4 = usb_msc_data_pipe_set_ep(self->msc_pipe, self->msc_eps[uVar3]);
      if (iVar4 == 0) goto LAB_104b4144;
    }
    if ((self->ptp_pipe != (UsbPtpDataPipe *)0x0) && (self->ptp_count != 0)) {
      uVar3 = 0;
      if (1 < self->ptp_count) {
        do {
          piVar1 = (int *)self->ptp_eps[uVar3 + 1];
          iVar4 = *piVar1;
          (((vtbl_entry*)(iVar4))[5].fn)
                    ((int)piVar1 + (int)((vtbl_entry*)(iVar4))[5].adj,
                     (uint32_t)(uintptr_t)self->ptp_eps[uVar3]);
          uVar3 = uVar3 + 1 & 0xff;
        } while ((int)uVar3 < (int)(self->ptp_count - 1));
      }
      iVar4 = usb_ptp_data_pipe_set_ep(self->ptp_pipe, self->ptp_eps[uVar3]);
      if (iVar4 == 0) goto LAB_104b4144;
    }
    uVar2 = 1;
  }
  else {
    uVar3 = 0;
    if (1 < self->ep0_count) {
      do {
        piVar1 = (int *)self->ep0_eps[uVar3 + 1];
        iVar4 = *piVar1;
        (((vtbl_entry*)(iVar4))[5].fn)
                  ((int)piVar1 + (int)((vtbl_entry*)(iVar4))[5].adj,
                   (uint32_t)(uintptr_t)self->ep0_eps[uVar3]);
        uVar3 = uVar3 + 1 & 0xff;
      } while ((int)uVar3 < (int)(self->ep0_count - 1));
    }
    iVar4 = usb_ep0_pipe_set_ep(self->ep0_pipe, self->ep0_eps[uVar3]);
    if (iVar4 != 0) goto LAB_104b4078;
LAB_104b4144:
    uVar2 = 0;
  }
  return uVar2;
}
