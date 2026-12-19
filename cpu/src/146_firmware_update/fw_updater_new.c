/* @k10d fw_updater_new @ 0x104678e4
 * name: verified (ROM-verified: FW updater constructor, vtable 0x105a8040, 0x294 bytes)
 * unit: 146_firmware_update
 * purpose:
 *   Constructor of class cls_105a8040 (FW updater).
 *   Heap-allocates the object when this is NULL, initializes it, returns it.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

uint32_t * fw_updater_new(uint32_t *raw_self)
{
  int i;

  if ((raw_self != (uint32_t *)0x0) ||
     (raw_self = (uint32_t *)heap_alloc((void *)0x294), raw_self != (uint32_t *)0x0)) {
    FwUpdater *self = (FwUpdater *)raw_self;

    cls_1059e4e0_new(raw_self);
    self->vtable = 0x105a8040/*ROM*/;
    heap_alloc_one_byte_1045926e((int)&self->model_info);
    zero_init_eight_byte_buffer((char *)&self->fw_version);
    fw_cpucom_rx_ring_init((uint32_t *)&self->cpucom_rx_ring);

    /* Zero parent fields at +0x234..+0x262 */
    self->mode_flag_obj         = (void *)0;
    self->notify_obj            = (void *)0;
    self->table_0x8a_val        = 0;
    self->cpucom_ctx            = (void *)0;
    self->release_obj           = (void *)0;
    self->sd_fs_obj             = (void *)0;
    self->sensor_field          = 0;
    self->reserved_250           = 0;
    self->reserved_252           = 0;
    self->model_id              = 0;
    self->current_fw_version_hi = 0;
    self->current_fw_version_lo = 0;
    self->kb_model_override     = 0;
    self->block_count           = 0;
    self->reserved_262           = 0;

    /* Zero cpucom_rx_buf[256] (64 iterations × 4 bytes) */
    for (i = 0; i < 64; i++) {
      self->cpucom_rx_buf[i * 4 + 0] = 0;
      self->cpucom_rx_buf[i * 4 + 1] = 0;
      self->cpucom_rx_buf[i * 4 + 2] = 0;
      self->cpucom_rx_buf[i * 4 + 3] = 0;
    }

    /* Zero cpucom_tx_buf[256] (64 iterations × 4 bytes) */
    for (i = 0; i < 64; i++) {
      self->cpucom_tx_buf[i * 4 + 0] = 0;
      self->cpucom_tx_buf[i * 4 + 1] = 0;
      self->cpucom_tx_buf[i * 4 + 2] = 0;
      self->cpucom_tx_buf[i * 4 + 3] = 0;
    }
  }
  return raw_self;
}
