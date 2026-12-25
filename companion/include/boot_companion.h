#ifndef BOOT_COMPANION_H
#define BOOT_COMPANION_H

/* boot_companion.h - Prototypes for companion/src/boot/ (W3-S7). */

/* Boot initialization */
void companion_init(void);
void companion_init_sub(void);
void companion_init_settings(void);
void companion_init_tables(void);
void companion_copy_flash_table(void);
void companion_return_immediately(void);
void companion_check_power_state(void);
void companion_init_flags(void);

/* Main entry point (crt0 imports _companion_main via LDI:32) */
void companion_main(void);

/* Interrupt handlers */
void companion_default_interrupt(void);
void companion_interrupt_25(void);
void companion_interrupt_37(void);
void companion_interrupt_42(void);
void companion_interrupt_45(void);
void companion_interrupt_48(void);
void companion_interrupt_49(void);
void companion_interrupt_54(void);
void companion_interrupt_59(void);
void companion_interrupt_60(void);
void companion_interrupt_62(void);

/* Vectors and tables (single-anchor files, do not merge) */
/* companion_vectors.c holds 0x000ffc00 */
/* companion_code_tables.c holds 0x00000000 */

#endif /* BOOT_COMPANION_H */
