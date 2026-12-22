#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_mgr_277.h"
#include "sensor_sync_ctx.h"
#include "sys_param_mgr.h"
#include "display_channel_manager.h"
#include "playback_disp_state_ctrl.h"
#include "spi_context_ops.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "irq_dispatcher.h"
#include "rtos_task.h"
#include "service_registry.h"
#include "irq_driver_base.h"

/* @k10d cls_1059cbf0_new @ 0x1041ab6e
 * name: verified (structural evidence: heap_alloc(0x90) when NULL; stores vtable 0x1059cbf0; returns self)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Constructor of PlaybackDispStateCtrl (cls_1059cbf0, vtable 0x1059cbf0, 0x90 bytes).
 * @end */
PlaybackDispStateCtrl *playback_disp_state_ctrl_new(PlaybackDispStateCtrl *self)
{
  if ((self != (PlaybackDispStateCtrl *)0x0) ||
      (self = (PlaybackDispStateCtrl *)heap_alloc((void *)sizeof(PlaybackDispStateCtrl)),
       self != (PlaybackDispStateCtrl *)0x0)) {
    subsystem_base_new(&self->subsystem);
    event_sink_base_new(&self->event_sink);
    irq_source_slot_new(&self->irq_slot);
    rtos_task_new(&self->task);
    self->subsystem.vtable = 0x1059cbf0/*ROM*/;
    self->event_sink.vtable = 0x1059cce0/*ROM*/;
    self->irq_slot.vtable = 0x1059cd00/*ROM*/;
    self->task.vtable = 0x1059cd28/*ROM*/;
    self->irq_dispatcher = 0;
    self->field_0x28 = 0;
    self->service_b8 = 0;
    self->exposure_param_src = 0;
    self->field_0x34 = 0;
    self->sensor_sync_ctx = 0;
    self->spi_ctx = 0;
    self->field_0x40 = 0;
    self->singleton_1051d40e = 0;
    self->sysparam_store = 0;
    self->ccd_dma_drv = 0;
    self->event_observer = 0;
    self->seq_ctx = 0;
    self->active_job = 0;
    self->slot_a.flags[0] = 0;
    self->slot_a.flags[1] = 0;
    self->slot_a.flags[2] = 0;
    self->slot_a.flags[3] = 1;
    self->slot_a.flags[4] = 0;
    self->slot_a.data = 0;
    self->slot_b.flags[0] = 0;
    self->slot_b.flags[1] = 0;
    self->slot_b.flags[2] = 0;
    self->slot_b.flags[3] = 1;
    self->slot_b.flags[4] = 0;
    self->slot_b.data = 0;
    self->suspend_flag = 0;
    rtos_event_flag_new(&self->main_flag);
    rtos_event_flag_new(&self->sync_flag);
    self->is_active = 0;
    self->run_requested = 0;
    self->abort_flag = 0;
  }
  return self;
}

/* @k10d cls_1059cbf0_delete @ 0x1041ac7e
 * name: verified (structural evidence: stores vtable 0x1059cbf0 to *this; heap_free(this) under (flags & 1))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_state_ctrl_delete(PlaybackDispStateCtrl *self, uint32_t flags)
{
  if (self != (PlaybackDispStateCtrl *)0x0) {
    self->subsystem.vtable = 0x1059cbf0/*ROM*/;
    self->event_sink.vtable = 0x1059cce0/*ROM*/;
    self->irq_slot.vtable = 0x1059cd00/*ROM*/;
    self->task.vtable = 0x1059cd28/*ROM*/;
    rtos_event_flag_delete(&self->sync_flag, 2);
    rtos_event_flag_delete(&self->main_flag, 2);
    rtos_task_delete(&self->task, 0);
    irq_source_slot_delete(&self->irq_slot, 0);
    event_sink_base_delete(&self->event_sink, 0);
    subsystem_base_delete(&self->subsystem, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d initialize_object_state_1041ad18 @ 0x1041ad18
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
uint32_t playback_disp_state_ctrl_init(PlaybackDispStateCtrl *self)
{
  void *pv_alloc_;
  uint32_t uVar1;
  void *pvVar2;
  IrqSourceSlot *irq_slot_ptr;
  int iVar4;

  rtos_task_alloc_and_create(&self->task, 10, 0x2000, 4);
  pv_alloc_ = get_or_init_singleton_object_1051d40e();
  uVar1 = (uintptr_t)pv_alloc_;
  self->singleton_1051d40e = uVar1;
  uVar1 = get_sysparam_store_instance();
  self->sysparam_store = uVar1;
  pvVar2 = (void *)service_registry_get_instance();
  uVar1 = service_registry_lookup(pvVar2, 0xc1);
  self->ccd_dma_drv = uVar1;
  uVar1 = service_registry_lookup(pvVar2, 0xb8);
  self->service_b8 = uVar1;
  iVar4 = *(int *)(self->irq_dispatcher + 4);
  irq_slot_ptr = &self->irq_slot;
  (((vtbl_entry *)(iVar4))[3].fn)
            (self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar4))[3].adj, irq_slot_ptr, 0x80000003/*SDRAM*/);
  iVar4 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry *)(iVar4))[3].fn)
            (self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar4))[3].adj, irq_slot_ptr, 0x80000004/*SDRAM*/);
  iVar4 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry *)(iVar4))[3].fn)
            (self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar4))[3].adj, irq_slot_ptr, 0x80000005/*SDRAM*/);
  iVar4 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry *)(iVar4))[3].fn)
            (self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar4))[3].adj, irq_slot_ptr, 0x80000006/*SDRAM*/);
  iVar4 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry *)(iVar4))[3].fn)
            (self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar4))[3].adj, irq_slot_ptr, 0x80000008/*SDRAM*/);
  iVar4 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry *)(iVar4))[3].fn)
            (self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar4))[3].adj, irq_slot_ptr, 0x80000009/*SDRAM*/);
  iVar4 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry *)(iVar4))[3].fn)
            (self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar4))[3].adj, irq_slot_ptr, 0x8000000b/*SDRAM*/);
  iVar4 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry *)(iVar4))[3].fn)
            (self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar4))[3].adj, irq_slot_ptr, 0x8000000c/*SDRAM*/);
  iVar4 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry *)(iVar4))[3].fn)
            (self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar4))[3].adj, irq_slot_ptr, 0x8000001a/*SDRAM*/);
  *(EventSinkBase **)(self->spi_ctx + 0x10) = &self->event_sink;
  rtos_event_flag_create_auto(&self->main_flag, 0);
  rtos_event_flag_create_auto(&self->sync_flag, 0);
  return 1;
}

/* @k10d return_constant_one_1041aeb6 @ 0x1041aeb6
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
uint32_t playback_disp_state_ctrl_is_ready(void)
{
  return 1;
}

/* @k10d invoke_virtual_slot_3_three_times @ 0x1041aeba
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_state_ctrl_unregister_irqs(PlaybackDispStateCtrl *self)
{
  IrqSourceSlot *irq_slot_ptr;
  int iVar2;

  iVar2 = *(int *)(self->irq_dispatcher + 4);
  irq_slot_ptr = &self->irq_slot;
  (((vtbl_entry *)(iVar2))[4].fn)(self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar2))[4].adj, irq_slot_ptr);
  iVar2 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry *)(iVar2))[4].fn)(self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar2))[4].adj, irq_slot_ptr);
  iVar2 = *(int *)(self->irq_dispatcher + 4);
  (((vtbl_entry *)(iVar2))[4].fn)(self->irq_dispatcher + 4 + (int)((vtbl_entry *)(iVar2))[4].adj, irq_slot_ptr);
  return;
}

/* @k10d state_accessor_disp @ 0x1041af14
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
uint32_t playback_disp_state_ctrl_dispatch_irq(PlaybackDispStateCtrl *self, uint32_t irq_id)
{
  switch (irq_id) {
  case 0x80000003/*SDRAM*/:
    (((vtbl_entry *)(self->subsystem.vtable))[21].fn)
              ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[21].adj, irq_id);
    break;
  case 0x80000004/*SDRAM*/:
  case 0x80000005/*SDRAM*/:
  case 0x80000006/*SDRAM*/:
    (((vtbl_entry *)(self->subsystem.vtable))[21].fn)
              ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[21].adj);
    break;
  case 0x80000008/*SDRAM*/:
  case 0x80000009/*SDRAM*/:
    (((vtbl_entry *)(self->subsystem.vtable))[22].fn)
              ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[22].adj);
    break;
  case 0x8000000b/*SDRAM*/:
  case 0x8000000c/*SDRAM*/:
    (((vtbl_entry *)(self->subsystem.vtable))[23].fn)
              ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[23].adj);
    break;
  case 0x8000001a/*SDRAM*/:
    (((vtbl_entry *)(self->subsystem.vtable))[24].fn)
              ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[24].adj);
  default:
  }
  return 0;
}

/* @k10d return_1_stub_1041b00c @ 0x1041b00c
 * unit: 097_display_spi_state (address-natural: after state_accessor_disp 0x1041af14)
 * @end */
uint32_t playback_disp_state_ctrl_vslot_ret1_1041b00c(void)
{
  return 1;
}

/* @k10d handle_object_event_flags @ 0x1041b010
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
uint32_t playback_disp_state_ctrl_handle_event(PlaybackDispStateCtrl *self, int32_t event_id, int32_t arg)
{
  if (event_id == 0x80002) {
    self->suspend_flag = 1;
  }
  else if (event_id < 0x80003) {
    if (event_id == 0x80001) {
      self->suspend_flag = 0;
      rtos_event_flag_set(&self->main_flag, 0x20);
    }
  }
  else if (event_id == 0x160001) {
    self->abort_flag = arg != 0;
  }
  return 1;
}

/* @k10d store_value_and_set_flag_1041b06c @ 0x1041b06c
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_state_ctrl_set_observer(PlaybackDispStateCtrl *self, uint32_t observer)
{
  self->event_observer = observer;
  rtos_event_flag_set(&self->main_flag, 0x40);
  return;
}

/* @k10d poll_event_flags_and_dispatch_1041b086 @ 0x1041b086
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_state_ctrl_task_loop(PlaybackDispStateCtrl *self)
{
  RtosEventFlag *main_flg;
  int iVar2;
  uint32_t flg_bits;

  flg_bits = 0;
  rtos_event_flag_wait_or(&self->main_flag, 0x40, &flg_bits, _DAT_105a2af0/*ROM*/);
  rtos_event_flag_clear(&self->main_flag, 0x40);
  (((vtbl_entry *)(self->subsystem.vtable))[25].fn)
            ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[25].adj);
  spc_wait_cpucom_line_clear_10506bc0(self->spi_ctx);
  (((vtbl_entry *)(self->subsystem.vtable))[27].fn)
            ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[27].adj);
  playback_disp_state_ctrl_signal_sync(self);
  iVar2 = *(int *)self->event_observer;
  (((vtbl_entry *)(iVar2))[2].fn)((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd00001, 0);
  do {
    do {
      main_flg = &self->main_flag;
      rtos_event_flag_wait_or(main_flg, 0x1ba, &flg_bits, _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear(main_flg, flg_bits & 0x1ba);
      if ((flg_bits & 0x10) != 0) {
        rtos_event_flag_clear(main_flg, 0x20);
        spc_release_object_at_offset_0x18_10506bda(self->spi_ctx);
        iVar2 = *(int *)self->event_observer;
        (((vtbl_entry *)(iVar2))[2].fn)
                  ((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd0000e, 0);
        self->is_active = 1;
      }
      if ((flg_bits & 2) != 0) {
        if (self->is_active != 0) {
          playback_disp_state_ctrl_wait_sync(self);
          call_two_helpers_on_object_10506c36(self->spi_ctx);
          (((vtbl_entry *)(self->subsystem.vtable))[17].fn)
                    ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[17].adj);
          call_helper_on_field_0x18_10506c50(self->spi_ctx);
        }
        iVar2 = *(int *)self->event_observer;
        (((vtbl_entry *)(iVar2))[2].fn)
                  ((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd0000d, 0);
        self->is_active = 0;
        self->abort_flag = 0;
      }
      if ((flg_bits & 0x20) != 0) {
        iVar2 = call_with_second_field(self->sensor_sync_ctx);
        if ((((iVar2 == 0) && (self->is_active != 0)) && (self->run_requested != 0)) &&
            (self->abort_flag == 0)) {
          iVar2 = *(int *)self->event_observer;
          iVar2 = (((vtbl_entry *)(iVar2))[2].fn)
                            ((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd0000f, 0);
          if (iVar2 == 0) {
            if (self->is_active != 0) {
              playback_disp_state_ctrl_wait_sync(self);
              call_two_helpers_on_object_10506c36(self->spi_ctx);
              (((vtbl_entry *)(self->subsystem.vtable))[17].fn)
                        ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[17].adj);
              call_helper_on_field_0x18_10506c50(self->spi_ctx);
            }
            iVar2 = *(int *)self->event_observer;
            (((vtbl_entry *)(iVar2))[2].fn)
                      ((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd0000d, 0);
            self->is_active = 0;
            self->abort_flag = 0;
          }
          else {
            iVar2 = (((vtbl_entry *)(self->subsystem.vtable))[18].fn)
                              ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[18].adj);
            rtos_event_flag_clear(&self->main_flag, 0x10);
            rtos_event_flag_clear(&self->main_flag, 0x20);
            if (((iVar2 != 0) && (self->active_job != 0)) &&
                (*(char *)(self->active_job + 0x5d) == '\0')) {
              iVar2 = *(int *)self->event_observer;
              (((vtbl_entry *)(iVar2))[2].fn)
                        ((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd00001, 0);
            }
          }
        }
        else {
          if (self->is_active != 0) {
            playback_disp_state_ctrl_wait_sync(self);
            call_two_helpers_on_object_10506c36(self->spi_ctx);
            (((vtbl_entry *)(self->subsystem.vtable))[17].fn)
                      ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[17].adj);
            call_helper_on_field_0x18_10506c50(self->spi_ctx);
          }
          iVar2 = *(int *)self->event_observer;
          (((vtbl_entry *)(iVar2))[2].fn)
                    ((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd0000d, 0);
          self->is_active = 0;
          self->abort_flag = 0;
        }
      }
      if ((flg_bits & 0x80) != 0) {
        (((vtbl_entry *)(self->subsystem.vtable))[19].fn)
                  ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[19].adj);
        rtos_event_flag_clear(main_flg, 0x10);
        iVar2 = *(int *)self->event_observer;
        (((vtbl_entry *)(iVar2))[2].fn)
                  ((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd00001, 0);
      }
      if ((flg_bits & 0x100) != 0) {
        (((vtbl_entry *)(self->subsystem.vtable))[20].fn)
                  ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[20].adj);
      }
    } while ((flg_bits & 8) == 0);
    (((vtbl_entry *)(self->subsystem.vtable))[29].fn)
              ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[29].adj);
  } while (true);
}

/* @k10d set_flag_and_store_byte_1041b406 @ 0x1041b406
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
uint32_t playback_disp_state_ctrl_set_run_request(PlaybackDispStateCtrl *self, uint8_t run)
{
  self->run_requested = run;
  if (run != 0) {
    return rtos_event_flag_set(&self->main_flag, 0x10);
  }
  return rtos_event_flag_set(&self->main_flag, 0x2);
}

/* @k10d set_flag_at_offset_0x7c_1041b42e @ 0x1041b42e
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_state_ctrl_signal_reset(PlaybackDispStateCtrl *self)
{
  rtos_event_flag_set(&self->main_flag, 0x80);
  return;
}

/* @k10d store_value_and_set_flag_1041b444 @ 0x1041b444
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_state_ctrl_post_cmd(PlaybackDispStateCtrl *self, uint32_t cmd)
{
  self->pending_cmd = cmd;
  rtos_event_flag_set(&self->main_flag, 0x100);
  return;
}

/* @k10d empty_stub_1041b460 @ 0x1041b460
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b460(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d empty_stub_1041b462 @ 0x1041b462
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b462(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d return_0_stub_1041b464 @ 0x1041b464
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_ret0_1041b464(void)
{
  return 0;
}

/* @k10d empty_stub_1041b468 @ 0x1041b468
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b468(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d return_1_stub_1041b46a @ 0x1041b46a
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_ret1_1041b46a(void)
{
  return 1;
}

/* @k10d empty_stub_1041b46e @ 0x1041b46e
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b46e(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d read_exposure_params_via_vtable @ 0x1041b470
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_state_ctrl_read_exposure_params(PlaybackDispStateCtrl *self, uint16_t *out_params)
{
  uint16_t uVar2;
  uint32_t uVar1;
  uint8_t uVar3;
  int iVar4;
  int iVar5;

  iVar4 = *(int *)(uintptr_t)self->exposure_param_src;
  iVar4 = (((vtbl_entry *)(iVar4))[2].fn)
                    ((int)self->exposure_param_src + (int)((vtbl_entry *)(iVar4))[2].adj, out_params);
  *out_params = (short)((iVar4 * 3) / 2);
  iVar4 = *(int *)(uintptr_t)self->exposure_param_src;
  uVar2 = (((vtbl_entry *)(iVar4))[3].fn)
                    ((int)self->exposure_param_src + (int)((vtbl_entry *)(iVar4))[3].adj);
  out_params[1] = uVar2;
  iVar4 = *(int *)(uintptr_t)self->exposure_param_src;
  uVar2 = (((vtbl_entry *)(iVar4))[4].fn)
                    ((int)self->exposure_param_src + (int)((vtbl_entry *)(iVar4))[4].adj);
  out_params[2] = uVar2;
  iVar4 = *(int *)(uintptr_t)self->exposure_param_src;
  uVar2 = (((vtbl_entry *)(iVar4))[5].fn)
                    ((int)self->exposure_param_src + (int)((vtbl_entry *)(iVar4))[5].adj);
  out_params[3] = uVar2;
  iVar4 = *(int *)(uintptr_t)self->exposure_param_src;
  uVar1 = (((vtbl_entry *)(iVar4))[6].fn)
                    ((int)self->exposure_param_src + (int)((vtbl_entry *)(iVar4))[6].adj);
  *(uint32_t *)(out_params + 4) = uVar1;
  iVar4 = *(int *)(uintptr_t)self->exposure_param_src;
  iVar4 = (((vtbl_entry *)(iVar4))[11].fn)
                    ((int)self->exposure_param_src + (int)((vtbl_entry *)(iVar4))[11].adj);
  if (iVar4 == 0) {
    uVar1 = 0;
  }
  else if (iVar4 == 1) {
    uVar1 = 4;
  }
  else if (iVar4 == 2) {
    uVar1 = 8;
  }
  else {
    uVar1 = 0xc;
  }
  *(uint32_t *)(out_params + 6) = uVar1;
  iVar4 = *(int *)(uintptr_t)self->exposure_param_src;
  uVar3 = (((vtbl_entry *)(iVar4))[79].fn)
                    ((int)self->exposure_param_src + (int)((vtbl_entry *)(iVar4))[79].adj);
  *(uint8_t *)(out_params + 8) = uVar3;
  iVar4 = *(int *)(uintptr_t)self->exposure_param_src;
  uVar2 = (((vtbl_entry *)(iVar4))[80].fn)
                    ((int)self->exposure_param_src + (int)((vtbl_entry *)(iVar4))[80].adj);
  out_params[9] = uVar2;
  iVar4 = *(int *)(uintptr_t)self->exposure_param_src;
  uVar2 = (((vtbl_entry *)(iVar4))[81].fn)
                    ((int)self->exposure_param_src + (int)((vtbl_entry *)(iVar4))[81].adj);
  out_params[10] = uVar2;
  iVar4 = *(int *)(uintptr_t)self->exposure_param_src;
  iVar4 = (((vtbl_entry *)(iVar4))[80].fn)
                    ((int)self->exposure_param_src + (int)((vtbl_entry *)(iVar4))[80].adj);
  iVar5 = *(int *)(uintptr_t)self->exposure_param_src;
  iVar5 = (((vtbl_entry *)(iVar5))[81].fn)
                    ((int)self->exposure_param_src + (int)((vtbl_entry *)(iVar5))[81].adj);
  *(int *)(out_params + 0xc) = iVar4 * 0x10 * iVar5;
  return;
}

/* @k10d empty_stub_1041b5ca @ 0x1041b5ca
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b5ca(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d dispatch_sequential_state_transitions @ 0x1041b5cc
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
uint32_t playback_disp_state_ctrl_run_sequence(PlaybackDispStateCtrl *self)
{
  uint32_t uVar1;
  int iVar2;

  call_helper_on_field_0x18_10506c50(self->spi_ctx);
  iVar2 = *(int *)self->event_observer;
  uVar1 = (((vtbl_entry *)(iVar2))[2].fn)
                    ((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd00002, 0);
  self->seq_ctx = uVar1;
  (((vtbl_entry *)(self->subsystem.vtable))[28].fn)
            ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[28].adj,
             self->seq_ctx + 0x60, 0);
  release_object_at_offset_four_10501766(self->sensor_sync_ctx);
  (((vtbl_entry *)(self->subsystem.vtable))[26].fn)
            ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[26].adj, 0);
  wait_cpucom_line_clear_10501778(self->sensor_sync_ctx);
  (((vtbl_entry *)(self->subsystem.vtable))[26].fn)
            ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[26].adj, 0);
  iVar2 = *(int *)self->event_observer;
  (((vtbl_entry *)(iVar2))[2].fn)((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd00003, 0);
  spc_release_object_at_offset_0x18_10506c1e(self->spi_ctx);
  spc_empty_stub_10506c30(self->spi_ctx);
  call_helper_with_global_arg(self->sensor_sync_ctx);
  spc_empty_stub_10506c32(self->spi_ctx);
  release_object_at_offset_four_105017ac(self->sensor_sync_ctx);
  iVar2 = *(int *)self->event_observer;
  (((vtbl_entry *)(iVar2))[2].fn)((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd00004, 0);
  (((vtbl_entry *)(self->subsystem.vtable))[26].fn)
            ((int)&self->subsystem.vtable + (int)((vtbl_entry *)(self->subsystem.vtable))[26].adj, 0);
  spc_empty_stub_10506c34(self->spi_ctx);
  wait_cpucom_line_clear_105017be(self->sensor_sync_ctx);
  call_two_helpers_on_object_10506c36(self->spi_ctx);
  iVar2 = *(int *)self->event_observer;
  (((vtbl_entry *)(iVar2))[2].fn)((int)self->event_observer + (int)((vtbl_entry *)(iVar2))[2].adj, 0xd00005, 0);
  return 1;
}

/* @k10d empty_stub_1041b726 @ 0x1041b726
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b726(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d empty_stub_1041b728 @ 0x1041b728
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b728(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d empty_stub_1041b72a @ 0x1041b72a
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b72a(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d empty_stub_1041b72c @ 0x1041b72c
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b72c(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d empty_stub_1041b72e @ 0x1041b72e
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b72e(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d empty_stub_1041b730 @ 0x1041b730
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b730(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d call_helper_with_zero_flag_1041b732 @ 0x1041b732
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
uint32_t playback_disp_state_ctrl_wait_sync(PlaybackDispStateCtrl *self)
{
  uint32_t flg_bits;

  flg_bits = 0;
  rtos_event_flag_wait_or(&self->sync_flag, 1, &flg_bits, 500);
  return flg_bits;
}

/* @k10d set_flag_at_offset_0x84_1041b75a @ 0x1041b75a
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_state_ctrl_signal_sync(PlaybackDispStateCtrl *self)
{
  rtos_event_flag_set(&self->sync_flag, 0x1);
  return;
}

/* @k10d set_flag_at_offset_0x84_1041b770 @ 0x1041b770
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_state_ctrl_clear_sync(PlaybackDispStateCtrl *self)
{
  rtos_event_flag_clear(&self->sync_flag, 1U);
  return;
}

/* @k10d empty_stub_1041b786 @ 0x1041b786
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b786(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d empty_stub_1041b788 @ 0x1041b788
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b788(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d empty_stub_1041b78a @ 0x1041b78a
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b78a(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d empty_stub_1041b78c @ 0x1041b78c
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b78c(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d empty_stub_1041b78e @ 0x1041b78e
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_vslot_noop_1041b78e(uint32_t self_raw)
{
  return self_raw;
}

/* @k10d FUN_1041b790 @ 0x1041b790
 * unit: 097_display_spi_state
 * @end */
uint32_t playback_disp_align16(uint32_t unused, int32_t value)
{
  (void)unused;
  return ((uint32_t)value + 0xfU) & 0xfffffff0U;
}

/* @k10d cls_1059cda0_delete @ 0x1041b7ac
 * name: verified (structural evidence: stores vtable 0x1059cda0 to *this; heap_free(this) under (flags & 1))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_irq_driver_base_delete(IrqSourceDriverBase *self, uint32_t flags)
{
  if (self != (IrqSourceDriverBase *)0x0) {
    self->base.vtable = 0x1059cda0/*ROM*/;
    self->irq_slot.vtable = 0x1059cf10/*ROM*/;
    irq_source_driver_base_delete(self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d free_object_if_flag_set_1041b7ee @ 0x1041b7ee
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_iface_cf38_delete(void *self, uint32_t flags)
{
  if ((self != (void *)0x0) &&
      (*(uint32_t *)((uint8_t *)self + 8) = 0x1059cf38/*ROM*/, (flags & 1) != 0)) {
    heap_free(self);
  }
  return;
}

/* @k10d store_vtable_and_free_if_flagged_1041b810 @ 0x1041b810
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */
void playback_disp_iface_cf48_delete(uint32_t *self, uint32_t flags)
{
  if ((self != (uint32_t *)0x0) && (*self = 0x1059cf48/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d playback_disp_vslot_ret0_1041b830 @ 0x1041b830
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b830(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b834 @ 0x1041b834
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b834(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b838 @ 0x1041b838
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b838(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b83c @ 0x1041b83c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b83c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b840 @ 0x1041b840
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b840(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret1_1041b844 @ 0x1041b844
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret1_1041b844(void)

{
  return 1;
}

/* @k10d playback_disp_vslot_ret1_1041b848 @ 0x1041b848
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret1_1041b848(void)

{
  return 1;
}

/* @k10d playback_disp_vslot_ret1_1041b84c @ 0x1041b84c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret1_1041b84c(void)

{
  return 1;
}

/* @k10d playback_disp_vslot_ret1_1041b850 @ 0x1041b850
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret1_1041b850(void)

{
  return 1;
}

/* @k10d playback_disp_vslot_ret2_1041b854 @ 0x1041b854
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret2_1041b854(void)

{
  return 2;
}

/* @k10d playback_disp_vslot_ret0_1041b858 @ 0x1041b858
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b858(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b85c @ 0x1041b85c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b85c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b860 @ 0x1041b860
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b860(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b864 @ 0x1041b864
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b864(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b868 @ 0x1041b868
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b868(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b86c @ 0x1041b86c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b86c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b870 @ 0x1041b870
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b870(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b874 @ 0x1041b874
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b874(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b878 @ 0x1041b878
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b878(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b87c @ 0x1041b87c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b87c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret1_1041b880 @ 0x1041b880
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret1_1041b880(void)

{
  return 1;
}

/* @k10d playback_disp_vslot_ret0_1041b884 @ 0x1041b884
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b884(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b888 @ 0x1041b888
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b888(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b88c @ 0x1041b88c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b88c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b890 @ 0x1041b890
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b890(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b894 @ 0x1041b894
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b894(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b898 @ 0x1041b898
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b898(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b89c @ 0x1041b89c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b89c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8a0 @ 0x1041b8a0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8a0(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8a4 @ 0x1041b8a4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8a4(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8a8 @ 0x1041b8a8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8a8(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8ac @ 0x1041b8ac
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8ac(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8b0 @ 0x1041b8b0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8b0(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8b4 @ 0x1041b8b4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8b4(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8b8 @ 0x1041b8b8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8b8(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8bc @ 0x1041b8bc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8bc(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8c0 @ 0x1041b8c0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8c0(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8c4 @ 0x1041b8c4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8c4(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret1_1041b8c8 @ 0x1041b8c8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret1_1041b8c8(void)

{
  return 1;
}

/* @k10d playback_disp_vslot_ret0_1041b8cc @ 0x1041b8cc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8cc(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret1_1041b8d0 @ 0x1041b8d0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret1_1041b8d0(void)

{
  return 1;
}

/* @k10d playback_disp_vslot_ret0_1041b8d4 @ 0x1041b8d4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8d4(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8d8 @ 0x1041b8d8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8d8(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret1_1041b8dc @ 0x1041b8dc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret1_1041b8dc(void)

{
  return 1;
}

/* @k10d playback_disp_vslot_ret0_1041b8e0 @ 0x1041b8e0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8e0(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8e4 @ 0x1041b8e4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8e4(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8e8 @ 0x1041b8e8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8e8(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8ec @ 0x1041b8ec
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8ec(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8f0 @ 0x1041b8f0
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8f0(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8f4 @ 0x1041b8f4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8f4(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8f8 @ 0x1041b8f8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8f8(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b8fc @ 0x1041b8fc
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b8fc(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b900 @ 0x1041b900
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b900(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b904 @ 0x1041b904
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b904(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b908 @ 0x1041b908
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b908(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b90c @ 0x1041b90c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b90c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b910 @ 0x1041b910
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b910(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b914 @ 0x1041b914
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b914(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b918 @ 0x1041b918
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b918(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b91c @ 0x1041b91c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b91c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b920 @ 0x1041b920
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b920(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b924 @ 0x1041b924
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b924(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b928 @ 0x1041b928
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b928(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b92c @ 0x1041b92c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b92c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b930 @ 0x1041b930
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b930(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b934 @ 0x1041b934
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b934(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b938 @ 0x1041b938
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b938(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b93c @ 0x1041b93c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b93c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b940 @ 0x1041b940
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b940(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b944 @ 0x1041b944
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b944(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret1_1041b948 @ 0x1041b948
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret1_1041b948(void)

{
  return 1;
}

/* @k10d playback_disp_vslot_ret0_1041b94c @ 0x1041b94c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b94c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b950 @ 0x1041b950
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b950(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b954 @ 0x1041b954
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b954(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b958 @ 0x1041b958
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b958(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b95c @ 0x1041b95c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b95c(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b960 @ 0x1041b960
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b960(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret1_1041b964 @ 0x1041b964
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret1_1041b964(void)

{
  return 1;
}

/* @k10d playback_disp_vslot_ret0_1041b968 @ 0x1041b968
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b968(void)

{
  return 0;
}

/* @k10d playback_disp_vslot_ret0_1041b96c @ 0x1041b96c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 097_display_spi_state (address-natural: after playback_disp_iface_cf48_delete 0x1041b810)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t playback_disp_vslot_ret0_1041b96c(void)

{
  return 0;
}
