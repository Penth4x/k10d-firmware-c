/* gnu_compat_intrinsics.h — fcc builtin shims for the GNU companion build.
 * fcc emits these inline: __DI = ANDCCR #0xef, __EI = ORCCR #0x10,
 * __set_il(n) = STILM #n. gcc equivalents via inline asm. */

#ifdef __GNUC__
#ifndef _GNU_COMPAT_INTRINSICS_H
#define _GNU_COMPAT_INTRINSICS_H

#define __DI()   __asm__ volatile ("\tANDCCR\t#0xef")
#define __EI()   __asm__ volatile ("\tORCCR\t#0x10")
#define __set_il(n) __asm__ volatile ("\tSTILM\t#%0" : : "i" ((n)))

#endif /* _GNU_COMPAT_INTRINSICS_H */
#endif /* __GNUC__ */
