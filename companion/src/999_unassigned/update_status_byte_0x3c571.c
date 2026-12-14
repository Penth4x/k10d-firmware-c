/* @k10d update_status_byte_0x3c571 @ 0x000c3e92
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets DAT_0x3c571 to 0x80 or 0x78 based on bit tests of DAT_0x3c492, DAT_0x3c181,
 *   DAT_0x3c588, and DAT_0x3c589.
 * summary:
 *   The function initializes DAT_0x3c571 to 0x80. It then evaluates a series of conditional
 *   branches checking specific bits in DAT_0x3c492, DAT_0x3c181, DAT_0x3c588, and
 *   DAT_0x3c589. If certain combinations of bits are set or clear, it overwrites
 *   DAT_0x3c571 with 0x78. No other side effects or memory writes are observed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_byte_0x3c571(void)

{
  IO8(0x3c571) = 0x80;
  if ((IO8(0x3c492) == '\x05') || ((IO8(0x3c492) == '\x04' && ((IO8(0x3c181) & 0x80) != 0)))) {
    if (((IO8(0x3c181) & 0x40) != 0) || ((IO8(0x3c589) & 0x40) != 0)) {
      IO8(0x3c571) = 0x78;
    }
  }
  else if (((IO8(0x3c181) & 0x80) == 0) &&
          (((IO8(0x3c588) & 0x20) == 0 && ((IO8(0x3c588) & 0x40) == 0)))) {
    if (((IO8(0x3c181) & 0x40) != 0) || ((IO8(0x3c589) & 0x40) != 0)) {
      IO8(0x3c571) = 0x78;
    }
  }
  else {
    IO8(0x3c571) = 0x78;
  }
  return;
}
