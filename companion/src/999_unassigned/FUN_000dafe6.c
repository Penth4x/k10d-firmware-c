/* @k10d FUN_000dafe6 @ 0x000dafe6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dafe6(void)

{
  if (((BITS8(0x3c198).b0 != 0)) && ((BITS8(0x3c4de).b4 != 0))) {
    build_status_word_and_dispatch();
  }
  return;
}
