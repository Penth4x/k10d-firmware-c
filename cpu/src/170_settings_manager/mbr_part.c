/* ---------------------------------------------------------------------------
 * mbr_part.c — MbrPart (16-byte MBR partition table entry), 6 functions (Unit 170)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mbr_part.h"

/* @k10d mbr_part_new @ 0x1047f12a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void mbr_part_new(MbrPart *self)

{
  if ((self != NULL) ||
     (self = (MbrPart *)heap_alloc((void *)sizeof(MbrPart)), self != NULL)) {
    ((uint8_t *)self)[0]  = 0;
    ((uint8_t *)self)[1]  = 0;
    ((uint8_t *)self)[2]  = 0;
    ((uint8_t *)self)[3]  = 0;
    ((uint8_t *)self)[4]  = 0;
    ((uint8_t *)self)[5]  = 0;
    ((uint8_t *)self)[6]  = 0;
    ((uint8_t *)self)[7]  = 0;
    ((uint8_t *)self)[8]  = 0;
    ((uint8_t *)self)[9]  = 0;
    ((uint8_t *)self)[10] = 0;
    ((uint8_t *)self)[11] = 0;
    ((uint8_t *)self)[12] = 0;
    ((uint8_t *)self)[13] = 0;
    ((uint8_t *)self)[14] = 0;
    ((uint8_t *)self)[15] = 0;
  }
  return;
}

/* @k10d mbr_part_delete @ 0x1047f182
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
void mbr_part_delete(MbrPart *self, uint flags)

{
  if ((self != NULL) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d mbr_part_init @ 0x1047f19a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a struct by setting a flag byte and populating fields via two helper calls.
 * summary:
 *   The function writes a flag byte (0x80 or 0x00) to the start of the struct based on
 *   param_2, copies param_3 to offset 4, and calls mbr_part_encode_chs twice to
 *   initialize sub-blocks at offsets 1 and 5. It then calls mbr_part_put_le32 twice
 *   to initialize fields at offsets 8 and 0xc using param_6 and param_7. The exact nature
 *   of the struct and the helpers is unknown.
 * @end */
void mbr_part_init(MbrPart *self,int bootable,uint8_t part_type,uint heads,ushort sec_per_trk,
                 int lba_start,int sector_count)

{
  uint32_t stk_frame[7];   /* frame slots Ghidra left untyped (stack0xffffffe4..) */
  uint8_t uVar1;
  uint *puVar2;
  
  puVar2 = (uint *)((uint8_t *)stk_frame + 0x0);
  if (bootable == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 0x80;
  }
  self->boot_flag = uVar1;
  self->part_type = part_type;
  mbr_part_encode_chs(self,self->chs_start,heads,(uint)sec_per_trk,lba_start);
  *puVar2 = lba_start + -1 + sector_count;
  mbr_part_encode_chs(self,self->chs_end,heads,(uint)sec_per_trk,*puVar2);
  mbr_part_put_le32(self,self->lba_start,lba_start);
  mbr_part_put_le32(self,self->sector_count,sector_count);
  return;
}

/* @k10d mbr_part_put_le32 @ 0x1047f1fa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Writes a 32-bit integer into a byte buffer in little-endian order.
 * summary:
 *   The function takes a pointer to a byte array (param_2) and a 32-bit value (param_3),
 *   then stores the value's bytes into the array starting at offset 0. The least
 *   significant byte is stored first at param_2[0], followed by the next bytes in ascending
 *   order up to the most significant byte at param_2[3]. This is a standard little-endian
 *   serialization routine. No other side effects or memory accesses are present.
 * @end */
void mbr_part_put_le32(MbrPart *self,uint8_t *dst,uint32_t value)

{
  dst[3] = (char)((uint)value >> 0x18);
  dst[2] = (char)((uint)value >> 0x10);
  dst[1] = (char)((uint)value >> 8);
  *dst = (char)value;
  return;
}

/* @k10d mbr_part_get_le32 @ 0x1047f216
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a 16-bit little-endian value from a byte array.
 * summary:
 *   The function takes a pointer to a byte array and constructs a 16-bit integer by
 *   combining the first two bytes in little-endian order (param_2[0] as LSB, param_2[1] as
 *   MSB). It ignores the first parameter and the upper bytes of the array. No callees are
 *   invoked.
 * @end */
uint32_t mbr_part_get_le32(MbrPart *self,uint8_t *src)

{
  return CONCAT13(src[3],CONCAT12(src[2],CONCAT11(src[1],*src)));
}

/* @k10d mbr_part_encode_chs @ 0x1047f232
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 170_settings_manager (unit names are model-proposed)
 * purpose:
 *   Encodes an exposure value into a 3-byte packed format with a special out-of-range
 *   marker.
 * summary:
 *   The function takes a value (param_5) and two divisors (param_3, param_4). If the value
 *   is below 0xfb0400, it performs integer division and modulo operations to extract high
 *   and low components, packing them into three bytes in param_2. The first byte contains
 *   the quotient of param_5/param_4 modulo param_3. The second byte combines the high bits
 *   of the quotient of param_5/(param_4*param_3) with the low 6 bits of param_5 % param_4
 *   plus 1. The third byte holds the low 8 bits of that quotient. If the value is >=
 *   0xfb0400, it writes the marker 0xfe, 0xff, 0xff. This pattern is consistent with
 *   encoding exposure values (EV) or similar signed/offset integer values into a compact
 *   binary format for transmission or storage.
 * @end */
/* WARNING: Instruction at (ram,0x1047f248) overlaps instruction at (ram,0x1047f246)
    */

void mbr_part_encode_chs(MbrPart *self,uint8_t *chs,uint heads,uint sec_per_trk,uint lba)

{
  uint uVar1;
  
  if (lba < 0xfb0400) {
    uVar1 = lba / ((sec_per_trk & 0xffff) * (heads & 0xffff)) & 0xffff;
    *chs = (char)((lba / sec_per_trk) % heads);
    chs[1] = (byte)((int)uVar1 >> 2) & 0xc0 | (char)(lba % sec_per_trk) + 1U & 0x3f;
    chs[2] = (char)uVar1;
  }
  else {
    *chs = 0xfe;
    chs[1] = 0xff;
    chs[2] = 0xff;
  }
  return;
}
