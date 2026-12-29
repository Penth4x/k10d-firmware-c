/* Minimal reproducer for FR30 GCC long-branch r0 clobber in delay slot.
 *
 * Compile with: fr30-elf-gcc -O2 -S repro_longbranch_r0.c
 *
 * Buggy output in h():
 *   ldi:20 #2000, r0
 *   cmp    0, r4
 *   bne    1f
 *   ldi:32 .L8, r0
 *   jmp:D  @r0
 * 1:
 *   subn   r0, sp   <-- executed in delay slot of jmp:D @r0 with r0 = .L8!
 *
 * Fixed by fr30.md commit e889b6522 (delayed_r0 excludes r0-referencing insns
 * from *branch_true, *branch_false, and jump delay slots).
 */
extern void use(char *, int);
extern volatile int g;
#define S g = g * 3 + 1; g ^= x; g += g >> 3;
#define S8 S S S S S S S S
#define S64 S8 S8 S8 S8 S8 S8 S8 S8
int f(int x)
{
    char buf[2000];
    if (__builtin_expect(x == 0, 1)) return 1;
    S64 S64
    use(buf, x);
    return 0;
}
int h(int x)
{
    char buf[2000];
    if (x != 0) { S64 S64 }
    use(buf, x);
    return 0;
}
