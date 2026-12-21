/* PrimeFeMmioRegs (9 flat Milbeaut M-4 PRIME CCD/Front-End MMIO funcs, consolidated from 127_rtos_kernel_services) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "prime_fe_mmio_regs.h"

/* @k10d alloc_mmio_base_pointer_104562c8 @ 0x104562c8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a 4-byte heap slot and stores a base address from the 0x40000000 region
 *   selected by param_2.
 * summary:
 *   Takes an optional pre-allocated pointer in param_1; if NULL, calls heap_alloc(4).
 *   Stores one of four 0x4000xxxx addresses into the first word based on param_2
 *   (0,1,2,else). The 0x40000000 region is not listed in the brief's verified MMIO map, so
 *   the specific device role is unknown. Returns void; the allocated pointer is not
 *   returned to the caller via r4 in the visible pseudocode, though the caller at
 *   0x10454470 likely manages the pointer separately or this is a helper that writes into a
 *   caller-provided slot.
 * @end */
void prime_fe_clamp_base_init(uint32_t *param_1,int param_2)
{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    if (param_2 == 1) {
      *param_1 = 0x40004000;
    }
    else if (param_2 == 2) {
      *param_1 = 0x40008000;
    }
    else {
      *param_1 = 0x40000000;
    }
  }
  return;
}

/* @k10d write_masked_word_to_object_offset_10456320 @ 0x10456320
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void prime_fe_set_clamp_f0(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xf0) = param_2 & 0x3fc;
  return;
}

/* @k10d write_masked_field_to_object_1045633e @ 0x1045633e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void prime_fe_set_clamp_f2(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xf2) = param_2 & 0x3fc;
  return;
}

/* @k10d write_masked_word_to_object_offset_1045635c @ 0x1045635c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void prime_fe_set_clamp_f4(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xf4) = param_2 & 0x3fc;
  return;
}

/* @k10d write_masked_field_to_object_1045637a @ 0x1045637a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void prime_fe_set_clamp_f6(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xf6) = param_2 & 0x3fc;
  return;
}

/* @k10d write_masked_word_to_object_offset_10456398 @ 0x10456398
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void prime_fe_set_clamp_f8(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xf8) = param_2 & 0x3fc;
  return;
}

/* @k10d write_masked_word_to_object_offset_104563b6 @ 0x104563b6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void prime_fe_set_clamp_fa(int *param_1,ushort param_2)
{
  *(ushort *)(*param_1 + 0xfa) = param_2 & 0x3fc;
  return;
}

/* @k10d alloc_mmio_base_pointer_10456600 @ 0x10456600
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a 4-byte heap slot and stores a base address from the 0x40000000 region
 *   selected by param_2.
 * summary:
 *   Takes an optional pre-allocated pointer or calls heap_alloc(4). Writes one of four
 *   0x4000xxxx addresses into the first word based on param_2 (0,1,2,else). The 0x40000000
 *   region is not listed in the brief's verified MMIO map, so the specific device role is
 *   unknown. Returns void; the pointer is either the input or the newly allocated slot.
 * @end */
void prime_fe_ob_base_init(uint32_t *param_1,int param_2)
{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    if (param_2 == 1) {
      *param_1 = 0x40004000;
    }
    else if (param_2 == 2) {
      *param_1 = 0x40008000;
    }
    else {
      *param_1 = 0x40000000;
    }
  }
  return;
}

/* @k10d alloc_and_init_pointer_field @ 0x10456748
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */
void prime_ccd_dma_base_init(uint32_t *param_1,int param_2)
{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)4), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    if (param_2 == 1) {
      *param_1 = 0x4000c300;
    }
    else if (param_2 == 2) {
      *param_1 = 0x4000c400;
    }
    else if (param_2 == 3) {
      *param_1 = 0x4000c500;
    }
    else {
      *param_1 = 0x4000c200;
    }
  }
  return;
}
