/* @k10d call_d5642_with_100 @ 0x000d562c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls FUN_000d5642 with the constant argument 100.
 * summary:
 *   A one-line wrapper that invokes FUN_000d5642 passing the decimal constant 100. No other
 *   operations, side effects, or state changes are visible in this function. The role of
 *   FUN_000d5642 is unknown, so the semantic meaning of the 100 argument cannot be
 *   determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void call_d5642_with_100(void)

{
  FUN_000d5642(100);
  return;
}
