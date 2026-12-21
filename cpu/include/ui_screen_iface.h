/* ui_screen_iface.h - Unit 200 Batch 1 Phase B
 * Typed UiScreenInterface struct (cls_105b51ec, 0x04 bytes).
 */

#ifndef __UNIT200_UI_SCREEN_IFACE__
#define __UNIT200_UI_SCREEN_IFACE__

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct UiScreenInterface {
  uint32_t vtable;        /* +0x00: vtable (0x105b51ec, derives cls_1059e490) */
} UiScreenInterface;

_Static_assert(sizeof(UiScreenInterface) == 0x04, "UiScreenInterface must be 0x04 bytes");
_Static_assert(offsetof(UiScreenInterface, vtable) == 0x00, "vtable at +0x00");

UiScreenInterface * ui_screen_iface_new(UiScreenInterface *self);
void ui_screen_iface_delete(UiScreenInterface *self,uint param_2);

#endif /* __UNIT200_UI_SCREEN_IFACE__ */
