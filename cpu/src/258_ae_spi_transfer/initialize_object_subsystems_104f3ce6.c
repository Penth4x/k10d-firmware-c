/* @k10d initialize_object_subsystems_104f3ce6 @ 0x104f3ce6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 258_ae_spi_transfer (unit names are model-proposed)
 * purpose:
 *   Resets and configures two sub-objects within the class instance and initializes a local
 *   buffer.
 * summary:
 *   The function calls initialization routines on the pointers stored at offsets 0xc and
 *   0x10 of the object. It zeroes out a local 16-byte buffer and passes it to
 *   prime_b2y_lut_set_reg_0d02. Finally, it retrieves a pointer from
 *   get_or_init_singleton_object_1051d40e and passes it to update_camera_state_flags with
 *   arguments 3 and 0. The specific roles of the sub-objects and the final initialization
 *   step are not determinable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_sensor_fe_driver.h"
#include "prime_b2y_lut_driver.h"

/* WARNING: Struct "cls_105c3a34": ignoring multiple overlapping fields */

uint32_t initialize_object_subsystems_104f3ce6(cls_105c3a34 *param_1)

{
  struct {
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint16_t uStack_14;
    uint16_t uStack_12;
    uint16_t uStack_10;
    uint16_t uStack_e;
    uint16_t uStack_c;
    uint16_t uStack_a;
  } _cfg_18;
  void *pvVar1;
  prime_sensor_fe_set_reg_8202(((uint32_t *)&(param_1->field_0x4))[2],0);
  prime_b2y_lut_set_reg_0002(((uint32_t *)&(param_1->field_0x4))[3],0);
  prime_b2y_lut_set_reg_0d00(((uint32_t *)&(param_1->field_0x4))[3],0);
  prime_b2y_lut_set_reg_0d00_2(((uint32_t *)&(param_1->field_0x4))[3],1,1);
  _cfg_18.uStack_18 = 0;
  _cfg_18.uStack_16 = 0;
  _cfg_18.uStack_14 = 0;
  _cfg_18.uStack_12 = 0;
  _cfg_18.uStack_10 = 0;
  _cfg_18.uStack_e = 0;
  _cfg_18.uStack_c = 0;
  _cfg_18.uStack_a = 0;
  prime_b2y_lut_set_reg_0d02(((uint32_t *)&(param_1->field_0x4))[3],&_cfg_18.uStack_18,&_cfg_18.uStack_18);
  pvVar1 = (void *)get_or_init_singleton_object_1051d40e();
  update_camera_state_flags(pvVar1,3,0);
  return 1;
}
