/* ---------------------------------------------------------------------------
 * cpucom_status_channel.c — CpucomStatusChannel (vtable 0x105a6a14, Unit 131)
 *
 * 55 methods in ROM address order (0x1045dd00..0x1045f174).
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "cpucom_msg.h"
#include "cpucom_channel_base.h"
#include "cpucom_pkt_z.h"
#include "cpucom_sr_status.h"
#include "cpucom_button_status.h"
#include "cpucom_pkt_x.h"
#include "cpucom_pkt_u.h"
#include "cpucom_pkt_n.h"
#include "cpucom_temp_pkt.h"
#include "cpucom_strobe_info.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_release_count.h"
#include "cpucom_strobe_pre_bch.h"
#include "cpucom_strobe_pre_ach.h"
#include "cpucom_body_status.h"
#include "cpucom_ae_ram_dump.h"
#include "cpucom_lens_info.h"
#include "cpucom_af_pint_pkt.h"
#include "cpucom_ram_dump_pkt.h"
#include "cpucom_eeprom_dump_pkt.h"
#include "cpucom_pkt_m.h"
#include "cpucom_pkt_t.h"
#include "cpucom_pint_shift_pkt.h"
#include "cpucom_af_info.h"
#include "cpucom_ae_info.h"
#include "cpucom_status_channel.h"
#include "async_listener_slot.h"

/* @k10d cpucom_status_copy_hook_noop @ 0x1045dd00
 * CpucomStatusChannel: bare-ret hook invoked before copying each cached status packet.
 * @end */
uint32_t cpucom_status_copy_hook_noop(uint32_t dst_pkt, uint32_t src_pkt)
{
  (void)src_pkt;
  return dst_pkt;
}

/* @k10d cpucom_status_channel_new @ 0x1045dd02
 * CpucomStatusChannel: constructor (0x33c bytes, vtable 0x105a6a14 / reply 0x105a6aa4).
 * @end */
CpucomStatusChannel *cpucom_status_channel_new(CpucomStatusChannel *self)
{
  int row;
  int col;

  if ((self != (CpucomStatusChannel *)0x0) ||
      (self = (CpucomStatusChannel *)heap_alloc((void *)0x33c), self != (CpucomStatusChannel *)0x0)) {
    cpucom_ch_base_new((CpucomChannelBase *)(uintptr_t)((uint32_t *)(void *)self), 0xff, 0xff);
    self->vtable = 0x105a6a14/*ROM*/;
    self->reply_vtable = 0x105a6aa4/*ROM*/;
    self->pkt_c = (void *)0x0;
    self->pkt_d = (void *)0x0;
    self->pkt_w = (void *)0x0;
    self->pkt_t = (void *)0x0;
    self->pkt_m = (void *)0x0;
    self->pkt_o = (void *)0x0;
    self->pkt_q = (void *)0x0;
    self->pkt_v = (void *)0x0;
    self->pkt_fh = (void *)0x0;
    self->pkt_j = (void *)0x0;
    self->pkt_b = (void *)0x0;
    self->pkt_k = (void *)0x0;
    self->pkt_l = (void *)0x0;
    self->pkt_r = (void *)0x0;
    self->pkt_at = (void *)0x0;
    self->pkt_gi = (void *)0x0;
    self->pkt_s = (void *)0x0;
    self->pkt_n = (void *)0x0;
    self->pkt_u = (void *)0x0;
    self->pkt_x = (void *)0x0;
    self->pkt_a = (void *)0x0;
    self->pkt_y = (void *)0x0;
    self->pkt_z = (void *)0x0;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(void *)self->data_lock));
    for (row = 0; row < 51; row++) {
      for (col = 0; col < 5; col++) {
        self->cmd_state[row][col] = 0;
      }
    }
    for (row = 0; row < CPUCOM_STATUS_PKT_COUNT; row++) {
      for (col = 0; col < 4; col++) {
        self->listeners[row][col] = (int *)0x0;
      }
    }
  }
  return self;
}

/* @k10d cpucom_status_channel_delete @ 0x1045de0a
 * CpucomStatusChannel: deleting destructor (vtable 0x105a6a14).
 * @end */
void cpucom_status_channel_delete(CpucomStatusChannel *self, uint flags)
{
  if (self != (CpucomStatusChannel *)0x0) {
    self->vtable = 0x105a6a14/*ROM*/;
    self->reply_vtable = 0x105a6aa4/*ROM*/;
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)((void *)self->data_lock), 2);
    cpucom_ch_base_delete((CpucomChannelBase *)(uintptr_t)((cls_105a7bf0 *)(void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d cpucom_status_channel_register_cmds @ 0x1045de58
 * CpucomStatusChannel: vtable[2] registers all 25 companion status letters (0x105a5e06)
 * and allocates all 23 cached status packet objects (+0x48..+0xa0).
 * @end */
uint32_t cpucom_status_channel_register_cmds(CpucomStatusChannel *self)
{
  void *pkt;
  uint32_t last_reg;
  int idx;

  cpucom_ch_base_init((CpucomChannelBase *)(uintptr_t)((void *)self));
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((char *)self->data_lock), 1, 0x1f);
  last_reg = 0;
  for (idx = 0; idx < CPUCOM_STATUS_PKT_COUNT; idx++) {
    last_reg = cpucom_ch_base_register_cmd((CpucomChannelBase *)(uintptr_t)((void *)self), (uint)*(const byte *)(idx * 2 + 0x105a5e06/*ROM*/));
  }
  pkt = heap_alloc((void *)0x14);
  if (pkt != (void *)0x0) {
    cpucom_ae_info_new((CpucomAeInfo *)pkt);
  }
  self->pkt_c = pkt;
  pkt = heap_alloc((void *)0x10);
  if (pkt != (void *)0x0) {
    cpucom_af_info_new((CpucomAfInfo *)pkt);
  }
  self->pkt_d = pkt;
  pkt = heap_alloc((void *)8);
  if (pkt != (void *)0x0) {
    cpucom_pint_shift_pkt_new((CpucomPintShiftPkt *)pkt);
  }
  self->pkt_w = pkt;
  pkt = heap_alloc((void *)0x24);
  if (pkt != (void *)0x0) {
    cpucom_pkt_t_new((CpucomPktT *)pkt);
  }
  self->pkt_t = pkt;
  pkt = heap_alloc((void *)0x24);
  if (pkt != (void *)0x0) {
    cpucom_pkt_m_new((CpucomPktM *)pkt);
  }
  self->pkt_m = pkt;
  pkt = heap_alloc((void *)0x24);
  if (pkt != (void *)0x0) {
    cpucom_eeprom_dump_pkt_new((CpucomEepromDumpPkt *)pkt);
  }
  self->pkt_o = pkt;
  pkt = heap_alloc((void *)0x24);
  if (pkt != (void *)0x0) {
    cpucom_ram_dump_pkt_new((CpucomRamDumpPkt *)pkt);
  }
  self->pkt_q = pkt;
  pkt = heap_alloc((void *)8);
  if (pkt != (void *)0x0) {
    cpucom_af_pint_pkt_new((CpucomAfPintPkt *)pkt);
  }
  self->pkt_v = pkt;
  pkt = heap_alloc((void *)0x4c);
  if (pkt != (void *)0x0) {
    cpucom_lens_info_new((CpucomLensInfo *)pkt);
  }
  self->pkt_fh = pkt;
  pkt = heap_alloc((void *)0x14);
  if (pkt != (void *)0x0) {
    cpucom_ae_ram_dump_new((CpucomAeRamDump *)pkt);
  }
  self->pkt_j = pkt;
  pkt = heap_alloc((void *)0x1c);
  if (pkt != (void *)0x0) {
    cpucom_body_status_new((CpucomBodyStatus *)pkt);
  }
  self->pkt_b = pkt;
  pkt = heap_alloc((void *)0x14);
  if (pkt != (void *)0x0) {
    cpucom_strobe_pre_ach_new((CpucomStrobePreAch *)pkt);
  }
  self->pkt_k = pkt;
  pkt = heap_alloc((void *)0x14);
  if (pkt != (void *)0x0) {
    cpucom_strobe_pre_bch_new((CpucomStrobePreBch *)pkt);
  }
  self->pkt_l = pkt;
  pkt = heap_alloc((void *)8);
  if (pkt != (void *)0x0) {
    cpucom_release_count_new((CpucomReleaseCount *)pkt);
  }
  self->pkt_r = pkt;
  pkt = heap_alloc((void *)8);
  if (pkt != (void *)0x0) {
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)pkt);
  }
  self->pkt_at = pkt;
  pkt = heap_alloc((void *)0x20);
  if (pkt != (void *)0x0) {
    cpucom_strobe_info_new((CpucomStrobeInfo *)pkt);
  }
  self->pkt_gi = pkt;
  pkt = heap_alloc((void *)8);
  if (pkt != (void *)0x0) {
    cpucom_temp_pkt_new((CpucomTempPkt *)pkt);
  }
  self->pkt_s = pkt;
  pkt = heap_alloc((void *)0xc);
  if (pkt != (void *)0x0) {
    cpucom_pkt_n_new((CpucomPktN *)pkt);
  }
  self->pkt_n = pkt;
  pkt = heap_alloc((void *)8);
  if (pkt != (void *)0x0) {
    cpucom_pkt_u_new((CpucomPktU *)pkt);
  }
  self->pkt_u = pkt;
  pkt = heap_alloc((void *)0xc);
  if (pkt != (void *)0x0) {
    cpucom_pkt_x_new((CpucomPktX *)pkt);
  }
  self->pkt_x = pkt;
  pkt = heap_alloc((void *)0x10);
  if (pkt != (void *)0x0) {
    cpucom_button_status_new((CpucomButtonStatus *)pkt);
  }
  self->pkt_a = pkt;
  pkt = heap_alloc((void *)8);
  if (pkt != (void *)0x0) {
    cpucom_sr_status_new((CpucomSrStatus *)pkt);
  }
  self->pkt_y = pkt;
  pkt = heap_alloc((void *)0xc);
  if (pkt != (void *)0x0) {
    cpucom_pkt_z_new((CpucomPktZ *)pkt);
  }
  self->pkt_z = pkt;
  return last_reg;
}

/* @k10d cpucom_status_get_pkt_c @ 0x1045e22a
 * CpucomStatusChannel: copy cached status packet C (0x43) (16 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_c(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_c;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 16 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_d @ 0x1045e268
 * CpucomStatusChannel: copy cached status packet D (0x44) (12 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_d(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_d;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 12 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_w @ 0x1045e2a6
 * CpucomStatusChannel: copy cached status packet W (0x57) (2 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_w(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_w;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 2 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_t @ 0x1045e2e4
 * CpucomStatusChannel: copy cached status packet T (0x54) (32 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_t(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_t;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 32 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_m @ 0x1045e322
 * CpucomStatusChannel: copy cached status packet M (0x4d) (32 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_m(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_m;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 32 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_o @ 0x1045e360
 * CpucomStatusChannel: copy cached status packet O (0x4f) (32 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_o(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_o;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 32 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_q @ 0x1045e39e
 * CpucomStatusChannel: copy cached status packet Q (0x51) (32 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_q(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_q;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 32 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_v @ 0x1045e3dc
 * CpucomStatusChannel: copy cached status packet V (0x56) (4 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_v(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_v;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 4 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_fh @ 0x1045e41a
 * CpucomStatusChannel: copy cached status packet F/H (0x46/0x48) (69 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_fh(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_fh;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 69 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_j @ 0x1045e458
 * CpucomStatusChannel: copy cached status packet J (0x4a) (16 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_j(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_j;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 16 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_b @ 0x1045e496
 * CpucomStatusChannel: copy cached status packet B (0x42) (23 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_b(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_b;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 23 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_k @ 0x1045e4d4
 * CpucomStatusChannel: copy cached status packet K (0x4b) (16 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_k(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_k;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 16 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_l @ 0x1045e512
 * CpucomStatusChannel: copy cached status packet L (0x4c) (16 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_l(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_l;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 16 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_r @ 0x1045e556
 * CpucomStatusChannel: copy cached status packet R (0x52) (4 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_r(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_r;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 4 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_at @ 0x1045e59a
 * CpucomStatusChannel: copy cached status packet @ (0x40) (4 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_at(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_at;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 4 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_gi @ 0x1045e5de
 * CpucomStatusChannel: copy cached status packet G/I (0x47/0x49) (27 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_gi(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_gi;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 27 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_s @ 0x1045e622
 * CpucomStatusChannel: copy cached status packet S (0x53) (1 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_s(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_s;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  *((uint8_t *)dst_pkt + 4) = *((const uint8_t *)pkt + 4);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_n @ 0x1045e660
 * CpucomStatusChannel: copy cached status packet N (0x4e) (8 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_n(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_n;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 8 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_u @ 0x1045e6a4
 * CpucomStatusChannel: copy cached status packet U (0x55) (1 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_u(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_u;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  *((uint8_t *)dst_pkt + 4) = *((const uint8_t *)pkt + 4);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_x @ 0x1045e6e2
 * CpucomStatusChannel: copy cached status packet X (0x58) (5 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_x(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_x;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 5 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_a @ 0x1045e726
 * CpucomStatusChannel: copy cached status packet A (0x41) (9 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_a(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_a;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 9 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_y @ 0x1045e76a
 * CpucomStatusChannel: copy cached status packet Y (0x59) (4 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_y(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_y;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 4 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_get_pkt_z @ 0x1045e7ae
 * CpucomStatusChannel: copy cached status packet Z (0x5a) (6 bytes) under data_lock.
 * @end */
void cpucom_status_get_pkt_z(CpucomStatusChannel *self, void *dst_pkt)
{
  void *pkt;
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_z;
  cpucom_status_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)pkt);
  for (idx = 6 - 1; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = *((const uint8_t *)pkt + idx + 4);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_alloc_listener_slot @ 0x1045e7f2
 * CpucomStatusChannel: allocate the first free listener slot (0..3) for status index 0..24.
 * @end */
uint32_t cpucom_status_alloc_listener_slot(CpucomStatusChannel *self, int slot_group, uint32_t listener)
{
  int slot;

  if (slot_group < CPUCOM_STATUS_PKT_COUNT) {
    for (slot = 0; slot < 4; slot++) {
      if (self->listeners[slot_group][slot] == (int *)0x0) {
        self->listeners[slot_group][slot] = (int *)(uintptr_t)listener;
        return 1;
      }
    }
  }
  return 0;
}

/* @k10d cpucom_status_request_pkt @ 0x1045e82c
 * CpucomStatusChannel: thin wrapper forwarding to cpucom_status_send_request.
 * @end */
int cpucom_status_request_pkt(CpucomStatusChannel *self, void *req_buf, int cmd_idx)
{
  return cpucom_status_send_request(self, req_buf, cmd_idx);
}

/* @k10d cpucom_status_dispatch_cmd_letter @ 0x1045e83a
 * CpucomStatusChannel: map companion status letter via ROM table 0x105a5e06 (25 entries;
 * 0x19 = unknown), dispatch to per-packet updater, and signal event_flg bit 0x2.
 * @end */
char cpucom_status_dispatch_cmd_letter(CpucomStatusChannel *self, char cmd_letter)
{
  int idx;
  char matched;
  uint32_t rx_buf;

  matched = (char)CPUCOM_STATUS_PKT_COUNT;
  for (idx = 0; idx < CPUCOM_STATUS_PKT_COUNT; idx++) {
    if (cmd_letter == *(const char *)(idx * 2 + 0x105a5e06/*ROM*/)) {
      matched = (char)idx;
      break;
    }
  }
  switch (matched) {
  case 0:  rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_c(self, rx_buf); break;
  case 1:  rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_d(self, rx_buf); break;
  case 2:  rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_w(self, rx_buf); break;
  case 3:  rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_t(self, rx_buf); break;
  case 4:  rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_m(self, rx_buf); break;
  case 5:  rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_o(self, rx_buf); break;
  case 6:  rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_q(self, rx_buf); break;
  case 7:  rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_v(self, rx_buf); break;
  case 8:  rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_fh(self, rx_buf, 0); break;
  case 9:  rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_fh(self, rx_buf, 1); break;
  case 10: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_j(self, rx_buf); break;
  case 11: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_b(self, rx_buf); break;
  case 12: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_k(self, rx_buf); break;
  case 13: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_l(self, rx_buf); break;
  case 14: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_r(self, rx_buf); break;
  case 15: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_at(self, rx_buf); break;
  case 16: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_gi(self, rx_buf, 0); break;
  case 17: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_gi(self, rx_buf, 1); break;
  case 18: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_s(self, rx_buf); break;
  case 19: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_n(self, rx_buf); break;
  case 20: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_u(self, rx_buf); break;
  case 21: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_x(self, rx_buf); break;
  case 22: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_a(self, rx_buf); break;
  case 23: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_y(self, rx_buf); break;
  case 24: rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self)); cpucom_status_update_pkt_z(self, rx_buf); break;
  default: break;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->event_flg), 0x2);
  return matched;
}

/* @k10d cpucom_status_notify_listeners @ 0x1045eada
 * CpucomStatusChannel: notify active listeners registered for status index 0..24
 * with event ID from ROM table 0x105a5e38 (0xa0001+idx), and wake matching pending request.
 * @end */
void cpucom_status_notify_listeners(CpucomStatusChannel *self, int slot_group, uint32_t arg)
{
  int slot;
  int *listener;
  uint32_t evt_id;

  if (slot_group < CPUCOM_STATUS_PKT_COUNT) {
    evt_id = *(const uint32_t *)(slot_group * 4 + 0x105a5e38/*ROM*/);
    for (slot = 0; slot < 4; slot++) {
      listener = self->listeners[slot_group][slot];
      if ((listener != (int *)0x0) && listener_is_active(listener)) {
        listener_on_event(listener, evt_id, arg);
      }
    }
    if ((self->pending_req_id > 0) &&
        (slot_group == *(const int *)((self->pending_req_id - 1) * 4 + 0x105a5e9c/*ROM*/))) {
      async_listener_slot_dispatch_and_release((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, evt_id, 0);
    }
  }
}

/* @k10d cpucom_status_update_pkt_c @ 0x1045ebc2
 * CpucomStatusChannel: unpack incoming status packet C (0x43) under data_lock.
 * @end */
void cpucom_status_update_pkt_c(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_c;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_d @ 0x1045ec00
 * CpucomStatusChannel: unpack incoming status packet D (0x44) under data_lock.
 * @end */
void cpucom_status_update_pkt_d(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_d;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_w @ 0x1045ec3e
 * CpucomStatusChannel: unpack incoming status packet W (0x57) under data_lock.
 * @end */
void cpucom_status_update_pkt_w(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_w;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_t @ 0x1045ec7c
 * CpucomStatusChannel: unpack incoming status packet T (0x54) under data_lock.
 * @end */
void cpucom_status_update_pkt_t(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_t;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_m @ 0x1045ecba
 * CpucomStatusChannel: unpack incoming status packet M (0x4d) under data_lock.
 * @end */
void cpucom_status_update_pkt_m(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_m;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_o @ 0x1045ecf8
 * CpucomStatusChannel: unpack incoming status packet O (0x4f) under data_lock.
 * @end */
void cpucom_status_update_pkt_o(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_o;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_q @ 0x1045ed36
 * CpucomStatusChannel: unpack incoming status packet Q (0x51) under data_lock.
 * @end */
void cpucom_status_update_pkt_q(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_q;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_v @ 0x1045ed74
 * CpucomStatusChannel: unpack incoming status packet V (0x56) under data_lock.
 * @end */
void cpucom_status_update_pkt_v(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_v;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_fh @ 0x1045edb2
 * CpucomStatusChannel: update cached status packet F/H (0x46/0x48) (delta scatter vs full unpack) under data_lock.
 * @end */
void cpucom_status_update_pkt_fh(CpucomStatusChannel *self, uint32_t rx_buf, int is_full)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_fh;
  if (is_full == 0) {
    cpucom_lens_info_apply_delta((CpucomLensInfo *)pkt, (const void *)(uintptr_t)rx_buf);
  }
  else {
    cpucom_status_pkt_unpack(pkt, rx_buf);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_j @ 0x1045ee00
 * CpucomStatusChannel: unpack incoming status packet J (0x4a) under data_lock.
 * @end */
void cpucom_status_update_pkt_j(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_j;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_b @ 0x1045ee3e
 * CpucomStatusChannel: unpack incoming status packet B (0x42) under data_lock.
 * @end */
void cpucom_status_update_pkt_b(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_b;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_k @ 0x1045ee7c
 * CpucomStatusChannel: unpack incoming status packet K (0x4b) under data_lock.
 * @end */
void cpucom_status_update_pkt_k(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_k;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_l @ 0x1045eeba
 * CpucomStatusChannel: unpack incoming status packet L (0x4c) under data_lock.
 * @end */
void cpucom_status_update_pkt_l(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_l;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_r @ 0x1045eef8
 * CpucomStatusChannel: unpack incoming status packet R (0x52) under data_lock.
 * @end */
void cpucom_status_update_pkt_r(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_r;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_at @ 0x1045ef36
 * CpucomStatusChannel: unpack incoming status packet @ (0x40) under data_lock.
 * @end */
void cpucom_status_update_pkt_at(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_at;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_gi @ 0x1045ef74
 * CpucomStatusChannel: update cached status packet G/I (0x47/0x49) (delta scatter vs full unpack) under data_lock.
 * @end */
void cpucom_status_update_pkt_gi(CpucomStatusChannel *self, uint32_t rx_buf, int is_full)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_gi;
  if (is_full == 0) {
    cpucom_strobe_info_apply_delta((CpucomStrobeInfo *)(uintptr_t)((int *)pkt), (void *)(uintptr_t)((int)rx_buf));
  }
  else {
    cpucom_status_pkt_unpack(pkt, rx_buf);
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_s @ 0x1045efc2
 * CpucomStatusChannel: unpack incoming status packet S (0x53) under data_lock.
 * @end */
void cpucom_status_update_pkt_s(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_s;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_n @ 0x1045f000
 * CpucomStatusChannel: unpack incoming status packet N (0x4e) under data_lock.
 * @end */
void cpucom_status_update_pkt_n(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_n;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_u @ 0x1045f03e
 * CpucomStatusChannel: unpack incoming status packet U (0x55) under data_lock.
 * @end */
void cpucom_status_update_pkt_u(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_u;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_x @ 0x1045f07c
 * CpucomStatusChannel: unpack incoming status packet X (0x58) under data_lock.
 * @end */
void cpucom_status_update_pkt_x(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_x;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_a @ 0x1045f0ba
 * CpucomStatusChannel: unpack incoming status packet A (0x41) under data_lock.
 * @end */
void cpucom_status_update_pkt_a(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_a;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_y @ 0x1045f0f8
 * CpucomStatusChannel: unpack incoming status packet Y (0x59) under data_lock.
 * @end */
void cpucom_status_update_pkt_y(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_y;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_update_pkt_z @ 0x1045f136
 * CpucomStatusChannel: unpack incoming status packet Z (0x5a) under data_lock.
 * @end */
void cpucom_status_update_pkt_z(CpucomStatusChannel *self, uint32_t rx_buf)
{
  void *pkt;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  pkt = self->pkt_z;
  cpucom_status_pkt_unpack(pkt, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_status_send_request @ 0x1045f174
 * CpucomStatusChannel: send a synchronous CPUCOM status request via ROM table 0x105a5dd4
 * ([cmd, insize] pairs) and track pending_req_id for completion notification.
 * @end */
int cpucom_status_send_request(CpucomStatusChannel *self, void *req_buf, int cmd_idx)
{
  bool locked;
  int result;

  locked = async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, req_buf);
  result = 0;
  if (locked) {
    self->pending_req_id = cmd_idx + 1;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(self->tx_msg), *(const uint8_t *)(cmd_idx * 2 + 0x105a5dd4/*ROM*/));
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(self->tx_msg), (uint)*(const byte *)(cmd_idx * 2 + 0x105a5dd5/*ROM*/));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(self->tx_msg), (void *)(uintptr_t)(req_buf));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(self->tx_msg), 0x1030001);
    result = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)(uintptr_t)self->tx_msg));
    if (result == 0) {
      async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj);
    }
  }
  return result;
}
