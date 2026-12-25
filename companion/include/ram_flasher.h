/* ram_flasher.h -- where the companion's RAM flasher (src/997_ram_flasher) is stored and where it runs.
 *
 * Stock stores a 0x706-byte flasher in the companion flash at 0xf8274 and copies it to RAM at 0x3ec00
 * before calling it (it erases the flash it is stored in, so it cannot run from there). Our C build of the
 * same functions is larger (fcc has no bit-test addressing), so it runs lower, in RAM that nothing but the
 * boot-time RAM clear writes (0x3e100-0x3ebff; observed in a stock update run) and ends before the flasher
 * data block stock copies to 0x3f308. Its image is kept in the emulator XROM until the companion code fits
 * the stock flash layout.
 *
 * companion/link.sh and scripts/companion_image.py read these three ae_values from this file. */
#ifndef RAM_FLASHER_H
#define RAM_FLASHER_H
#define FLASHER_RUN   0x0003EA00   /* run address: the entry FUN_000f8274 is linked first, at this address */
#define FLASHER_MAX   0x00000908   /* FLASHER_RUN + FLASHER_MAX = 0x3f308, the flasher data block */
#define FLASHER_LOAD  0x001FF000   /* where the image is stored (XROM) */
#endif
