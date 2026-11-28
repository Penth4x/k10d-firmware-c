/* @k10d alloc_and_init_small_struct_1045c524 @ 0x1045c524
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void alloc_and_init_small_struct_1045c524(uint16_t *rec, uint32_t word, uint32_t field_2, uint32_t field_3,
                 uint8_t field_4, uint8_t field_5, uint8_t field_6, uint8_t field_7)

{
  uint8_t *bytes;

  /* If rec is null, allocate an 8-byte record; skip init if alloc fails. */
  if ((rec != (uint16_t *)0x0) ||
     (rec = (uint16_t *)heap_alloc((void *)8), rec != (uint16_t *)0x0)) {
    bytes = (uint8_t *)rec;
    *rec = (uint16_t)word;       /* offset 0: halfword */
    bytes[2] = (uint8_t)field_2; /* offset 2: byte     */
    bytes[3] = (uint8_t)field_3; /* offset 3: byte     */
    bytes[4] = field_4;          /* offset 4: byte     */
    bytes[5] = field_5;          /* offset 5: byte     */
    bytes[6] = field_6;          /* offset 6: byte     */
    bytes[7] = field_7;          /* offset 7: byte     */
  }
  return;
}
