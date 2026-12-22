/* ---------------------------------------------------------------------------
 * screen_manager.c — ScreenManager class (vtable 0x105a8b34, 0x1bc bytes, 19 methods)
 *
 * Methods (in ROM address order):
 *   screen_mgr_new                     @ 0x1046b3ca
 *   screen_mgr_delete                  @ 0x1046b524
 *   screen_mgr_init_task               @ 0x1046b60e
 *   screen_mgr_reset_refs              @ 0x1046b69a
 *   screen_mgr_identity_stub           @ 0x1046b6d2
 *   screen_mgr_stub_true               @ 0x1046b6d4
 *   screen_mgr_on_status_a             @ 0x1046b6d8
 *   screen_mgr_add_input_sink          @ 0x1046b704
 *   copy_four_byte_blocks_reversed     @ 0x1046b72e
 *   map_segment_index_to_code          @ 0x1046b7a0
 *   screen_mgr_task                    @ 0x1046b7dc
 *   screen_mgr_render                  @ 0x1046b82a
 *   resolve_status_segment_mask        @ 0x1046bc7e
 *   check_even_value_in_set            @ 0x1046bce6
 *   screen_mgr_store_key_record_locked @ 0x1046bd00
 *   screen_mgr_forward_input           @ 0x1046bd4a
 *   gpio_input_item_2b                 @ 0x1046be2c
 *   gpio_input_item_2c                 @ 0x1046be3e
 *   gpio_input_item_2d                 @ 0x1046be50
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "gpio_pin_driver.h"
#include "rtos_task.h"
#include "key_record.h"
#include "cpucom_button_status.h"
#include "cpucom_status_channel.h"
#include "cpucom_body_status.h"
#include "cpucom_lens_info.h"
#include "screen_manager.h"
#include "service_registry.h"

/* @k10d screen_mgr_new @ 0x1046b3ca
 * name: verified (structural evidence: heap_alloc(0x1bc) when NULL; stores vtable 0x105a8b34)
 * unit: 149_screen_manager
 * purpose:
 *   Constructor of ScreenManager (vtable 0x105a8b34, 0x1bc bytes).
 * @end */
ScreenManager *screen_mgr_new(ScreenManager *self)
{
  int i;

  if (self != NULL || (self = (ScreenManager *)heap_alloc((void *)sizeof(ScreenManager)), self != NULL)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)(void *)self));
    event_sink_base_new((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(void *)&self->observer_vtable));
    rtos_task_new((RtosTask *)self->task_obj);
    self->vtable = 0x105a8b34u;
    self->observer_vtable = 0x105a8b74u;
    self->task_vtable = 0x105a8b94u;
    self->refs[0] = NULL;
    self->refs[1] = NULL;
    self->refs[2] = NULL;
    self->active_flag = 1;
    key_record_new((KeyRecord *)(uintptr_t)((cls_105a8a1c *)self->key_record));
    self->cpucom_ctx = NULL;
    get_lens_fw_update_status((char *)self->sub_bc, 2, 0x10, (vec_ctor_fn)cpucom_button_status_new);
    get_lens_fw_update_status((char *)self->sub_dc, 2, 0x1c, (vec_ctor_fn)cpucom_body_status_new);
    get_lens_fw_update_status((char *)self->sub_114, 2, 0x4c, (vec_ctor_fn)cpucom_lens_info_new);
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)self->lock_sem));
    rtos_event_flag_new((RtosEventFlag *)(void *)((cls_105a2af8 *)self->wake_flg));
    /* Initialize 15 segment bytes x 4 arrays */
    for (i = 0; i < 15; i++) {
      self->seg_prev[i]    = 0xff;
      self->seg_cur[i]     = 0;
      self->seg_blink_a[i] = 0;
      self->seg_blink_b[i] = 0;
    }
    self->input_sinks[0] = NULL;
    self->input_sinks[1] = NULL;
    self->input_sinks[2] = NULL;
    self->input_sinks[3] = NULL;
  }
  return self;
}

/* @k10d screen_mgr_delete @ 0x1046b524
 * name: verified (structural evidence: stores vtable 0x105a8b34 to *this; heap_free(this) under flags&1)
 * unit: 149_screen_manager
 * purpose:
 *   Deleting destructor of ScreenManager (vtable 0x105a8b34).
 * @end */
void screen_mgr_delete(ScreenManager *self, uint flags)
{
  uint32_t auStack_18[2];
  uint32_t *uptr1 = (uint32_t *)auStack_18;

  if (self != NULL) {
    self->vtable = 0x105a8b34u;
    self->observer_vtable = 0x105a8b74u;
    self->task_vtable = 0x105a8b94u;
    rtos_event_flag_delete((RtosEventFlag *)(void *)((cls_105a2af8 *)self->wake_flg), 2);
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)self->lock_sem), 2);
    *uptr1 = 0;
    uptr1[1] = 0;
    lens_fw_update_teardown((uint32_t)(uintptr_t)self->sub_114, 0x2, 0x4c, (void *)cpucom_lens_info_delete, 0);
    *uptr1 = 0;
    uptr1[1] = 0;
    lens_fw_update_teardown((uint32_t)(uintptr_t)self->sub_dc, 0x2, 0x1c, (void *)cpucom_body_status_delete, 0);
    *uptr1 = 0;
    uptr1[1] = 0;
    lens_fw_update_teardown((uint32_t)(uintptr_t)self->sub_bc, 0x2, 0x10, (void *)cpucom_button_status_delete, 0);
    key_record_delete((KeyRecord *)(uintptr_t)((cls_105a8a1c *)self->key_record), 2);
    rtos_task_delete((RtosTask *)self->task_obj, 0);
    event_sink_base_delete((EventSinkBase *)(void *)(uintptr_t)((cls_1059e458 *)(void *)&self->observer_vtable), 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)(void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d screen_mgr_init_task @ 0x1046b60e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 149_screen_manager
 * purpose:
 *   Initializes the render task, semaphore, wake flag, GPIO flag refs, and CPUCOM listener slot.
 * @end */
uint32_t screen_mgr_init_task(ScreenManager *self)
{
  void *global_obj;
  uint32_t val;

  rtos_task_alloc_and_create((RtosTask *)self->task_obj, 0xc, 0x1000, 4);
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((char *)self->lock_sem), 1, 0x1f);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)self->wake_flg), 0);
  global_obj = (void *)service_registry_get_instance();
  val = service_registry_lookup(global_obj, 0x4c);
  self->refs[0] = (void *)val;
  val = service_registry_lookup(global_obj, 0x4e);
  self->refs[1] = (void *)val;
  val = service_registry_lookup(global_obj, 0x4d);
  self->refs[2] = (void *)val;
  cpucom_status_alloc_listener_slot((CpucomStatusChannel *)(uintptr_t)(self->cpucom_ctx), 0x16, (int)(uintptr_t)&self->observer_vtable);
  return 1;
}

/* @k10d screen_mgr_reset_refs @ 0x1046b69a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 149_screen_manager
 * purpose:
 *   Clears notification flags on the three GPIO flag refs and sets active_flag = 1.
 * @end */
uint32_t screen_mgr_reset_refs(ScreenManager *self)
{
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(self->refs[0]));
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(self->refs[1]));
  gpio_pin_driver_set_input((GpioPinDriver *)(void *)(uintptr_t)(self->refs[2]));
  self->active_flag = 1;
  return 1;
}

/* @k10d screen_mgr_identity_stub @ 0x1046b6d2
 * name: by shape (2-byte bare ret)
 * unit: 149_screen_manager
 * @end */
uint32_t screen_mgr_identity_stub(uint32_t val)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return val;
}

/* @k10d screen_mgr_stub_true @ 0x1046b6d4
 * unit: 149_screen_manager
 * @end */
uint32_t screen_mgr_stub_true(void)
{
  return 1;
}

/* @k10d screen_mgr_on_status_a @ 0x1046b6d8
 * name: verified (vtable 0x105a8b34 listener for event 0xa0015 companion status 'A')
 * unit: 149_screen_manager
 * purpose:
 *   Posts wake_flg bit 0 when companion-CPU status 'A' event 0xa0015 arrives.
 * @end */
bool screen_mgr_on_status_a(ScreenManager *self, int event_id)
{
  if (event_id == 0xa0015) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)self->wake_flg), 0x1);
  }
  return event_id == 0xa0015;
}

/* @k10d screen_mgr_add_input_sink @ 0x1046b704
 * name: verified (registers an input sink in the first free slot of input_sinks[0..3])
 * unit: 149_screen_manager
 * @end */
uint32_t screen_mgr_add_input_sink(ScreenManager *self, uint32_t sink_ptr)
{
  int slot;

  for (slot = 0; slot < 4; slot++) {
    if (self->input_sinks[slot] == NULL) {
      self->input_sinks[slot] = (int *)(uintptr_t)sink_ptr;
      return 1;
    }
  }
  return 0;
}

/* @k10d copy_four_byte_blocks_reversed @ 0x1046b72e
 * Copies four 15-byte segment state blocks from key_record (+0x04/+0x13/+0x22/+0x31)
 * under the ScreenManager semaphore lock.
 * @end */
void copy_four_byte_blocks_reversed(ScreenManager *self, void *dst_buf)
{
  uint8_t *dst = (uint8_t *)dst_buf;
  int i;

  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)self->lock_sem));
  for (i = 0; i < 15; i++) {
    dst[i + 0x04] = self->key_record[i + 0x04];
    dst[i + 0x13] = self->key_record[i + 0x13];
    dst[i + 0x22] = self->key_record[i + 0x22];
    dst[i + 0x31] = self->key_record[i + 0x31];
  }
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)self->lock_sem));
}

/* @k10d map_segment_index_to_code @ 0x1046b7a0
 * name: unnamed (mode dial segment bitmask -> mode code)
 * unit: 149_screen_manager
 * @end */
uint32_t map_segment_index_to_code(ScreenManager *self, uint32_t seg_mask)
{
  uint32_t code;

  (void)self;
  switch (seg_mask) {
  case 2:
  case 10:
    code = 3;
    break;
  default:
    code = 2;
    break;
  case 6:
    code = 5;
    break;
  case 0xc:
    code = 0xf;
    break;
  case 0xe:
    code = 4;
    break;
  case 0x12:
    code = 0xff;
    break;
  case 0x16:
    code = 0xd;
    break;
  case 0x18:
  case 0x1a:
    code = 0x10;
    break;
  case 0x1c:
    code = 9;
    break;
  case 0x1e:
    code = 8;
    break;
  }
  return code;
}

/* @k10d screen_mgr_task @ 0x1046b7dc
 * name: earlier (ScreenManager main task loop)
 * unit: 149_screen_manager
 * purpose:
 *   Waits on wake_flg bit 0, renders top-LCD segment diffs, and forwards key_record to input sinks.
 * @end */
void screen_mgr_task(ScreenManager *self)
{
  uint wake_mask = 0;

  do {
    do {
      rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)self->wake_flg), 1, (uint32_t *)(void *)(&wake_mask), _DAT_105a2af0/*ROM*/);
      rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)self->wake_flg), wake_mask);
    } while ((wake_mask & 1) == 0);
    screen_mgr_render(self);
    screen_mgr_forward_input(self, (uint32_t)(uintptr_t)self->key_record);
  } while (true);
}

/* @k10d screen_mgr_render @ 0x1046b82a
 * name: earlier (carried from an earlier Ghidra session, not re-verified)
 * unit: 149_screen_manager
 * purpose:
 *   Reads latest companion status blocks, computes segment diff/blink masks,
 *   and stores the updated key/status record under lock.
 * @end */
void screen_mgr_render(ScreenManager *self)
{
  int idx;
  int item_idx;
  int item_idx_2e;
  int item_idx_2f;
  byte gpio_mask;
  byte resolved_mask;
  byte item_32_mask;
  uint8_t seg_code;
  const StatusItemDesc *loc_ptr;
  int *frame_slot;
  /* stock frame offsets 0x74..0x8: preserved exact layout (frame_struct.py) */
  struct {
    uint32_t auStack_74[1];
    uint8_t pad_0_[80];
    uint8_t abStack_20[9];
    uint8_t abStack_17[9];
    byte bStack_e;
    byte bStack_d;
    byte bStack_c;
    byte bStack_b;
    byte auStack_a[2];
  } frame_;

  frame_slot = (int *)frame_.auStack_74;

  /* Shift previous -> shadow for sub_bc (9B), sub_dc (23B), sub_114 (69B), then fetch fresh blocks */
  for (idx = 8; idx >= 0; idx--) {
    self->sub_bc[0x14 + idx] = self->sub_bc[0x04 + idx];
  }
  cpucom_status_get_pkt_a((CpucomStatusChannel *)(uintptr_t)((int)(uintptr_t)self->cpucom_ctx), (int *)self->sub_bc);

  for (idx = 0x16; idx >= 0; idx--) {
    self->sub_dc[0x20 + idx] = self->sub_dc[0x04 + idx];
  }
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)((int)(uintptr_t)self->cpucom_ctx), (char *)self->sub_dc);

  for (idx = 0x44; idx >= 0; idx--) {
    self->sub_114[0x50 + idx] = self->sub_114[0x04 + idx];
  }
  cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)((int)(uintptr_t)self->cpucom_ctx), (char *)self->sub_114);

  /* Extract 9-byte current & previous status bitmaps */
  screen_subobj_read_block(self->sub_bc, frame_.abStack_20);
  screen_subobj_read_block(self->sub_bc + 0x10, frame_.abStack_17);

  for (idx = 0; idx < 9; idx++) {
    if ((idx == iRam105a69b4) || (idx == iRam105a69bc) ||
        (idx == iRam105a68a4) || (idx == iRam105a68ac)) {
      self->seg_prev[idx] = frame_.abStack_20[idx];
      self->seg_cur[idx] = 0;
      self->seg_blink_a[idx] = 0;
      self->seg_blink_b[idx] = frame_.abStack_20[idx] ^ frame_.abStack_17[idx];
    }
    else {
      self->seg_prev[idx] = frame_.abStack_20[idx];
      self->seg_cur[idx] = (uint8_t)((frame_.abStack_20[idx] ^ 0xff) & frame_.abStack_17[idx]);
      self->seg_blink_a[idx] = (uint8_t)((frame_.abStack_17[idx] ^ 0xff) & frame_.abStack_20[idx]);
      self->seg_blink_b[idx] = frame_.abStack_20[idx] ^ frame_.abStack_17[idx];
    }
  }

  resolved_mask = resolve_status_segment_mask(self, self->seg_prev[iRam105a6934]);
  loc_ptr = status_item_location(0x2b);
  item_idx = loc_ptr->byte_offset;
  if (gpio_input_item_2b(self) == 0) {
    gpio_mask = 0xff;
  }
  else {
    gpio_mask = (byte)(status_item_location(0x2b)->bit_mask ^ 0xff);
  }
  if (gpio_input_item_2c(self) != 0) {
    gpio_mask = (byte)((status_item_location(0x2c)->bit_mask ^ 0xff) & gpio_mask);
  }
  if (gpio_input_item_2d(self) != 0) {
    gpio_mask = (byte)((status_item_location(0x2d)->bit_mask ^ 0xff) & gpio_mask);
  }

  self->seg_cur[item_idx] = (uint8_t)((gpio_mask ^ 0xff) & self->seg_prev[item_idx]);
  self->seg_blink_a[item_idx] = (uint8_t)((self->seg_prev[item_idx] ^ 0xff) & gpio_mask);
  self->seg_blink_b[item_idx] = self->seg_prev[item_idx] ^ gpio_mask;
  self->seg_prev[item_idx] = gpio_mask;

  loc_ptr = status_item_location(0x2e);
  item_idx_2e = loc_ptr->byte_offset;
  loc_ptr = status_item_location(0x2f);
  item_idx_2f = loc_ptr->byte_offset;
  if (self->seg_prev[item_idx_2e] == resolved_mask) {
    self->seg_blink_b[item_idx_2e] = 0;
    self->seg_blink_b[item_idx_2f] = 0;
  }
  else {
    self->seg_blink_b[item_idx_2e] = uRam105a6938;
    self->seg_blink_b[item_idx_2f] = 0xff;
  }

  self->seg_prev[item_idx_2e] = resolved_mask;
  self->seg_cur[item_idx_2e] = 0;
  self->seg_blink_a[item_idx_2e] = 0;
  seg_code = (uint8_t)map_segment_index_to_code(self, resolved_mask);
  self->seg_prev[item_idx_2f] = seg_code;
  self->seg_cur[item_idx_2f] = 0;
  self->seg_blink_a[item_idx_2f] = 0;

  frame_.bStack_e = screen_subobj_read_byte(self->sub_dc, 0);
  frame_.bStack_c = screen_subobj_read_byte(self->sub_114, 1);
  frame_.auStack_a[0] = screen_subobj_read_byte(self->sub_114, 5);
  frame_.bStack_d = screen_subobj_read_byte(self->sub_dc + 0x1c, 0);
  frame_.bStack_b = screen_subobj_read_byte(self->sub_114 + 0x4c, 1);
  frame_.auStack_a[1] = screen_subobj_read_byte(self->sub_114 + 0x4c, 5);

  loc_ptr = status_item_location(0x30);
  item_idx = loc_ptr->byte_offset;
  self->seg_prev[item_idx] = frame_.bStack_e;
  self->seg_cur[item_idx] = 0;
  self->seg_blink_a[item_idx] = 0;
  self->seg_blink_b[item_idx] = frame_.bStack_e ^ frame_.bStack_d;

  loc_ptr = status_item_location(0x31);
  item_idx = loc_ptr->byte_offset;
  self->seg_prev[item_idx] = frame_.bStack_c;
  self->seg_cur[item_idx] = 0;
  self->seg_blink_a[item_idx] = 0;
  self->seg_blink_b[item_idx] = frame_.bStack_c ^ frame_.bStack_b;

  loc_ptr = status_item_location(0x32);
  item_idx = loc_ptr->byte_offset;
  item_32_mask = status_item_location(0x32)->bit_mask;
  self->seg_prev[item_idx] = frame_.auStack_a[0];
  self->seg_cur[item_idx] = (uint8_t)((frame_.auStack_a[0] ^ item_32_mask) & frame_.auStack_a[1]);
  self->seg_blink_a[item_idx] = (uint8_t)((item_32_mask ^ frame_.auStack_a[1]) & frame_.auStack_a[0]);
  self->seg_blink_b[item_idx] = frame_.auStack_a[0] ^ frame_.auStack_a[1];

  if (self->active_flag != 0) {
    for (idx = 0; idx < 15; idx++) {
      self->seg_cur[idx] = 0;
      self->seg_blink_a[idx] = 0;
      self->seg_blink_b[idx] = 0;
    }
    self->active_flag = 0;
  }

  *frame_slot = (int)(uintptr_t)self->seg_blink_b;
  screen_mgr_store_key_record_locked(self,
                                     (uint32_t)(uintptr_t)self->seg_prev,
                                     (uint32_t)(uintptr_t)self->seg_cur,
                                     (uint32_t)(uintptr_t)self->seg_blink_a,
                                     (uint32_t)*frame_slot);
}

/* @k10d resolve_status_segment_mask @ 0x1046bc7e
 * name: model (validates and normalizes mode-dial segment bitmask)
 * unit: 149_screen_manager
 * @end */
byte resolve_status_segment_mask(ScreenManager *self, byte seg_mask)
{
  byte mask = bRam105a6938;
  uint32_t valid;
  const StatusItemDesc *loc_ptr;

  seg_mask = seg_mask & mask;
  valid = check_even_value_in_set(self, (uint32_t)seg_mask);
  if (valid == 0) {
    loc_ptr = status_item_location(0x2e);
    seg_mask = self->seg_prev[loc_ptr->byte_offset] & mask;
    valid = check_even_value_in_set(self, seg_mask);
    if (valid == 0) {
      seg_mask = 8;
    }
    else if (seg_mask == 2) {
      seg_mask = 10;
    }
    else if (seg_mask == 0x1a) {
      seg_mask = 0x18;
    }
  }
  else if (seg_mask == 2) {
    seg_mask = 10;
  }
  else if (seg_mask == 0x1a) {
    seg_mask = 0x18;
  }
  return seg_mask;
}

/* @k10d check_even_value_in_set @ 0x1046bce6
 * name: unnamed (returns 1 if val is a valid mode-dial segment bitmask)
 * unit: 149_screen_manager
 * @end */
uint32_t check_even_value_in_set(ScreenManager *self, uint32_t val)
{
  uint32_t valid = 0;

  (void)self;
  switch (val) {
  case 2:
  case 6:
  case 8:
  case 10:
  case 0xc:
  case 0xe:
  case 0x12:
  case 0x16:
  case 0x18:
  case 0x1a:
  case 0x1c:
  case 0x1e:
    valid = 1;
    break;
  default:
    break;
  }
  return valid;
}

/* @k10d screen_mgr_store_key_record_locked @ 0x1046bd00
 * name: model (stores 4 segment arrays into key_record under lock_sem)
 * unit: 149_screen_manager
 * @end */
void screen_mgr_store_key_record_locked(ScreenManager *self,
                                        uint32_t seg_prev, uint32_t seg_cur,
                                        uint32_t seg_blink_a, uint32_t seg_blink_b)
{
  uint32_t auStack_20[1];
  uint32_t *uptr1 = (uint32_t *)auStack_20;

  rtos_mutex_lock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)self->lock_sem));
  *uptr1 = seg_blink_b;
  key_record_store((KeyRecord *)(uintptr_t)((int)(uintptr_t)self->key_record), (const uint8_t *)(uintptr_t)((int)seg_prev), (const uint8_t *)(uintptr_t)((int)seg_cur), (const uint8_t *)(uintptr_t)((int)seg_blink_a), (const uint8_t *)(uintptr_t)((int)(*uptr1)));
  rtos_mutex_unlock((RtosMutex *)(void *)(uintptr_t)((uint32_t *)self->lock_sem));
}

/* @k10d screen_mgr_forward_input @ 0x1046bd4a
 * name: verified (dispatches key_record to each active registered input sink)
 * unit: 149_screen_manager
 * @end */
void screen_mgr_forward_input(ScreenManager *self, uint32_t key_rec)
{
  int slot;

  /* Slot 0: is_active WITH key_rec (extra arg), then on_event if active */
  if (self->input_sinks[0] != NULL &&
      input_sink_is_active_with_rec(self->input_sinks[0], (uint8_t *)(uintptr_t)key_rec) != 0) {
    input_sink_on_event(self->input_sinks[0], key_rec);
  }

  /* Slots 1..3: is_active WITHOUT key_rec, then on_event if active */
  for (slot = 1; slot < 4; slot++) {
    if (self->input_sinks[slot] != NULL &&
        input_sink_is_active(self->input_sinks[slot]) != 0) {
      input_sink_on_event(self->input_sinks[slot], key_rec);
    }
  }
}

/* @k10d gpio_input_item_2b @ 0x1046be2c
 * name: verified (main-CPU input GPIO 0x50000107 bit 0x20 == 0, status item 0x2b)
 * unit: 149_screen_manager
 * @end */
uint gpio_input_item_2b(ScreenManager *self)
{
  return (uint)gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)(uintptr_t)(self->refs[0]));
}

/* @k10d gpio_input_item_2c @ 0x1046be3e
 * name: verified (main-CPU input GPIO 0x50000107 bit 0x80 == 0, status item 0x2c)
 * unit: 149_screen_manager
 * @end */
uint gpio_input_item_2c(ScreenManager *self)
{
  return (uint)gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)(uintptr_t)(self->refs[1]));
}

/* @k10d gpio_input_item_2d @ 0x1046be50
 * name: verified (main-CPU input GPIO 0x50000107 bit 0x40 == 0, status item 0x2d)
 * unit: 149_screen_manager
 * @end */
uint gpio_input_item_2d(ScreenManager *self)
{
  return (uint)gpio_pin_driver_is_low((const GpioPinDriver *)(const void *)(uintptr_t)(self->refs[2]));
}
