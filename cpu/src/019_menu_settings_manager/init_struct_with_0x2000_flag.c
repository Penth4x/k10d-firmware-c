/* @k10d init_struct_with_0x2000_flag @ 0x1036bed2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
#include "sensor_pipe_buf_ops.h"
void init_struct_with_0x2000_flag(cls_10557fec *obj, uint32_t flag)
{
    /* 32-bit store at offset 0xc (within the struct's pad region) */
    *(uint32_t *)((uint8_t *)obj + 0xc) = 0x2000;
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)0x80018088), 0x2000);
    init_object_with_flag_and_byte_104c4948(_DAT_8000439c, obj, flag);
}
