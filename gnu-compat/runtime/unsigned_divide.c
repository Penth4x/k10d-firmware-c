/* @k10d unsigned_divide @ 0x10544b44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * @end */
/* RENAMED (Andrew, 13:5x): 'unsigned_divide' was a misleading model name — the body
 * implements lib911 soft_uint_divide (per scripts/data/lib911_in_stock.tsv semantics). */
#include "frv_intrinsics.h"
#include "../runtime_decls.h"
/* funcs.h excluded: lib911 macros (3583ef12) rewrite these function names; runtime_decls.h supplies the surface (GNU-lane) */

uint soft_uint_divide(uint dividend, uint divisor)

{
  return dividend / divisor;
}
