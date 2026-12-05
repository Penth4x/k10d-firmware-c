/* @k10d copy_setting_into_buffer @ 0x1048ef34
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 191_sr_calibration_setup (unit names are model-proposed)
 * purpose:
 *   Copies a 28-byte block from a local buffer into a structure at param_1 and passes it to
 *   a helper.
 * summary:
 *   The function calls get_or_create_singleton_object_10485138 and setting_get with ID
 *   0xa9, likely to initialize or validate a setting context. It then copies 28 bytes (7
 *   words) from a local stack buffer (auStack_24) into a region starting at param_1+0x24,
 *   overwriting two 16-bit fields at offsets 0x24 and 0x2c. Finally, it calls
 *   process_event_queue_entry_103fe55a with a value from get_or_init_static_buffer_103fe528
 *   and the local buffer as arguments. The specific camera subsystem is not identifiable
 *   from the available callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_setting_into_buffer(int param_1)

{
  int iVar1;
  uint32_t lang;
  uint32_t uVar2;
  /* stock builds this record at fp-56 and passes a copy at fp-28 (28 bytes, this field order) */
  struct {
    uint32_t text;      /* the language's string: ((uint32_t *)*(param_1 + 0x30))[lang] */
    uint16_t f00;
    uint16_t f02;
    uint32_t f04;
    uint16_t f14;
    uint16_t f16;
    uint8_t f18;
    uint8_t pad19;
    uint16_t f26;
    uint16_t f28;
    uint16_t f2a;
    uint16_t f2c;
    uint16_t f24;
  } rec, arg;

  iVar1 = get_or_create_singleton_object_10485138();
  lang = setting_get(*(int *)(iVar1 + 0x10),0xa9);
  uVar2 = get_or_init_static_buffer_103fe528();
  rec.text = ((uint32_t *)*(int *)(param_1 + 0x30))[lang];
  rec.f00 = *(uint16_t *)(param_1 + 0x0);
  rec.f02 = *(uint16_t *)(param_1 + 0x2);
  rec.f04 = *(uint32_t *)(param_1 + 0x4);
  rec.f14 = *(uint16_t *)(param_1 + 0x14);
  rec.f16 = *(uint16_t *)(param_1 + 0x16);
  rec.f18 = *(uint8_t *)(param_1 + 0x18);
  rec.f26 = *(uint16_t *)(param_1 + 0x26);
  rec.f28 = *(uint16_t *)(param_1 + 0x28);
  rec.f2a = *(uint16_t *)(param_1 + 0x2a);
  rec.f2c = *(uint16_t *)(param_1 + 0x2c);
  rec.f24 = *(uint16_t *)(param_1 + 0x24);
  arg = rec;
  process_event_queue_entry_103fe55a((uint32_t *)(uVar2),(uint32_t *)&arg);
  return;
}
