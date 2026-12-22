/* ---------------------------------------------------------------------------
 * prime_fe_mmio_regs.h — PrimeFeMmioRegs (9 flat Milbeaut M-4 PRIME CCD/Front-End MMIO funcs)
 * Unit 127: cpu/src/127_rtos_kernel_services/ consolidated into cpu/src/hardware/
 *
 * ZERO inheritance, ZERO vtables, ZERO cpu/gen refs. All 9 take exact existing
 * signatures (uint32_t pointer or int pointer, plus ushort/int) so all 3 external callers compile with 0 warnings.
 * ------------------------------------------------------------------------- */
#ifndef K10D_PRIME_FE_MMIO_REGS_H
#define K10D_PRIME_FE_MMIO_REGS_H

#include "frv_intrinsics.h"

#include <stdint.h>

/* PrimeFeMmioRegs (9 functions, consolidated from 127_rtos_kernel_services) */
void prime_fe_clamp_base_init(uint32_t *base, int ch);   /* alloc_mmio_base_pointer_104562c8 @ 0x104562c8 */
void prime_fe_set_clamp_f0(int *base, ushort val);       /* write_masked_word_to_object_offset_10456320 @ 0x10456320 */
void prime_fe_set_clamp_f2(int *base, ushort val);       /* write_masked_field_to_object_1045633e @ 0x1045633e */
void prime_fe_set_clamp_f4(int *base, ushort val);       /* write_masked_word_to_object_offset_1045635c @ 0x1045635c */
void prime_fe_set_clamp_f6(int *base, ushort val);       /* write_masked_field_to_object_1045637a @ 0x1045637a */
void prime_fe_set_clamp_f8(int *base, ushort val);       /* write_masked_word_to_object_offset_10456398 @ 0x10456398 */
void prime_fe_set_clamp_fa(int *base, ushort val);       /* write_masked_word_to_object_offset_104563b6 @ 0x104563b6 */
void prime_fe_ob_base_init(uint32_t *base, int ch);      /* alloc_mmio_base_pointer_10456600 @ 0x10456600 */
void prime_ccd_dma_base_init(uint32_t *base, int ch);    /* alloc_and_init_pointer_field @ 0x10456748 */

#endif /* K10D_PRIME_FE_MMIO_REGS_H */
