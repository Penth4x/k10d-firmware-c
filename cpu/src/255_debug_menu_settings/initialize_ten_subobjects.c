/* @k10d initialize_ten_subobjects @ 0x104eca82
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 255_debug_menu_settings (unit names are model-proposed)
 * purpose:
 *   Calls ten functions in sequence, each passing a pointer offset from the base object
 *   pointer.
 * summary:
 *   The function takes a base pointer (param_1) and invokes ten distinct code addresses.
 *   Each call passes a pointer calculated by adding a specific offset (ranging from 4 to
 *   0x70) to the base pointer. This pattern is consistent with initializing or resetting
 *   multiple sub-objects or fields within a larger structure. No specific camera subsystem
 *   behavior is evident from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "display_channel_manager.h"

void initialize_ten_subobjects(cls_105c2b6c *param_1)

{
  empty_stub_104eb9ec((uint32_t)(&param_1->field_0x4));
  empty_stub_104ebcb6((uint32_t)(&param_1->field_0x10));
  empty_stub_104ebea8((uint32_t)(&param_1->field_0x1c));
  empty_stub_104ebfb6((uint32_t)(&param_1->field_0x28));
  empty_stub_104ec44a((uint32_t)(&param_1->field_0x34));
  empty_stub_104ed414((uint32_t)(&param_1->field_0x40));
  empty_stub_104ed51c((uint32_t)(&param_1->field_0x4c));
  empty_stub_104ed604((uint32_t)(&param_1->field_0x58));
  empty_stub_104ed854((uint32_t)(&param_1->field_0x64));
  empty_stub_1050a888((uint32_t)(&param_1->field_0x70));
  return;
}
