/* CpucomFwInfoChannel (cls_105a7b48, 0x48 B, 13 methods) — Companion CPUCOM Command 0x04 Channel (ROM FW info). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_model_info.h"
#include "cpucom_msg.h"
#include "cpucom_channel_base.h"
#include "cpucom_fwinfo_channel.h"
#include "async_listener_slot.h"

/* @k10d cpucom_fwinfo_channel_new @ 0x10464a8c
 * name: verified (structural evidence: heap_alloc(0x48) when NULL; stores vtable 0x105a7b48; returns param_1)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a7b48 (vtable 0x105a7b48, 0x48 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x48) when NULL; stores vtable 0x105a7b48; returns param_1
 * @end */
CpucomFwInfoChannel *cpucom_fwinfo_channel_new(CpucomFwInfoChannel *self)
{
  if ((self != NULL) ||
      (self = (CpucomFwInfoChannel *)heap_alloc((void *)sizeof(CpucomFwInfoChannel)), self != NULL)) {
    cpucom_ch_base_new((CpucomChannelBase *)(uintptr_t)((uint32_t *)(void *)self), 0, 5);
    self->vtable = 0x105a7b48u/*ROM*/;
    self->reply_vtable = 0x105a7bd8u/*ROM*/;
  }
  return self;
}

/* @k10d cpucom_fwinfo_channel_delete @ 0x10464ace
 * name: verified (structural evidence: stores vtable 0x105a7b48 to *this; heap_free(this) under (param_2 & 1))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7b48 (vtable 0x105a7b48): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7b48 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_fwinfo_channel_delete(CpucomFwInfoChannel *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105a7b48u/*ROM*/;
    self->reply_vtable = 0x105a7bd8u/*ROM*/;
    cpucom_ch_base_delete((CpucomChannelBase *)(uintptr_t)((cls_105a7bf0 *)(void *)self), 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_fwinfo_channel_init @ 0x10464b0e
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Fills a 5-byte virtual buffer with values read from a local context object.
 * summary:
 *   This function is virtual slot 2 of class cls_105a7b48. It calls the base class virtual
 *   slot 2 (cpucom_ch_base_init) and initializes a local context (uStack_9). It
 *   retrieves a virtual buffer pointer via a virtual call on param_1 (slot 10) and
 *   populates it with 5 bytes derived from calls to return_global_word_104592ce,
 *   return_global_word_104592d8, get_ram_byte_at_10000068, and get_ram_byte_at_10000069.
 *   The final byte is a packed combination of the last two values. It concludes by calling
 *   heap_free_if_flagged with the context and a length of 2.
 * @end */
uint32_t cpucom_fwinfo_channel_init(CpucomFwInfoChannel *self)
{
  uint8_t *tx_buf;
  uint16_t word;
  uint8_t ver_hi;
  uint8_t ver_lo;
  uint8_t tmp_obj;

  cpucom_ch_base_init((CpucomChannelBase *)(uintptr_t)(self));
  camera_model_info_new((int)&tmp_obj);
  tx_buf = (uint8_t *)cpucom_get_tx_buf(self);
  word = camera_model_info_get_fw_major();
  tx_buf[0] = (uint8_t)(word >> 8);
  word = camera_model_info_get_fw_major();
  tx_buf[1] = (uint8_t)word;
  tx_buf[2] = (uint8_t)(camera_model_info_get_fw_minor((uint32_t)&tmp_obj) >> 8);
  tx_buf[3] = (uint8_t)camera_model_info_get_fw_minor((uint32_t)&tmp_obj);
  ver_hi = (uint8_t)camera_model_info_get_subver_hi((uint32_t)&tmp_obj);
  ver_lo = camera_model_info_get_subver_lo((uint32_t)&tmp_obj);
  tx_buf[4] = (uint8_t)((ver_hi << 5) | (ver_lo & 0x1fu));
  camera_model_info_delete(&tmp_obj, 2);
  return 1;
}

/* @k10d cpucom_fwinfo_get_byte0 @ 0x10464bb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint32_t cpucom_fwinfo_get_byte0(CpucomFwInfoChannel *self)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  return vt[11].fn((uint8_t *)self + vt[11].adj, 0, 0xff);
}

/* @k10d cpucom_fwinfo_get_byte1 @ 0x10464bd0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint32_t cpucom_fwinfo_get_byte1(CpucomFwInfoChannel *self)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  return vt[11].fn((uint8_t *)self + vt[11].adj, 1, 0xff);
}

/* @k10d cpucom_fwinfo_get_word0 @ 0x10464bee
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Executes a three-stage operation by calling three helper functions in sequence and
 *   returning the final result.
 * summary:
 *   The function calls cpucom_fwinfo_get_byte1 with the input pointer, then
 *   cpucom_fwinfo_get_byte0 to obtain a 16-bit value, and finally
 *   cpucom_ch_base_pack_u16 passing the pointer, an extra output value, and the 16-bit
 *   result. The return value of the third call is returned to the caller. The specific
 *   subsystem or protocol is not determinable from the pseudocode alone.
 * @end */
uint cpucom_fwinfo_get_word0(CpucomFwInfoChannel *self)
{
  ushort lo = (ushort)cpucom_fwinfo_get_byte1(self);
  short hi = (short)cpucom_fwinfo_get_byte0(self);
  return (uint)cpucom_ch_base_pack_u16((CpucomChannelBase *)(uintptr_t)(self), lo, hi);
}

/* @k10d cpucom_fwinfo_get_byte2 @ 0x10464c10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint32_t cpucom_fwinfo_get_byte2(CpucomFwInfoChannel *self)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  return vt[11].fn((uint8_t *)self + vt[11].adj, 2, 0xff);
}

/* @k10d cpucom_fwinfo_get_byte3 @ 0x10464c2e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint32_t cpucom_fwinfo_get_byte3(CpucomFwInfoChannel *self)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  return vt[11].fn((uint8_t *)self + vt[11].adj, 3, 0xff);
}

/* @k10d cpucom_fwinfo_get_word1 @ 0x10464c4c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls three helper functions in sequence, passing the second's return value to the
 *   third.
 * summary:
 *   The function takes a single pointer argument and invokes
 *   cpucom_fwinfo_get_byte3, then cpucom_fwinfo_get_byte2, and finally
 *   cpucom_ch_base_pack_u16. The return value of cpucom_fwinfo_get_byte2 is
 *   cast to a short and passed as the third argument to cpucom_ch_base_pack_u16. The
 *   specific roles of these callees are not verified, so the operation is described
 *   mechanically as a three-step sequence.
 * @end */
uint cpucom_fwinfo_get_word1(CpucomFwInfoChannel *self)
{
  ushort lo = (ushort)cpucom_fwinfo_get_byte3(self);
  short hi = (short)cpucom_fwinfo_get_byte2(self);
  return (uint)cpucom_ch_base_pack_u16((CpucomChannelBase *)(uintptr_t)(self), lo, hi);
}

/* @k10d cpucom_fwinfo_get_u32_0 @ 0x10464c6e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Calls three helper functions sequentially on a context pointer, passing the second's
 *   return value to the third.
 * summary:
 *   The function takes a context pointer (param_1) and calls
 *   cpucom_fwinfo_get_word1, then cpucom_fwinfo_get_word0, and finally
 *   cpucom_ch_base_pack_u32_words, passing the return value of the second call as an
 *   argument to the third. It returns the result of the final call. The specific subsystem
 *   role is not determinable from the pseudocode alone, as the callees lack verified names.
 * @end */
uint cpucom_fwinfo_get_u32_0(CpucomFwInfoChannel *self)
{
  uint lo = cpucom_fwinfo_get_word1(self);
  int hi = (int)cpucom_fwinfo_get_word0(self);
  return cpucom_ch_base_pack_u32_words((CpucomChannelBase *)(uintptr_t)(self), lo, hi);
}

/* @k10d cpucom_fwinfo_get_hi3_byte4 @ 0x10464c90
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 11 on an object and returns bits 5-12 of the result.
 * summary:
 *   The function performs a virtual call to slot 11 (offset 0x5c) of the object pointed to
 *   by param_1, passing arguments 4 and 0xe0. It then extracts bits 5 through 12 of the
 *   returned integer value. The specific subsystem or device role is not determinable from
 *   the pseudocode alone.
 * @end */
uint cpucom_fwinfo_get_hi3_byte4(CpucomFwInfoChannel *self)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  int raw = (int)vt[11].fn((uint8_t *)self + vt[11].adj, 4, 0xe0);
  return (uint)((raw >> 5) & 0xff);
}

/* @k10d cpucom_fwinfo_get_lo5_byte4 @ 0x10464cb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint32_t cpucom_fwinfo_get_lo5_byte4(CpucomFwInfoChannel *self)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  return vt[11].fn((uint8_t *)self + vt[11].adj, 4, 0x1f);
}

/* @k10d cpucom_fwinfo_channel_send @ 0x10464cd0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
uint32_t cpucom_fwinfo_channel_send(CpucomFwInfoChannel *self, void *reply_ctx)
{
  uint32_t ret = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), uRam105a7b44);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)bRam105a7b45);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x10b0001);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}
