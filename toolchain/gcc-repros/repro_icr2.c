/* Faithful reproducer for FRV GCC miscompile in cls_105b9400_new
 * The UB pattern: (&param_1->field_0x0c)[iVar2] where field_0x0c is scalar
 */
#include <stdint.h>

struct sensor_cfg {
    uint32_t field_0x00;
    uint16_t field_0x04;
    uint16_t field_0x06;
    uint32_t field_0x08;
    uint8_t  field_0x0c;   /* scalar, NOT array */
    uint8_t  field_0x0d;
    uint8_t  field_0x0e;
    uint8_t  field_0x0f;
    uint32_t field_0x10;
    uint32_t field_0x14;
    uint32_t field_0x18;
    uint32_t field_0x1c;
    uint32_t field_0x20;
    uint32_t field_0x24;
    uint32_t field_0x28;
    uint32_t field_0x2c;
    uint32_t field_0x30;
    uint8_t  field_0x31;
    uint8_t  field_0x32;
    uint8_t  field_0x33;
    uint8_t  field_0x34;
};

void cls_105b9400_new_loop(struct sensor_cfg *param_1)
{
    int iVar1, iVar2, iVar3;
    iVar3 = 3;
    iVar1 = 0;
    do {
        iVar2 = iVar1;
        (&param_1->field_0x0c)[iVar2] = 0;   /* UB: scalar indexed as array */
        (&param_1->field_0x0d)[iVar2] = 0;
        (&param_1->field_0x0e)[iVar2] = 0;
        iVar3 = iVar3 + -1;
        iVar1 = iVar2 + 3;
    } while (-1 < iVar3);
    (&param_1->field_0x0f)[iVar2] = 0;       /* final store */
    param_1->field_0x31 = 0;
    param_1->field_0x32 = 0;
    param_1->field_0x33 = 0;
    param_1->field_0x34 = 0;
}
