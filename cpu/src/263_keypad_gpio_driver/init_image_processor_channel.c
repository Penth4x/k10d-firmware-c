/* @k10d init_image_processor_channel @ 0x104ff3ee
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 263_keypad_gpio_driver (unit names are model-proposed)
 * purpose:
 *   Initializes an image processor channel by resetting a control field and configuring a
 *   transfer descriptor.
 * summary:
 *   This function is virtual slot 2 of class cls_105d49dc, which resides in the
 *   image_processor_driver module. It calls wait_flg_obj to write 0 to the object's field
 *   at offset 0x3c, likely resetting a status or enable flag. It then calls
 *   rtos_task_alloc_and_create with parameters (0xe, 0x1000, 4) on the field at offset 8,
 *   which appears to set up a DMA or memory transfer configuration for the image processor
 *   engine. The function returns 1, indicating successful initialization.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"

uint32_t init_image_processor_channel(cls_105d49dc *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x3c), 0);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0xe,0x1000,4);
  return 1;
}
