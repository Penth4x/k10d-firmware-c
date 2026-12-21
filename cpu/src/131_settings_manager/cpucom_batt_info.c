/* ---------------------------------------------------------------------------
 * cpucom_batt_info.c — CpucomBattInfo (vtable 0x105a5d5c, Units 130+131)
 *
 * 25 methods in ROM address order (0x1045d2ba..0x1045d684).
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_batt_info.h"

/* @k10d cpucom_batt_info_new @ 0x1045d2ba
 * CpucomBattInfo: constructor (0x0c bytes, vtable 0x105a5d5c), zeroes 6-byte payload.
 * @end */
CpucomBattInfo *cpucom_batt_info_new(CpucomBattInfo *self)
{
  int idx;

  if ((self != (CpucomBattInfo *)0x0) ||
      (self = (CpucomBattInfo *)heap_alloc((void *)0xc), self != (CpucomBattInfo *)0x0)) {
    cpucom_packet_base_new((CpucomPacketBase *)(void *)self);
    self->vtable = (uintptr_t)&DAT_105a5d5c/*ROM*/;
    for (idx = 0; idx < 6; idx++) {
      self->data[idx] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_batt_info_delete @ 0x1045d310
 * CpucomBattInfo: deleting destructor (vtable 0x105a5d5c).
 * @end */
void cpucom_batt_info_delete(CpucomBattInfo *self, uint flags)
{
  if (self != (CpucomBattInfo *)0x0) {
    self->vtable = (uintptr_t)&DAT_105a5d5c/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d cpucom_batt_info_get_field @ 0x1045d346
 * CpucomBattInfo: vtable[2] extract battery telemetry field 0..9 via ROM table 0x105a5c64.
 * @end */
int cpucom_batt_info_get_field(CpucomBattInfo *self, int field_idx)
{
  int desc_off;
  uint32_t val;

  if (field_idx == 8) {
    val = (uint32_t)cpucom_packet_pack_u16((CpucomPacketBase *)(void *)self,
        (ushort)self->data[_DAT_105a5ca4/*ROM*/ + 1],
        (ushort)self->data[_DAT_105a5ca4/*ROM*/]);
  }
  else if (field_idx == 9) {
    val = cpucom_packet_pack_u32((CpucomPacketBase *)(void *)self,
        (uint)self->data[_DAT_105a5cac/*ROM*/ + 3],
        (uint)self->data[_DAT_105a5cac/*ROM*/ + 2],
        (uint)self->data[_DAT_105a5cac/*ROM*/ + 1],
        self->data[_DAT_105a5cac/*ROM*/]);
  }
  else {
    desc_off = field_idx * 8;
    val = (int)(uint)(self->data[*(int *)(DAT_105a5c64/*ROM*/ + desc_off)] &
                      DAT_105a5c68[desc_off]) >> (DAT_105a5c69[desc_off] & 0x1f);
  }
  return (int)val;
}

/* @k10d cpucom_batt_info_has_field @ 0x1045d3c8
 * CpucomBattInfo: vtable[3] test whether battery telemetry field 0..9 is non-zero.
 * @end */
uint32_t cpucom_batt_info_has_field(CpucomBattInfo *self, int field_idx)
{
  uint32_t nonzero;

  if (field_idx == 8) {
    nonzero = 0;
    if ((self->data[_DAT_105a5ca4/*ROM*/ + 1] != 0) ||
        (self->data[_DAT_105a5ca4/*ROM*/] != 0)) {
      nonzero = 1;
    }
  }
  else if (field_idx == 9) {
    nonzero = 0;
    if ((self->data[_DAT_105a5cac/*ROM*/ + 3] != 0) ||
        (self->data[_DAT_105a5cac/*ROM*/ + 2] != 0) ||
        (self->data[_DAT_105a5cac/*ROM*/ + 1] != 0) ||
        (self->data[_DAT_105a5cac/*ROM*/] != 0)) {
      nonzero = 1;
    }
  }
  else {
    nonzero = 1;
    if ((self->data[*(int *)(DAT_105a5c64/*ROM*/ + field_idx * 8)] &
         DAT_105a5c68[field_idx * 8]) == 0) {
      nonzero = 0;
    }
  }
  return nonzero;
}

/* @k10d cpucom_batt_info_copy_out @ 0x1045d458
 * CpucomBattInfo: vtable[4] copy 6-byte battery payload out to caller buffer.
 * @end */
void cpucom_batt_info_copy_out(CpucomBattInfo *self, void *dst)
{
  int idx;

  for (idx = 5; idx >= 0; idx--) {
    ((uint8_t *)dst)[idx] = self->data[idx];
  }
}

/* @k10d cpucom_batt_info_data_ptr @ 0x1045d466
 * CpucomBattInfo: vtable[5] return pointer to 6-byte battery payload (+0x04).
 * @end */
uint8_t *cpucom_batt_info_data_ptr(CpucomBattInfo *self)
{
  return self->data;
}

/* @k10d cpucom_batt_info_mask_byte @ 0x1045d46a
 * CpucomBattInfo: vtable[6] return (data[byte_idx] & mask).
 * @end */
byte cpucom_batt_info_mask_byte(CpucomBattInfo *self, int byte_idx, byte mask)
{
  return (byte)(self->data[byte_idx] & mask);
}

/* @k10d cpucom_batt_info_test_bits @ 0x1045d476
 * CpucomBattInfo: vtable[7] return ((data[byte_idx] & mask) != 0).
 * @end */
bool cpucom_batt_info_test_bits(CpucomBattInfo *self, int byte_idx, byte mask)
{
  return (self->data[byte_idx] & mask) != 0;
}

/* @k10d cpucom_batt_info_copy_in @ 0x1045d486
 * CpucomBattInfo: vtable[8] copy 6-byte battery payload in from companion RX buffer.
 * @end */
void cpucom_batt_info_copy_in(CpucomBattInfo *self, const void *src)
{
  int idx;

  for (idx = 5; idx >= 0; idx--) {
    self->data[idx] = ((const uint8_t *)src)[idx];
  }
}

/* @k10d cpucom_batt_has_kind_flag @ 0x1045d494
 * CpucomBattInfo: test field 1 (data[0] & 0x80) via vtable[3].
 * @end */
uint32_t cpucom_batt_has_kind_flag(CpucomBattInfo *self)
{
  return cpucom_batt_vcall_has_field(self, 1);
}

/* @k10d cpucom_batt_get_kind @ 0x1045d4b0
 * CpucomBattInfo: read field 0 ([KIND]: 2=Body, 3=Grip) via vtable[2].
 * @end */
uint8_t cpucom_batt_get_kind(CpucomBattInfo *self)
{
  return (uint8_t)cpucom_batt_vcall_get_field(self, 0);
}

/* @k10d cpucom_batt_get_body_level @ 0x1045d4ce
 * CpucomBattInfo: read field 3 ([STATE LEVEL BODY]) via vtable[2].
 * @end */
uint8_t cpucom_batt_get_body_level(CpucomBattInfo *self)
{
  return (uint8_t)cpucom_batt_vcall_get_field(self, 3);
}

/* @k10d cpucom_batt_get_grip_level @ 0x1045d4ec
 * CpucomBattInfo: read field 2 ([STATE LEVEL GRIP]) via vtable[2].
 * @end */
uint8_t cpucom_batt_get_grip_level(CpucomBattInfo *self)
{
  return (uint8_t)cpucom_batt_vcall_get_field(self, 2);
}

/* @k10d cpucom_batt_get_body_noload_ad @ 0x1045d50a
 * CpucomBattInfo: read field 4 ([BODY NO LOAD A/D]) via vtable[2].
 * @end */
uint8_t cpucom_batt_get_body_noload_ad(CpucomBattInfo *self)
{
  return (uint8_t)cpucom_batt_vcall_get_field(self, 4);
}

/* @k10d cpucom_batt_get_body_load_ad @ 0x1045d528
 * CpucomBattInfo: read field 5 ([BODY LOAD A/D]) via vtable[2].
 * @end */
uint8_t cpucom_batt_get_body_load_ad(CpucomBattInfo *self)
{
  return (uint8_t)cpucom_batt_vcall_get_field(self, 5);
}

/* @k10d cpucom_batt_get_grip_noload_ad @ 0x1045d546
 * CpucomBattInfo: read field 6 ([GRIP NO LOAD A/D]) via vtable[2].
 * @end */
uint8_t cpucom_batt_get_grip_noload_ad(CpucomBattInfo *self)
{
  return (uint8_t)cpucom_batt_vcall_get_field(self, 6);
}

/* @k10d cpucom_batt_get_grip_load_ad @ 0x1045d564
 * CpucomBattInfo: read field 7 ([GRIP LOAD A/D]) via vtable[2].
 * @end */
uint8_t cpucom_batt_get_grip_load_ad(CpucomBattInfo *self)
{
  return (uint8_t)cpucom_batt_vcall_get_field(self, 7);
}

/* @k10d cpucom_batt_get_active_level @ 0x1045d582
 * CpucomBattInfo: return active battery state level (Body if kind==2, Grip if kind==3).
 * @end */
uint32_t cpucom_batt_get_active_level(CpucomBattInfo *self)
{
  int kind;

  kind = (int)cpucom_batt_get_kind(self);
  if (kind == 2) {
    return (uint32_t)cpucom_batt_get_body_level(self);
  }
  if (kind == 3) {
    return (uint32_t)cpucom_batt_get_grip_level(self);
  }
  return 0;
}

/* @k10d cpucom_batt_get_active_noload_ad @ 0x1045d5ae
 * CpucomBattInfo: return active battery no-load A/D (Body if kind==2, Grip if kind==3).
 * @end */
uint32_t cpucom_batt_get_active_noload_ad(CpucomBattInfo *self)
{
  int kind;

  kind = (int)cpucom_batt_get_kind(self);
  if (kind == 2) {
    return (uint32_t)cpucom_batt_get_body_noload_ad(self);
  }
  if (kind == 3) {
    return (uint32_t)cpucom_batt_get_grip_noload_ad(self);
  }
  return 0;
}

/* @k10d cpucom_batt_get_active_load_ad @ 0x1045d5da
 * CpucomBattInfo: return active battery load A/D (Body if kind==2, Grip if kind==3).
 * @end */
uint32_t cpucom_batt_get_active_load_ad(CpucomBattInfo *self)
{
  int kind;

  kind = (int)cpucom_batt_get_kind(self);
  if (kind == 2) {
    return (uint32_t)cpucom_batt_get_body_load_ad(self);
  }
  if (kind == 3) {
    return (uint32_t)cpucom_batt_get_grip_load_ad(self);
  }
  return 0;
}

/* @k10d cpucom_batt_get_level_by_kind @ 0x1045d606
 * CpucomBattInfo: return battery state level for explicit kind (2=Body, 3=Grip).
 * @end */
uint32_t cpucom_batt_get_level_by_kind(CpucomBattInfo *self, int kind)
{
  if (kind == 2) {
    return (uint32_t)cpucom_batt_get_body_level(self);
  }
  if (kind == 3) {
    return (uint32_t)cpucom_batt_get_grip_level(self);
  }
  return 0;
}

/* @k10d cpucom_batt_get_noload_ad_by_kind @ 0x1045d626
 * CpucomBattInfo: return battery no-load A/D for explicit kind (2=Body, 3=Grip).
 * @end */
uint32_t cpucom_batt_get_noload_ad_by_kind(CpucomBattInfo *self, int kind)
{
  if (kind == 2) {
    return (uint32_t)cpucom_batt_get_body_noload_ad(self);
  }
  if (kind == 3) {
    return (uint32_t)cpucom_batt_get_grip_noload_ad(self);
  }
  return 0;
}

/* @k10d cpucom_batt_get_load_ad_by_kind @ 0x1045d646
 * CpucomBattInfo: return battery load A/D for explicit kind (2=Body, 3=Grip).
 * @end */
uint32_t cpucom_batt_get_load_ad_by_kind(CpucomBattInfo *self, int kind)
{
  if (kind == 2) {
    return (uint32_t)cpucom_batt_get_body_load_ad(self);
  }
  if (kind == 3) {
    return (uint32_t)cpucom_batt_get_grip_load_ad(self);
  }
  return 0;
}

/* @k10d cpucom_batt_get_header_u16 @ 0x1045d666
 * CpucomBattInfo: read field 8 (packed data[0..1] u16) via vtable[2].
 * @end */
uint16_t cpucom_batt_get_header_u16(CpucomBattInfo *self)
{
  return (uint16_t)cpucom_batt_vcall_get_field(self, 8);
}

/* @k10d cpucom_batt_get_ad_words_u32 @ 0x1045d684
 * CpucomBattInfo: read field 9 (packed data[2..5] u32) via vtable[2].
 * @end */
void cpucom_batt_get_ad_words_u32(CpucomBattInfo *self)
{
  cpucom_batt_vcall_get_field(self, 9);
}
