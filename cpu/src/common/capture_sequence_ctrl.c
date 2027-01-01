#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_mgr_277.h"
#include "sensor_sync_ctx.h"
#include "settings_buf_mgr_259.h"
#include "sys_param_mgr.h"
#include "prime_pipeline_clients.h"
#include "display_channel_manager.h"
#include "playback_disp_state_ctrl.h"
#include "spi_context_ops.h"
#include "prime_ccd_dma_driver.h"
#include "rtos_event_flag.h"
#include "rtos_alarm.h"
#include "syscall_traps.h"
#include "console_uart.h"
#include "ae_ev_offset_control_ops.h"
#include "capture_sequence_ctrl.h"
#include "runtime_lib_ops.h"
#include "capture_seq_ops.h"

/* @k10d cls_1059d1d8_new @ 0x1041b970
 * name: verified (structural evidence: heap_alloc(0xf8) when NULL; stores vtable 0x1059d1d8; returns param_1)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_1059d1d8 (vtable 0x1059d1d8, 0xf8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xf8) when NULL; stores vtable 0x1059d1d8; returns param_1
 * @end */

CaptureSequenceCtrl *capture_seq_ctrl_new(CaptureSequenceCtrl *self)
{
  if ((self != (CaptureSequenceCtrl *)0) ||
     (self = (CaptureSequenceCtrl *)heap_alloc((void *)0xf8), self != (CaptureSequenceCtrl *)0)) {
    playback_disp_state_ctrl_new(&self->base);
    rtos_alarm_new(&self->alarm);
    self->base.subsystem.vtable = 0x1059d1d8/*ROM*/;
    self->base.event_sink.vtable = 0x1059d2d0/*ROM*/;
    self->base.irq_slot.vtable = 0x1059d2f0/*ROM*/;
    self->base.task.vtable = 0x1059d318/*ROM*/;
    self->alarm.vtable = 0x1059d330/*ROM*/;
    self->state_flag_98 = 0U;
    self->field_0x9c = 0U;
    self->field_0xa0 = 0U;
    self->field_0xa1 = 0U;
    self->field_0xa2 = 0U;
    self->field_0xa3 = 0U;
    self->field_0xa4 = 0U;
    self->field_0xa5 = 0U;
    self->field_0xa6 = 0U;
    self->field_0xa7 = 0U;
    self->field_0xa8 = 0U;
    self->field_0xa9 = 0U;
    self->field_0xaa = 0U;
    self->field_0xab = 0U;
    self->field_0xac = 0U;
    self->field_0xae = 0U;
    self->field_0xb0 = 0U;
    self->field_0xb2 = 0U;
    self->field_0xb4 = 0U;
    self->capture_state = 2U;
    self->field_0xc0 = 0U;
    rtos_event_flag_new(&self->capture_flag_a);
    rtos_event_flag_new(&self->capture_flag_b);
    self->ccd_chan_68 = 0U;
    self->ccd_chan_6c = 0U;
    self->ccd_chan_70 = 0U;
    self->ccd_chan_74 = 0U;
    self->ccd_chan_7c = 0U;
    self->ccd_chan_80 = 0U;
    self->ccd_chan_30 = 0U;
    self->ccd_chan_4c = 0U;
    self->field_0xf4 = 0U;
  }
  return self;
}

/* @k10d cls_1059d1d8_delete @ 0x1041ba70
 * name: verified (structural evidence: stores vtable 0x1059d1d8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1059d1d8 (vtable 0x1059d1d8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1059d1d8 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void capture_seq_ctrl_delete(CaptureSequenceCtrl *self, uint32_t flags)
{
  if (self != (CaptureSequenceCtrl *)0) {
    self->base.subsystem.vtable = 0x1059d1d8/*ROM*/;
    self->base.event_sink.vtable = 0x1059d2d0/*ROM*/;
    self->base.irq_slot.vtable = 0x1059d2f0/*ROM*/;
    self->base.task.vtable = 0x1059d318/*ROM*/;
    self->alarm.vtable = 0x1059d330/*ROM*/;
    rtos_event_flag_delete(&self->capture_flag_b, 2U);
    rtos_event_flag_delete(&self->capture_flag_a, 2U);
    rtos_alarm_delete(&self->alarm, 0U);
    playback_disp_state_ctrl_delete(&self->base, 0U);
    if ((flags & 1U) != 0U) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d init_object_fields_from_base @ 0x1041baf8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Initializes object fields at offsets 0x90-0xf0 by calling helpers and storing derived
 *   pointers from offset 0x4c.
 * summary:
 *   This function acts as a virtual method (slot 2) for class cls_1059d1d8. It first calls
 *   the base class virtual method (initialize_object_state_1041ad18) and two other helper
 *   functions (rtos_alarm_create, wait_flg_obj) on specific object offsets. It then
 *   populates a series of integer fields (0xd4 through 0xf0) with values calculated by
 *   adding fixed offsets to the integer stored at offset 0x4c of the object. The function
 *   returns 1.
 * @end */

uint32_t capture_seq_ctrl_init(CaptureSequenceCtrl *param_1)

{
  playback_disp_state_ctrl_init((PlaybackDispStateCtrl *)param_1);
  rtos_alarm_create((RtosAlarm *)(&param_1->alarm));
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->capture_flag_a), 0);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->capture_flag_b), 0);
  param_1->ccd_chan_68 = param_1->base.ccd_dma_drv + 0x68;
  param_1->ccd_chan_6c = param_1->base.ccd_dma_drv + 0x6c;
  param_1->ccd_chan_70 = param_1->base.ccd_dma_drv + 0x70;
  param_1->ccd_chan_74 = param_1->base.ccd_dma_drv + 0x74;
  param_1->ccd_chan_7c = param_1->base.ccd_dma_drv + 0x7c;
  param_1->ccd_chan_80 = param_1->base.ccd_dma_drv + 0x80;
  *(int *)&param_1->ccd_chan_30 = param_1->base.ccd_dma_drv + 0x30;
  param_1->ccd_chan_4c = param_1->base.ccd_dma_drv + 0x4c;
  return 1;
}

/* @k10d override_parent_slot3 @ 0x1041bb96
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls the base class virtual method slot 3 and returns 1.
 * summary:
 *   This function is virtual method slot 3 of class cls_1059d1d8. It unconditionally
 *   invokes the corresponding base class method (slot 3 of cls_1059cbf0) and returns the
 *   constant value 1. No other state is modified or inspected.
 * @end */

uint32_t capture_seq_ctrl_is_ready(void)

{
  playback_disp_state_ctrl_is_ready();
  return 1;
}

/* @k10d override_slot4_call_base @ 0x1041bba6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Virtual slot 4 override that forwards to the base class slot 4 implementation.
 * summary:
 *   This function is virtual method slot 4 of class cls_1059d1d8. It contains no local
 *   logic and simply calls invoke_virtual_slot_3_three_times, which is the corresponding
 *   virtual slot 4 of the parent class cls_1059cbf0. This pattern indicates a pass-through
 *   override where the derived class does not modify the base class behavior for this
 *   specific virtual method.
 * @end */

void capture_seq_ctrl_unregister_irqs(CaptureSequenceCtrl *param_1)

{
  playback_disp_state_ctrl_unregister_irqs((PlaybackDispStateCtrl *)param_1);
  return;
}

/* @k10d dispatch_on_state_field_1041bbb4 @ 0x1041bbb4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_on_alarm(CaptureSequenceCtrl *param_1)

{
  int iVar1;
  
  iVar1 = param_1->field_0xbc;
  if (iVar1 == 0) {
    (((vtbl_entry*)(param_1->base.subsystem.vtable))[25].fn)
              ((int)&param_1->base.subsystem.vtable + (int)*(short *)(param_1->base.subsystem.vtable + 200));
  }
  else if (iVar1 == 1) {
    capture_seq_ctrl_set_flag_a_bit1((uint32_t)param_1);
  }
  else if (iVar1 == 2) {
    param_1->field_0xc0 = 1;
  }
  return;
}

/* @k10d query_object_state_via_virtual_calls @ 0x1041bbf8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_query_timing(CaptureSequenceCtrl *param_1,uint *param_2,uint32_t *param_3,uint32_t *param_4)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar2))[32].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar2))[32].adj,1,param_3,param_4);
  iVar2 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar2))[31].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar2))[31].adj);
  iVar2 = *(int *)(param_1->base.service_b8 + 4);
  uVar1 = (((vtbl_entry*)(iVar2))[34].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar2))[34].adj,1);
  *param_3 = uVar1;
  iVar2 = *(int *)(param_1->base.service_b8 + 4);
  uVar1 = (((vtbl_entry*)(iVar2))[34].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar2))[34].adj,0);
  *param_4 = uVar1;
  iVar2 = *(int *)(param_1->base.service_b8 + 4);
  iVar2 = (((vtbl_entry*)(iVar2))[33].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar2))[33].adj);
  *param_2 = (uint)(iVar2 != 0);
  iVar2 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar2))[32].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar2))[32].adj,0);
  return;
}

/* @k10d invoke_virtual_slot_28 @ 0x1041bcae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_vslot28_start(CaptureSequenceCtrl *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[35].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[35].adj);
  return;
}

/* @k10d invoke_virtual_slot_29 @ 0x1041bccc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_vslot29_stop(CaptureSequenceCtrl *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[36].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[36].adj);
  return;
}

/* @k10d call_virtual_slots_with_flags @ 0x1041bcea
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Invokes two virtual methods on an object via a vtable pointer, passing 1 and 0 as
 *   arguments, and stores the return values in two output pointers.
 * summary:
 *   The function retrieves a vtable pointer from an object structure at offset 0x2c. It
 *   performs two virtual calls using the Cfront idiom, targeting the same vtable slot
 *   (offset 0x114) but with different integer arguments (1 and 0). The results of these
 *   calls are written to the memory locations pointed to by param_2 and param_3
 *   respectively. No specific camera subsystem behavior is evident from the mechanical
 *   structure alone.
 * @end */

void capture_seq_ctrl_query_flags(CaptureSequenceCtrl *param_1,uint32_t *param_2,uint32_t *param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1->base.service_b8 + 4);
  uVar1 = (((vtbl_entry*)(iVar2))[34].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar2))[34].adj,1,param_3);
  *param_2 = uVar1;
  iVar2 = *(int *)(param_1->base.service_b8 + 4);
  uVar1 = (((vtbl_entry*)(iVar2))[34].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar2))[34].adj,0);
  *param_3 = uVar1;
  return;
}

/* @k10d invoke_virtual_slot_two_1041bd2e @ 0x1041bd2e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_vslot_notify(CaptureSequenceCtrl *param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[33].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[33].adj);
  return;
}

/* @k10d FUN_1041bd4c @ 0x1041bd4c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 097_display_spi_state (address-natural: after invoke_virtual_slot_two_1041bd2e 0x1041bd2e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void capture_seq_ctrl_set_flag_c0(int param_1)

{
  *(uint8_t *)(param_1 + 0xa1) = 1;
  return;
}

/* @k10d call_single_helper_1041bd54 @ 0x1041bd54
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   The function consists solely of a call to set_state_two_and_clear_flag with no
 *   arguments and no return value handling. No other operations, memory accesses, or state
 *   changes are visible in the pseudocode. The role of the callee is unknown, so the
 *   wrapper's specific purpose cannot be determined beyond forwarding the call.
 * @end */

void capture_seq_ctrl_vslot_release(uint32_t param_x0)
{
  capture_seq_ctrl_reset_state_two((uint32_t)param_x0);
  return;
}

/* @k10d initialize_capture_state_flags @ 0x1041bd62
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Sets the first five bytes of a state structure to 1 and the fourth word at offset 8 to
 *   0.
 * summary:
 *   The function writes a fixed pattern to the memory pointed to by param_2: bytes 0-4 are
 *   set to 1, and the 32-bit value at offset 8 is set to 0. It is called by
 *   execute_capture_sequence, suggesting it initializes a capture-related state or flag
 *   structure before the capture sequence begins. No other callees are present.
 * @end */

void capture_seq_ctrl_init_slot_flags(void *param_1,uint8_t *param_2)

{
  *param_2 = 1;
  param_2[1] = 1;
  param_2[2] = 1;
  param_2[3] = 1;
  param_2[4] = 1;
  *(uint32_t *)(param_2 + 8) = 0;
  return;
}

/* @k10d execute_capture_sequence @ 0x1041bd7e
 * name: verified (structural evidence: emulator: task 7; its startup must finish for the mode menu to work)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Capture task (task 7) one-shot sequence: drives the companion handshake (0x10506c62)
 *   and serial channel 2, runs the exposure/readout steps, and on completion raises mode
 *   event 0xd0000b (which unblocks the mode event loop at boot).
 * summary:
 *   VERIFIED: emulator: task 7; its startup must finish for the mode menu to work
 * @end */

/* WARNING: Instruction at (ram,0x1041c72e) overlaps instruction at (ram,0x1041c72c)
    */

uint32_t capture_seq_ctrl_exec_capture(CaptureSequenceCtrl *param_1)

{
  char cVar1;
  uint8_t *puVar2;
  char cVar8;
  void *pvVar3;
  uint32_t uVar4;
  int *piVar5;
  uint uVar6;
  short sVar7;
  int iVar9;
  uint32_t uVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  uint8_t *puVar14;
  bool bVar15;
  /* stock frame offsets 0x44..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_44[4];
    uint8_t pad_0_[20];
    int iStack_2c;
    uint8_t pad_1_[30];
    short sStack_a;
  } frame_;
  puVar14 = frame_.auStack_44;
  disp_chan_rdy_disable_irq(param_1->base.spi_ctx);
  capture_seq_ctrl_wait_flag_a_bit0(param_1);
  release_object_at_offset_four_10501766(param_1->base.sensor_sync_ctx);
  capture_seq_ctrl_release_resource(param_1);
  aeev_set_irq_enable_bit(param_1->base.irq_dispatcher,-0x7fffffe6,0);
  iVar12 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar12))[10].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[10].adj,1);
  signal_twai_flag_object(param_1->base.spi_ctx);
  iVar12 = query_object_property_slot3(param_1->base.spi_ctx);
  bVar15 = iVar12 == 0;
  cVar8 = read_sysparam_byte((uint8_t *)param_1->base.sysparam_store);
  iVar12 = *(int *)param_1->base.event_observer;
  iVar12 = (((vtbl_entry*)(iVar12))[2].fn)
                     ((int)param_1->base.event_observer + (int)((vtbl_entry*)(iVar12))[2].adj,0xd00002,0);
  if (iVar12 == 0) {
    param_1->base.suspend_flag = 1;
  }
  else {
    param_1->base.seq_ctx = iVar12;
    iVar12 = *(int *)(iVar12 + 0xf4);
    param_1->field_0xf4 = iVar12;
    if (*(char *)(iVar12 + 0x40) != '\0') {
      append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d348/*ROM*/,2);
      iVar12 = param_1->field_0xf4;
      iVar13 = *(int *)(param_1->base.service_b8 + 4);
      pvVar3 = (void *)(((vtbl_entry*)(iVar13))[37].fn)
                                 (param_1->base.service_b8 + (int)((vtbl_entry*)(iVar13))[37].adj);
      parse_and_store_buffered_records(iVar12,pvVar3,1,2);
      append_newline_to_buffer(param_1->field_0xf4,2);
      append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d358/*ROM*/,2);
      iVar12 = param_1->field_0xf4;
      iVar13 = *(int *)(param_1->base.service_b8 + 4);
      pvVar3 = (void *)(((vtbl_entry*)(iVar13))[39].fn)
                                 (param_1->base.service_b8 + (int)((vtbl_entry*)(iVar13))[39].adj);
      parse_and_store_buffered_records(iVar12,pvVar3,1,2);
      append_newline_to_buffer(param_1->field_0xf4,2);
      append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d364/*ROM*/,2);
      uVar10 = param_1->field_0xf4;
      iVar12 = *(int *)(param_1->base.service_b8 + 4);
      uVar4 = (((vtbl_entry*)(iVar12))[34].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[34].adj,1)
      ;
      copy_stream_bytes_into_struct(uVar10,(void*)(uVar4),1,(void *)2);
      uVar10 = param_1->field_0xf4;
      iVar12 = *(int *)(param_1->base.service_b8 + 4);
      uVar4 = (((vtbl_entry*)(iVar12))[34].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[34].adj,0)
      ;
      copy_stream_bytes_into_struct(uVar10,(void*)(uVar4),1,(void *)2);
      append_newline_to_buffer(param_1->field_0xf4,2);
    }
    capture_seq_ctrl_init_slot_flags(param_1,(void*)(&param_1->base.slot_a));
    (((vtbl_entry*)(param_1->base.subsystem.vtable))[28].fn)
              ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[28].adj,
               param_1->base.seq_ctx + 0x60,0);
    iVar12 = playback_disp_state_ctrl_wait_sync((PlaybackDispStateCtrl *)param_1);
    if (iVar12 == 0) {
      param_1->field_0xa6 = 0;
      param_1->field_0xa7 = 0;
      piVar5 = (int *)param_1->base.event_observer;
      if (param_1->field_0xa0 == '\0') {
        (((vtbl_entry*)(*piVar5))[2].fn)((int)piVar5 + (int)((vtbl_entry*)(*piVar5))[2].adj,0xd00005,0);
      }
      else {
        (((vtbl_entry*)(*piVar5))[2].fn)((int)piVar5 + (int)((vtbl_entry*)(*piVar5))[2].adj,0xd00009,0);
        param_1->field_0xa0 = 0;
      }
    }
    pvVar3 = (void *)(uintptr_t)param_1->base.singleton_1051d40e;
    uVar6 = read_bounded_array_element_1051d696(pvVar3,0);
    update_camera_state_flags(pvVar3,0,uVar6 & 0xfffd);
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    (((vtbl_entry*)(iVar12))[5].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[5].adj,0);
    capture_seq_ctrl_send_capture_params(param_1);
    capture_seq_ctrl_invoke_vmethod_batch(param_1);
    query_four_virtual_properties(param_1);
    capture_seq_ctrl_build_status_pkt(param_1,0);
    build_capture_status_packet_10420374(param_1,0,param_1->base.seq_ctx);
    capture_seq_ctrl_classify_quality(param_1,param_1->base.seq_ctx);
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    iVar12 = (((vtbl_entry*)(iVar12))[38].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[38].adj);
    if (iVar12 == 0) {
      uVar6 = *(uint *)(param_1->base.seq_ctx + 0x18);
      iVar12 = param_1->base.seq_ctx;
      iVar13 = 0x1c;
    }
    else {
      uVar6 = *(uint *)(param_1->base.seq_ctx + 0x1c);
      iVar12 = param_1->base.seq_ctx;
      iVar13 = 0x18;
    }
    capture_seq_ctrl_send_exposure_offsets(param_1,uVar6,*(uint *)(iVar13 + iVar12));
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    (((vtbl_entry*)(iVar12))[8].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[8].adj,0);
  }
  wait_cpucom_line_clear_10501778(param_1->base.sensor_sync_ctx);
  iVar12 = *(int *)param_1->base.event_observer;
  (((vtbl_entry*)(iVar12))[2].fn)((int)param_1->base.event_observer + (int)((vtbl_entry*)(iVar12))[2].adj,0xd00003,0)
  ;
  iVar12 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar12))[12].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[12].adj);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  param_1->state_flag_98 = 1;
  spc_release_object_at_offset_0x18_10506c1e(param_1->base.spi_ctx);
  if (param_1->base.suspend_flag == '\0') {
    console_trace_exit_noop(0);
    frame_.sStack_a = 0;
    sVar7 = call_kernel_with_zero_arg();
    __trap_get_entry_status_word((int)sVar7,&frame_.sStack_a);
    sVar7 = call_kernel_with_zero_arg();
    __trap_set_timer_channel_value((int)sVar7,6);
    param_1->base.active_job = param_1->base.seq_ctx;
    puVar2 = (void*)(&param_1->base.slot_b);
    capture_seq_ctrl_init_slot_flags(param_1,puVar2);
    param_1->base.seq_ctx = 0;
    piVar5 = (int *)param_1->base.active_job;
    puVar14[3] = 0;
    configure_sensor_readout_channels((int)param_1,0,piVar5,puVar2,puVar14[3]);
    spc_empty_stub_10506c30((uint32_t)(param_1->base.spi_ctx));
    call_helper_with_global_arg(param_1->base.sensor_sync_ctx);
    if ((bVar15) || (cVar8 != '\0')) {
      param_1->field_0xc0 = 0;
      param_1->field_0xbc = 2;
      rtos_alarm_start((RtosAlarm *)(&param_1->alarm),0xc);
    }
    param_1->state_flag_98 = 0;
    iVar12 = param_1->base.active_job;
    uVar6 = compute_scaled_value(param_1);
    *(uint *)(iVar12 + 0x48) = uVar6;
    if (*(char *)(param_1->field_0xf4 + 0x40) != '\0') {
      append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d374/*ROM*/,0);
      copy_stream_bytes_into_struct(param_1->field_0xf4,(void*)(param_1->field_0x9c),1,0);
      append_newline_to_buffer(param_1->field_0xf4,0);
    }
    param_1->field_0x9c = 0;
    iVar12 = *(int *)param_1->base.event_observer;
    (((vtbl_entry*)(iVar12))[2].fn)
              ((int)param_1->base.event_observer + (int)((vtbl_entry*)(iVar12))[2].adj,0xd00004,0);
    pvVar3 = (void *)(uintptr_t)param_1->base.singleton_1051d40e;
    uVar6 = read_bounded_array_element_1051d696(pvVar3,0);
    update_camera_state_flags(pvVar3,0,uVar6 & 0xffff | 2);
    (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
              ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
    if ((bVar15) || (cVar8 != '\0')) {
      cVar1 = param_1->field_0xc0;
      while (cVar1 == '\0') {
        (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
                  ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
        cVar1 = param_1->field_0xc0;
      }
    }
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    (((vtbl_entry*)(iVar12))[9].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[9].adj,0);
    playback_disp_state_ctrl_clear_sync((PlaybackDispStateCtrl *)param_1);
    capture_seq_ctrl_clear_flag_b_bit0(param_1);
    init_capture_state_block(param_1,param_1->base.active_job,puVar2);
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    (((vtbl_entry*)(iVar12))[5].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[5].adj,1);
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    (((vtbl_entry*)(iVar12))[6].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[6].adj,1);
    (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
              ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
    capture_seq_ctrl_clear_flag_a_bit1(param_1);
    if ((bVar15) || (cVar8 != '\0')) {
      param_1->field_0xbc = 1;
      rtos_alarm_start((RtosAlarm *)(&param_1->alarm),0x19);
    }
    piVar5 = (int *)param_1->base.active_job;
    puVar14[3] = 0;
    configure_sensor_readout_channels((int)param_1,1,piVar5,puVar2,puVar14[3]);
    capture_seq_ctrl_build_status_pkt(param_1,1);
    build_capture_status_packet_10420374(param_1,1,param_1->base.active_job);
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    iVar12 = (((vtbl_entry*)(iVar12))[38].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[38].adj);
    if (iVar12 == 0) {
      uVar6 = *(uint *)(param_1->base.active_job + 0x24);
      iVar12 = param_1->base.active_job;
      iVar13 = 0x20;
    }
    else {
      uVar6 = *(uint *)(param_1->base.active_job + 0x20);
      iVar12 = param_1->base.active_job;
      iVar13 = 0x24;
    }
    capture_seq_ctrl_send_exposure_offsets(param_1,uVar6,*(uint *)(iVar13 + iVar12));
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    (((vtbl_entry*)(iVar12))[8].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[8].adj,1);
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    (((vtbl_entry*)(iVar12))[9].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[9].adj,1);
    if ((bVar15) || (cVar8 != '\0')) {
      capture_seq_ctrl_wait_flag_a_bit1(param_1);
    }
    spc_empty_stub_10506c32((uint32_t)(param_1->base.spi_ctx));
    release_object_at_offset_four_105017ac(param_1->base.sensor_sync_ctx);
    sVar7 = call_kernel_with_zero_arg();
    __trap_set_timer_channel_value((int)sVar7,(int)frame_.sStack_a);
    (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
              ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
    capture_seq_ctrl_clear_flag_a_bit0(param_1);
    param_1->field_0xbc = 0;
    rtos_alarm_start((RtosAlarm *)(&param_1->alarm),0x1e);
    console_trace_enter_noop(0);
    release_capture_resources(param_1);
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    (((vtbl_entry*)(iVar12))[7].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[7].adj);
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    (((vtbl_entry*)(iVar12))[10].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[10].adj,0);
    iVar12 = *(int *)param_1->base.event_observer;
    (((vtbl_entry*)(iVar12))[2].fn)
              ((int)param_1->base.event_observer + (int)((vtbl_entry*)(iVar12))[2].adj,0xd00006,0);
    spc_empty_stub_10506c34((uint32_t)(param_1->base.spi_ctx));
    wait_cpucom_line_clear_105017be(param_1->base.sensor_sync_ctx);
    disp_chan_release_and_rst_low(param_1->base.spi_ctx);
    clear_twai_flag(param_1->base.spi_ctx);
    iVar12 = *(int *)param_1->base.event_observer;
    (((vtbl_entry*)(iVar12))[2].fn)
              ((int)param_1->base.event_observer + (int)((vtbl_entry*)(iVar12))[2].adj,0xd0000c,0);
    if (*(char *)(param_1->field_0xf4 + 0x40) != '\0') {
      append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d380/*ROM*/,0);
      iVar12 = *(int *)(param_1->base.service_b8 + 4);
      iVar12 = (((vtbl_entry*)(iVar12))[45].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[45].adj);
      iVar13 = 0;
      frame_.iStack_2c = 4;
      iVar11 = 0;
      iVar9 = 4;
      do {
        copy_stream_bytes_into_struct(param_1->field_0xf4,(void*)(iVar13),1,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(*(uint32_t *)(iVar12 + iVar11)),1,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(*(uint32_t *)(iVar12 + iVar9)),1,0);
        append_newline_to_buffer(param_1->field_0xf4,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(iVar13 + 1),1,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(*(uint32_t *)(iVar12 + iVar11 + 8)),1,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(*(uint32_t *)(iVar12 + iVar9 + 8)),1,0);
        append_newline_to_buffer(param_1->field_0xf4,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(iVar13 + 2),1,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(*(uint32_t *)(iVar12 + iVar11 + 0x10)),1,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(*(uint32_t *)(iVar12 + iVar9 + 0x10)),1,0);
        append_newline_to_buffer(param_1->field_0xf4,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(iVar13 + 3),1,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(*(uint32_t *)(iVar12 + iVar11 + 0x18)),1,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(*(uint32_t *)(iVar12 + iVar9 + 0x18)),1,0);
        append_newline_to_buffer(param_1->field_0xf4,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(iVar13 + 4),1,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(*(uint32_t *)(iVar12 + iVar11 + 0x20)),1,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(char *)(*(uint32_t *)(iVar12 + iVar9 + 0x20)),1,0);
        append_newline_to_buffer(param_1->field_0xf4,0);
        iVar13 = iVar13 + 5;
        iVar9 = iVar9 + 0x28;
        iVar11 = iVar11 + 0x28;
        frame_.iStack_2c = frame_.iStack_2c + -1;
      } while (-1 < frame_.iStack_2c);
    }
    aeev_set_irq_mask_by_channel(param_1->base.irq_dispatcher,-0x7fffffe6,0);
    uVar4 = 1;
  }
  else {
    param_1->state_flag_98 = 0;
    spc_release_object_at_offset_0x18_10506c0c(param_1->base.spi_ctx);
    aeev_set_irq_mask_by_channel(param_1->base.irq_dispatcher,-0x7fffffe6,0);
    iVar12 = *(int *)(param_1->base.service_b8 + 4);
    (((vtbl_entry*)(iVar12))[11].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar12))[11].adj);
    iVar12 = *(int *)param_1->base.event_observer;
    (((vtbl_entry*)(iVar12))[2].fn)
              ((int)param_1->base.event_observer + (int)((vtbl_entry*)(iVar12))[2].adj,0xd0000b,0);
    param_1->base.suspend_flag = 0;
    uVar4 = 0;
  }
  return uVar4;
}

/* @k10d execute_two_phase_state_transition @ 0x1041c7b4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Performs a complex two-stage state transition on an object, involving virtual calls,
 *   flag updates, and helper function sequences.
 * summary:
 *   The function manipulates an object structure (param_1) by calling virtual methods on
 *   sub-objects at offsets 0xb and 0x14. It appears to execute a sequence of operations in
 *   two distinct phases (indicated by the repeated patterns with different parameters and
 *   offsets), updating internal state flags and calling various helper functions like
 *   initialize_capture_state_flags and configure_sensor_readout_channels. The code includes
 *   logic for calculating values based on object fields and conditionally executing loops.
 * @end */

void capture_seq_ctrl_exec_two_phase(CaptureSequenceCtrl *param_1)

{
  uint8_t *puVar1;
  uint uVar2;
  uint32_t uVar3;
  short sVar4;
  int *piVar5;
  void *pvVar6;
  int iVar7;
  int iVar8;
  uint8_t *puVar9;
  /* stock frame offsets 0x44..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_44[4];
    uint8_t pad_0_[54];
    short sStack_a;
  } frame_;
  puVar9 = frame_.auStack_44;
  pvVar6 = (void *)(uintptr_t)param_1->base.singleton_1051d40e;
  uVar2 = read_bounded_array_element_1051d696(pvVar6,0x18);
  update_camera_state_flags(pvVar6,0x18,uVar2 & 0xffff | 4);
  capture_seq_ctrl_release_resource(param_1);
  aeev_set_irq_enable_bit(param_1->base.irq_dispatcher,-0x7fffffe6,0);
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar7))[10].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[10].adj,1);
  iVar7 = *(int *)param_1->base.event_observer;
  uVar3 = (((vtbl_entry*)(iVar7))[2].fn)
                    ((int)param_1->base.event_observer + (int)((vtbl_entry*)(iVar7))[2].adj,0xd0000a,0);
  param_1->base.seq_ctx = uVar3;
  capture_seq_ctrl_init_slot_flags(param_1,(void*)(&param_1->base.slot_a));
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[28].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[28].adj,
             param_1->base.seq_ctx + 0x60,1);
  iVar7 = playback_disp_state_ctrl_wait_sync((PlaybackDispStateCtrl *)param_1);
  if (iVar7 == 0) {
    param_1->field_0xa6 = 0;
    param_1->field_0xa7 = 0;
    iVar7 = *(int *)param_1->base.event_observer;
    (((vtbl_entry*)(iVar7))[2].fn)((int)param_1->base.event_observer + (int)((vtbl_entry*)(iVar7))[2].adj,0xd00005,0)
    ;
  }
  pvVar6 = (void *)(uintptr_t)param_1->base.singleton_1051d40e;
  uVar2 = read_bounded_array_element_1051d696(pvVar6,0);
  update_camera_state_flags(pvVar6,0,uVar2 & 0xfffd);
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar7))[5].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[5].adj,0);
#ifdef K10D_CUSTOM_LVGL_LUA
  /* Cold silent closed-shutter dark capture (Task 7 flag 0x80) needs the exact same
   * CCD Front-End + NuCORE AFE initialization that normal capture runs before readout,
   * but only once per boot (subsequent Live View frames already have PRIME CCD-FE warm,
   * matching Stock 1.31's post-capture dark-frame path). */
  {
    extern int  k10d_shooting_fe_is_warm(void);
    extern void k10d_shooting_mark_fe_warm(void);
    if (!k10d_shooting_fe_is_warm()) {
      capture_seq_ctrl_send_capture_params(param_1);
      capture_seq_ctrl_invoke_vmethod_batch(param_1);
      query_four_virtual_properties(param_1);
      k10d_shooting_mark_fe_warm();
    }
  }
#endif
  capture_seq_ctrl_build_status_pkt(param_1,0);
  build_capture_status_packet_10420374(param_1,0,param_1->base.seq_ctx);
#ifdef K10D_CUSTOM_LVGL_LUA
  capture_seq_ctrl_classify_quality(param_1,param_1->base.seq_ctx);
#endif
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  iVar7 = (((vtbl_entry*)(iVar7))[38].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[38].adj);
  if (iVar7 == 0) {
    uVar2 = *(uint *)(param_1->base.seq_ctx + 0x18);
    iVar7 = param_1->base.seq_ctx;
    iVar8 = 0x1c;
  }
  else {
    uVar2 = *(uint *)(param_1->base.seq_ctx + 0x1c);
    iVar7 = param_1->base.seq_ctx;
    iVar8 = 0x18;
  }
  capture_seq_ctrl_send_exposure_offsets(param_1,uVar2,*(uint *)(iVar8 + iVar7));
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar7))[8].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[8].adj,0);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  iVar7 = *(int *)param_1->base.event_observer;
  (((vtbl_entry*)(iVar7))[2].fn)((int)param_1->base.event_observer + (int)((vtbl_entry*)(iVar7))[2].adj,0xd00007,0);
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar7))[12].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[12].adj);
  frame_.sStack_a = 0;
  sVar4 = call_kernel_with_zero_arg();
  __trap_get_entry_status_word((int)sVar4,&frame_.sStack_a);
  sVar4 = call_kernel_with_zero_arg();
  __trap_set_timer_channel_value((int)sVar4,6);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  iVar7 = (int)((uint)(*(int *)(param_1->base.seq_ctx + 0x48) << 3) / 10) >> 5;
  param_1->field_0xa1 = 0;
  check_kernel_call_success_10459fea((int)((uint)(*(int *)(param_1->base.seq_ctx + 0x48) << 3) / 10) & 0x1f);
  if ((iVar7 != 0) && (iVar8 = 0, iVar7 != 0)) {
    do {
      if (param_1->field_0xa1 != '\0') break;
      check_kernel_call_success_10459fea(0x20);
      iVar8 = iVar8 + 1;
    } while (iVar8 < iVar7);
  }
  console_trace_exit_noop(0);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  param_1->base.active_job = param_1->base.seq_ctx;
  puVar1 = (void*)(&param_1->base.slot_b);
  capture_seq_ctrl_init_slot_flags(param_1,puVar1);
  param_1->base.seq_ctx = 0;
  piVar5 = (int *)param_1->base.active_job;
  puVar9[3] = 1;
  configure_sensor_readout_channels((int)param_1,0,piVar5,puVar1,puVar9[3]);
  iVar7 = *(int *)param_1->base.event_observer;
  (((vtbl_entry*)(iVar7))[2].fn)((int)param_1->base.event_observer + (int)((vtbl_entry*)(iVar7))[2].adj,0xd00008,0);
  pvVar6 = (void *)(uintptr_t)param_1->base.singleton_1051d40e;
  uVar2 = read_bounded_array_element_1051d696(pvVar6,0);
  update_camera_state_flags(pvVar6,0,uVar2 & 0xffff | 2);
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar7))[9].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[9].adj,0);
  playback_disp_state_ctrl_clear_sync((PlaybackDispStateCtrl *)param_1);
  capture_seq_ctrl_clear_flag_b_bit0(param_1);
  init_capture_state_block(param_1,param_1->base.active_job,puVar1);
  param_1->field_0xa0 = 1;
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar7))[5].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[5].adj,1);
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar7))[6].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[6].adj,1);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  piVar5 = (int *)param_1->base.active_job;
  puVar9[3] = 1;
  configure_sensor_readout_channels((int)param_1,1,piVar5,puVar1,puVar9[3]);
  capture_seq_ctrl_build_status_pkt(param_1,1);
  build_capture_status_packet_10420374(param_1,1,param_1->base.active_job);
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  iVar7 = (((vtbl_entry*)(iVar7))[38].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[38].adj);
  if (iVar7 == 0) {
    uVar2 = *(uint *)(param_1->base.active_job + 0x24);
    iVar7 = param_1->base.active_job;
    iVar8 = 0x20;
  }
  else {
    uVar2 = *(uint *)(param_1->base.active_job + 0x20);
    iVar7 = param_1->base.active_job;
    iVar8 = 0x24;
  }
  capture_seq_ctrl_send_exposure_offsets(param_1,uVar2,*(uint *)(iVar8 + iVar7));
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar7))[8].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[8].adj,1);
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar7))[9].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[9].adj,1);
  sVar4 = call_kernel_with_zero_arg();
  __trap_set_timer_channel_value((int)sVar4,(int)frame_.sStack_a);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  console_trace_enter_noop(0);
  release_capture_resources(param_1);
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar7))[7].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[7].adj);
  iVar7 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar7))[10].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar7))[10].adj,0);
  aeev_set_irq_mask_by_channel(param_1->base.irq_dispatcher,-0x7fffffe6,0);
  pvVar6 = (void *)(uintptr_t)param_1->base.singleton_1051d40e;
  uVar2 = read_bounded_array_element_1051d696(pvVar6,0x18);
  update_camera_state_flags(pvVar6,0x18,uVar2 & 0xfffb);
  return;
}

/* @k10d run_exposure_sequence_1041cd02 @ 0x1041cd02
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Executes a multi-stage exposure sequence by toggling virtual device states and updating
 *   timing parameters.
 * summary:
 *   The function orchestrates a complex state machine, likely for a camera exposure or
 *   sensor readout cycle. It calls a series of helper functions (e.g.,
 *   release_capture_resource, populate_and_send_four_property_structs) and performs virtual
 *   method calls on an object at param_1[0xb] to set various flags (0/1) at different
 *   vtable offsets. It also updates fields in a structure at param_1[0x1d] with values
 *   derived from param_1[0x39] and param_1[0x3a] via functions at 0x10456ed6 and
 *   0x10456ee6, and conditionally updates a UI or status object at param_1[0x3d].
 * @end */

void capture_seq_ctrl_run_exposure(CaptureSequenceCtrl *param_1)

{
  int iVar1;
  short sVar3;
  uint32_t uVar2;
  uint uVar4;
  uint32_t uVar5;
  int iVar6;
  short sStack_a;
  
  param_1->field_0xf4 = *(uint32_t *)(param_1->base.pending_cmd + 0x50);
  capture_seq_ctrl_release_resource(param_1);
  aeev_set_irq_enable_bit(param_1->base.irq_dispatcher,-0x7fffffe6,0);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[10].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[10].adj,1);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[5].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[5].adj,0);
  capture_seq_ctrl_init_slot_flags(param_1,(void*)(&param_1->base.slot_a));
  capture_seq_ctrl_send_property_structs(param_1);
  capture_seq_ctrl_invoke_vmethod_batch(param_1);
  query_four_virtual_properties(param_1);
  capture_seq_ctrl_build_status_pkt(param_1,0);
  build_and_send_two_property_packets(param_1,0,(uint32_t *)param_1->base.pending_cmd);
  capture_seq_ctrl_classify_and_dispatch(param_1,param_1->base.pending_cmd);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  iVar1 = (((vtbl_entry*)(iVar1))[38].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[38].adj);
  if (iVar1 == 0) {
    uVar4 = *(uint *)(param_1->base.pending_cmd + 0x1c);
    iVar1 = param_1->base.pending_cmd;
    iVar6 = 0x20;
  }
  else {
    uVar4 = *(uint *)(param_1->base.pending_cmd + 0x20);
    iVar1 = param_1->base.pending_cmd;
    iVar6 = 0x1c;
  }
  capture_seq_ctrl_send_exposure_offsets(param_1,uVar4,*(uint *)(iVar6 + iVar1));
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[8].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[8].adj,0);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[12].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[12].adj);
  sStack_a = 0;
  sVar3 = call_kernel_with_zero_arg();
  __trap_get_entry_status_word((int)sVar3,&sStack_a);
  sVar3 = call_kernel_with_zero_arg();
  __trap_set_timer_channel_value((int)sVar3,6);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  check_kernel_call_success_10459fea(*(uint32_t *)(param_1->base.pending_cmd + 0x18));
  console_trace_exit_noop(0);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  configure_timer_channel_pair(param_1,0);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[9].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[9].adj,0);
  capture_seq_ctrl_clear_flag_b_bit0(param_1);
  *(uint8_t *)(param_1->base.pending_cmd + 0x2c) = 1;
  configure_timer_channels(param_1);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[5].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[5].adj,1);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[6].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[6].adj,1);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  configure_timer_channel_pair(param_1,1);
  capture_seq_ctrl_build_status_pkt(param_1,1);
  build_and_send_two_property_packets(param_1,1,(uint32_t *)param_1->base.pending_cmd);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  iVar1 = (((vtbl_entry*)(iVar1))[38].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[38].adj);
  if (iVar1 == 0) {
    uVar4 = *(uint *)(param_1->base.pending_cmd + 0x28);
    iVar1 = param_1->base.pending_cmd;
    iVar6 = 0x24;
  }
  else {
    uVar4 = *(uint *)(param_1->base.pending_cmd + 0x24);
    iVar1 = param_1->base.pending_cmd;
    iVar6 = 0x28;
  }
  capture_seq_ctrl_send_exposure_offsets(param_1,uVar4,*(uint *)(iVar6 + iVar1));
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[8].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[8].adj,1);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[9].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[9].adj,1);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  iVar1 = param_1->base.pending_cmd;
  uVar2 = prime_ccd_ch_reg_34_6ed6((int *)(param_1->ccd_chan_7c));
  *(uint32_t *)(iVar1 + 0x30) = uVar2;
  iVar1 = param_1->base.pending_cmd;
  uVar2 = prime_ccd_ch_reg_34_6ed6((int *)(param_1->ccd_chan_80));
  *(uint32_t *)(iVar1 + 0x34) = uVar2;
  iVar1 = param_1->base.pending_cmd;
  uVar2 = prime_ccd_ch_reg_38_6ee6((int *)(param_1->ccd_chan_7c));
  *(uint32_t *)(iVar1 + 0x40) = uVar2;
  iVar1 = param_1->base.pending_cmd;
  uVar2 = prime_ccd_ch_reg_38_6ee6((int *)(param_1->ccd_chan_80));
  *(uint32_t *)(iVar1 + 0x44) = uVar2;
  if ((param_1->field_0xf4 != 0) && (*(char *)(param_1->field_0xf4 + 0x40) != '\0')) {
    append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d38c/*ROM*/,0);
    uVar5 = param_1->field_0xf4;
    uVar2 = prime_ccd_ch_reg_34_6ed6((int *)(param_1->ccd_chan_7c));
    copy_stream_bytes_into_struct(uVar5,(void*)(uVar2),1,0);
    uVar5 = param_1->field_0xf4;
    uVar2 = prime_ccd_ch_reg_38_6ee6((int *)(param_1->ccd_chan_7c));
    copy_stream_bytes_into_struct(uVar5,(void*)(uVar2),1,0);
    append_newline_to_buffer(param_1->field_0xf4,0);
    append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d3a0/*ROM*/,0);
    uVar5 = param_1->field_0xf4;
    uVar2 = prime_ccd_ch_reg_34_6ed6((int *)(param_1->ccd_chan_80));
    copy_stream_bytes_into_struct(uVar5,(void*)(uVar2),1,0);
    uVar5 = param_1->field_0xf4;
    uVar2 = prime_ccd_ch_reg_38_6ee6((int *)(param_1->ccd_chan_80));
    copy_stream_bytes_into_struct(uVar5,(void*)(uVar2),1,0);
    append_newline_to_buffer(param_1->field_0xf4,0);
  }
  console_trace_enter_noop(0);
  release_capture_resources(param_1);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[7].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[7].adj);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[10].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[10].adj,0);
  (((vtbl_entry*)(param_1->base.subsystem.vtable))[26].fn)
            ((int)&param_1->base.subsystem.vtable + (int)((vtbl_entry*)(param_1->base.subsystem.vtable))[26].adj,0);
  iVar1 = param_1->base.pending_cmd;
  uVar2 = prime_ccd_ch_reg_34_6ed6((int *)(param_1->ccd_chan_7c));
  *(uint32_t *)(iVar1 + 0x38) = uVar2;
  iVar1 = param_1->base.pending_cmd;
  uVar2 = prime_ccd_ch_reg_34_6ed6((int *)(param_1->ccd_chan_80));
  *(uint32_t *)(iVar1 + 0x3c) = uVar2;
  iVar1 = param_1->base.pending_cmd;
  uVar2 = prime_ccd_ch_reg_38_6ee6((int *)(param_1->ccd_chan_7c));
  *(uint32_t *)(iVar1 + 0x48) = uVar2;
  iVar1 = param_1->base.pending_cmd;
  uVar2 = prime_ccd_ch_reg_38_6ee6((int *)(param_1->ccd_chan_80));
  *(uint32_t *)(iVar1 + 0x4c) = uVar2;
  capture_seq_ctrl_set_flag_b_bit0(param_1);
  if ((param_1->field_0xf4 != 0) && (*(char *)(param_1->field_0xf4 + 0x40) != '\0')) {
    append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d3b4/*ROM*/,0);
    uVar5 = param_1->field_0xf4;
    uVar2 = prime_ccd_ch_reg_34_6ed6((int *)(param_1->ccd_chan_7c));
    copy_stream_bytes_into_struct(uVar5,(void*)(uVar2),1,0);
    uVar5 = param_1->field_0xf4;
    uVar2 = prime_ccd_ch_reg_38_6ee6((int *)(param_1->ccd_chan_7c));
    copy_stream_bytes_into_struct(uVar5,(void*)(uVar2),1,0);
    append_newline_to_buffer(param_1->field_0xf4,0);
    append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d3c8/*ROM*/,0);
    uVar5 = param_1->field_0xf4;
    uVar2 = prime_ccd_ch_reg_34_6ed6((int *)(param_1->ccd_chan_80));
    copy_stream_bytes_into_struct(uVar5,(void*)(uVar2),1,0);
    uVar5 = param_1->field_0xf4;
    uVar2 = prime_ccd_ch_reg_38_6ee6((int *)(param_1->ccd_chan_80));
    copy_stream_bytes_into_struct(uVar5,(void*)(uVar2),1,0);
    append_newline_to_buffer(param_1->field_0xf4,0);
  }
  sVar3 = call_kernel_with_zero_arg();
  __trap_set_timer_channel_value((int)sVar3,(int)sStack_a);
  aeev_set_irq_mask_by_channel(param_1->base.irq_dispatcher,-0x7fffffe6,0);
  iVar1 = *(int *)param_1->base.event_observer;
  (((vtbl_entry*)(iVar1))[2].fn)((int)param_1->base.event_observer + (int)((vtbl_entry*)(iVar1))[2].adj,0xd00010,0);
  return;
}

/* @k10d invoke_two_virtual_methods_and_update_flags @ 0x1041d30e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calls two virtual methods on an object referenced by param_1, then updates a flag field
 *   via two helper calls.
 * summary:
 *   The function retrieves a pointer from param_1+0x2c, then calls virtual slots at offsets
 *   0x2c and 0x34 on the object at that pointer+4, passing a this-adjusted pointer and 0.
 *   It then reads a pointer from param_1+0x44, calls read_bounded_array_element_1051d696
 *   with that pointer and 0, and passes the result (masked with 0xfffd) to
 *   update_camera_state_flags along with the pointer and 0. The callees are not named, so
 *   the specific subsystem is unknown.
 * @end */

void capture_seq_ctrl_update_capture_flags(CaptureSequenceCtrl *param_1)

{
  uint uVar1;
  void *pvVar2;
  int iVar3;
  
  iVar3 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar3))[5].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar3))[5].adj,0);
  iVar3 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar3))[6].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar3))[6].adj,0);
  pvVar2 = (void *)(uintptr_t)param_1->base.singleton_1051d40e;
  uVar1 = read_bounded_array_element_1051d696(pvVar2,0);
  update_camera_state_flags(pvVar2,0,uVar1 & 0xfffd);
  return;
}

/* @k10d accumulate_and_flush_sensor_offsets @ 0x1041d370
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1041d384) overlaps instruction at (ram,0x1041d382)
    */

void capture_seq_ctrl_flush_sensor_offsets(CaptureSequenceCtrl *param_1,int param_2,uint param_3)

{
  uint16_t uVar1;
  uint16_t uVar2;
  uint16_t uVar3;
  int *piVar4;
  int iVar5;
  
  if ((param_3 & 0x1000) == 0) {
    return;
  }
  if (param_2 == -0x7ffffffd) {
    iVar5 = 0xa2;
  }
  else if (param_2 == -0x7ffffffc) {
    iVar5 = 0xa3;
  }
  else if (param_2 == -0x7ffffffb) {
    iVar5 = 0xa4;
  }
  else {
    if (param_2 != -0x7ffffffa) goto code_r0x1041d3c6;
    iVar5 = 0xa5;
  }
  *(uint8_t *)((int)&param_1->base.subsystem.vtable + iVar5) = 1;
code_r0x1041d3c6:
  if (param_1->field_0xa6 == '\0') {
    if (((param_1->field_0xa2 != '\0') && (param_1->field_0xa3 != '\0')) &&
       ((param_1->field_0xa4 != '\0' && (param_1->field_0xa5 != '\0')))) {
      param_1->field_0xa6 = 1;
      param_1->field_0xa2 = 0;
      param_1->field_0xa3 = 0;
      param_1->field_0xa4 = 0;
      param_1->field_0xa5 = 0;
    }
  }
  else if ((((param_1->field_0xa2 != '\0') && (param_1->field_0xa3 != '\0')) &&
           (param_1->field_0xa4 != '\0')) &&
          ((param_1->field_0xa5 != '\0' && (param_1->field_0xa6 != '\0')))) {
    param_1->field_0xa7 = 1;
    param_1->field_0xa2 = 0;
    param_1->field_0xa3 = 0;
    param_1->field_0xa4 = 0;
    param_1->field_0xa5 = 0;
  }
  if ((param_1->field_0xa6 != '\0') && (param_1->field_0xa7 != '\0')) {
    param_1->field_0xa6 = 0;
    param_1->field_0xa7 = 0;
    playback_disp_state_ctrl_signal_sync((PlaybackDispStateCtrl *)param_1);
    if (param_1->field_0xa0 == '\0') {
      if (*(char *)(param_1->base.active_job + 0x5d) == '\0') {
        capture_seq_ctrl_set_flag_b_bit0(param_1);
      }
    }
    else {
      capture_seq_ctrl_set_flag_b_bit0(param_1);
    }
    iVar5 = *(int *)param_1->base.exposure_param_src;
    iVar5 = (((vtbl_entry*)(iVar5))[79].fn)((int)param_1->base.exposure_param_src + (int)((vtbl_entry*)(iVar5))[79].adj);
    if (iVar5 == 0) {
      iVar5 = param_1->base.active_job;
      uVar1 = param_1->field_0xae;
      uVar2 = param_1->field_0xb0;
      uVar3 = param_1->field_0xb2;
      *(uint16_t *)(iVar5 + 0x40) = param_1->field_0xac;
      *(uint16_t *)(iVar5 + 0x42) = uVar1;
      *(uint16_t *)(iVar5 + 0x44) = uVar2;
      *(uint16_t *)(iVar5 + 0x46) = uVar3;
    }
    else {
      iVar5 = param_1->base.active_job;
      *(uint16_t *)(iVar5 + 0xc0) = 0;
      *(uint16_t *)(iVar5 + 0xc2) = 0;
      *(uint16_t *)(iVar5 + 0xc4) = 0;
      *(uint16_t *)(iVar5 + 0xc6) = 0;
      *(uint16_t *)(iVar5 + 0xb8) = -param_1->field_0xac;
      *(uint16_t *)(iVar5 + 0xba) = -param_1->field_0xae;
      *(uint16_t *)(iVar5 + 0xbc) = -param_1->field_0xb0;
      *(uint16_t *)(iVar5 + 0xbe) = -param_1->field_0xb2;
    }
    param_1->field_0xb2 = 0;
    param_1->field_0xb0 = 0;
    param_1->field_0xae = 0;
    param_1->field_0xac = 0;
    piVar4 = (int *)param_1->base.event_observer;
    if (param_1->field_0xa0 == '\0') {
      (((vtbl_entry*)(*piVar4))[2].fn)((int)piVar4 + (int)((vtbl_entry*)(*piVar4))[2].adj,0xd00005,0);
    }
    else {
      (((vtbl_entry*)(*piVar4))[2].fn)((int)piVar4 + (int)((vtbl_entry*)(*piVar4))[2].adj,0xd00009,0);
      param_1->field_0xa0 = 0;
    }
  }
  return;
}

/* @k10d FUN_1041d578 @ 0x1041d578
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 097_display_spi_state (address-natural: after accumulate_and_flush_sensor_offsets 0x1041d370)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void capture_seq_ctrl_dispatch_offsets(int param_1,uint32_t param_2,uint param_3)

{
  if ((param_3 & 4) != 0) {
    *(uint8_t *)(*(int *)(param_1 + 0x74) + 0x2c) = 0;
  }
  if ((param_3 & 1) != 0) {
    *(uint8_t *)(*(int *)(param_1 + 0x74) + 0x2c) = 0;
  }
  return;
}

/* @k10d compute_two_normalized_ratios @ 0x1041d59a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

/* WARNING: Instruction at (ram,0x1041d5b0) overlaps instruction at (ram,0x1041d5ae)
    */

void capture_seq_ctrl_compute_ratios(CaptureSequenceCtrl *param_1,int param_2,uint param_3)

{
  struct {
    int iStack_a8;
    int iStack_a4;
    uint32_t uStack_a0;
    uint32_t uStack_9c;
    int iStack_98;
    int iStack_94;
    uint32_t uStack_90;
    uint32_t uStack_8c;
    uint16_t uStack_88;
    uint16_t uStack_86;
    uint16_t uStack_84;
    uint16_t uStack_82;
    int iStack_80;
    int iStack_7c;
    uint32_t uStack_78;
    uint32_t uStack_74;
    int iStack_70;
    int iStack_6c;
    uint32_t uStack_68;
    uint32_t uStack_64;
    uint16_t uStack_60;
    uint16_t uStack_5e;
    uint16_t uStack_5c;
    uint16_t uStack_5a;
    uint32_t uStack_58;
    uint32_t uStack_54;
    int iStack_50;
    int iStack_4c;
    uint32_t uStack_48;
    uint32_t uStack_44;
    int iStack_40;
    int iStack_3c;
    uint16_t uStack_38;
    uint16_t uStack_36;
    uint16_t uStack_34;
    uint16_t uStack_32;
    uint32_t uStack_30;
    uint32_t uStack_2c;
    int iStack_28;
    int iStack_24;
    uint32_t uStack_20;
    uint32_t uStack_1c;
    int iStack_18;
    int iStack_14;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_a8;
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  if ((param_3 & 0x10) != 0) {
    iVar4 = *(int *)param_1->base.exposure_param_src;
    iVar4 = (((vtbl_entry*)(iVar4))[64].fn)((int)param_1->base.exposure_param_src + (int)((vtbl_entry*)(iVar4))[64].adj,param_2,param_3);
    iVar5 = *(int *)param_1->base.exposure_param_src;
    iVar5 = (((vtbl_entry*)(iVar5))[65].fn)((int)param_1->base.exposure_param_src + (int)((vtbl_entry*)(iVar5))[65].adj);
    uVar1 = iVar4 * iVar5;
    if (param_2 == -0x7ffffff5) {
      param_1->field_0xa8 = 1;
    }
    else if (param_2 == -0x7ffffff4) {
      param_1->field_0xa9 = 1;
    }
    if (param_1->field_0xaa == '\0') {
      if ((param_1->field_0xa8 != '\0') && (param_1->field_0xa9 != '\0')) {
        param_1->field_0xaa = 1;
        param_1->field_0xa8 = 0;
        param_1->field_0xa9 = 0;
        _cfg_a8.iStack_a8 = 0;
        _cfg_a8.iStack_a4 = 0;
        _cfg_a8.uStack_a0 = 0;
        _cfg_a8.uStack_9c = 0;
        _cfg_a8.iStack_98 = 0;
        _cfg_a8.iStack_94 = 0;
        _cfg_a8.uStack_90 = 0;
        _cfg_a8.uStack_8c = 0;
        _cfg_a8.uStack_88 = 0;
        _cfg_a8.uStack_86 = 0;
        _cfg_a8.uStack_84 = 0;
        _cfg_a8.uStack_82 = 0;
        _cfg_a8.iStack_80 = 0;
        _cfg_a8.iStack_7c = 0;
        _cfg_a8.uStack_78 = 0;
        _cfg_a8.uStack_74 = 0;
        _cfg_a8.iStack_70 = 0;
        _cfg_a8.iStack_6c = 0;
        _cfg_a8.uStack_68 = 0;
        _cfg_a8.uStack_64 = 0;
        _cfg_a8.uStack_60 = 0;
        _cfg_a8.uStack_5e = 0;
        _cfg_a8.uStack_5c = 0;
        _cfg_a8.uStack_5a = 0;
        read_structured_fields_via_getters(param_1->base.field_0x28,*(uint32_t *)&param_1->ccd_chan_30,&_cfg_a8.iStack_a8);
        read_structured_fields_via_getters(param_1->base.field_0x28,param_1->ccd_chan_4c,&_cfg_a8.iStack_80);
        uVar2 = (uVar1 - _cfg_a8.iStack_98) - _cfg_a8.iStack_94;
        if (uVar2 == 0) {
          uVar2 = uVar1;
        }
        uVar3 = (uVar1 - _cfg_a8.iStack_70) - _cfg_a8.iStack_6c;
        if (uVar3 == 0) {
          uVar3 = uVar1;
        }
        param_1->field_0xac = (short)((uint)(_cfg_a8.iStack_a8 + _cfg_a8.iStack_a4) / uVar2);
        param_1->field_0xae = (short)((uint)(_cfg_a8.iStack_80 + _cfg_a8.iStack_7c) / uVar3);
        if (*(char *)(param_1->field_0xf4 + 0x40) != '\0') {
          append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d3dc/*ROM*/,0);
          copy_stream_bytes_into_struct(param_1->field_0xf4,(void*)(uintptr_t)(param_1->field_0xac),1,0);
          append_newline_to_buffer(param_1->field_0xf4,0);
          append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d3e4/*ROM*/,0);
          copy_stream_bytes_into_struct(param_1->field_0xf4,(void*)(uintptr_t)(param_1->field_0xae),1,0);
          append_newline_to_buffer(param_1->field_0xf4,0);
        }
      }
    }
    else if (((param_1->field_0xa8 != '\0') && (param_1->field_0xa9 != '\0')) &&
            (param_1->field_0xaa != '\0')) {
      param_1->field_0xab = 1;
      param_1->field_0xa8 = 0;
      param_1->field_0xa9 = 0;
      _cfg_a8.uStack_58 = 0;
      _cfg_a8.uStack_54 = 0;
      _cfg_a8.iStack_50 = 0;
      _cfg_a8.iStack_4c = 0;
      _cfg_a8.uStack_48 = 0;
      _cfg_a8.uStack_44 = 0;
      _cfg_a8.iStack_40 = 0;
      _cfg_a8.iStack_3c = 0;
      _cfg_a8.uStack_38 = 0;
      _cfg_a8.uStack_36 = 0;
      _cfg_a8.uStack_34 = 0;
      _cfg_a8.uStack_32 = 0;
      _cfg_a8.uStack_30 = 0;
      _cfg_a8.uStack_2c = 0;
      _cfg_a8.iStack_28 = 0;
      _cfg_a8.iStack_24 = 0;
      _cfg_a8.uStack_20 = 0;
      _cfg_a8.uStack_1c = 0;
      _cfg_a8.iStack_18 = 0;
      _cfg_a8.iStack_14 = 0;
      _cfg_a8.uStack_10 = 0;
      _cfg_a8.uStack_e = 0;
      _cfg_a8.uStack_c = 0;
      _cfg_a8.uStack_a = 0;
      read_structured_fields_via_getters(param_1->base.field_0x28,*(uint32_t *)&param_1->ccd_chan_30,&_cfg_a8.uStack_58);
      read_structured_fields_via_getters(param_1->base.field_0x28,param_1->ccd_chan_4c,&_cfg_a8.uStack_30);
      uVar2 = (uVar1 - _cfg_a8.iStack_3c) - _cfg_a8.iStack_40;
      if (uVar2 == 0) {
        uVar2 = uVar1;
      }
      uVar3 = (uVar1 - _cfg_a8.iStack_14) - _cfg_a8.iStack_18;
      if (uVar3 == 0) {
        uVar3 = uVar1;
      }
      param_1->field_0xb2 = (short)((uint)(_cfg_a8.iStack_4c + _cfg_a8.iStack_50) / uVar2);
      param_1->field_0xb0 = (short)((uint)(_cfg_a8.iStack_24 + _cfg_a8.iStack_28) / uVar3);
      if (*(char *)(param_1->field_0xf4 + 0x40) != '\0') {
        append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d3f0/*ROM*/,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(void*)(uintptr_t)(param_1->field_0xb2),1,0);
        append_newline_to_buffer(param_1->field_0xf4,0);
        append_bytes_to_ring_buffer(param_1->field_0xf4,0x1059d3f8/*ROM*/,0);
        copy_stream_bytes_into_struct(param_1->field_0xf4,(void*)(uintptr_t)(param_1->field_0xb0),1,0);
        append_newline_to_buffer(param_1->field_0xf4,0);
      }
    }
    if ((param_1->field_0xaa != '\0') && (param_1->field_0xab != '\0')) {
      param_1->field_0xaa = 0;
      param_1->field_0xab = 0;
    }
  }
  return;
}

/* @k10d empty_stub_1041d9e2 @ 0x1041d9e2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 097_display_spi_state (address-natural: after compute_two_normalized_ratios 0x1041d59a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void capture_seq_ctrl_noop_1041d9e2(void)

{
  return;
}

/* @k10d set_flag_and_increment_counter @ 0x1041d9ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_on_frame_done(CaptureSequenceCtrl *param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->capture_flag_b), 0x1);
  if (param_1->state_flag_98 != '\0') {
    param_1->field_0x9c = param_1->field_0x9c + 1;
  }
  return;
}

/* @k10d read_word_at_offset_0xc4_1041da14 @ 0x1041da14
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from offset 0xc4 of the object pointed to by param_1.
 * summary:
 *   The function calls eventflag_wai_flg with a pointer to (param_1 + 0xc4), a length of 1,
 *   a local stack variable initialized to 0, and a constant global pointer _DAT_105a2af0.
 *   It returns the value stored in the local variable after the call. The caller is
 *   execute_capture_sequence, suggesting this reads a status or result field from a
 *   capture-related structure.
 * @end */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t capture_seq_ctrl_wait_flag_a_bit0(void *param_1)

{
  uint32_t uStack_c;
  
  uStack_c = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0xc4)), 1, (uint32_t *)(void *)(&uStack_c), _DAT_105a2af0/*ROM*/);
  return uStack_c;
}

/* @k10d set_flag_at_offset_0xc4_1041da40 @ 0x1041da40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_set_flag_a_bit0(CaptureSequenceCtrl *param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->capture_flag_a), 0x1);
  return;
}

/* @k10d set_flag_at_offset_0xc4_1041da56 @ 0x1041da56
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_clear_flag_a_bit0(void *param_1)

{
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0xc4)), (uint)(1));
  return;
}

/* @k10d read_word_at_offset_0xc4_1041da6c @ 0x1041da6c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Reads a 32-bit value from param_1 + 0xc4 via a helper call.
 * summary:
 *   The function calls eventflag_wai_flg with a pointer to param_1 + 0xc4, a size of 2, a
 *   pointer to a local zero-initialized variable, and a constant 0x1e. It returns the value
 *   stored in the local variable after the call. The caller is execute_capture_sequence,
 *   but the callee eventflag_wai_flg is not named, so the specific subsystem role is not
 *   determinable from the provided information.
 * @end */

uint32_t capture_seq_ctrl_wait_flag_a_bit1(void *param_1)

{
  uint32_t uStack_c;
  
  uStack_c = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0xc4)), 2, (uint32_t *)(void *)(&uStack_c), 0x1e);
  return uStack_c;
}

/* @k10d set_flag_at_offset_0xc4_1041da92 @ 0x1041da92
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_set_flag_a_bit1(int param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0xc4)), 0x2);
  return;
}

/* @k10d write_two_bytes_to_param_offset @ 0x1041daa8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes the value 2 to the memory location at param_1 + 0xc4 via a helper call.
 * summary:
 *   The function takes a single pointer argument and calls eventflag_clr_flg with an offset
 *   of 0xc4 from that pointer and the constant value 2. It is called by
 *   execute_capture_sequence, suggesting it sets a specific field in a capture-related
 *   structure. The exact role of the field at offset 0xc4 is not determinable from this
 *   pseudocode alone.
 * @end */

void capture_seq_ctrl_clear_flag_a_bit1(void *param_1)

{
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0xc4)), 2);
  return;
}

/* @k10d set_flag_at_offset_0x7c_1041dabe @ 0x1041dabe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_set_flag_b_bit0(void *param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)((int)param_1 + 0x7c)), 0x8);
  return;
}

/* @k10d write_value_to_object_offset @ 0x1041dad4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Writes the constant 8 to the memory location 0x7c bytes after the given object pointer.
 * summary:
 *   This function takes a single pointer argument and calls eventflag_clr_flg with the
 *   address of the field at offset 0x7c within that object and the value 8. It is a thin
 *   wrapper that sets a specific field in a structure, likely a state or mode flag, given
 *   the small integer value. The caller execute_capture_sequence suggests this is part of
 *   the capture task's state management.
 * @end */

void capture_seq_ctrl_clear_flag_b_bit0(void *param_1)

{
  rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(void *)((char *)param_1 + 0x7c)), 8);
  return;
}

/* @k10d wait_on_object_with_timeout @ 0x1041daea
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Signals an object, waits for a response with a 500-unit timeout, then signals it again.
 * summary:
 *   The function operates on a structure at param_1 + 0xcc. It first calls
 *   eventflag_clr_flg with a flag of 1, likely to signal or unlock the object. It then
 *   calls eventflag_wai_flg, passing a local zero-initialized variable and a timeout value
 *   of 500, which suggests a wait or receive operation with a timeout. Finally, it calls
 *   eventflag_clr_flg again with the same parameters. The pattern of signal-wait-signal is
 *   typical for inter-task communication or synchronization primitives in an RTOS.
 * @end */

void capture_seq_ctrl_wait_with_timeout(CaptureSequenceCtrl *param_1,int param_2)

{
  uint32_t uStack_c;
  
  if (param_2 == 0) {
    rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->capture_flag_b), 1);
  }
  uStack_c = 0;
  rtos_event_flag_wait_or((RtosEventFlag *)(void *)(&param_1->capture_flag_b), 1, (uint32_t *)(void *)(&uStack_c), 500);
  rtos_event_flag_clear((RtosEventFlag *)(void *)(&param_1->capture_flag_b), 1);
  return;
}

/* @k10d dispatch_object_state_update_1041db34 @ 0x1041db34
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Reads fields from a sub-object, builds a local struct, and invokes three virtual
 *   methods on a parent object.
 * summary:
 *   The function checks a flag via read_sysparam_byte on a pointer at param_1+0x48. If set,
 *   it populates a local stack structure with values retrieved via get_sysparam_store_byte
 *   and a direct memory read, then calls a virtual method (slot at offset 0xf4) on an
 *   object found at param_1+0x2c. It subsequently calls two more virtual methods (slots at
 *   0x74 and 0x6c) on the same object. Finally, it sets a flag at param_1+0xb8 and calls
 *   two helpers on the pointer at param_1+0x44.
 * @end */

void capture_seq_ctrl_dispatch_state_update(CaptureSequenceCtrl *param_1)

{
  struct {
    uint8_t uStack_14;
    uint8_t uStack_13;
    uint8_t uStack_12;
    uint8_t uStack_11;
    uint8_t uStack_10;
    uint16_t uStack_e;
    uint32_t uStack_c;
  } _cfg_14;
  char cVar3;
  int iVar1;
  uint uVar2;
  void *pvVar4;
  cVar3 = read_sysparam_byte((uint8_t *)param_1->base.sysparam_store);
  if (cVar3 != '\0') {
    _cfg_14.uStack_c = 0x1059cf38/*ROM*/;
    _cfg_14.uStack_14 = 0;
    _cfg_14.uStack_13 = 0;
    _cfg_14.uStack_12 = 0;
    _cfg_14.uStack_11 = 0;
    _cfg_14.uStack_10 = 0;
    _cfg_14.uStack_e = 0;
    iVar1 = get_sysparam_store_byte((uint8_t *)(param_1->base.sysparam_store),(uint32_t)(6));
    _cfg_14.uStack_14 = iVar1 == 0;
    _cfg_14.uStack_13 = get_sysparam_store_byte((uint8_t *)(param_1->base.sysparam_store),(uint32_t)(7));
    _cfg_14.uStack_12 = 1;
    _cfg_14.uStack_11 = get_sysparam_store_byte((uint8_t *)(param_1->base.sysparam_store),(uint32_t)(0xb));
    _cfg_14.uStack_10 = get_sysparam_store_byte((uint8_t *)(param_1->base.sysparam_store),(uint32_t)(9));
    _cfg_14.uStack_e = *(uint16_t *)(param_1->base.sysparam_store + 0x20);
    iVar1 = *(int *)(param_1->base.service_b8 + 4);
    (((vtbl_entry*)(iVar1))[30].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[30].adj,&_cfg_14.uStack_14);
    _cfg_14.uStack_c = 0x1059cf38/*ROM*/;
  }
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[14].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[14].adj);
  iVar1 = *(int *)(param_1->base.service_b8 + 4);
  (((vtbl_entry*)(iVar1))[13].fn)(param_1->base.service_b8 + (int)((vtbl_entry*)(iVar1))[13].adj);
  param_1->capture_state = 1;
  pvVar4 = (void *)(uintptr_t)param_1->base.singleton_1051d40e;
  uVar2 = read_bounded_array_element_1051d696(pvVar4,0);
  update_camera_state_flags(pvVar4,0,uVar2 & 0xfffb);
  return;
}

/* @k10d set_state_two_and_clear_flag @ 0x1041dc36
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_reset_state_two(int param_1)

{
  uint uVar1;
  void *pvVar2;
  int iVar3;
  
  if (*(int *)(param_1 + 0xb8) != 2) {
    iVar3 = *(int *)(*(int *)(param_1 + 0x2c) + 4);
    (((vtbl_entry*)(iVar3))[18].fn)(*(int *)(param_1 + 0x2c) + (int)((vtbl_entry*)(iVar3))[18].adj,1);
    *(uint32_t *)(param_1 + 0xb8) = 2;
    pvVar2 = *(void **)(param_1 + 0x44);
    uVar1 = read_bounded_array_element_1051d696(pvVar2,0);
    update_camera_state_flags(pvVar2,0,uVar1 & 0xfffb);
  }
  return;
}

/* @k10d release_capture_resource @ 0x1041dc8e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_release_resource(void *param_1)

{
  uint uVar1;
  void *pvVar2;
  int iVar3;
  
  if (*(int *)((int)param_1 + 0xb8) != 0) {
    iVar3 = *(int *)(*(int *)((int)param_1 + 0x2c) + 4);
    (((vtbl_entry*)(iVar3))[18].fn)(*(int *)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar3))[18].adj,0);
    *(uint32_t *)((int)param_1 + 0xb8) = 0;
    pvVar2 = *(void **)((int)param_1 + 0x44);
    uVar1 = read_bounded_array_element_1051d696(pvVar2,0);
    update_camera_state_flags(pvVar2,0,uVar1 & 0xffff | 4);
  }
  return;
}

/* @k10d compute_and_send_exposure_offsets @ 0x1041dce4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Calculates two exposure adjustment values from parameters and sends them to a display
 *   or control object.
 * summary:
 *   The function processes two input parameters (param_2, param_3) by calling helper
 *   functions (compute_lens_fw_crc32, multiply_two_floats) to derive two integer values
 *   (iVar2, iVar3). It applies a correction based on a short value at offset 0xb4 in the
 *   object pointed to by param_1. If a flag at offset 0x40 of the object at param_1+0xf4 is
 *   set, it sends these values via copy_stream_bytes_into_struct. Finally, it invokes a
 *   virtual method (slot at offset 0x84) on the object at param_1+0x2c, passing the
 *   computed values. The caller execute_capture_sequence suggests this is part of the
 *   exposure or metering setup during capture.
 * @end */

void capture_seq_ctrl_send_exposure_offsets(void *param_1,uint param_2,uint param_3)

{
  double d2;
  double d3;
  int iVar2;
  int iVar3;
  int iVar6;
  
  d2 = 0.0;
  if (param_2 >= 0x2000) {
    d2 = rt_log10_10544eca((double)param_2 * (1.0 / 8192.0)) * 20.0;
  }
  d3 = 0.0;
  if (param_3 >= 0x2000) {
    d3 = rt_log10_10544eca((double)param_3 * (1.0 / 8192.0)) * 20.0;
  }
  iVar2 = (int)(d2 * 10000.0);
  iVar3 = (int)(d3 * 10000.0);
  if (*(short *)((int)param_1 + 0xb4) != 0) {
    iVar2 = iVar2 + (uint)*(ushort *)((int)param_1 + 0xb4) * -0xeb2e;
    iVar3 = iVar3 + (uint)*(ushort *)((int)param_1 + 0xb4) * -0xeb2e;
  }
  if (*(char *)(*(int *)((int)param_1 + 0xf4) + 0x40) != '\0') {
    append_bytes_to_ring_buffer(*(int *)((int)param_1 + 0xf4),0x1059d404/*ROM*/,0);
    copy_stream_bytes_into_struct((int)(*(uint32_t *)((int)param_1 + 0xf4)),(void *)(iVar2),(int)(1),(void *)(0));
    copy_stream_bytes_into_struct((int)(*(uint32_t *)((int)param_1 + 0xf4)),(void *)(iVar3),(int)(1),(void *)(0));
    append_newline_to_buffer(*(int *)((int)param_1 + 0xf4),0);
    append_bytes_to_ring_buffer(*(int *)((int)param_1 + 0xf4),0x1059d414/*ROM*/,0);
    copy_stream_bytes_into_struct((int)(*(uint32_t *)((int)param_1 + 0xf4)),(char *)(uintptr_t)(*(uint16_t *)((int)param_1 + 0xb4)),(int)(1),(void *)(0));
    append_newline_to_buffer(*(int *)((int)param_1 + 0xf4),0);
  }
  iVar6 = *(int *)(*(int *)((int)param_1 + 0x2c) + 4);
  (((vtbl_entry*)(iVar6))[16].fn)
            (*(int *)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar6))[16].adj,iVar2,iVar3);
  return;
}

/* @k10d classify_capture_quality @ 0x1041de72
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Determines a 3-level quality tier from a minimum dimension and dispatches a virtual
 *   update.
 * summary:
 *   Reads four 32-bit values from param_2 (offsets 0x18-0x24) and calculates the minimum.
 *   It maps this minimum to a tier: 0 if < 0x6001, 1 if < 0xc001, and 2 otherwise. This
 *   tier is stored at param_1+0xb4 and passed as an argument to a virtual function call
 *   (slot 17) on an object pointer found at param_1+0x2c.
 * @end */

void capture_seq_ctrl_classify_quality(void *param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  uVar1 = *(uint *)(param_2 + 0x18);
  if (*(uint *)(param_2 + 0x1c) < uVar1) {
    uVar1 = *(uint *)(param_2 + 0x1c);
  }
  if (*(uint *)(param_2 + 0x20) < uVar1) {
    uVar1 = *(uint *)(param_2 + 0x20);
  }
  if (*(uint *)(param_2 + 0x24) < uVar1) {
    uVar1 = *(uint *)(param_2 + 0x24);
  }
  *(uint16_t *)((int)param_1 + 0xb4) = 0;
  if (uVar1 < 0xc001) {
    if (uVar1 < 0x6001) {
      *(uint16_t *)((int)param_1 + 0xb4) = 0;
      uVar2 = 0;
    }
    else {
      *(uint16_t *)((int)param_1 + 0xb4) = 1;
      uVar2 = 1;
    }
  }
  else {
    *(uint16_t *)((int)param_1 + 0xb4) = 2;
    uVar2 = 2;
  }
#ifdef K10D_CUSTOM_LVGL_LUA
  {
    extern void k10d_afe_lab_on_tier(uint16_t *tier_inout);
    uint16_t ov_t = (uint16_t)uVar2;
    k10d_afe_lab_on_tier(&ov_t);
    *(uint16_t *)((int)param_1 + 0xb4) = ov_t;
    uVar2 = (uint32_t)ov_t;
  }
#endif
  iVar3 = *(int *)(*(int *)((int)param_1 + 0x2c) + 4);
  (((vtbl_entry*)(iVar3))[17].fn)(*(int *)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar3))[17].adj,uVar2);
  return;
}

/* @k10d classify_and_dispatch_value @ 0x1041dee4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Computes a 3-level category from a clamped value in param_2 and dispatches it via a
 *   virtual call.
 * summary:
 *   The function reads four uint fields from param_2 (offsets 0x1c-0x28) and takes their
 *   minimum. It maps this minimum to a category: 0 if <0x6001, 1 if <0xc001, else 2. This
 *   category is stored at param_1+0xb4 and passed as an argument to a virtual method (slot
 *   17) of the object pointer found at param_1+0x2c. No specific camera subsystem is
 *   identifiable from the code alone.
 * @end */

void capture_seq_ctrl_classify_and_dispatch(void *param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;
  int iVar3;
  
  uVar1 = *(uint *)(param_2 + 0x1c);
  if (*(uint *)(param_2 + 0x20) < uVar1) {
    uVar1 = *(uint *)(param_2 + 0x20);
  }
  if (*(uint *)(param_2 + 0x24) < uVar1) {
    uVar1 = *(uint *)(param_2 + 0x24);
  }
  if (*(uint *)(param_2 + 0x28) < uVar1) {
    uVar1 = *(uint *)(param_2 + 0x28);
  }
  *(uint16_t *)((int)param_1 + 0xb4) = 0;
  if (uVar1 < 0xc001) {
    if (uVar1 < 0x6001) {
      *(uint16_t *)((int)param_1 + 0xb4) = 0;
      uVar2 = 0;
    }
    else {
      *(uint16_t *)((int)param_1 + 0xb4) = 1;
      uVar2 = 1;
    }
  }
  else {
    *(uint16_t *)((int)param_1 + 0xb4) = 2;
    uVar2 = 2;
  }
#ifdef K10D_CUSTOM_LVGL_LUA
  {
    extern void k10d_afe_lab_on_tier(uint16_t *tier_inout);
    uint16_t ov_t = (uint16_t)uVar2;
    k10d_afe_lab_on_tier(&ov_t);
    *(uint16_t *)((int)param_1 + 0xb4) = ov_t;
    uVar2 = (uint32_t)ov_t;
  }
#endif
  iVar3 = *(int *)(*(int *)((int)param_1 + 0x2c) + 4);
  (((vtbl_entry*)(iVar3))[17].fn)(*(int *)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar3))[17].adj,uVar2);
  return;
}

/* @k10d populate_and_send_capture_params @ 0x1041df56
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Populates four large parameter structs from virtual object properties and transmits
 *   them to four target channels.
 * summary:
 *   The function initializes four large stack structures (approx 0x40 bytes each) by
 *   calling numerous virtual methods on an object pointer stored at param_1+0x30. It maps
 *   specific virtual slots to struct fields, including a size calculation based on a
 *   virtual property (0x5c) and offset calculations based on another (0x9c). It then calls
 *   apply_struct_fields_via_setters four times to transmit these structs to channels
 *   identified by pointers at param_1+0xd4 through 0xe0. Finally, it constructs two smaller
 *   parameter blocks (aiStack_78, aiStack_54) based on virtual properties (0x134, 0x13c)
 *   and sends them via apply_pipeline_config_to_channels to channels at param_1+0xec and
 *   0xf0, followed by a final update via write_fourteen_mmio_values.
 * @end */

void capture_seq_ctrl_send_capture_params(void *param_1)

{
  struct {
    uint8_t uStack_198;
    uint8_t uStack_197;
    uint8_t uStack_196;
    uint8_t uStack_195;
    uint8_t uStack_194;
    uint32_t uStack_190;
    uint32_t uStack_18c;
    uint16_t uStack_188;
    uint16_t uStack_186;
    uint16_t uStack_184;
    uint16_t uStack_182;
    uint16_t uStack_180;
    int iStack_17c;
    uint32_t uStack_178;
    uint32_t uStack_174;
    uint32_t uStack_170;
    uint8_t uStack_16c;
    uint16_t uStack_16a;
    uint16_t uStack_168;
    uint16_t uStack_166;
    uint16_t uStack_164;
    uint16_t uStack_162;
    uint16_t uStack_160;
    uint32_t uStack_15c;
    uint32_t uStack_158;
    uint32_t uStack_154;
    uint8_t uStack_150;
    uint8_t uStack_14f;
    uint8_t uStack_14e;
    uint8_t uStack_14d;
    uint8_t uStack_14c;
    uint32_t uStack_148;
    uint32_t uStack_144;
    uint16_t uStack_140;
    uint16_t uStack_13e;
    uint16_t uStack_13c;
    uint16_t uStack_13a;
    uint16_t uStack_138;
    int iStack_134;
    uint32_t uStack_130;
    uint32_t uStack_12c;
    uint32_t uStack_128;
    uint8_t uStack_124;
    uint16_t uStack_122;
    uint16_t uStack_120;
    uint16_t uStack_11e;
    uint16_t uStack_11c;
    uint16_t uStack_11a;
    uint16_t uStack_118;
    uint32_t uStack_114;
    uint32_t uStack_110;
    uint32_t uStack_10c;
    uint8_t uStack_108;
    uint8_t uStack_107;
    uint8_t uStack_106;
    uint8_t uStack_105;
    uint8_t uStack_104;
    uint32_t uStack_100;
    uint32_t uStack_fc;
    uint16_t uStack_f8;
    uint16_t uStack_f6;
    uint16_t uStack_f4;
    uint16_t uStack_f2;
    uint16_t uStack_f0;
    int iStack_ec;
    uint32_t uStack_e8;
    uint32_t uStack_e4;
    uint32_t uStack_e0;
    uint8_t uStack_dc;
    uint16_t uStack_da;
    uint16_t uStack_d8;
    uint16_t uStack_d6;
    uint16_t uStack_d4;
    uint16_t uStack_d2;
    uint16_t uStack_d0;
    uint32_t uStack_cc;
    uint32_t uStack_c8;
    uint32_t uStack_c4;
    uint8_t uStack_c0;
    uint8_t uStack_bf;
    uint8_t uStack_be;
    uint8_t uStack_bd;
    uint8_t uStack_bc;
    uint32_t uStack_b8;
    uint32_t uStack_b4;
    uint16_t uStack_b0;
    uint16_t uStack_ae;
    uint16_t uStack_ac;
    uint16_t uStack_aa;
    uint16_t uStack_a8;
    int iStack_a4;
    uint32_t uStack_a0;
    uint32_t uStack_9c;
    uint32_t uStack_98;
    uint8_t uStack_94;
    uint16_t uStack_92;
    uint16_t uStack_90;
    uint16_t uStack_8e;
    uint16_t uStack_8c;
    uint16_t uStack_8a;
    uint16_t uStack_88;
    uint32_t uStack_84;
    uint32_t uStack_80;
    uint32_t uStack_7c;
    int aiStack_78[5];  /* +0x120 */
    uint8_t uStack_64;  /* +0x134 */
    uint8_t uStack_63;  /* +0x135 */
    uint8_t uStack_62;  /* +0x136 */
    uint8_t uStack_61;  /* +0x137 */
    uint8_t uStack_60;  /* +0x138 */
    uint8_t uStack_5f;  /* +0x139 */
    uint8_t uStack_5e;  /* +0x13a */
    uint8_t uStack_5d;  /* +0x13b */
    uint8_t uStack_5c;  /* +0x13c */
    uint8_t uStack_5b;  /* +0x13d */
    uint8_t uStack_5a;  /* +0x13e */
    uint8_t uStack_59;  /* +0x13f */
    uint8_t uStack_58;  /* +0x140 */
    uint8_t uStack_57;  /* +0x141 */
    uint8_t _pad_142[2];  /* +0x142 */
    int aiStack_54[5];  /* +0x144 */
    uint8_t uStack_40;  /* +0x158 */
    uint8_t uStack_3f;  /* +0x159 */
    uint8_t uStack_3e;  /* +0x15a */
    uint8_t uStack_3d;  /* +0x15b */
    uint8_t uStack_3c;  /* +0x15c */
    uint8_t uStack_3b;  /* +0x15d */
    uint8_t uStack_3a;  /* +0x15e */
    uint8_t uStack_39;  /* +0x15f */
    uint8_t uStack_38;  /* +0x160 */
    uint8_t uStack_37;  /* +0x161 */
    uint8_t uStack_36;  /* +0x162 */
    uint8_t uStack_35;  /* +0x163 */
    uint8_t uStack_34;  /* +0x164 */
    uint8_t uStack_33;  /* +0x165 */
  
  uint8_t tail_[15];
} _cfg_198;
  struct {
    uint8_t uStack_d;
    uint8_t uStack_c;
    uint8_t uStack_b;
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_d;
  char cVar1;
  uint8_t uVar2;
  uint32_t uVar3;
  int iVar4;
  int iVar5;
  struct {   /* stock frame layout: the callee reads past auStack_30 */
    uint16_t auStack_30[8];
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
  
  uint8_t tail_[3];
} _cfg_30;
  _cfg_d.uStack_d = 1;
  _cfg_d.uStack_c = 1;
  _cfg_d.uStack_b = 1;
  _cfg_d.uStack_a = 1;
  _cfg_d.uStack_9 = 1;
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_d.uStack_d = (((vtbl_entry*)(iVar5))[8].fn)
                       ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[8].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_d.uStack_c = (((vtbl_entry*)(iVar5))[9].fn)
                       ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[9].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_d.uStack_b = (((vtbl_entry*)(iVar5))[40].fn)
                       ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[40].adj);
  _cfg_d.uStack_a = 1;
  _cfg_d.uStack_9 = 1;
  dispatch_seven_byte_command(*(uint32_t *)((int)param_1 + 0x28),&_cfg_d.uStack_d);
  _cfg_198.uStack_198 = 1;
  _cfg_198.uStack_197 = 0;
  _cfg_198.uStack_196 = 0;
  _cfg_198.uStack_195 = 0;
  _cfg_198.uStack_194 = 0;
  _cfg_198.uStack_190 = 8;
  _cfg_198.uStack_18c = 0;
  _cfg_198.uStack_188 = 0;
  _cfg_198.uStack_186 = 0;
  _cfg_198.uStack_184 = 0;
  _cfg_198.uStack_182 = 0;
  _cfg_198.uStack_180 = 0;
  _cfg_198.iStack_17c = 0;
  _cfg_198.uStack_178 = 0;
  _cfg_198.uStack_174 = 0;
  _cfg_198.uStack_170 = 0;
  _cfg_198.uStack_16c = 0;
  _cfg_198.uStack_16a = 0;
  _cfg_198.uStack_168 = 0;
  _cfg_198.uStack_166 = 0;
  _cfg_198.uStack_164 = 0;
  _cfg_198.uStack_162 = 1;
  _cfg_198.uStack_160 = 1;
  _cfg_198.uStack_154 = 0x80000000/*SDRAM*/;
  _cfg_198.uStack_15c = 0;
  _cfg_198.uStack_158 = 0;
  _cfg_198.uStack_150 = 1;
  _cfg_198.uStack_14f = 0;
  _cfg_198.uStack_148 = 8;
  _cfg_198.uStack_144 = 0;
  _cfg_198.uStack_140 = 0;
  _cfg_198.uStack_13e = 0;
  _cfg_198.uStack_13c = 0;
  _cfg_198.uStack_13a = 0;
  _cfg_198.uStack_138 = 0;
  _cfg_198.iStack_134 = 0;
  _cfg_198.uStack_130 = 0;
  _cfg_198.uStack_12c = 0;
  _cfg_198.uStack_128 = 0;
  _cfg_198.uStack_124 = 0;
  _cfg_198.uStack_122 = 0;
  _cfg_198.uStack_120 = 0;
  _cfg_198.uStack_11e = 0;
  _cfg_198.uStack_11c = 0;
  _cfg_198.uStack_11a = 1;
  _cfg_198.uStack_118 = 1;
  _cfg_198.uStack_10c = 0x80000000/*SDRAM*/;
  _cfg_198.uStack_114 = 0;
  _cfg_198.uStack_110 = 0;
  _cfg_198.uStack_108 = 1;
  _cfg_198.uStack_107 = 0;
  _cfg_198.uStack_fc = 0;
  _cfg_198.uStack_100 = 8;
  _cfg_198.uStack_f8 = 0;
  _cfg_198.uStack_f6 = 0;
  _cfg_198.uStack_f4 = 0;
  _cfg_198.uStack_f2 = 0;
  _cfg_198.uStack_f0 = 0;
  _cfg_198.iStack_ec = 0;
  _cfg_198.uStack_e8 = 0;
  _cfg_198.uStack_e4 = 0;
  _cfg_198.uStack_e0 = 0;
  _cfg_198.uStack_dc = 0;
  _cfg_198.uStack_da = 0;
  _cfg_198.uStack_d8 = 0;
  _cfg_198.uStack_d6 = 0;
  _cfg_198.uStack_d4 = 0;
  _cfg_198.uStack_d2 = 1;
  _cfg_198.uStack_d0 = 1;
  _cfg_198.uStack_c4 = 0x80000000/*SDRAM*/;
  _cfg_198.uStack_cc = 0;
  _cfg_198.uStack_c8 = 0;
  _cfg_198.uStack_c0 = 1;
  _cfg_198.uStack_bf = 0;
  _cfg_198.uStack_b4 = 0;
  _cfg_198.uStack_b8 = 8;
  _cfg_198.uStack_b0 = 0;
  _cfg_198.uStack_ae = 0;
  _cfg_198.uStack_ac = 0;
  _cfg_198.uStack_aa = 0;
  _cfg_198.uStack_a8 = 0;
  _cfg_198.iStack_a4 = 0;
  _cfg_198.uStack_a0 = 0;
  _cfg_198.uStack_9c = 0;
  _cfg_198.uStack_98 = 0;
  _cfg_198.uStack_94 = 0;
  _cfg_198.uStack_7c = 0x80000000/*SDRAM*/;
  _cfg_198.uStack_92 = 0;
  _cfg_198.uStack_90 = 0;
  _cfg_198.uStack_8e = 0;
  _cfg_198.uStack_8c = 0;
  _cfg_198.uStack_8a = 1;
  _cfg_198.uStack_88 = 1;
  _cfg_198.uStack_84 = 0;
  _cfg_198.uStack_80 = 0;
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_14e = _cfg_198.uStack_14f;
  _cfg_198.uStack_14d = _cfg_198.uStack_14f;
  _cfg_198.uStack_14c = _cfg_198.uStack_14f;
  _cfg_198.uStack_106 = _cfg_198.uStack_107;
  _cfg_198.uStack_105 = _cfg_198.uStack_107;
  _cfg_198.uStack_104 = _cfg_198.uStack_107;
  _cfg_198.uStack_be = _cfg_198.uStack_bf;
  _cfg_198.uStack_bd = _cfg_198.uStack_bf;
  _cfg_198.uStack_bc = _cfg_198.uStack_bf;
  _cfg_198.uStack_198 = (((vtbl_entry*)(iVar5))[7].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[7].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_150 = (((vtbl_entry*)(iVar5))[7].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[7].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_108 = (((vtbl_entry*)(iVar5))[7].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[7].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_c0 = (((vtbl_entry*)(iVar5))[7].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[7].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_197 = (((vtbl_entry*)(iVar5))[8].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[8].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_14f = (((vtbl_entry*)(iVar5))[8].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[8].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_107 = (((vtbl_entry*)(iVar5))[8].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[8].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_bf = (((vtbl_entry*)(iVar5))[8].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[8].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_196 = (((vtbl_entry*)(iVar5))[9].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[9].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_14e = (((vtbl_entry*)(iVar5))[9].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[9].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_106 = (((vtbl_entry*)(iVar5))[9].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[9].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  uVar3 = 8;
  _cfg_198.uStack_be = (((vtbl_entry*)(iVar5))[9].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[9].adj);
  _cfg_198.uStack_195 = 0;
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_14d = _cfg_198.uStack_195;
  _cfg_198.uStack_105 = _cfg_198.uStack_195;
  _cfg_198.uStack_bd = _cfg_198.uStack_195;
  iVar5 = (((vtbl_entry*)(iVar5))[11].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[11].adj);
  if (iVar5 == 0) {
    uVar3 = 0;
  }
  else if (iVar5 == 1) {
    uVar3 = 4;
  }
  else if (iVar5 == 2) {
    uVar3 = 8;
  }
  else if (iVar5 == 3) {
    uVar3 = 0xc;
  }
  _cfg_198.uStack_18c = 0;
  _cfg_198.uStack_144 = 0;
  _cfg_198.uStack_fc = 0;
  _cfg_198.uStack_b4 = 0;
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_190 = uVar3;
  _cfg_198.uStack_148 = uVar3;
  _cfg_198.uStack_100 = uVar3;
  _cfg_198.uStack_b8 = uVar3;
  _cfg_198.uStack_188 = (((vtbl_entry*)(iVar5))[12].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[12].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_140 = (((vtbl_entry*)(iVar5))[12].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[12].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_f8 = (((vtbl_entry*)(iVar5))[12].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[12].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_b0 = (((vtbl_entry*)(iVar5))[12].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[12].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_186 = (((vtbl_entry*)(iVar5))[13].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[13].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_13e = (((vtbl_entry*)(iVar5))[13].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[13].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_f6 = (((vtbl_entry*)(iVar5))[13].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[13].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_ae = (((vtbl_entry*)(iVar5))[13].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[13].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_184 = (((vtbl_entry*)(iVar5))[16].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[16].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_13c = (((vtbl_entry*)(iVar5))[16].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[16].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_f4 = (((vtbl_entry*)(iVar5))[16].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[16].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_ac = (((vtbl_entry*)(iVar5))[16].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[16].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_182 = (((vtbl_entry*)(iVar5))[17].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[17].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_13a = (((vtbl_entry*)(iVar5))[17].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[17].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_f2 = (((vtbl_entry*)(iVar5))[17].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[17].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_aa = (((vtbl_entry*)(iVar5))[17].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[17].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_180 = (((vtbl_entry*)(iVar5))[19].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[19].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_138 = (((vtbl_entry*)(iVar5))[19].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[19].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_f0 = (((vtbl_entry*)(iVar5))[19].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[19].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_a8 = (((vtbl_entry*)(iVar5))[19].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[19].adj);
  _cfg_198.uStack_174 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 8);
  _cfg_198.uStack_12c = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 8);
  _cfg_198.uStack_e4 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 8);
  _cfg_198.uStack_9c = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 8);
  _cfg_198.uStack_170 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0xc);
  _cfg_198.uStack_128 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0xc);
  _cfg_198.uStack_e0 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0xc);
  _cfg_198.uStack_98 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0xc);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_16a = (((vtbl_entry*)(iVar5))[23].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[23].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_122 = (((vtbl_entry*)(iVar5))[23].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[23].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_da = (((vtbl_entry*)(iVar5))[23].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[23].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_92 = (((vtbl_entry*)(iVar5))[23].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[23].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_168 = (((vtbl_entry*)(iVar5))[24].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[24].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_120 = (((vtbl_entry*)(iVar5))[24].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[24].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_d8 = (((vtbl_entry*)(iVar5))[24].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[24].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_90 = (((vtbl_entry*)(iVar5))[24].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[24].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_166 = (((vtbl_entry*)(iVar5))[25].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar5 + 200));
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_11e = (((vtbl_entry*)(iVar5))[25].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar5 + 200));
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_d6 = (((vtbl_entry*)(iVar5))[25].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar5 + 200));
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_8e = (((vtbl_entry*)(iVar5))[25].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar5 + 200));
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_164 = (((vtbl_entry*)(iVar5))[26].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[26].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_11c = (((vtbl_entry*)(iVar5))[26].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[26].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_d4 = (((vtbl_entry*)(iVar5))[26].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[26].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_8c = (((vtbl_entry*)(iVar5))[26].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[26].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_162 = (((vtbl_entry*)(iVar5))[27].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[27].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_11a = (((vtbl_entry*)(iVar5))[27].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[27].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_d2 = (((vtbl_entry*)(iVar5))[27].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[27].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_8a = (((vtbl_entry*)(iVar5))[27].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[27].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_160 = (((vtbl_entry*)(iVar5))[28].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[28].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_118 = (((vtbl_entry*)(iVar5))[28].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[28].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_d0 = (((vtbl_entry*)(iVar5))[28].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[28].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_88 = (((vtbl_entry*)(iVar5))[28].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[28].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_194 = (((vtbl_entry*)(iVar5))[10].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[10].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_14c = (((vtbl_entry*)(iVar5))[10].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[10].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_104 = (((vtbl_entry*)(iVar5))[10].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[10].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_bc = (((vtbl_entry*)(iVar5))[10].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[10].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_16c = (((vtbl_entry*)(iVar5))[22].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[22].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_124 = (((vtbl_entry*)(iVar5))[22].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[22].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_dc = (((vtbl_entry*)(iVar5))[22].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[22].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_94 = (((vtbl_entry*)(iVar5))[22].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[22].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  iVar5 = (((vtbl_entry*)(iVar5))[7].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[7].adj);
  iVar4 = 0x40;
  if (iVar5 == 0) {
    iVar4 = 0x20;
  }
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.iStack_17c = (((vtbl_entry*)(iVar5))[19].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[19].adj);
  _cfg_198.iStack_17c = _cfg_198.iStack_17c + iVar4;
  iVar5 = **(int **)((int)param_1 + 0x30);
  iVar5 = (((vtbl_entry*)(iVar5))[19].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[19].adj);
  _cfg_198.iStack_134 = iVar4 + iVar5 * -3;
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.iStack_ec = (((vtbl_entry*)(iVar5))[19].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[19].adj);
  _cfg_198.iStack_ec = _cfg_198.iStack_ec + iVar4;
  iVar5 = **(int **)((int)param_1 + 0x30);
  iVar5 = (((vtbl_entry*)(iVar5))[19].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[19].adj);
  _cfg_198.iStack_a4 = iVar4 + iVar5 * -3;
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_15c = (((vtbl_entry*)(iVar5))[29].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[29].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_158 = (((vtbl_entry*)(iVar5))[30].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[30].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_114 = (((vtbl_entry*)(iVar5))[31].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[31].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_110 = (((vtbl_entry*)(iVar5))[32].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[32].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_cc = (((vtbl_entry*)(iVar5))[33].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[33].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_c8 = (((vtbl_entry*)(iVar5))[34].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[34].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_84 = (((vtbl_entry*)(iVar5))[35].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[35].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_80 = (((vtbl_entry*)(iVar5))[36].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[36].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_154 = (((vtbl_entry*)(iVar5))[37].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[37].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_10c = (((vtbl_entry*)(iVar5))[37].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[37].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_c4 = (((vtbl_entry*)(iVar5))[37].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[37].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_7c = (((vtbl_entry*)(iVar5))[37].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[37].adj);
  apply_struct_fields_via_setters(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xd4),&_cfg_198.uStack_198
              );
  apply_struct_fields_via_setters(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xd8),&_cfg_198.uStack_150
              );
  apply_struct_fields_via_setters(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xdc),&_cfg_198.uStack_108
              );
  apply_struct_fields_via_setters(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xe0),&_cfg_198.uStack_c0)
  ;
  _cfg_198.aiStack_78[0] = 0;
  _cfg_198.aiStack_78[3] = 0xc0;
  _cfg_198.aiStack_78[1] = 0;
  _cfg_198.aiStack_78[4] = 0;
  _cfg_198.uStack_64 = 0;
  _cfg_198.aiStack_78[2] = 0x8000;
  _cfg_198.uStack_63 = 0;
  _cfg_198.uStack_62 = 1;
  _cfg_198.uStack_61 = 0;
  _cfg_198.uStack_5d = 1;
  _cfg_198.uStack_57 = 1;
  _cfg_198.uStack_60 = 0;
  _cfg_198.aiStack_54[2] = 0x8000;
  _cfg_198.uStack_5f = 0;
  _cfg_198.uStack_5e = 0;
  _cfg_198.uStack_5c = 0;
  _cfg_198.uStack_5b = 0;
  _cfg_198.uStack_5a = 0;
  _cfg_198.uStack_59 = 0;
  _cfg_198.uStack_58 = 0;
  _cfg_198.aiStack_54[0] = 0;
  _cfg_198.aiStack_54[1] = 0;
  _cfg_198.aiStack_54[3] = 0xc0;
  _cfg_198.aiStack_54[4] = 0;
  _cfg_198.uStack_40 = 0;
  _cfg_198.uStack_3f = 0;
  _cfg_198.uStack_3e = 1;
  _cfg_198.uStack_3d = 0;
  _cfg_198.uStack_3c = 0;
  _cfg_198.uStack_3b = 0;
  _cfg_198.uStack_3a = 0;
  _cfg_198.uStack_38 = 0;
  _cfg_198.uStack_37 = 0;
  _cfg_198.uStack_36 = 0;
  _cfg_198.uStack_35 = 0;
  _cfg_198.uStack_34 = 0;
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_39 = _cfg_198.uStack_3e;
  _cfg_198.uStack_33 = _cfg_198.uStack_3e;
  iVar5 = (((vtbl_entry*)(iVar5))[38].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[38].adj);
  if (iVar5 == 2) {
    _cfg_198.aiStack_78[0] = 0x8000;
    _cfg_198.aiStack_54[0] = 0x8000;
  }
  else if (iVar5 == 1) {
    _cfg_198.aiStack_78[0] = 0x4000;
    _cfg_198.aiStack_54[0] = 0x4000;
  }
  else if (iVar5 == 0) {
    _cfg_198.aiStack_78[0] = 0;
    _cfg_198.aiStack_54[0] = 0;
  }
  else if (iVar5 == 3) {
    _cfg_198.aiStack_78[0] = 0xc000;
    _cfg_198.aiStack_54[0] = 0xc000;
  }
  iVar5 = **(int **)((int)param_1 + 0x30);
  iVar5 = (((vtbl_entry*)(iVar5))[39].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[39].adj);
  if (iVar5 == 0) {
    _cfg_198.aiStack_78[1] = 0;
    _cfg_198.aiStack_54[1] = 0;
  }
  else if (iVar5 == 1) {
    _cfg_198.aiStack_78[1] = 0x400;
    _cfg_198.aiStack_54[1] = 0x400;
  }
  else if (iVar5 == 2) {
    _cfg_198.aiStack_78[1] = 0x600;
    _cfg_198.aiStack_54[1] = 0x600;
  }
  else if (iVar5 == 3) {
    _cfg_198.aiStack_78[1] = 0x200;
    _cfg_198.aiStack_54[1] = 0x200;
  }
  _cfg_198.aiStack_78[2] = 0x8000;
  _cfg_198.aiStack_54[2] = 0xc000;
  _cfg_198.aiStack_78[4] = 0;
  _cfg_198.aiStack_54[4] = 0;
  _cfg_198.aiStack_78[3] = 0;
  _cfg_198.aiStack_54[3] = 0;
  _cfg_198.uStack_64 = 0;
  _cfg_198.uStack_63 = 0;
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_62 = (((vtbl_entry*)(iVar5))[40].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[40].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_5f = (((vtbl_entry*)(iVar5))[8].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[8].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_5e = (((vtbl_entry*)(iVar5))[9].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[9].adj);
  _cfg_198.uStack_61 = 0;
  _cfg_198.uStack_60 = 0;
  _cfg_198.uStack_5d = 1;
  _cfg_198.uStack_5c = 0;
  _cfg_198.uStack_59 = 0;
  _cfg_198.uStack_5a = 0;
  _cfg_198.uStack_58 = 0;
  _cfg_198.uStack_57 = 0;
  _cfg_198.uStack_40 = 0;
  _cfg_198.uStack_3f = 0;
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_5b = _cfg_198.uStack_5d;
  _cfg_198.uStack_3e = (((vtbl_entry*)(iVar5))[40].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[40].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_3b = (((vtbl_entry*)(iVar5))[8].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[8].adj);
  iVar5 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_3a = (((vtbl_entry*)(iVar5))[9].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar5))[9].adj);
  _cfg_198.uStack_3d = 0;
  _cfg_198.uStack_3c = 0;
  _cfg_198.uStack_39 = 1;
  _cfg_198.uStack_38 = 0;
  _cfg_198.uStack_35 = 0;
  _cfg_198.uStack_36 = 0;
  _cfg_198.uStack_34 = 0;
  _cfg_198.uStack_33 = 0;
  if ((*(ushort *)(*(int *)((int)param_1 + 0x54) + 0x10) < 0x55) ||
     (_cfg_198.uStack_37 = _cfg_198.uStack_39, *(char *)(*(int *)((int)param_1 + 0x54) + 0x5c) != '\0')) {
    _cfg_198.uStack_5b = 0;
    _cfg_198.uStack_37 = 0;
  }
  cVar1 = read_sysparam_byte(*(uint8_t **)((int)param_1 + 0x48));
  if ((cVar1 != '\0') &&
     (iVar5 = get_sysparam_store_byte((void*)(*(uint32_t *)((int)param_1 + 0x48)),0x1b), iVar5 == 0)) {
    _cfg_198.uStack_5b = 0;
    _cfg_198.uStack_37 = 0;
  }
  apply_pipeline_config_to_channels(*(int *)((int)param_1 + 0x28),*(int **)((int)param_1 + 0xec),_cfg_198.aiStack_78);
  apply_pipeline_config_to_channels(*(int *)((int)param_1 + 0x28),*(int **)((int)param_1 + 0xf0),_cfg_198.aiStack_54);
  _cfg_30.auStack_30[4] = 0;
  _cfg_30.auStack_30[5] = 0;
  _cfg_30.auStack_30[6] = 0;
  _cfg_30.auStack_30[7] = 0;
  _cfg_30.auStack_30[0] = *(uint16_t *)(*(int *)((int)param_1 + 0x54) + 0x38);
  _cfg_30.auStack_30[1] = *(uint16_t *)(*(int *)((int)param_1 + 0x54) + 0x3a);
  _cfg_30.auStack_30[2] = *(uint16_t *)(*(int *)((int)param_1 + 0x54) + 0x3c);
  _cfg_30.auStack_30[3] = *(uint16_t *)(*(int *)((int)param_1 + 0x54) + 0x3e);
  _cfg_30.uStack_20 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0x28);
  _cfg_30.uStack_1c = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0x2c);
  _cfg_30.uStack_18 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0x30);
  _cfg_30.uStack_14 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0x34);
  write_fourteen_mmio_values(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xec),&_cfg_30.auStack_30[0])
  ;
  write_fourteen_mmio_values(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xf0),&_cfg_30.auStack_30[0])
  ;
  iVar5 = *(int *)((int)param_1 + 0x28);
  iVar4 = *(int *)(*(int *)((int)param_1 + 0x2c) + 4);
  uVar2 = (((vtbl_entry*)(iVar4))[40].fn)
                    (*(int *)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar4))[40].adj);
  *(uint8_t *)(iVar5 + 0xc) = uVar2;
  configure_peripheral_via_function_pointers(*(uint32_t *)((int)param_1 + 0x28));
  return;
}

/* @k10d populate_and_send_four_property_structs @ 0x1041eeb0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Populates four large stack structures with values from virtual object properties and
 *   sends them via helper functions.
 * summary:
 *   The function reads numerous properties from a virtual object (via vtable calls on the
 *   pointer at param_1+0x30) to populate four large stack-based structures. It calculates
 *   specific offsets and flags based on enumerated values (e.g., mapping 0-3 to 0, 4, 8,
 *   12). It then calls dispatch_seven_byte_command and apply_struct_fields_via_setters to
 *   transmit these structures. Finally, it initializes two smaller structs with
 *   timing/offset values (0x2000) and sends them via write_fourteen_mmio_values, and
 *   updates a status byte in the object.
 * @end */

void capture_seq_ctrl_send_property_structs(void *param_1)

{
  struct {
    uint8_t uStack_198;
    uint8_t uStack_197;
    uint8_t uStack_196;
    uint8_t uStack_195;
    uint8_t uStack_194;
    uint32_t uStack_190;
    uint32_t uStack_18c;
    uint16_t uStack_188;
    uint16_t uStack_186;
    uint16_t uStack_184;
    uint16_t uStack_182;
    uint16_t uStack_180;
    int iStack_17c;
    uint32_t uStack_178;
    uint32_t uStack_174;
    uint32_t uStack_170;
    uint8_t uStack_16c;
    uint16_t uStack_16a;
    uint16_t uStack_168;
    uint16_t uStack_166;
    uint16_t uStack_164;
    uint16_t uStack_162;
    uint16_t uStack_160;
    uint32_t uStack_15c;
    uint32_t uStack_158;
    uint32_t uStack_154;
    uint8_t uStack_150;
    uint8_t uStack_14f;
    uint8_t uStack_14e;
    uint8_t uStack_14d;
    uint8_t uStack_14c;
    uint32_t uStack_148;
    uint32_t uStack_144;
    uint16_t uStack_140;
    uint16_t uStack_13e;
    uint16_t uStack_13c;
    uint16_t uStack_13a;
    uint16_t uStack_138;
    int iStack_134;
    uint32_t uStack_130;
    uint32_t uStack_12c;
    uint32_t uStack_128;
    uint8_t uStack_124;
    uint16_t uStack_122;
    uint16_t uStack_120;
    uint16_t uStack_11e;
    uint16_t uStack_11c;
    uint16_t uStack_11a;
    uint16_t uStack_118;
    uint32_t uStack_114;
    uint32_t uStack_110;
    uint32_t uStack_10c;
    uint8_t uStack_108;
    uint8_t uStack_107;
    uint8_t uStack_106;
    uint8_t uStack_105;
    uint8_t uStack_104;
    uint32_t uStack_100;
    uint32_t uStack_fc;
    uint16_t uStack_f8;
    uint16_t uStack_f6;
    uint16_t uStack_f4;
    uint16_t uStack_f2;
    uint16_t uStack_f0;
    int iStack_ec;
    uint32_t uStack_e8;
    uint32_t uStack_e4;
    uint32_t uStack_e0;
    uint8_t uStack_dc;
    uint16_t uStack_da;
    uint16_t uStack_d8;
    uint16_t uStack_d6;
    uint16_t uStack_d4;
    uint16_t uStack_d2;
    uint16_t uStack_d0;
    uint32_t uStack_cc;
    uint32_t uStack_c8;
    uint32_t uStack_c4;
    uint8_t uStack_c0;
    uint8_t uStack_bf;
    uint8_t uStack_be;
    uint8_t uStack_bd;
    uint8_t uStack_bc;
    uint32_t uStack_b8;
    uint32_t uStack_b4;
    uint16_t uStack_b0;
    uint16_t uStack_ae;
    uint16_t uStack_ac;
    uint16_t uStack_aa;
    uint16_t uStack_a8;
    int iStack_a4;
    uint32_t uStack_a0;
    uint32_t uStack_9c;
    uint32_t uStack_98;
    uint8_t uStack_94;
    uint16_t uStack_92;
    uint16_t uStack_90;
    uint16_t uStack_8e;
    uint16_t uStack_8c;
    uint16_t uStack_8a;
    uint16_t uStack_88;
    uint32_t uStack_84;
    uint32_t uStack_80;
    uint32_t uStack_7c;
    int aiStack_78[5];  /* +0x120 */
    uint8_t uStack_64;  /* +0x134 */
    uint8_t uStack_63;  /* +0x135 */
    uint8_t uStack_62;  /* +0x136 */
    uint8_t uStack_61;  /* +0x137 */
    uint8_t uStack_60;  /* +0x138 */
    uint8_t uStack_5f;  /* +0x139 */
    uint8_t uStack_5e;  /* +0x13a */
    uint8_t uStack_5d;  /* +0x13b */
    uint8_t uStack_5c;  /* +0x13c */
    uint8_t uStack_5b;  /* +0x13d */
    uint8_t uStack_5a;  /* +0x13e */
    uint8_t uStack_59;  /* +0x13f */
    uint8_t uStack_58;  /* +0x140 */
    uint8_t uStack_57;  /* +0x141 */
    uint8_t _pad_142[2];  /* +0x142 */
    int aiStack_54[5];  /* +0x144 */
    uint8_t uStack_40;  /* +0x158 */
    uint8_t uStack_3f;  /* +0x159 */
    uint8_t uStack_3e;  /* +0x15a */
    uint8_t uStack_3d;  /* +0x15b */
    uint8_t uStack_3c;  /* +0x15c */
    uint8_t uStack_3b;  /* +0x15d */
    uint8_t uStack_3a;  /* +0x15e */
    uint8_t uStack_39;  /* +0x15f */
    uint8_t uStack_38;  /* +0x160 */
    uint8_t uStack_37;  /* +0x161 */
    uint8_t uStack_36;  /* +0x162 */
    uint8_t uStack_35;  /* +0x163 */
    uint8_t uStack_34;  /* +0x164 */
    uint8_t uStack_33;  /* +0x165 */
  
  uint8_t tail_[15];
} _cfg_198;
  struct {
    uint8_t uStack_d;
    uint8_t uStack_c;
    uint8_t uStack_b;
    uint8_t uStack_a;
    uint8_t uStack_9;
  } _cfg_d;
  int iVar1;
  uint8_t uVar2;
  uint32_t uVar3;
  int iVar4;
  struct {   /* stock frame layout: the callee reads past auStack_30 */
    uint16_t auStack_30[8];
    uint32_t uStack_20;
    uint32_t uStack_1c;
    uint32_t uStack_18;
    uint32_t uStack_14;
  
  uint8_t tail_[3];
} _cfg_30;
  _cfg_d.uStack_d = 1;
  _cfg_d.uStack_c = 1;
  _cfg_d.uStack_b = 1;
  _cfg_d.uStack_a = 1;
  _cfg_d.uStack_9 = 1;
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_d.uStack_d = (((vtbl_entry*)(iVar4))[8].fn)
                       ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[8].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_d.uStack_c = (((vtbl_entry*)(iVar4))[9].fn)
                       ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[9].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_d.uStack_b = (((vtbl_entry*)(iVar4))[40].fn)
                       ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[40].adj);
  _cfg_d.uStack_a = 1;
  _cfg_d.uStack_9 = _cfg_d.uStack_a;
  dispatch_seven_byte_command(*(uint32_t *)((int)param_1 + 0x28),&_cfg_d.uStack_d);
  _cfg_198.uStack_198 = 1;
  _cfg_198.uStack_197 = 0;
  _cfg_198.uStack_196 = 0;
  _cfg_198.uStack_195 = 0;
  _cfg_198.uStack_194 = 0;
  _cfg_198.uStack_190 = 8;
  _cfg_198.uStack_18c = 0;
  _cfg_198.uStack_188 = 0;
  _cfg_198.uStack_186 = 0;
  _cfg_198.uStack_184 = 0;
  _cfg_198.uStack_182 = 0;
  _cfg_198.uStack_180 = 0;
  _cfg_198.iStack_17c = 0;
  _cfg_198.uStack_178 = 0;
  _cfg_198.uStack_174 = 0;
  _cfg_198.uStack_170 = 0;
  _cfg_198.uStack_16c = 0;
  _cfg_198.uStack_16a = 0;
  _cfg_198.uStack_168 = 0;
  _cfg_198.uStack_166 = 0;
  _cfg_198.uStack_164 = 0;
  _cfg_198.uStack_162 = 1;
  _cfg_198.uStack_160 = 1;
  _cfg_198.uStack_154 = 0x80000000/*SDRAM*/;
  _cfg_198.uStack_15c = 0;
  _cfg_198.uStack_158 = 0;
  _cfg_198.uStack_150 = 1;
  _cfg_198.uStack_14f = 0;
  _cfg_198.uStack_14e = 0;
  _cfg_198.uStack_14d = 0;
  _cfg_198.uStack_14c = 0;
  _cfg_198.uStack_148 = 8;
  _cfg_198.uStack_144 = 0;
  _cfg_198.uStack_140 = 0;
  _cfg_198.uStack_13e = 0;
  _cfg_198.uStack_13c = 0;
  _cfg_198.uStack_13a = 0;
  _cfg_198.uStack_138 = 0;
  _cfg_198.iStack_134 = 0;
  _cfg_198.uStack_130 = 0;
  _cfg_198.uStack_12c = 0;
  _cfg_198.uStack_128 = 0;
  _cfg_198.uStack_124 = 0;
  _cfg_198.uStack_122 = 0;
  _cfg_198.uStack_120 = 0;
  _cfg_198.uStack_11e = 0;
  _cfg_198.uStack_11c = 0;
  _cfg_198.uStack_11a = 1;
  _cfg_198.uStack_118 = 1;
  _cfg_198.uStack_10c = 0x80000000/*SDRAM*/;
  _cfg_198.uStack_114 = 0;
  _cfg_198.uStack_110 = 0;
  _cfg_198.uStack_108 = 1;
  _cfg_198.uStack_107 = 0;
  _cfg_198.uStack_106 = 0;
  _cfg_198.uStack_105 = 0;
  _cfg_198.uStack_104 = 0;
  _cfg_198.uStack_fc = 0;
  _cfg_198.uStack_100 = 8;
  _cfg_198.uStack_f8 = 0;
  _cfg_198.uStack_f6 = 0;
  _cfg_198.uStack_f4 = 0;
  _cfg_198.uStack_f2 = 0;
  _cfg_198.uStack_f0 = 0;
  _cfg_198.iStack_ec = 0;
  _cfg_198.uStack_e8 = 0;
  _cfg_198.uStack_e4 = 0;
  _cfg_198.uStack_e0 = 0;
  _cfg_198.uStack_dc = 0;
  _cfg_198.uStack_da = 0;
  _cfg_198.uStack_d8 = 0;
  _cfg_198.uStack_d6 = 0;
  _cfg_198.uStack_d4 = 0;
  _cfg_198.uStack_d2 = 1;
  _cfg_198.uStack_d0 = 1;
  _cfg_198.uStack_c4 = 0x80000000/*SDRAM*/;
  _cfg_198.uStack_cc = 0;
  _cfg_198.uStack_c8 = 0;
  _cfg_198.uStack_c0 = 1;
  _cfg_198.uStack_bf = 0;
  _cfg_198.uStack_be = 0;
  _cfg_198.uStack_bd = 0;
  _cfg_198.uStack_bc = 0;
  _cfg_198.uStack_b8 = 8;
  _cfg_198.uStack_b4 = 0;
  _cfg_198.uStack_b0 = 0;
  _cfg_198.uStack_ae = 0;
  _cfg_198.uStack_ac = 0;
  _cfg_198.uStack_aa = 0;
  _cfg_198.uStack_a8 = 0;
  _cfg_198.iStack_a4 = 0;
  _cfg_198.uStack_a0 = 0;
  _cfg_198.uStack_9c = 0;
  _cfg_198.uStack_98 = 0;
  _cfg_198.uStack_94 = 0;
  _cfg_198.uStack_92 = 0;
  _cfg_198.uStack_90 = 0;
  _cfg_198.uStack_8e = 0;
  _cfg_198.uStack_8c = 0;
  _cfg_198.uStack_8a = 1;
  _cfg_198.uStack_88 = 1;
  _cfg_198.uStack_7c = 0x80000000/*SDRAM*/;
  _cfg_198.uStack_84 = 0;
  _cfg_198.uStack_80 = 0;
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_198 = (((vtbl_entry*)(iVar4))[7].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[7].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_150 = (((vtbl_entry*)(iVar4))[7].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[7].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_108 = (((vtbl_entry*)(iVar4))[7].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[7].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_c0 = (((vtbl_entry*)(iVar4))[7].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[7].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_197 = (((vtbl_entry*)(iVar4))[8].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[8].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_14f = (((vtbl_entry*)(iVar4))[8].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[8].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_107 = (((vtbl_entry*)(iVar4))[8].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[8].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_bf = (((vtbl_entry*)(iVar4))[8].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[8].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_196 = (((vtbl_entry*)(iVar4))[9].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[9].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_14e = (((vtbl_entry*)(iVar4))[9].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[9].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_106 = (((vtbl_entry*)(iVar4))[9].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[9].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_be = (((vtbl_entry*)(iVar4))[9].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[9].adj);
  _cfg_198.uStack_195 = 0;
  _cfg_198.uStack_14d = 0;
  _cfg_198.uStack_105 = 0;
  _cfg_198.uStack_bd = 0;
  uVar3 = 8;
  iVar4 = **(int **)((int)param_1 + 0x30);
  iVar4 = (((vtbl_entry*)(iVar4))[11].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[11].adj);
  if (iVar4 == 0) {
    uVar3 = 0;
  }
  else if (iVar4 == 1) {
    uVar3 = 4;
  }
  else if (iVar4 == 2) {
    uVar3 = 8;
  }
  else if (iVar4 == 3) {
    uVar3 = 0xc;
  }
  _cfg_198.uStack_18c = 0;
  _cfg_198.uStack_144 = 0;
  _cfg_198.uStack_fc = 0;
  _cfg_198.uStack_b4 = 0;
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_190 = uVar3;
  _cfg_198.uStack_148 = uVar3;
  _cfg_198.uStack_100 = uVar3;
  _cfg_198.uStack_b8 = uVar3;
  _cfg_198.uStack_188 = (((vtbl_entry*)(iVar4))[12].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[12].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_140 = (((vtbl_entry*)(iVar4))[12].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[12].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_f8 = (((vtbl_entry*)(iVar4))[12].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[12].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_b0 = (((vtbl_entry*)(iVar4))[12].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[12].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_186 = (((vtbl_entry*)(iVar4))[13].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[13].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_13e = (((vtbl_entry*)(iVar4))[13].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[13].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_f6 = (((vtbl_entry*)(iVar4))[13].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[13].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_ae = (((vtbl_entry*)(iVar4))[13].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[13].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_184 = (((vtbl_entry*)(iVar4))[16].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[16].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_13c = (((vtbl_entry*)(iVar4))[16].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[16].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_f4 = (((vtbl_entry*)(iVar4))[16].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[16].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_ac = (((vtbl_entry*)(iVar4))[16].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[16].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_182 = (((vtbl_entry*)(iVar4))[17].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[17].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_13a = (((vtbl_entry*)(iVar4))[17].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[17].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_f2 = (((vtbl_entry*)(iVar4))[17].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[17].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_aa = (((vtbl_entry*)(iVar4))[17].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[17].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_180 = (((vtbl_entry*)(iVar4))[19].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[19].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_138 = (((vtbl_entry*)(iVar4))[19].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[19].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_f0 = (((vtbl_entry*)(iVar4))[19].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[19].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_a8 = (((vtbl_entry*)(iVar4))[19].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[19].adj);
  _cfg_198.uStack_174 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 8);
  _cfg_198.uStack_12c = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 8);
  _cfg_198.uStack_e4 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 8);
  _cfg_198.uStack_9c = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 8);
  _cfg_198.uStack_170 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0xc);
  _cfg_198.uStack_128 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0xc);
  _cfg_198.uStack_e0 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0xc);
  _cfg_198.uStack_98 = *(uint32_t *)(*(int *)((int)param_1 + 0x54) + 0xc);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_16a = (((vtbl_entry*)(iVar4))[23].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[23].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_122 = (((vtbl_entry*)(iVar4))[23].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[23].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_da = (((vtbl_entry*)(iVar4))[23].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[23].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_92 = (((vtbl_entry*)(iVar4))[23].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[23].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_168 = (((vtbl_entry*)(iVar4))[24].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[24].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_120 = (((vtbl_entry*)(iVar4))[24].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[24].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_d8 = (((vtbl_entry*)(iVar4))[24].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[24].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_90 = (((vtbl_entry*)(iVar4))[24].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[24].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_166 = (((vtbl_entry*)(iVar4))[25].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar4 + 200));
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_11e = (((vtbl_entry*)(iVar4))[25].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar4 + 200));
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_d6 = (((vtbl_entry*)(iVar4))[25].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar4 + 200));
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_8e = (((vtbl_entry*)(iVar4))[25].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar4 + 200));
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_164 = (((vtbl_entry*)(iVar4))[26].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[26].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_11c = (((vtbl_entry*)(iVar4))[26].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[26].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_d4 = (((vtbl_entry*)(iVar4))[26].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[26].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_8c = (((vtbl_entry*)(iVar4))[26].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[26].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_162 = (((vtbl_entry*)(iVar4))[27].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[27].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_11a = (((vtbl_entry*)(iVar4))[27].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[27].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_d2 = (((vtbl_entry*)(iVar4))[27].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[27].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_8a = (((vtbl_entry*)(iVar4))[27].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[27].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_160 = (((vtbl_entry*)(iVar4))[28].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[28].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_118 = (((vtbl_entry*)(iVar4))[28].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[28].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_d0 = (((vtbl_entry*)(iVar4))[28].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[28].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_88 = (((vtbl_entry*)(iVar4))[28].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[28].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_194 = (((vtbl_entry*)(iVar4))[10].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[10].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_14c = (((vtbl_entry*)(iVar4))[10].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[10].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_104 = (((vtbl_entry*)(iVar4))[10].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[10].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_bc = (((vtbl_entry*)(iVar4))[10].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[10].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_16c = (((vtbl_entry*)(iVar4))[22].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[22].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_124 = (((vtbl_entry*)(iVar4))[22].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[22].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_dc = (((vtbl_entry*)(iVar4))[22].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[22].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_94 = (((vtbl_entry*)(iVar4))[22].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[22].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  iVar1 = (((vtbl_entry*)(iVar4))[7].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[7].adj);
  iVar4 = 0x40;
  if (iVar1 == 0) {
    iVar4 = 0x20;
  }
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_198.iStack_17c = (((vtbl_entry*)(iVar1))[19].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[19].adj);
  _cfg_198.iStack_17c = _cfg_198.iStack_17c + iVar4;
  iVar1 = **(int **)((int)param_1 + 0x30);
  iVar1 = (((vtbl_entry*)(iVar1))[19].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[19].adj);
  _cfg_198.iStack_134 = iVar4 + iVar1 * -3;
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_198.iStack_ec = (((vtbl_entry*)(iVar1))[19].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[19].adj);
  _cfg_198.iStack_ec = _cfg_198.iStack_ec + iVar4;
  iVar1 = **(int **)((int)param_1 + 0x30);
  iVar1 = (((vtbl_entry*)(iVar1))[19].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[19].adj);
  _cfg_198.iStack_a4 = iVar4 + iVar1 * -3;
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_15c = (((vtbl_entry*)(iVar4))[29].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[29].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_158 = (((vtbl_entry*)(iVar4))[30].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[30].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_114 = (((vtbl_entry*)(iVar4))[31].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[31].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_110 = (((vtbl_entry*)(iVar4))[32].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[32].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_cc = (((vtbl_entry*)(iVar4))[33].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[33].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_c8 = (((vtbl_entry*)(iVar4))[34].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[34].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_84 = (((vtbl_entry*)(iVar4))[35].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[35].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_80 = (((vtbl_entry*)(iVar4))[36].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[36].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_154 = (((vtbl_entry*)(iVar4))[37].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[37].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_10c = (((vtbl_entry*)(iVar4))[37].fn)
                         ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[37].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_c4 = (((vtbl_entry*)(iVar4))[37].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[37].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_7c = (((vtbl_entry*)(iVar4))[37].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[37].adj);
  apply_struct_fields_via_setters(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xd4),&_cfg_198.uStack_198
              );
  apply_struct_fields_via_setters(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xd8),&_cfg_198.uStack_150
              );
  apply_struct_fields_via_setters(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xdc),&_cfg_198.uStack_108
              );
  apply_struct_fields_via_setters(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xe0),&_cfg_198.uStack_c0)
  ;
  _cfg_198.aiStack_78[0] = 0;
  _cfg_198.aiStack_78[3] = 0xc0;
  _cfg_198.aiStack_78[1] = 0;
  _cfg_198.aiStack_78[4] = 0;
  _cfg_198.uStack_64 = 0;
  _cfg_198.aiStack_78[2] = 0x8000;
  _cfg_198.uStack_63 = 0;
  _cfg_198.uStack_62 = 1;
  _cfg_198.uStack_5d = 1;
  _cfg_198.uStack_57 = 1;
  _cfg_198.uStack_61 = 0;
  _cfg_198.aiStack_54[2] = 0x8000;
  _cfg_198.uStack_60 = 0;
  _cfg_198.uStack_5f = 0;
  _cfg_198.uStack_5e = 0;
  _cfg_198.uStack_5c = 0;
  _cfg_198.uStack_5b = 0;
  _cfg_198.uStack_5a = 0;
  _cfg_198.uStack_59 = 0;
  _cfg_198.uStack_58 = 0;
  _cfg_198.aiStack_54[0] = 0;
  _cfg_198.aiStack_54[1] = 0;
  _cfg_198.aiStack_54[3] = 0xc0;
  _cfg_198.aiStack_54[4] = 0;
  _cfg_198.uStack_40 = 0;
  _cfg_198.uStack_3f = 0;
  _cfg_198.uStack_3e = 1;
  _cfg_198.uStack_3d = 0;
  _cfg_198.uStack_3c = 0;
  _cfg_198.uStack_3b = 0;
  _cfg_198.uStack_3a = 0;
  _cfg_198.uStack_38 = 0;
  _cfg_198.uStack_37 = 0;
  _cfg_198.uStack_36 = 0;
  _cfg_198.uStack_35 = 0;
  _cfg_198.uStack_34 = 0;
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_39 = _cfg_198.uStack_3e;
  _cfg_198.uStack_33 = _cfg_198.uStack_3e;
  iVar4 = (((vtbl_entry*)(iVar4))[38].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[38].adj);
  if (iVar4 == 2) {
    _cfg_198.aiStack_78[0] = 0x8000;
    _cfg_198.aiStack_54[0] = 0x8000;
  }
  else if (iVar4 == 1) {
    _cfg_198.aiStack_78[0] = 0x4000;
    _cfg_198.aiStack_54[0] = 0x4000;
  }
  else if (iVar4 == 0) {
    _cfg_198.aiStack_78[0] = 0;
    _cfg_198.aiStack_54[0] = 0;
  }
  else if (iVar4 == 3) {
    _cfg_198.aiStack_78[0] = 0xc000;
    _cfg_198.aiStack_54[0] = 0xc000;
  }
  iVar4 = **(int **)((int)param_1 + 0x30);
  iVar4 = (((vtbl_entry*)(iVar4))[39].fn)
                    ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[39].adj);
  if (iVar4 == 0) {
    _cfg_198.aiStack_78[1] = 0;
    _cfg_198.aiStack_54[1] = 0;
  }
  else if (iVar4 == 1) {
    _cfg_198.aiStack_78[1] = 0x400;
    _cfg_198.aiStack_54[1] = 0x400;
  }
  else if (iVar4 == 2) {
    _cfg_198.aiStack_78[1] = 0x600;
    _cfg_198.aiStack_54[1] = 0x600;
  }
  else if (iVar4 == 3) {
    _cfg_198.aiStack_78[1] = 0x200;
    _cfg_198.aiStack_54[1] = 0x200;
  }
  _cfg_198.aiStack_78[2] = 0x8000;
  _cfg_198.aiStack_54[2] = 0xc000;
  _cfg_198.aiStack_78[4] = 0;
  _cfg_198.aiStack_54[4] = 0;
  _cfg_198.aiStack_78[3] = 0;
  _cfg_198.aiStack_54[3] = 0;
  _cfg_198.uStack_64 = 0;
  _cfg_198.uStack_63 = 0;
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_62 = (((vtbl_entry*)(iVar4))[40].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[40].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_5f = (((vtbl_entry*)(iVar4))[8].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[8].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_5e = (((vtbl_entry*)(iVar4))[9].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[9].adj);
  _cfg_198.uStack_61 = 0;
  _cfg_198.uStack_60 = 0;
  _cfg_198.uStack_5d = 1;
  _cfg_198.uStack_5c = 0;
  _cfg_198.uStack_5b = 0;
  _cfg_198.uStack_59 = 0;
  _cfg_198.uStack_5a = 0;
  _cfg_198.uStack_58 = 0;
  _cfg_198.uStack_57 = 0;
  _cfg_198.uStack_40 = 0;
  _cfg_198.uStack_3f = 0;
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_3e = (((vtbl_entry*)(iVar4))[40].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[40].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_3b = (((vtbl_entry*)(iVar4))[8].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[8].adj);
  iVar4 = **(int **)((int)param_1 + 0x30);
  _cfg_198.uStack_3a = (((vtbl_entry*)(iVar4))[9].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar4))[9].adj);
  _cfg_198.uStack_3d = 0;
  _cfg_198.uStack_3c = 0;
  _cfg_198.uStack_39 = 1;
  _cfg_198.uStack_38 = 0;
  _cfg_198.uStack_37 = 0;
  _cfg_198.uStack_35 = 0;
  _cfg_198.uStack_36 = 0;
  _cfg_198.uStack_34 = 0;
  _cfg_198.uStack_33 = 0;
  apply_pipeline_config_to_channels(*(int *)((int)param_1 + 0x28),*(int **)((int)param_1 + 0xec),_cfg_198.aiStack_78);
  apply_pipeline_config_to_channels(*(int *)((int)param_1 + 0x28),*(int **)((int)param_1 + 0xf0),_cfg_198.aiStack_54);
  _cfg_30.auStack_30[4] = 0;
  _cfg_30.auStack_30[5] = 0;
  _cfg_30.auStack_30[6] = 0;
  _cfg_30.auStack_30[7] = 0;
  _cfg_30.auStack_30[0] = 0;
  _cfg_30.auStack_30[1] = 0;
  _cfg_30.auStack_30[2] = 0;
  _cfg_30.auStack_30[3] = 0;
  _cfg_30.uStack_20 = 0x2000;
  _cfg_30.uStack_1c = 0x2000;
  _cfg_30.uStack_18 = 0x2000;
  _cfg_30.uStack_14 = 0x2000;
  write_fourteen_mmio_values(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xec),&_cfg_30.auStack_30[0])
  ;
  write_fourteen_mmio_values(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xf0),&_cfg_30.auStack_30[0])
  ;
  iVar4 = *(int *)((int)param_1 + 0x28);
  iVar1 = *(int *)(*(int *)((int)param_1 + 0x2c) + 4);
  uVar2 = (((vtbl_entry*)(iVar1))[40].fn)
                    (*(int *)((int)param_1 + 0x2c) + (int)((vtbl_entry*)(iVar1))[40].adj);
  *(uint8_t *)(iVar4 + 0xc) = uVar2;
  configure_peripheral_via_function_pointers(*(uint32_t *)((int)param_1 + 0x28));
  return;
}

/* @k10d invoke_virtual_method_batch @ 0x1041fd74
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 097_display_spi_state (unit names are model-proposed)
 * purpose:
 *   Invokes ten virtual methods on an object and passes the results to a helper function.
 * summary:
 *   The function retrieves a pointer from param_1+0x30 and uses it to call ten virtual
 *   methods (slots 0x194 through 0x1dc) with adjusted 'this' pointers. It stores the return
 *   values in a local stack array, appends four constant values (0x4c, 0x4a, 0x4a, 0x1c),
 *   and passes this array to write_parameter_block_to_mmio twice with different parameters
 *   from param_1. The specific role of the virtual methods and the helper function is not
 *   determinable from the provided context.
 * @end */

void capture_seq_ctrl_invoke_vmethod_batch(void *param_1)

{
  struct {
    uint16_t uStack_2c;
    uint16_t uStack_2a;
    uint16_t uStack_28;
    uint16_t uStack_26;
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint16_t uStack_1c;
    uint16_t uStack_1a;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_2c;
  int iVar1;
  _cfg_2c.uStack_2c = 0;
  _cfg_2c.uStack_2a = 0;
  _cfg_2c.uStack_28 = 0;
  _cfg_2c.uStack_26 = 0;
  _cfg_2c.uStack_24 = 0;
  _cfg_2c.uStack_22 = 0;
  _cfg_2c.uStack_20 = 0;
  _cfg_2c.uStack_1e = 0;
  _cfg_2c.uStack_1c = 0;
  _cfg_2c.uStack_1a = 0;
  _cfg_2c.uStack_18 = 0;
  _cfg_2c.uStack_16 = 0;
  _cfg_2c.uStack_14 = 0;
  _cfg_2c.uStack_12 = 0;
  _cfg_2c.uStack_10 = 0;
  _cfg_2c.uStack_e = 0;
  _cfg_2c.uStack_c = 0;
  _cfg_2c.uStack_a = 0;
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_2c.uStack_2c = (((vtbl_entry*)(iVar1))[50].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)*(short *)(iVar1 + 400));
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_2c.uStack_2a = (((vtbl_entry*)(iVar1))[51].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[51].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_2c.uStack_28 = (((vtbl_entry*)(iVar1))[52].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[52].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_2c.uStack_26 = (((vtbl_entry*)(iVar1))[53].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[53].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_2c.uStack_24 = (((vtbl_entry*)(iVar1))[54].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[54].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_2c.uStack_22 = (((vtbl_entry*)(iVar1))[55].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[55].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_2c.uStack_20 = (((vtbl_entry*)(iVar1))[56].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[56].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_2c.uStack_1e = (((vtbl_entry*)(iVar1))[57].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[57].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_2c.uStack_1c = (((vtbl_entry*)(iVar1))[58].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[58].adj);
  iVar1 = **(int **)((int)param_1 + 0x30);
  _cfg_2c.uStack_1a = (((vtbl_entry*)(iVar1))[59].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar1))[59].adj);
  _cfg_2c.uStack_18 = 0x4c;
  _cfg_2c.uStack_16 = 0x4a;
  _cfg_2c.uStack_14 = 0x4a;
  _cfg_2c.uStack_12 = 0x1c;
  write_parameter_block_to_mmio(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xec),&_cfg_2c.uStack_2c)
  ;
  write_parameter_block_to_mmio(*(uint32_t *)((int)param_1 + 0x28),*(uint32_t *)((int)param_1 + 0xf0),&_cfg_2c.uStack_2c)
  ;
  return;
}

/* @k10d build_capture_status_packet_1041fee6 @ 0x1041fee6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 097_display_spi_state (unit names are model-proposed)
 * @end */

void capture_seq_ctrl_build_status_pkt(void *param_1,int param_2)

{
  struct {
    uint16_t uStack_24;
    uint16_t uStack_22;
    uint16_t uStack_20;
    uint16_t uStack_1e;
    uint32_t uStack_1c;
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint32_t uStack_10;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_24;
  char cVar1;
  int iVar2;
  _cfg_24.uStack_24 = 0;
  _cfg_24.uStack_22 = 0;
  _cfg_24.uStack_20 = 0;
  _cfg_24.uStack_1e = 0;
  _cfg_24.uStack_1c = 0;
  _cfg_24.uStack_18 = 0;
  _cfg_24.uStack_16 = 0;
  _cfg_24.uStack_14 = 0;
  _cfg_24.uStack_12 = 0;
  _cfg_24.uStack_10 = 0;
  _cfg_24.uStack_c = 0x20;
  _cfg_24.uStack_a = 0x20;
  iVar2 = **(int **)((int)param_1 + 0x30);
  _cfg_24.uStack_22 = (((vtbl_entry*)(iVar2))[60].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar2))[60].adj,param_2);
  if (param_2 == 1) {
    iVar2 = **(int **)((int)param_1 + 0x30);
    _cfg_24.uStack_24 = (((vtbl_entry*)(iVar2))[63].fn)
                          ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar2))[63].adj);
  }
  else {
    iVar2 = **(int **)((int)param_1 + 0x30);
    _cfg_24.uStack_24 = (((vtbl_entry*)(iVar2))[62].fn)
                          ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar2))[62].adj);
  }
  iVar2 = **(int **)((int)param_1 + 0x30);
  _cfg_24.uStack_1e = (((vtbl_entry*)(iVar2))[64].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar2))[64].adj);
  iVar2 = **(int **)((int)param_1 + 0x30);
  _cfg_24.uStack_20 = (((vtbl_entry*)(iVar2))[65].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar2))[65].adj);
  _cfg_24.uStack_16 = _cfg_24.uStack_22;
  _cfg_24.uStack_1c = 0;
  _cfg_24.uStack_18 = _cfg_24.uStack_24;
  iVar2 = **(int **)((int)param_1 + 0x30);
  _cfg_24.uStack_12 = (((vtbl_entry*)(iVar2))[66].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar2))[66].adj);
  iVar2 = **(int **)((int)param_1 + 0x30);
  _cfg_24.uStack_14 = (((vtbl_entry*)(iVar2))[67].fn)
                        ((int)*(int **)((int)param_1 + 0x30) + (int)((vtbl_entry*)(iVar2))[67].adj);
  _cfg_24.uStack_c = 0x20;
  _cfg_24.uStack_a = 0x20;
  _cfg_24.uStack_10 = 0;
  cVar1 = read_sysparam_byte(*(uint8_t **)((int)param_1 + 0x48));
  if (cVar1 != '\0') {
    iVar2 = get_sysparam_store_byte((char *)(*(uint32_t *)((int)param_1 + 0x48)),0x1b);
    if (iVar2 != 0) {
      _cfg_24.uStack_c = *(uint16_t *)(*(int *)((int)param_1 + 0x48) + 0x2c);
      _cfg_24.uStack_a = *(uint16_t *)(*(int *)((int)param_1 + 0x48) + 0x2e);
      switch(*(uint16_t *)(*(int *)((int)param_1 + 0x48) + 0x30)) {
      case 0:
      default:
        _cfg_24.uStack_10 = 0;
        break;
      case 1:
        _cfg_24.uStack_10 = 1;
        break;
      case 2:
        _cfg_24.uStack_10 = 2;
        break;
      case 3:
        _cfg_24.uStack_10 = 3;
        break;
      case 4:
        _cfg_24.uStack_10 = 4;
        break;
      case 5:
        _cfg_24.uStack_10 = 5;
        break;
      case 6:
        _cfg_24.uStack_10 = 6;
        break;
      case 7:
        _cfg_24.uStack_10 = 7;
        break;
      case 8:
        _cfg_24.uStack_10 = 8;
      }
    }
    switch(*(uint16_t *)(*(int *)((int)param_1 + 0x48) + 0x32)) {
    case 0:
      _cfg_24.uStack_1c = 0;
      break;
    case 1:
      _cfg_24.uStack_1c = 1;
      break;
    case 2:
      _cfg_24.uStack_1c = 2;
      break;
    case 3:
      _cfg_24.uStack_1c = 3;
      break;
    case 4:
      _cfg_24.uStack_1c = 4;
      break;
    case 5:
      _cfg_24.uStack_1c = 5;
      break;
    case 6:
      _cfg_24.uStack_1c = 6;
      break;
    case 7:
      _cfg_24.uStack_1c = 7;
      break;
    case 8:
      _cfg_24.uStack_1c = 8;
      break;
    case 9:
      _cfg_24.uStack_1c = 9;
      break;
    case 10:
      _cfg_24.uStack_1c = 10;
      break;
    default:
      _cfg_24.uStack_1c = 0;
    }
  }
  populate_struct_from_array(*(uint32_t *)((int)param_1 + 0x28),*(int **)((int)param_1 + 0xec),&_cfg_24.uStack_24);
  populate_struct_from_array(*(uint32_t *)((int)param_1 + 0x28),*(int **)((int)param_1 + 0xf0),&_cfg_24.uStack_24);
  return;
}
