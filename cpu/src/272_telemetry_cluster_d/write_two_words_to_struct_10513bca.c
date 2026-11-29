/* @k10d write_two_words_to_struct_10513bca @ 0x10513bca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 272_telemetry_cluster_d (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_two_words_to_struct_10513bca(uint16_t *base,int idx,uint16_t lo_half,uint16_t hi_half)

{
  base[idx] = lo_half;
  base[idx + 0x50] = hi_half;
  return;
}
