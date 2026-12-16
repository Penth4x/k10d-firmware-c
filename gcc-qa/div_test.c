/* FR60 hardware-division regression (d341): with the new .md patterns,
 * unsigned 32-bit div/mod must inline as the canonical sequence
 * (mov/div0u/div1 x32/mov) with NO library call. Signed stays a call
 * (abs + unsigned + sign-fix, stock's own idiom). Combined div+mod must
 * fuse to the single-sequence udivmodsi4. */
volatile unsigned int va, vb;
unsigned int q, r;

void test_udiv(void)  { q = va / vb; }
void test_umod(void)  { r = va % vb; }
void test_both(void)  { q = va / vb; r = va % vb; }
void test_const(void) { q = va / 0x14; }   /* divisor const — still inline */
int  test_sdiv(int a, int b) { return a / b; }  /* signed: call allowed */
