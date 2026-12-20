/* ---------------------------------------------------------------------------
 * cpucom_button_status.h — CpucomButtonStatus (cls_105a705c, 0x10 B, 9 methods)
 *
 * Companion CPUCOM Packet 'A' (Button/Dial/Switch Status, 9-byte bitfield payload, table 0x105a686c)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_BUTTON_STATUS_H
#define CPUCOM_BUTTON_STATUS_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomButtonStatus {
  const vtbl_entry *vtable;          /* +0x00: cls_105a705c */
  uint8_t           data[9];      /* +0x04: packet payload (9 bytes) */
  uint8_t           _pad[3];
} CpucomButtonStatus;

typedef char _cpucom_button_status_size_check[(sizeof(CpucomButtonStatus) == 0x10) ? 1 : -1];
typedef char _cpucom_button_status_off_data_check[(offsetof(CpucomButtonStatus, data) == 0x04) ? 1 : -1];

CpucomButtonStatus *cpucom_button_status_new(CpucomButtonStatus *self);
void     cpucom_button_status_delete(CpucomButtonStatus *self, uint flags);
int      cpucom_button_status_get_field(CpucomButtonStatus *self, int field_idx);
bool     cpucom_button_status_has_field(CpucomButtonStatus *self, int field_idx);
void     cpucom_button_status_copy_out(CpucomButtonStatus *self, void *dst);
uint8_t *cpucom_button_status_data_ptr(CpucomButtonStatus *self);
uint8_t  cpucom_button_status_mask_byte(CpucomButtonStatus *self, int offset, uint8_t mask);
bool     cpucom_button_status_test_bits(CpucomButtonStatus *self, int offset, uint8_t mask);
void     cpucom_button_status_copy_in(CpucomButtonStatus *self, const void *src);

#endif /* CPUCOM_BUTTON_STATUS_H */
