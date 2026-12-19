/* @k10d populate_object_fields_from_globals @ 0x1046789c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 146_firmware_update (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "fw_updater.h"

uint32_t populate_object_fields_from_globals(void *raw_self)
{
  int val1;
  void *vptr2;
  uint32_t uval3;
  FwUpdater *self = (FwUpdater *)raw_self;

  val1 = get_cls_105a7db4_singleton();
  self->cpucom_ctx   = *(void **)(val1 + 0xc);
  self->release_obj  = *(void **)(val1 + 8);
  vptr2 = (void *)get_or_init_sram_buffer_104277bc();
  uval3 = read_table_entry_field(vptr2, 0x4d);
  self->mode_flag_obj = (void *)uval3;
  return 1;
}
