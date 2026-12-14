/* Regression for the d340 GCC-FRV-class address-computation drop reported on
 * this backend family: `&p->field` as a CALL ARGUMENT must emit the
 * base+offset addn, not pass the raw offset. Symptom on FR-V was writes to
 * I/O 0x42c instead of the heap object; on FR30 check the emitted sequence. */
typedef struct { int a; char pad[0x1c]; int f20; } obj_t;
extern void writeit(void *dst, int val);
extern void writef(obj_t *p);
void writef(obj_t *p) { writeit(&p->f20, 7); }
/* variant: two levels, forces offset through a register */
typedef struct { obj_t inner[4]; } outer_t;
void write_outer(outer_t *o) { writeit(&o->inner[2].f20, 9); }
