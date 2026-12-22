#ifndef K10D_HOST_GLOBALS_H
#define K10D_HOST_GLOBALS_H

#include <stdint.h>

/* Minimal host declarations for ROM tables used by tested OG K10D modules.
 * Shadows cpu/include/globals.h via -Itests/host_include before -Icpu/include
 * so real firmware .c files compile unmodified under host gcc + ASan/UBSan. */

extern uint8_t DAT_105a5c1c[];
extern uint8_t DAT_105a3980[];
extern uint8_t DAT_105a4676[];
extern uint8_t DAT_105a4692[];
extern uint8_t DAT_105a46f2[];
extern uint8_t DAT_105a46fa[];
extern uint8_t DAT_105a4702[];
extern uint8_t DAT_105a470a[];
extern uint8_t DAT_105a4896[];
extern uint16_t uRam105a47f4;
extern uint16_t uRam105a47fa;
extern uint16_t uRam105a47fe;
extern uint16_t uRam105a4804;
extern uint16_t uRam105a480a;
extern uint16_t uRam105a480e;
extern uint8_t  DAT_10621ff0[];
extern uint8_t  DAT_106220f1[];
extern int16_t  DAT_1062223c;
extern uint32_t DAT_1062235c;
extern uint32_t DAT_105b7324;
extern uintptr_t _DAT_80014a6c;
extern uint32_t _DAT_80014a70;

#endif /* K10D_HOST_GLOBALS_H */
