/* ---------------------------------------------------------------------------
 * cpucom_strobe_pre_bch.h — CpucomStrobePreBch (DAT_105a6e1c, 0x14 B, 9 methods)
 *
 * Companion CPUCOM Packet 'L' (STROBE PRE-BCH RAMDUMP, 16-byte raw payload)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_STROBE_PRE_BCH_H
#define CPUCOM_STROBE_PRE_BCH_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomStrobePreBch {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6e1c */
  uint8_t           data[16];      /* +0x04: packet payload (16 bytes) */
} CpucomStrobePreBch;

typedef char _cpucom_strobe_pre_bch_size_check[(sizeof(CpucomStrobePreBch) == 0x14) ? 1 : -1];
typedef char _cpucom_strobe_pre_bch_off_data_check[(offsetof(CpucomStrobePreBch, data) == 0x04) ? 1 : -1];

CpucomStrobePreBch *cpucom_strobe_pre_bch_new(CpucomStrobePreBch *self);
void     cpucom_strobe_pre_bch_delete(CpucomStrobePreBch *self, uint flags);
uint8_t  cpucom_strobe_pre_bch_get_field(CpucomStrobePreBch *self, int index);
bool     cpucom_strobe_pre_bch_has_field(CpucomStrobePreBch *self, int index);
void     cpucom_strobe_pre_bch_copy_out(CpucomStrobePreBch *self, void *dst);
uint8_t *cpucom_strobe_pre_bch_data_ptr(CpucomStrobePreBch *self);
uint8_t  cpucom_strobe_pre_bch_mask_byte(CpucomStrobePreBch *self, int offset, uint8_t mask);
bool     cpucom_strobe_pre_bch_test_bits(CpucomStrobePreBch *self, int offset, uint8_t mask);
void     cpucom_strobe_pre_bch_copy_in(CpucomStrobePreBch *self, const void *src);

#endif /* CPUCOM_STROBE_PRE_BCH_H */
