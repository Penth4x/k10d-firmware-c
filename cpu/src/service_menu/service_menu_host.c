/* ---------------------------------------------------------------------------
 * service_menu_host.c — ServiceMenuHost task (vtable 0x105b2b70, 26 methods, Units 178-180)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_heap_pool.h"
#include "rtos_task.h"
#include "rtos_alarm.h"
#include "osd_display_driver.h"
#include "key_check_screen.h"
#include "fw_ver_screen.h"
#include "modset_parser.h"
#include "osd_blitter.h"
#include "konami_seq.h"
#include "ura1_menu_screen.h"
#include "service_menu_host.h"
#include "event_flag_sync_ops.h"
#include "shooting_mode_ctx_ops.h"

/* @k10d svc_menu_host_new @ 0x10485f3c
 * name: verified (structural evidence: heap_alloc(0xac) when NULL; stores vtable 0x105b2b70; returns param_1)
 * unit: 178_menu_context_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b2b70 (vtable 0x105b2b70, 0xac bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xac) when NULL; stores vtable 0x105b2b70; returns param_1
 * @end */
ServiceMenuHost *svc_menu_host_new(ServiceMenuHost *self)
{
  if ((self != (ServiceMenuHost *)0x0) ||
      (self = (ServiceMenuHost *)heap_alloc((void *)sizeof(ServiceMenuHost)),
       self != (ServiceMenuHost *)0x0)) {
    cls_1059e128_new((cls_1059e128 *)self);
    rtos_alarm_new(&self->timer);
    self->vtable = (uint32_t)(uintptr_t)&DAT_105b2b70/*ROM*/;
    self->sub_vt_04 = (uint32_t)(uintptr_t)&DAT_105b2c30/*ROM*/;
    self->sub_vt_18 = (uint32_t)(uintptr_t)&DAT_105b2c50/*ROM*/;
    *(uint32_t *)((char *)self + 0x2c) = (uint32_t)(uintptr_t)&DAT_105b2c80/*ROM*/;
    self->sub_vt_30 = (uint32_t)(uintptr_t)&DAT_105b2c98/*ROM*/;
    self->sub_vt_34 = (uint32_t)(uintptr_t)&DAT_105b2cb8/*ROM*/;
    *(uint32_t *)((char *)self + 0x44) = (uint32_t)(uintptr_t)&DAT_105b2cf8/*ROM*/;
    rtos_event_flag_new((RtosEventFlag *)(void *)(&self->evflag));
    self->timer_fired = 0;
    self->active_screen = (void *)0x0;
    self->state_58 = 0;
    key_record_new(&self->key_record);
    self->screen_ready = 0;
    self->osd_ctx = (void *)0x0;
    self->fb_front = (void *)0x0;
    self->fb_back = (void *)0x0;
  }
  return self;
}

/* @k10d svc_menu_host_delete @ 0x10485ff0
 * name: verified (structural evidence: stores vtable 0x105b2b70 to *this; heap_free(this) under (param_2 & 1))
 * unit: 178_menu_context_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b2b70 (vtable 0x105b2b70): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b2b70 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void svc_menu_host_delete(ServiceMenuHost *self, uint flags)
{
  if (self != (ServiceMenuHost *)0x0) {
    self->vtable = (uint32_t)(uintptr_t)&DAT_105b2b70/*ROM*/;
    self->sub_vt_04 = (uint32_t)(uintptr_t)&DAT_105b2c30/*ROM*/;
    self->sub_vt_18 = (uint32_t)(uintptr_t)&DAT_105b2c50/*ROM*/;
    *(uint32_t *)((char *)self + 0x2c) = (uint32_t)(uintptr_t)&DAT_105b2c80/*ROM*/;
    self->sub_vt_30 = (uint32_t)(uintptr_t)&DAT_105b2c98/*ROM*/;
    self->sub_vt_34 = (uint32_t)(uintptr_t)&DAT_105b2cb8/*ROM*/;
    *(uint32_t *)((char *)self + 0x44) = (uint32_t)(uintptr_t)&DAT_105b2cf8/*ROM*/;
    key_record_delete(&self->key_record, 2);
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&self->evflag), 2);
    rtos_alarm_delete(&self->timer, 0);
    cls_1059e128_delete((cls_1059e128 *)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d svc_menu_host_init @ 0x1048608c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 178_menu_context_init (unit names are model-proposed)
 * purpose:
 *   Initializes specific fields of an object structure by calling helper functions and
 *   storing a value from a getter.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs initialization on
 *   several offsets. It calls rtos_task_alloc_and_create on offset 0x1c with parameters 0xf,
 *   0x1800, and 4. It calls wait_flg_obj on offset 0x48 with 0. It calls
 *   rtos_alarm_create on offset 0x40. Finally, it retrieves a value from
 *   fw_ver_screen_get_instance and stores it at offset 0x54. It returns 1. The
 *   specific roles of the callees are unknown, so the operation is described mechanically
 *   as field initialization.
 * @end */
uint32_t svc_menu_host_init(ServiceMenuHost *self)
{
  rtos_task_alloc_and_create((RtosTask *)(&self->task), 0xf, 0x1800, 4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&self->evflag), 0);
  rtos_alarm_create(&self->timer);
  self->active_screen = (void *)(uintptr_t)fw_ver_screen_get_instance();
  return 1;
}

/* @k10d svc_menu_host_stub_true_a @ 0x104860d4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 178_menu_context_init (address-natural: after svc_menu_host_init 0x1048608c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_true_a(void)
{
  return 1;
}

/* @k10d svc_menu_host_stub_noop_a @ 0x104860d8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 178_menu_context_init (address-natural: after svc_menu_host_stub_true_a 0x104860d4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_noop_a(uint32_t arg1)
{
  return arg1;
}

/* @k10d svc_menu_host_stub_true_b @ 0x104860da
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 178_menu_context_init (address-natural: after svc_menu_host_stub_true_a 0x104860d4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_true_b(void)
{
  return 1;
}

/* @k10d svc_menu_host_stub_true_c @ 0x104860de
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 178_menu_context_init (address-natural: after svc_menu_host_stub_true_a 0x104860d4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_true_c(void)
{
  return 1;
}

/* @k10d svc_menu_host_is_ready @ 0x104860e2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 178_menu_context_init (address-natural: after svc_menu_host_stub_true_a 0x104860d4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t svc_menu_host_is_ready(ServiceMenuHost *self)
{
  return self->screen_ready;
}

/* @k10d svc_menu_host_post_keys @ 0x104860e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 179_settings_module_init (unit names are model-proposed)
 * @end */
uint32_t svc_menu_host_post_keys(ServiceMenuHost *self, const KeyRecord *src)
{
  int rem;
  int idx;

  rem = 0xf;
  do {
    idx = rem - 1;
    self->key_record.state[idx] = src->state[idx];
    rem = idx;
  } while (idx != 0);
  rem = 0xf;
  do {
    idx = rem - 1;
    self->key_record.newly_asserted[idx] = src->newly_asserted[idx];
    rem = idx;
  } while (idx != 0);
  rem = 0xf;
  do {
    idx = rem - 1;
    self->key_record.newly_released[idx] = src->newly_released[idx];
    rem = idx;
  } while (idx != 0);
  rem = 0xf;
  do {
    idx = rem - 1;
    self->key_record.changed[idx] = src->changed[idx];
    rem = idx;
  } while (idx != 0);
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&self->evflag), 0x4);
  return 1;
}

/* @k10d svc_menu_host_stub_false @ 0x1048614a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 179_settings_module_init (address-natural: after svc_menu_host_post_keys 0x104860e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_false(void)
{
  return 0;
}

/* @k10d svc_menu_host_check_modset @ 0x1048614e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 179_settings_module_init (unit names are model-proposed)
 * @end */
int svc_menu_host_check_modset(ServiceMenuHost *self, uint32_t *out_exists)
{
  int exists;

  (void)self;
  *out_exists = 0;
  exists = modset_file_exists_check(modset_parser_singleton());
  if (exists != 0) {
    *out_exists = 1;
  }
  return exists;
}

/* @k10d svc_menu_host_check_konami @ 0x10486176
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 179_settings_module_init (unit names are model-proposed)
 * purpose:
 *   Calls a helper to get a value, then passes it with param_2 to a second helper,
 *   returning the result.
 * summary:
 *   The function calls konami_s0_get_instance with no arguments to obtain an
 *   initial value. It then calls konami_seq_check_hold_keys, passing the result from the first
 *   call and the input pointer param_2. The return value of the second call is returned
 *   directly. The specific roles of the callees are unknown, so the operation is described
 *   mechanically as a two-step chain.
 * @end */
uint32_t svc_menu_host_check_konami(ServiceMenuHost *self, int *key_event)
{
  KonamiState *konami_obj;

  (void)self;
  konami_obj = konami_s0_get_instance();
  return konami_seq_check_hold_keys(konami_obj, key_event);
}

/* @k10d svc_menu_host_set_timer_flag @ 0x10486194
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 179_settings_module_init (address-natural: after svc_menu_host_check_konami 0x10486176)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void svc_menu_host_set_timer_flag(ServiceMenuHost *self)
{
  self->timer_fired = 1;
}

/* @k10d svc_menu_host_request_exit @ 0x1048619c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 179_settings_module_init (unit names are model-proposed)
 * @end */
void svc_menu_host_request_exit(ServiceMenuHost *self)
{
  rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&self->evflag), 0x1);
}

/* @k10d svc_menu_host_stub_noop_b @ 0x104861b2
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 179_settings_module_init (address-natural: after svc_menu_host_request_exit 0x1048619c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_noop_b(uint32_t arg1)
{
  return arg1;
}

/* @k10d svc_menu_host_stub_noop_c @ 0x104861b4
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 179_settings_module_init (address-natural: after svc_menu_host_request_exit 0x1048619c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_noop_c(uint32_t arg1)
{
  return arg1;
}

/* @k10d svc_menu_host_stub_noop_d @ 0x104861b6
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 179_settings_module_init (address-natural: after svc_menu_host_stub_noop_c 0x104861b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_noop_d(uint32_t arg1)
{
  return arg1;
}

/* @k10d svc_menu_host_task_loop @ 0x104861b8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 179_settings_module_init (unit names are model-proposed)
 * purpose:
 *   Polls an event source in a loop until a specific flag is set, handling intermediate
 *   states.
 * summary:
 *   The function initializes a local counter and enters a loop calling eventflag_wai_flg to
 *   fetch a status word into uStack_c. It then calls eventflag_clr_flg, likely to process
 *   or acknowledge the event. The loop breaks if bit 0 of the status is set. If bit 2 is
 *   set, it clears a flag at param_1+0x9c, calls svc_menu_host_dispatch_event with mode
 *   2, and sets the flag if the call succeeds. Finally, it calls
 *   svc_menu_host_dispatch_event with mode 1 and svc_menu_host_free_fbs to clean
 *   up or finalize the state.
 * @end */
void svc_menu_host_task_loop(ServiceMenuHost *self)
{
  uint32_t handled;
  uint flg_bits;

  svc_menu_host_enter_mode(self, self->boot_mode);
  flg_bits = 0;
  while (true) {
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)&self->evflag), 7, (uint32_t *)(void *)(&flg_bits), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->evflag), flg_bits);
    if ((flg_bits & 1) != 0) {
      break;
    }
    if ((flg_bits & 4) != 0) {
      self->screen_ready = 0;
      handled = svc_menu_host_dispatch_event(self, 2, (uint32_t)(uintptr_t)&self->key_record);
      if (handled != 0) {
        self->screen_ready = 1;
      }
    }
  }
  svc_menu_host_dispatch_event(self, 1, 0);
  svc_menu_host_free_fbs(self, 0);
}

/* @k10d svc_menu_host_stub_noop_e @ 0x10486236
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 179_settings_module_init (address-natural: after svc_menu_host_task_loop 0x104861b8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_noop_e(uint32_t arg1)
{
  return arg1;
}

/* @k10d svc_menu_host_enter_mode @ 0x10486238
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
void svc_menu_host_enter_mode(ServiceMenuHost *self, int mode)
{
  void *sys_heap;
  uint32_t blk;
  int cur_scr;
  int next_scr;

  sys_heap = (void *)get_system_heap();
  blk = mempool_get_block((RtosHeapPool *)sys_heap, (void *)0x96000, 0);
  self->fb_front = (void *)(uintptr_t)blk;
  sys_heap = (void *)get_system_heap();
  blk = mempool_get_block((RtosHeapPool *)sys_heap, (void *)0x96000, 0);
  self->fb_back = (void *)(uintptr_t)blk;
  svc_menu_host_setup_osd(self);
  if (mode == 0) {
    blk = fw_ver_screen_get_instance();
  }
  else if (mode == 1) {
    blk = (uint32_t)(uintptr_t)modset_parser_singleton();
  }
  else if (mode == 2) {
    blk = (uint32_t)(uintptr_t)key_check_screen_get_instance();
  }
  else {
    if (mode != 3) {
      self->active_screen = (void *)0x0;
      goto enter_screen;
    }
    blk = (uint32_t)(uintptr_t)ura1_menu_get_instance();
  }
  self->active_screen = (void *)(uintptr_t)blk;
enter_screen:
  self->screen_ready = 0;
  cur_scr = (int)(uintptr_t)self->active_screen;
  if (cur_scr == 0) {
    call_helper_with_0x50000((int)(uintptr_t)self, 0);
  }
  else {
    next_scr = (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[3].fn)
                    (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[3].adj + cur_scr);
    while (self->active_screen = (void *)(uintptr_t)next_scr, next_scr != cur_scr) {
      (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[4].fn)
                (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[4].adj + cur_scr);
      cur_scr = (int)(uintptr_t)self->active_screen;
      if (cur_scr == 0) {
        goto check_exited;
      }
      next_scr = (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[3].fn)
                      (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[3].adj + cur_scr);
    }
    self->screen_ready = 1;
check_exited:
    if (self->active_screen == (void *)0x0) {
      call_helper_with_0x50000((int)(uintptr_t)self, 0);
    }
  }
}

/* @k10d svc_menu_host_free_fbs @ 0x1048634a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
void svc_menu_host_free_fbs(ServiceMenuHost *self, uint32_t unused_arg)
{
  void *sys_heap;

  (void)unused_arg;
  self->screen_ready = 0;
  sys_heap = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)sys_heap, self->fb_front);
  sys_heap = (void *)get_system_heap();
  mempool_release_block((RtosHeapPool *)sys_heap, self->fb_back);
  self->fb_front = (void *)0x0;
  self->fb_back = (void *)0x0;
}

/* @k10d svc_menu_host_start_timer @ 0x1048638e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
bool svc_menu_host_start_timer(ServiceMenuHost *self, int timeout_ms)
{
  self->timer_fired = 0;
  return rtos_alarm_start(&self->timer, timeout_ms);
}

/* @k10d svc_menu_host_stop_timer @ 0x104863a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 180_menu_manager (unit names are model-proposed)
 * @end */
void svc_menu_host_stop_timer(ServiceMenuHost *self)
{
  self->timer_fired = 0;
  rtos_alarm_stop(&self->timer);
}

/* @k10d svc_menu_host_dispatch_event @ 0x104863c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Traverses a linked list starting at param_1+0x54, calling virtual methods on each node
 *   until the list is exhausted or null.
 * summary:
 *   The function reads a pointer from offset 0x54 of the input object. If non-null, it
 *   enters a loop calling virtual slot 2 (offset 0x14) to get the next node, then virtual
 *   slot 3 (offset 0x24) on the current node. It updates the list head in param_1+0x54 with
 *   the next pointer. If the list becomes null, it calls call_helper_with_0x50000 with 0.
 *   It also checks a condition via efs_check_and_clear_event_flag on param_1+8 and calls
 *   call_helper_with_0x50000 if that returns 0. Returns 1 if the list was non-empty
 *   initially, 0 otherwise.
 * @end */
uint32_t svc_menu_host_dispatch_event(ServiceMenuHost *self, uint32_t event_type, uint32_t event_data)
{
  int next_scr;
  int cur_scr;
  uint32_t still_active;

  cur_scr = (int)(uintptr_t)self->active_screen;
  still_active = 1;
  if (cur_scr != 0) {
    next_scr = (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[2].fn)
                    (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[2].adj + cur_scr,
                     event_type, event_data);
    while (self->active_screen = (void *)(uintptr_t)next_scr, next_scr != cur_scr) {
      (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[4].fn)
                (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[4].adj + cur_scr);
      cur_scr = (int)(uintptr_t)self->active_screen;
      if (cur_scr == 0) {
        break;
      }
      next_scr = (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[3].fn)
                      (((vtbl_entry *)(*(int *)(cur_scr + 0x48)))[3].adj + cur_scr);
    }
    if (self->active_screen == (void *)0x0) {
      still_active = 0;
      call_helper_with_0x50000((int)(uintptr_t)self, 0);
    }
  }
  if ((self->active_screen == (void *)0x0) &&
      (efs_check_and_clear_event_flag((void *)&self->boot_mode) == 0)) {
    still_active = 0;
    call_helper_with_0x50000((int)(uintptr_t)self, 0);
  }
  return still_active;
}

/* @k10d svc_menu_host_setup_osd @ 0x10486464
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls three helper functions with fields from param_1 if two pointer fields are non-
 *   null.
 * summary:
 *   Checks that the integers at offsets 0xa4 and 0xa8 of the object pointed to by param_1
 *   are non-zero. If both are set, it calls osd_display_driver_configure_output with the values at offsets
 *   0xa0, 0xa4, and 0xa8, then calls osd_blitter_configure_readout with the value at 0xa0
 *   and constants 9 and 0, and finally calls svc_menu_host_clear_osd with param_1.
 *   The specific roles of the callees and the object structure are unknown.
 * @end */
void svc_menu_host_setup_osd(ServiceMenuHost *self)
{
  if ((self->fb_front != (void *)0x0) && (self->fb_back != (void *)0x0)) {
    osd_display_driver_configure_output((OsdDisplayDriver *)(uintptr_t)((int)(uintptr_t)self->osd_ctx),
                     (int)(uintptr_t)self->fb_front,
                     (int)(uintptr_t)self->fb_back);
    osd_blitter_configure_readout(self->osd_ctx, 9, 0);
    svc_menu_host_clear_osd(self);
  }
}

/* @k10d svc_menu_host_clear_osd @ 0x104864a0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Reads a value from an object field at offset 0xa0, transforms it, and writes the result
 *   back to the same field.
 * summary:
 *   The function dereferences the pointer at param_1 + 0xa0 and passes it to
 *   osd_display_driver_get_layer_b_fb to compute a new value. It then calls osd_display_driver_clear_fb with
 *   the original pointer, the computed value, and the constant 1, likely to store or update
 *   the field. The specific roles of the callees and the object structure are unknown.
 * @end */
void svc_menu_host_clear_osd(ServiceMenuHost *self)
{
  uint32_t fb_addr = osd_display_driver_get_layer_b_fb((OsdDisplayDriver *)(uintptr_t)((uint32_t)(uintptr_t)self->osd_ctx));
  osd_display_driver_clear_fb((OsdDisplayDriver *)(uintptr_t)((uint32_t)(uintptr_t)self->osd_ctx), fb_addr, 1);
}

/* @k10d svc_menu_host_stub_false_b @ 0x10485f2e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 177_module_state_manager (address-natural: after dbg_lcd_console_clear_line 0x10485f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_false_b(void)

{
  return 0;
}

/* @k10d svc_menu_host_stub_noop_f @ 0x10485f32
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 177_module_state_manager (address-natural: after dbg_lcd_console_clear_line 0x10485f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_noop_f(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d svc_menu_host_stub_noop_g @ 0x10485f34
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 177_module_state_manager (address-natural: after dbg_lcd_console_clear_line 0x10485f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_noop_g(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d svc_menu_host_stub_noop_h @ 0x10485f36
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 177_module_state_manager (address-natural: after dbg_lcd_console_clear_line 0x10485f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_noop_h(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d svc_menu_host_stub_noop_i @ 0x10485f38
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 177_module_state_manager (address-natural: after dbg_lcd_console_clear_line 0x10485f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_noop_i(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}

/* @k10d svc_menu_host_stub_noop_j @ 0x10485f3a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 177_module_state_manager (address-natural: after dbg_lcd_console_clear_line 0x10485f16)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t svc_menu_host_stub_noop_j(uint32_t param_1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_1;
}
