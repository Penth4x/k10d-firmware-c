/* EvDisplayMapping (19 pure flat C AE/Av/EV/Tv exposure table lookup & quantization funcs) */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ev_display_mapping.h"
#include "runtime_lib_ops.h"

/* @k10d map_code_to_value @ 0x1045a8ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t ev_map_code_to_value(uint32_t unused_first, uint32_t input_code)
{
  uint32_t mapped_value;

  switch (input_code) {
  case 0:
  default:
    mapped_value = 0;
    break;
  case 3:
    mapped_value = 0xfffffffd;
    break;
  case 4:
    mapped_value = 0xfffffffb;
    break;
  case 5:
    mapped_value = 0xfffffff9;
    break;
  case 8:
    mapped_value = 0xfffffff6;
    break;
  case 0xb:
    mapped_value = 0xfffffff3;
    break;
  case 0xc:
    mapped_value = 0xfffffff1;
    break;
  case 0xd:
    mapped_value = 0xffffffef;
    break;
  case 0x10:
    mapped_value = 0xffffffec;
    break;
  case 0xf0:
    mapped_value = 0x14;
    break;
  case 0xf3:
    mapped_value = 0x11;
    break;
  case 0xf4:
    mapped_value = 0xf;
    break;
  case 0xf5:
    mapped_value = 0xd;
    break;
  case 0xf8:
    mapped_value = 10;
    break;
  case 0xfb:
    mapped_value = 7;
    break;
  case 0xfc:
    mapped_value = 5;
    break;
  case 0xfd:
    mapped_value = 3;
    break;
  }

  return mapped_value;
}


/* @k10d map_index_to_offset_1045a954 @ 0x1045a954
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t ev_map_index_to_offset_1045a954(uint32_t unused,int enabled,uint32_t index)

{
  uint32_t result;

  result = 0;
  if (enabled != 0) {
    switch(index) {
    case 0:
    default:
      result = 0;
      break;
    case 3:
      result = 3;
      break;
    case 4:
      result = 5;
      break;
    case 5:
      result = 7;
      break;
    case 8:
      result = 10;
      break;
    case 0xb:
      result = 0xd;
      break;
    case 0xc:
      result = 0xf;
      break;
    case 0xd:
      result = 0x11;
      break;
    case 0x10:
      result = 0x14;
    }
  }
  return result;
}


/* @k10d lookup_or_compute_index @ 0x1045a994
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint ev_lookup_or_compute_index(uint32_t first_param,uint expected_field_a,uint expected_field_b,uint table_stride_mode,byte max_index)

{
  uint index;
  uint index_low_bits;
  int table_offset;
  uint32_t version_compare_result;
  uint64_t d1, d2, d3, d4;
  uint64_t fixed_point_product;
  
  index = 0x1c;
  if (table_stride_mode == 1) {
    do {
      index_low_bits = index & 0xf;
      if ((((((index_low_bits == 1) || (index_low_bits == 4)) || (index_low_bits == 7)) ||
            ((index_low_bits == 9 || (index_low_bits == 0xc)))) ||
           (index_low_bits == 0xf)) &&
          ((expected_field_a == *(ushort *)(index * 4 + 0x105a3ba8/*ROM*/) &&
           (expected_field_b == *(ushort *)(index * 4 + 0x105a3baa/*ROM*/))))) {
        if (index <= max_index) {
          return index;
        }
        return (uint)max_index;
      }
      index = index + 1 & 0xff;
    } while (index < 0xa5);
  }
  else {
    do {
      table_offset = index * 4 + (table_stride_mode & 0xffff) * 0x228;
      if ((expected_field_a == *(ushort *)(DAT_105a3980/*ROM*/ + table_offset)) &&
          (expected_field_b == *(ushort *)(table_offset + 0x105a3982/*ROM*/))) {
        if (index <= max_index) {
          return index;
        }
        return (uint)max_index;
      }
      index = index + 4 & 0xff;
    } while (index < 0xa5);
  }
  index = rt_negate_signed_integer(expected_field_a);
  index_low_bits = rt_negate_signed_integer(expected_field_b);
  version_compare_result = compare_version_fields(index_low_bits,index);
  index = compute_float_division(version_compare_result,0x3f800000);
  d1 = convert_signed_byte_to_unsigned(index);
  d2 = build_lens_update_packet_10544cd0((uint)(d1 >> 32),(void *)(uint)d1);
  d3 = build_lens_update_packet_10544cd0(0x40000000,0);
  fixed_point_product = multiply_fixed_point_values_105445a2((uint)(d2 >> 32),(uint)d2,(uint)(d3 >> 32),(uint)d3);
  index = encode_float32_to_fixed_point((uint)((ulonglong)fixed_point_product >> 0x20),(uint)fixed_point_product);
  version_compare_result = compute_float_division(index,0x41000000);
  index = multiply_fixed_point_values_10544412(version_compare_result,0x42880000);
  d1 = convert_signed_byte_to_unsigned(index);
  d4 = add_two_64_bit_integers((uint)(d1 >> 32),(uint)d1,0x3fe00000,0);
  index = normalize_fixed_point_value_105448ac((uint)(d4 >> 32),(uint)d4);
  index_low_bits = index & 0xff;
  if (index_low_bits < 0x1c) {
    index = 0x1c;
  }
  else if (index_low_bits < 0xa5) {
    if (table_stride_mode == 1) {
      index_low_bits = index & 7;
      switch(index_low_bits) {
      case 0:
      case 1:
      case 2:
        index_low_bits = 1;
        break;
      case 3:
      case 4:
      case 5:
        index_low_bits = 4;
        break;
      case 6:
      case 7:
        index_low_bits = 7;
      default:
        break;
      }
      index_low_bits = (index & 0xf8) + index_low_bits;
    }
    else {
      index_low_bits = index_low_bits + 1 & 0xfc;
    }
    index = (uint)max_index;
    if (index_low_bits <= max_index) {
      index = index_low_bits;
    }
  }
  else {
    index = (uint)max_index;
    if (0xa3 < index) {
      index = 0xa4;
    }
  }
  return index;
}


/* @k10d find_exposure_value_index @ 0x1045ae8c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * purpose:
 *   Searches a table for an index matching a computed ratio, falling back to a clamped
 *   value if not found.
 * summary:
 *   The function computes a scaled ratio (param_2 * 10 / param_3) and searches a table of
 *   short integers for a match. If param_4 is 1, it searches a specific subset of indices
 *   (0, 3, 5, 8, 11, 13) in the table at 0x105a4794. Otherwise, it searches a table at
 *   0x105a4692 with a stride determined by param_4. If no match is found, it calls a series
 *   of helper functions (negate_signed_integer, compare_version_fields,
 *   compute_float_division, compare_signed_fixed_point, convert_signed_byte_to_unsigned,
 *   add_two_64_bit_integers, normalize_fixed_point_value_105448ac) to compute a fallback
 *   value, which is then clamped to the range 0-127 and adjusted based on param_4.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint ev_find_exposure_value_index(uint32_t unused_arg, short ev_num, int ev_den, uint table_mode)

{
  short target_ev;
  uint scan_idx;
  uint result;
  uint32_t fp_value;
  uint64_t d1;
  uint64_t d2;

  target_ev = (short)((ev_num * 10) / ev_den);
  scan_idx = 0;

  if (table_mode == 1) {
    do {
      result = scan_idx & 0xf;
      if (((((result == 0) || (result == 3)) || (result == 5)) ||
          (((result == 8 || (result == 0xb)) || (result == 0xd)))) &&
         (target_ev == *(short *)(scan_idx * 2 + 0x105a4794/*ROM*/))) {
        return scan_idx;
      }
      scan_idx = scan_idx + 1 & 0xff;
    } while (scan_idx < 0x81);
  }
  else {
    do {
      if (target_ev == *(short *)(DAT_105a4692/*ROM*/ + scan_idx * 2 + (table_mode & 0xffff) * 0x102)) {
        return scan_idx;
      }
      scan_idx = scan_idx + 4 & 0xff;
    } while (scan_idx < 0x81);
  }

  scan_idx = rt_negate_signed_integer((int)ev_num);
  result = rt_negate_signed_integer(ev_den);
  fp_value = compare_version_fields(scan_idx, result);
  fp_value = compute_float_division(fp_value, 0x41000000);
  scan_idx = compare_signed_fixed_point(0x42800000, fp_value);
  d1 = convert_signed_byte_to_unsigned(scan_idx);
  d2 = add_two_64_bit_integers((uint)(d1 >> 32), (uint)d1, 0x3fe00000, 0);
  scan_idx = normalize_fixed_point_value_105448ac((uint)(d2 >> 32), (uint)d2);

  if ((scan_idx & 0xff) < 0x81) {
    scan_idx = (scan_idx & 0xff) + 1;
    if (table_mode == 1) {
      result = scan_idx & 7;
      switch (result) {
      case 0:
      case 1:
      case 2:
        result = 0;
        break;
      case 3:
      case 4:
        result = 3;
        break;
      case 5:
      case 6:
      case 7:
        result = 5;
      default:
        break;
      }
      result = (scan_idx & 0xf8) + result;
    }
    else {
      result = scan_idx & 0xfc;
    }
  }
  else {
    result = 0x80;
  }

  return result;
}


/* @k10d read_byte_from_rodata_table @ 0x1045ae82
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * purpose:
 *   Returns the byte at index param_2 from a read-only data table at 0x105a4676.
 * summary:
 *   The function performs a simple array lookup, returning the byte at offset param_2 from
 *   the global data block starting at 0x105a4676. It ignores param_1 entirely. The role of
 *   the data table is unknown, and no callees are present to provide context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t ev_read_byte_from_rodata_table(uint32_t unused,int table_index)

{
  return (DAT_105a4676/*ROM*/)[table_index];
}


/* @k10d lookup_aperture_value_index @ 0x1045ab64
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint ev_lookup_aperture_value_index(uint32_t aperture_code, uint numerator, int denominator,
                                 uint table_id, char direct_return_flag, byte direct_return_value)
{
  uint quotient;
  uint table_index;
  uint nibble;
  uint32_t version_cmp;
  uint64_t d1, d2, d3, d4;
  uint64_t fixed_product;

  /* signed 16-bit division: (numerator * 10) / denominator, truncated to 16 bits */
  quotient = (int)((numerator & 0xffff) * 10) / denominator & 0xffff;

  if (direct_return_flag == '\x01') {
    table_index = (uint)direct_return_value;
  }
  else {
    if (table_id == 2) {
      /* search aperture table for table_id 2: indices 0x43..0x76 */
      table_index = 0x43;
      do {
        if (quotient == *(ushort *)(table_index * 2 + 0x105a388e/*ROM*/)) {
          return table_index;
        }
        table_index = table_index + 1 & 0xff;
      } while (table_index < 0x77);
    }
    else {
      table_index = 0x44;
      if (table_id == 1) {
        /* search aperture table for table_id 1: indices 0x44..0xac,
           only entries whose low nibble is 1,4,7,9,12,15 */
        do {
          nibble = table_index & 0xf;
          if (((((nibble == 1) || (nibble == 4)) || (nibble == 7)) ||
              (((nibble == 9 || (nibble == 0xc)) || (nibble == 0xf)))) &&
             (quotient == *(ushort *)(table_index * 2 + 0x105a37b6/*ROM*/))) {
            return table_index;
          }
          table_index = table_index + 1 & 0xff;
        } while (table_index < 0xad);
      }
      else {
        /* general table: stride 4, base = 0x105a36de + table_id * 0xd8 */
        do {
          if (quotient == *(ushort *)((table_id & 0xffff) * 0xd8 + 0x105a36de/*ROM*/ + table_index * 2)) {
            return table_index;
          }
          table_index = table_index + 4 & 0xff;
        } while (table_index < 0xad);
      }
    }

    /* no table match: compute a fallback index via fixed-point arithmetic */
    quotient = rt_negate_signed_integer(numerator);
    table_index = rt_negate_signed_integer(denominator);
    version_cmp = compare_version_fields(quotient, table_index);
    quotient = compute_float_division(version_cmp, version_cmp);
    d1 = convert_signed_byte_to_unsigned(quotient);
    d2 = build_lens_update_packet_10544cd0((uint)(d1 >> 32), (void *)(uint)d1);
    d3 = build_lens_update_packet_10544cd0(0x40000000, 0);
    fixed_product = multiply_fixed_point_values_105445a2((uint)(d2 >> 32), (uint)d2,
                                                         (uint)(d3 >> 32), (uint)d3);
    quotient = encode_float32_to_fixed_point((uint)((ulonglong)fixed_product >> 0x20),
                                             (uint)fixed_product);
    version_cmp = compute_float_division(quotient, 0x41000000);
    quotient = multiply_fixed_point_values_10544412(version_cmp, 0x42880000);
    d1 = convert_signed_byte_to_unsigned(quotient);
    d4 = add_two_64_bit_integers((uint)(d1 >> 32), (uint)d1, 0x3fe00000, 0);
    quotient = normalize_fixed_point_value_105448ac((uint)(d4 >> 32), (uint)d4);
    table_index = quotient & 0xff;

    /* clamp result to valid aperture range [0x44, 0xac] */
    if (table_index < 0x44) {
      table_index = 0x44;
    }
    else if (table_index < 0xad) {
      if (table_id == 1) {
        /* snap to nearest valid aperture step (1, 4, or 7) */
        table_index = quotient & 7;
        switch (table_index) {
        case 0:
        case 1:
        case 2:
          table_index = 1;
          break;
        case 3:
        case 4:
        case 5:
          table_index = 4;
          break;
        case 6:
        case 7:
          table_index = 7;
        default:
          break;
        }
        table_index = (quotient & 0xf8) + table_index;
      }
      else {
        table_index = table_index + 1 & 0xfc;
      }
    }
    else {
      table_index = 0xac;
    }
  }
  return table_index;
}


/* @k10d map_keycode_to_index @ 0x1045ad86
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * purpose:
 *   Maps a raw key code to a 0x20-0x40 index, checking a lookup table first and falling
 *   back to a computed value.
 * summary:
 *   First scans a 65-entry table at 0x105a3e3c for a match with param_2, returning the
 *   index if found. If not found, it calls a series of helper functions
 *   (negate_signed_integer, compute_float_division, etc.) to compute a base value, then
 *   clamps the result to the range [0x20, 0x40]. It applies a +/-1 adjustment based on the
 *   lower 4 bits of an intermediate value (normalize_fixed_point_value_105448ac) if the
 *   result is in the range [0x20, 0x40).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint ev_map_keycode_to_index(uint32_t unused_first_arg,uint raw_keycode)

{
  uint scan_index;
  uint adjusted_index;
  uint32_t compare_result;
  uint64_t d1, d2, d3, d4;
  uint64_t multiply_result;
  
  scan_index = 0x20;
  do {
    if (raw_keycode == *(ushort *)(scan_index * 2 + 0x105a3e3c/*ROM*/)) {
      return scan_index;
    }
    scan_index = scan_index + 1 & 0xff;
  } while (scan_index < 0x41);
  scan_index = rt_negate_signed_integer(raw_keycode);
  scan_index = compute_float_division(scan_index,0x3ea3d70a);
  d1 = convert_signed_byte_to_unsigned(scan_index);
  d2 = build_lens_update_packet_10544cd0((uint)(d1 >> 32),(void *)(uint)d1);
  d3 = build_lens_update_packet_10544cd0(0x40000000,0);
  multiply_result = multiply_fixed_point_values_105445a2((uint)(d2 >> 32),(uint)d2,(uint)(d3 >> 32),(uint)d3);
  scan_index = encode_float32_to_fixed_point((uint)((ulonglong)multiply_result >> 0x20),(uint)multiply_result);
  compare_result = compare_signed_fixed_point(scan_index,0x3f800000);
  scan_index = compute_float_division(compare_result,0x41000000);
  d1 = convert_signed_byte_to_unsigned(scan_index);
  d4 = add_two_64_bit_integers((uint)(d1 >> 32),(uint)d1,0x3fe00000,0);
  scan_index = normalize_fixed_point_value_105448ac((uint)(d4 >> 32),(uint)d4);
  adjusted_index = scan_index & 0xff;
  if (adjusted_index < 0x20) {
    adjusted_index = 0x20;
  }
  else if (adjusted_index < 0x41) {
    scan_index = scan_index & 0xf;
    if ((((scan_index == 1) || (scan_index == 6)) || (scan_index == 9)) || (scan_index == 0xe)) {
      adjusted_index = adjusted_index - 1 & 0xff;
    }
    else if (((scan_index == 2) || (scan_index == 7)) || ((scan_index == 10 || (scan_index == 0xf)))) {
      adjusted_index = adjusted_index + 1 & 0xff;
    }
  }
  else {
    adjusted_index = 0x40;
  }
  return adjusted_index;
}


/* @k10d compute_complement_of_helper_result @ 0x1045b000
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * purpose:
 *   Calls a helper and returns the 8-bit two's complement of its result.
 * summary:
 *   Invokes find_exposure_value_index with the four input parameters. Takes the returned
 *   value, masks it to 8 bits, and subtracts it from 0x40 (64) to produce the final return
 *   value. The specific role of the helper is unknown, so the operation is described
 *   mechanically as a complement calculation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint ev_compute_complement_of_helper_result(uint32_t arg1, short arg2, int arg3, uint arg4)
{
  uint raw_ev_index;

  raw_ev_index = ev_find_exposure_value_index(arg1, arg2, arg3, arg4);
  return 0x40 - raw_ev_index & 0xff;
}


/* @k10d return_3_stub_1045b05a @ 0x1045b05a
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 128_ev_display_mapping (address-natural: after compute_complement_of_helper_result 0x1045b000)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t ev_return_3_stub_1045b05a(void)

{
  return 3;
}


/* @k10d map_index_to_code_value @ 0x1045b062
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t ev_map_index_to_code_value(uint32_t unused_ctx, uint32_t ev_index)

{
  uint32_t code_value;

  switch (ev_index) {
  case 0:
    code_value = 0xf0;
    break;
  case 1:
    code_value = 0xf3;
    break;
  case 2:
    code_value = 0xf4;
    break;
  case 3:
    code_value = 0xf5;
    break;
  case 4:
    code_value = 0xf8;
    break;
  case 5:
    code_value = 0xfb;
    break;
  case 6:
    code_value = 0xfc;
    break;
  case 7:
    code_value = 0xfd;
    break;
  case 8:
    code_value = 0;
    break;
  case 9:
    code_value = 3;
    break;
  case 10:
    code_value = 4;
    break;
  case 0xb:
    code_value = 5;
    break;
  case 0xc:
    code_value = 8;
    break;
  default:
    code_value = 0;
  }
  return code_value;
}


/* @k10d FUN_1045b0aa @ 0x1045b0aa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 74 bytes)
 * unit: 128_ev_display_mapping (address-natural: after map_index_to_code_value 0x1045b062)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t ev_FUN_1045b0aa(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  switch(param_2) {
  case 0:
  default:
    uVar1 = 8;
    break;
  case 3:
    uVar1 = 9;
    break;
  case 4:
    uVar1 = 10;
    break;
  case 5:
    uVar1 = 0xb;
    break;
  case 8:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0x10:
    uVar1 = 0xc;
    break;
  case 0xf0:
    uVar1 = 0;
    break;
  case 0xf3:
    uVar1 = 1;
    break;
  case 0xf4:
    uVar1 = 2;
    break;
  case 0xf5:
    uVar1 = 3;
    break;
  case 0xf8:
    uVar1 = 4;
    break;
  case 0xfb:
    uVar1 = 5;
    break;
  case 0xfc:
    uVar1 = 6;
    break;
  case 0xfd:
    uVar1 = 7;
  }
  return uVar1;
}


/* @k10d map_event_code_to_value @ 0x1045b0f4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * purpose:
 *   Returns a small integer (0-12) based on a switch over the second argument.
 * summary:
 *   The function takes two parameters but only uses param_2 in a switch statement to select
 *   a return value. It maps specific input codes (e.g., 0, 3-5, 8, 0xb-0xd, 0x10, 0xf0,
 *   0xf3-0xf5, 0xf8, 0xfb-0xfd) to fixed integer outputs (8, 10, 12, 0, 2, 4, 6). The first
 *   parameter is unused. Without context on what these codes represent, the specific domain
 *   role is unclear.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t ev_map_event_code_to_value(uint32_t unused_event_context, uint32_t event_code)

{
  uint32_t mapped_value;

  switch (event_code) {
  case 0:
  default:
    mapped_value = 8;
    break;
  case 3:
  case 4:
  case 5:
    mapped_value = 10;
    break;
  case 8:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0x10:
    mapped_value = 0xc;
    break;
  case 0xf0:
    mapped_value = 0;
    break;
  case 0xf3:
  case 0xf4:
  case 0xf5:
    mapped_value = 2;
    break;
  case 0xf8:
    mapped_value = 4;
    break;
  case 0xfb:
  case 0xfc:
  case 0xfd:
    mapped_value = 6;
  }

  return mapped_value;
}


/* @k10d map_mode_code_to_index_1045b126 @ 0x1045b126
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t ev_map_mode_code_to_index_1045b126(uint32_t ignored_current_index, uint32_t mode_code)
{
  uint32_t mapped_index;

  /*
   * Original: if mode_code == 0xfe, fall through to the 0x1045b160 path and
   * return 8. Otherwise, index a 32-bit jump table at 0x105a564c by
   * (mode_code << 2) and jump to the selected branch. Each selected branch
   * loads r4 in its delay slot and branches to ret.
   */
  switch (mode_code) {
  case 0:
  default:
    mapped_index = 8;
    break;
  case 3:
  case 4:
    mapped_index = 9;
    break;
  case 5:
    mapped_index = 0xb;
    break;
  case 8:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0x10:
    mapped_index = 0xc;
    break;
  case 0xf0:
    mapped_index = 0;
    break;
  case 0xf3:
    mapped_index = 1;
    break;
  case 0xf4:
  case 0xf5:
    mapped_index = 3;
    break;
  case 0xf8:
    mapped_index = 4;
    break;
  case 0xfb:
    mapped_index = 5;
    break;
  case 0xfc:
  case 0xfd:
    mapped_index = 7;
    break;
  }

  return mapped_index;
}


/* @k10d FUN_1045b164 @ 0x1045b164
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 128_ev_display_mapping (address-natural: after map_mode_code_to_index_1045b126 0x1045b126)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t ev_FUN_1045b164(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  switch(param_2) {
  case 0:
    uVar1 = 0;
    break;
  default:
    uVar1 = 0x10;
    break;
  case 3:
  case 4:
  case 5:
    uVar1 = 4;
    break;
  case 8:
    uVar1 = 8;
    break;
  case 0xb:
  case 0xc:
  case 0xd:
    uVar1 = 0xc;
    break;
  case 0x10:
    uVar1 = 0x10;
  }
  return uVar1;
}


/* @k10d quantize_exposure_value @ 0x1045b1c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint ev_quantize_exposure_value(uint32_t unused_arg,uint ev_num,uint ev_den,uint ev_mode)

{
  int ev_table_offset;
  uint ev_scaled;
  uint ev_table_idx;
  uint32_t ev_negated_num;
  uint64_t d1;
  uint64_t d2;
  
  ev_scaled = (int)((ev_num & 0xffff) * 10) / (int)ev_den & 0xffff;
  if (ev_mode == 1) {
    if (ev_scaled == uRam105a47f4) {
      return 0x10;
    }
    if (ev_scaled == uRam105a47fa) {
      return 0xd;
    }
    if (ev_scaled == uRam105a47fe) {
      return 0xb;
    }
    if (ev_scaled == uRam105a4804) {
      return 8;
    }
    if (ev_scaled == uRam105a480a) {
      return 5;
    }
    if (ev_scaled == uRam105a480e) {
      return 3;
    }
  }
  else {
    ev_table_offset = (ev_mode & 0xffff) * 0x102;
    if (ev_scaled == *(ushort *)(DAT_105a46f2/*ROM*/ + ev_table_offset)) {
      return 0x10;
    }
    if (ev_scaled == *(ushort *)(DAT_105a46fa/*ROM*/ + ev_table_offset)) {
      return 0xc;
    }
    if (ev_scaled == *(ushort *)(DAT_105a4702/*ROM*/ + ev_table_offset)) {
      return 8;
    }
    if (ev_scaled == *(ushort *)(DAT_105a470a/*ROM*/ + ev_table_offset)) {
      return 4;
    }
  }
  if ((ev_num == 0) || (ev_den == 0)) {
    return 0;
  }
  ev_scaled = rt_negate_signed_integer(ev_num);
  ev_table_idx = rt_negate_signed_integer(ev_den);
  ev_negated_num = compare_version_fields(ev_scaled,ev_table_idx);
  ev_scaled = compute_float_division(ev_negated_num,0x41000000);
  d1 = convert_signed_byte_to_unsigned(ev_scaled);
  d2 = add_two_64_bit_integers((uint)(d1 >> 32), (uint)d1, 0x3fe00000, 0);
  ev_scaled = normalize_fixed_point_value_105448ac((uint)(d2 >> 32), (uint)d2);
  ev_scaled = ev_scaled & 0xff;
  if (ev_mode == 1) {
    if (ev_scaled < 3) {
      return 3;
    }
    if (8 < ev_scaled) {
      return 8;
    }
    ev_table_idx = ev_scaled + 1 & 7;
    switch(ev_table_idx) {
    case 0:
    case 1:
    case 2:
      ev_table_idx = 0;
      break;
    case 3:
    case 4:
      ev_table_idx = 3;
      break;
    case 5:
    case 6:
    case 7:
      ev_table_idx = 5;
    default:
      break;
    }
    return (ev_scaled + 1 & 0xf8) + ev_table_idx;
  }
  if (ev_scaled < 4) {
    return 4;
  }
  if (ev_scaled < 0xd) {
    return ev_scaled + 1 & 0xfc;
  }
  return 0xc;
}


/* @k10d FUN_1045b18e @ 0x1045b18e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 50 bytes)
 * unit: 128_ev_display_mapping (address-natural: after map_mode_code_to_index_1045b126 0x1045b126)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t ev_FUN_1045b18e(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  switch(param_2) {
  case 0:
    uVar1 = 0;
    break;
  default:
    uVar1 = 0x10;
    break;
  case 3:
  case 4:
    uVar1 = 3;
    break;
  case 5:
    uVar1 = 5;
    break;
  case 8:
    uVar1 = 8;
    break;
  case 0xb:
  case 0xc:
    uVar1 = 0xb;
    break;
  case 0xd:
    uVar1 = 0xd;
    break;
  case 0x10:
    uVar1 = 0x10;
  }
  return uVar1;
}


/* @k10d read_byte_from_table_1045b3a0 @ 0x1045b3a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint8_t ev_read_byte_from_table_1045b3a0(uint32_t unused_arg,int byte_index)
{
  /* Original: load base 0x105a4896 into r13, then ldub @(r13,r5),r4. */
  return (DAT_105a4896/*ROM*/)[byte_index];
}


/* @k10d map_mode_index_to_code_1045b3aa @ 0x1045b3aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t ev_map_mode_index_to_code_1045b3aa(uint32_t unused_first_arg,
                                         uint32_t mode_index,
                                         int mode_subindex)
{
  uint32_t mode_code;

  switch (mode_index) {
    case 1:
      mode_code = 1;
      break;
    case 2:
      mode_code = 8;
      break;
    case 3:
      mode_code = 9;
      break;
    case 4:
      mode_code = 10;
      break;
    case 5:
      mode_code = 2;
      break;
    case 6:
      mode_code = 3;
      break;
    case 7:
      mode_code = 10;
      break;
    case 8:
      if (mode_subindex == 0) {
        return 5;
      }
      if (mode_subindex == 1) {
        return 6;
      }
    default:
      mode_code = 0;
      break;
  }

  return mode_code;
}


/* @k10d map_mode_code_to_index_1045b3e8 @ 0x1045b3e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 128_ev_display_mapping (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "runtime_lib_ops.h"

uint32_t ev_map_mode_code_to_index_1045b3e8(uint32_t mode_code, uint32_t mode_code_lo, uint32_t sub_mode_code)

{
  uint32_t mapped_index;

  switch (mode_code_lo) {
  default:
switchD_1045b3f6_caseD_0:
    mapped_index = 0;
    break;
  case 1:
    mapped_index = 1;
    break;
  case 2:
    mapped_index = 5;
    break;
  case 3:
    mapped_index = 6;
    break;
  case 5:
  case 6:
    mapped_index = 8;
    break;
  case 8:
    mapped_index = 2;
    break;
  case 9:
    mapped_index = 3;
    break;
  case 10:
    switch (sub_mode_code) {
    case 0:
    case 1:
    case 2:
    case 5:
    case 7:
    case 10:
    case 0xf:
      mapped_index = 4;
      break;
    default:
      goto switchD_1045b3f6_caseD_0;
    case 4:
    case 6:
    case 8:
    case 9:
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
      mapped_index = 7;
    }
  }
  return mapped_index;
}

