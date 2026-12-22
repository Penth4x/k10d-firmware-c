/* prime_sys_irq_driver.h - PrimeSysIrqDriver (cls_105a2388, 0x10 B, 94 methods)
 * PRIME ASIC system IRQ controller / MMIO enable-status-clear register driver.
 */

#ifndef K10D_PRIME_SYS_IRQ_DRIVER_H
#define K10D_PRIME_SYS_IRQ_DRIVER_H

#include "frv_intrinsics.h"
#include "irq_driver_base.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* PrimeSysIrqDriver (cls_105a2388, vtables 0x105a2388 / 0x105a23b8): 0x10 bytes */
typedef struct PrimeSysIrqDriver {
  IrqSourceDriverBase base; /* +0x00 (0x10 B): ServiceBase + IrqSourceSlot */
} PrimeSysIrqDriver;

_Static_assert(sizeof(PrimeSysIrqDriver) == 0x10, "PrimeSysIrqDriver size");
_Static_assert(offsetof(PrimeSysIrqDriver, base) == 0x00, "PrimeSysIrqDriver.base");

PrimeSysIrqDriver *prime_sys_irq_driver_new(PrimeSysIrqDriver *self);
void prime_sys_irq_driver_delete(PrimeSysIrqDriver *self, uint flags);
uint32_t prime_sys_irq_driver_init(void);
uint32_t prime_sys_irq_driver_reset(void);
uint32_t prime_sys_irq_driver_shutdown(uint32_t param_1);
void prime_sys_irq_driver_on_irq(PrimeSysIrqDriver *self, uint32_t arg);
void prime_sys_irq_write_40128002_208e(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_40128002_209e(PrimeSysIrqDriver *self);
ushort prime_sys_irq_read_40128004_20b0(PrimeSysIrqDriver *self);
void prime_sys_irq_write_40128004_20c2(PrimeSysIrqDriver *self, ushort param_2);
void prime_sys_irq_imgp_irq_enable_set(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_imgp_irq_enable(PrimeSysIrqDriver *self);
ushort prime_sys_irq_imgp_irq_status(PrimeSysIrqDriver *self);
void prime_sys_irq_imgp_irq_clear(PrimeSysIrqDriver *self, ushort param_2);
void prime_sys_irq_imgp_irq_mask_write(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c210_211e(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c310_2130(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c310_2140(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c410_2152(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c410_2162(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c510_2174(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c510_2184(PrimeSysIrqDriver *self);
ushort prime_sys_irq_read_4000c212_2196(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c212_21a8(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c312_21b8(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c312_21ca(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c412_21da(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c412_21ec(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c512_21fc(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c512_220e(PrimeSysIrqDriver *self, ushort param_2);
void prime_sys_irq_write_4000c610_221e(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c610_2240(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c710_227c(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c710_229e(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c810_22da(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c810_22fc(PrimeSysIrqDriver *self);
ushort prime_sys_irq_read_4000c612_2338(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c612_2374(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c712_2396(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c712_23d2(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_4000c812_23f4(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4000c812_2430(PrimeSysIrqDriver *self, ushort param_2);
void prime_sys_irq_write_40000006_2452(PrimeSysIrqDriver *self, ushort param_2);
int prime_sys_irq_read_40000006_2464(PrimeSysIrqDriver *self);
void prime_sys_irq_write_40004006_2478(PrimeSysIrqDriver *self, ushort param_2);
int prime_sys_irq_read_40004006_248a(PrimeSysIrqDriver *self);
void prime_sys_irq_write_40008006_249e(PrimeSysIrqDriver *self, ushort param_2);
int prime_sys_irq_read_40008006_24b0(PrimeSysIrqDriver *self);
ushort prime_sys_irq_read_40000006_24c4(PrimeSysIrqDriver *self);
void prime_sys_irq_write_40000006_24d4(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_40004006_24ea(PrimeSysIrqDriver *self);
void prime_sys_irq_write_40004006_24fa(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_40008006_2514(PrimeSysIrqDriver *self);
void prime_sys_irq_write_40008006_2524(PrimeSysIrqDriver *self, ushort param_2);
void prime_sys_irq_write_400a0030_253e(PrimeSysIrqDriver *self, int param_2);
bool prime_sys_irq_read_400a0030_2554(PrimeSysIrqDriver *self);
bool prime_sys_irq_read_400a0032_256a(PrimeSysIrqDriver *self);
void prime_sys_irq_write_400a0032_2580(PrimeSysIrqDriver *self);
void prime_sys_irq_write_40030ff4_258e(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_read_40030ff4_259e(PrimeSysIrqDriver *self);
ushort prime_sys_irq_read_40030ff6_25b0(PrimeSysIrqDriver *self);
void prime_sys_irq_write_40030ff6_25c2(PrimeSysIrqDriver *self, ushort param_2);
void prime_sys_irq_write_40030402_25d2(PrimeSysIrqDriver *self, ushort param_2);
int prime_sys_irq_read_40030402_25e4(PrimeSysIrqDriver *self);
ushort prime_sys_irq_read_40030402_25f8(PrimeSysIrqDriver *self);
void prime_sys_irq_write_40030402_2608(PrimeSysIrqDriver *self, ushort param_2);
void prime_sys_irq_write_4003000e_2630(PrimeSysIrqDriver *self, uint8_t param_2);
uint8_t prime_sys_irq_read_4003000e_263a(PrimeSysIrqDriver *self);
uint8_t prime_sys_irq_read_4003000f_2644(PrimeSysIrqDriver *self);
void prime_sys_irq_write_4003000f_264e(PrimeSysIrqDriver *self, uint32_t param_x1);
void prime_sys_irq_rescon0_irq_set_enable(PrimeSysIrqDriver *self, uint param_2);
ushort prime_sys_irq_rescon0_irq_enable(PrimeSysIrqDriver *self);
void prime_sys_irq_rescon1_irq_enable_set(PrimeSysIrqDriver *self, uint param_2);
ushort prime_sys_irq_rescon1_irq_enable(PrimeSysIrqDriver *self);
ushort prime_sys_irq_rescon0_irq_status(PrimeSysIrqDriver *self);
void prime_sys_irq_rescon0_irq_clear(PrimeSysIrqDriver *self, ushort param_2);
ushort prime_sys_irq_rescon1_irq_status(PrimeSysIrqDriver *self);
void prime_sys_irq_rescon1_irq_clear(PrimeSysIrqDriver *self, ushort param_2);
void prime_sys_irq_write_40090004_2806(PrimeSysIrqDriver *self, int param_2);
bool prime_sys_irq_read_40090004_281c(PrimeSysIrqDriver *self);
bool prime_sys_irq_read_40090006_2832(PrimeSysIrqDriver *self);
void prime_sys_irq_write_40090006_2848(PrimeSysIrqDriver *self);
void prime_sys_irq_write_400d0004_2856(PrimeSysIrqDriver *self, int param_2);
bool prime_sys_irq_read_400d0004_286c(PrimeSysIrqDriver *self);
bool prime_sys_irq_read_400d0006_2882(PrimeSysIrqDriver *self);
void prime_sys_irq_write_400d0006_2898(PrimeSysIrqDriver *self);
void prime_sys_irq_write_401c0106_28a6(PrimeSysIrqDriver *self, uint32_t param_2);
ushort prime_sys_irq_rtc_read_reg_pair_0106(PrimeSysIrqDriver *self);
ushort prime_sys_irq_rtc_read_reg_pair_0104(PrimeSysIrqDriver *self);
void prime_sys_irq_write_401c0104_2930(PrimeSysIrqDriver *self, uint32_t rtc_status_word);
void prime_sys_irq_write_400e0014_294e(PrimeSysIrqDriver *self, int param_2);
bool prime_sys_irq_read_400e0014_2964(PrimeSysIrqDriver *self);
bool prime_sys_irq_read_400e0016_297a(PrimeSysIrqDriver *self);
void prime_sys_irq_write_400e0016_2990(PrimeSysIrqDriver *self);

#endif /* K10D_PRIME_SYS_IRQ_DRIVER_H */
