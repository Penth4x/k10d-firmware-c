/* ---------------------------------------------------------------------------
 * cpucom_batt_info.h — CpucomBattInfo 6-byte battery packet (vtable 0x105a5d5c)
 *
 * ROM-verified via emit_state_values_to_stream (0x105d8eec..0x105d8f70):
 *   field 0: [KIND]               (data[0] & 0x0f: 2=Body, 3=Grip)
 *   field 1: kind_flag            (data[0] & 0x80)
 *   field 2: [STATE LEVEL GRIP]   (data[1] & 0x0f)
 *   field 3: [STATE LEVEL BODY]   ((data[1] & 0xf0) >> 4)
 *   field 4: [BODY NO LOAD A/D]   (data[2])
 *   field 5: [BODY LOAD A/D]      (data[3])
 *   field 6: [GRIP NO LOAD A/D]   (data[4])
 *   field 7: [GRIP LOAD A/D]      (data[5])
 *   field 8: header_u16           (data[0..1])
 *   field 9: ad_words_u32         (data[2..5])
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_BATT_INFO_H
#define CPUCOM_BATT_INFO_H

#include <stdint.h>
#include <stddef.h>
#include "frv_intrinsics.h"

typedef struct CpucomBattInfo {
  uint32_t vtable;       /* +0x00: &DAT_105a5d5c */
  uint8_t  data[6];      /* +0x04..+0x09: 6-byte battery telemetry payload */
  uint8_t  _pad_0a[2];   /* +0x0a..+0x0b */
} CpucomBattInfo;

_Static_assert(sizeof(CpucomBattInfo) == 0x0c, "CpucomBattInfo sizeof");
_Static_assert(offsetof(CpucomBattInfo, vtable) == 0x00, "vtable offset");
_Static_assert(offsetof(CpucomBattInfo, data) == 0x04, "data offset");

/* Genuine virtual-call inline helpers for CpucomBattInfo vtable[2]/vtable[3] */
static inline uint32_t cpucom_batt_vcall_get_field(CpucomBattInfo *self, int field_idx)
{
  const vtbl_entry *vt = (const vtbl_entry *)(uintptr_t)self->vtable;
  return vt[2].fn((uint8_t *)self + vt[2].adj, field_idx);
}

static inline uint32_t cpucom_batt_vcall_has_field(CpucomBattInfo *self, int field_idx)
{
  const vtbl_entry *vt = (const vtbl_entry *)(uintptr_t)self->vtable;
  return vt[3].fn((uint8_t *)self + vt[3].adj, field_idx);
}

/* Methods (in ROM address order, 25 methods across Units 130+131) */
CpucomBattInfo *cpucom_batt_info_new(CpucomBattInfo *self);
void            cpucom_batt_info_delete(CpucomBattInfo *self, uint flags);
int             cpucom_batt_info_get_field(CpucomBattInfo *self, int field_idx);
uint32_t        cpucom_batt_info_has_field(CpucomBattInfo *self, int field_idx);
void            cpucom_batt_info_copy_out(CpucomBattInfo *self, void *dst);
uint8_t        *cpucom_batt_info_data_ptr(CpucomBattInfo *self);
byte            cpucom_batt_info_mask_byte(CpucomBattInfo *self, int byte_idx, byte mask);
bool            cpucom_batt_info_test_bits(CpucomBattInfo *self, int byte_idx, byte mask);
void            cpucom_batt_info_copy_in(CpucomBattInfo *self, const void *src);
uint32_t        cpucom_batt_has_kind_flag(CpucomBattInfo *self);
uint8_t         cpucom_batt_get_kind(CpucomBattInfo *self);
uint8_t         cpucom_batt_get_body_level(CpucomBattInfo *self);
uint8_t         cpucom_batt_get_grip_level(CpucomBattInfo *self);
uint8_t         cpucom_batt_get_body_noload_ad(CpucomBattInfo *self);
uint8_t         cpucom_batt_get_body_load_ad(CpucomBattInfo *self);
uint8_t         cpucom_batt_get_grip_noload_ad(CpucomBattInfo *self);
uint8_t         cpucom_batt_get_grip_load_ad(CpucomBattInfo *self);
uint32_t        cpucom_batt_get_active_level(CpucomBattInfo *self);
uint32_t        cpucom_batt_get_active_noload_ad(CpucomBattInfo *self);
uint32_t        cpucom_batt_get_active_load_ad(CpucomBattInfo *self);
uint32_t        cpucom_batt_get_level_by_kind(CpucomBattInfo *self, int kind);
uint32_t        cpucom_batt_get_noload_ad_by_kind(CpucomBattInfo *self, int kind);
uint32_t        cpucom_batt_get_load_ad_by_kind(CpucomBattInfo *self, int kind);
uint16_t        cpucom_batt_get_header_u16(CpucomBattInfo *self);
void            cpucom_batt_get_ad_words_u32(CpucomBattInfo *self);

#endif /* CPUCOM_BATT_INFO_H */
