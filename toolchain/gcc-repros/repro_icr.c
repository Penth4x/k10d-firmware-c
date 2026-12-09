/* Reproducer for FRV GCC miscompile in cls_105b9400_new
 * Struct with 4 adjacent uint8 fields at offset 0xc..0xf,
 * do/while loop that should zero them.
 * Expected: loop start pointer = r8+0xc (param_1 + 0xc)
 * Bug: loop start pointer = 0xfffffc6a (garbage)
 */
#include <stdint.h>

struct sensor_cfg {
    uint32_t field_0x00;   /* 0x00 */
    uint16_t field_0x04;   /* 0x04 */
    uint16_t field_0x06;   /* 0x06 */
    uint32_t field_0x08;   /* 0x08 */
    uint8_t  field_0x0c;   /* 0x0c */
    uint8_t  field_0x0d;   /* 0x0d */
    uint8_t  field_0x0e;   /* 0x0e */
    uint8_t  field_0x0f;   /* 0x0f */
    uint32_t field_0x10;   /* 0x10 */
    uint32_t field_0x14;   /* 0x14 */
    uint32_t field_0x18;   /* 0x18 - loop end */
};

void zero_fields_0xc_to_0xf(struct sensor_cfg *param_1)
{
    uint8_t *p = (uint8_t *)&param_1->field_0x0c;
    uint8_t *end = (uint8_t *)&param_1->field_0x18;
    do {
        *p = 0;
        p++;
    } while (p != end);
}
