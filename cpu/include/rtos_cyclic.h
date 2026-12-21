/* ---------------------------------------------------------------------------
 * rtos_cyclic.h — RtosCyclic class (vtable 0x105a2ab0, 0xc bytes, 7 methods)
 *
 * REALOS / uITRON cyclic timer handler C++ wrapper (acre_cyc / sta_cyc / stp_cyc).
 * --------------------------------------------------------------------------- */
#ifndef K10D_RTOS_CYCLIC_H
#define K10D_RTOS_CYCLIC_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"

#ifndef K10D_RTOS_CYCLIC_TYPE_DEFINED
#define K10D_RTOS_CYCLIC_TYPE_DEFINED
typedef struct RtosCyclic {
  int32_t  cyc_id;     /* +0x00: REALOS cyclic handler ID (from acre_cyc) */
  int32_t  period_ms;  /* +0x04: cyclic period (cyctim) */
  uint32_t vtable;     /* +0x08: vtable pointer (DAT_105a2ab0) */
} RtosCyclic;
_Static_assert(sizeof(RtosCyclic) == 0xc, "RtosCyclic size");
_Static_assert(offsetof(RtosCyclic, cyc_id) == 0x0, "RtosCyclic.cyc_id");
_Static_assert(offsetof(RtosCyclic, period_ms) == 0x4, "RtosCyclic.period_ms");
_Static_assert(offsetof(RtosCyclic, vtable) == 0x8, "RtosCyclic.vtable");
#endif

void        rtos_cyclic_new(RtosCyclic *self);
RtosCyclic *rtos_cyclic_new_with_period(RtosCyclic *self, int period_ms);
void        rtos_cyclic_delete(RtosCyclic *self, uint flags);
int         rtos_cyclic_create(RtosCyclic *self, int period_ms);
bool        rtos_cyclic_start(RtosCyclic *self, int period_ms);
bool        rtos_cyclic_stop(RtosCyclic *self);
void        rtos_cyclic_trampoline(RtosCyclic *self);

#endif /* K10D_RTOS_CYCLIC_H */
