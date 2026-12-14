/* Reload-bug regression: (plus reg imm) with dst==src under reload pressure.
 * d339 bug: reload picked dst==src for ldi:20/32 alternatives, emitting
 * ldi K,rX; addn rX,rX (destroys base). Fixed constraint "=&r,&r,&r" 12-05.
 * This forces the exact shape: sum = ptr + imm with both live. */
volatile int sink;
struct big { int f[16]; };
extern struct big *gp;
int f0(struct big *p) { sink = 1; return p->f[0] + 0x12345678; }
int f1(struct big *p) { sink = 2; return p->f[1] + 0x1234; }
int f2(struct big *p) { sink = 3; return p->f[2] + 0x7f; }
int f3(struct big *p) { sink = 4; gp = p; return p->f[3] + 0x123456; }
int f4(struct big *p) { sink = 5; return p->f[4] + 0x12345678 + p->f[5]; }
