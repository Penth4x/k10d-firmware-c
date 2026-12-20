#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_tag_entry.h"
#include "exif_tag_factory_base.h"
#include "exif_mn_tag_factory.h"

/* @k10d get_or_create_singleton_object_104a93d0 @ 0x104a93d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_mn_tag_factory_get_instance(void)

{
  if (iRam80049090 == 0) {
    iRam80049090 = 1;
    exif_mn_tag_factory_new((cls_105b6ac8 *)0x80049084/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800105ec/*SDRAM*/);
  }
  return 0x80049084/*SDRAM*/;
}

/* @k10d store_two_values_into_object @ 0x104a9402
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Writes two values returned by helper functions into offsets 4 and 8 of the object.
 * summary:
 *   The function calls call_subroutine_and_return_0x2026 and return_constant_0x5468 with a
 *   local stack variable as an argument. It stores the return value of the first call at
 *   offset 4 and the second at offset 8 of the object pointed to by param_1. It returns 1
 *   unconditionally. The specific roles of the callees and the object fields are not
 *   determinable from the provided information.
 * @end */
uint32_t exif_mn_tag_factory_init(cls_105b6ac8 *param_1)

{
  uint32_t uVar1;
  uint8_t uStack_9;
  
  uVar1 = call_subroutine_and_return_0x2026((uint32_t)&uStack_9);
  param_1->field_0x4 = uVar1;
  uVar1 = return_constant_0x5468((uint32_t)&uStack_9);
  param_1->field_0x8 = uVar1;
  return 1;
}

/* @k10d dispatch_by_range_id @ 0x104a9434
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 207_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_mn_tag_factory_create_tag(cls_105b6ac8 *param_1,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 < 0x10) {
    uVar1 = exif_mn_tag_factory_create_tag_000x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  else if (param_2 < 0x20) {
    uVar1 = exif_mn_tag_factory_create_tag_001x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  else if (param_2 < 0x30) {
    uVar1 = exif_mn_tag_factory_create_tag_002x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  else if (param_2 < 0x40) {
    uVar1 = exif_mn_tag_factory_create_tag_003x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  else if (param_2 < 0x50) {
    uVar1 = exif_mn_tag_factory_create_tag_004x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  else if ((param_2 < 0x50) || (0x5f < param_2)) {
    if ((param_2 < 0x60) || (0x6f < param_2)) {
      if ((param_2 < 0x200) || (0x20f < param_2)) {
        if ((param_2 < 0x210) || (0x21f < param_2)) {
          if ((param_2 < 0x220) || (0x22f < param_2)) {
            if ((param_2 < 0x3f0) || (0x3ff < param_2)) {
              if ((0x3ff < param_2) && (param_2 < 0x410)) {
                uVar1 = exif_mn_tag_factory_create_tag_040x((int)param_1,param_2);
              }
            }
            else {
              uVar1 = exif_mn_tag_factory_create_tag_03ff((uint32_t)(param_1),(int)(param_2));
            }
          }
          else {
            uVar1 = exif_mn_tag_factory_create_tag_022x((uint32_t)param_1, (uint32_t)param_2);
          }
        }
        else {
          uVar1 = exif_mn_tag_factory_create_tag_021x((uint32_t)(param_1),(uint32_t)(param_2));
        }
      }
      else {
        uVar1 = exif_mn_tag_factory_create_tag_020x((uint32_t)(param_1),(uint32_t)(param_2));
      }
    }
    else {
      uVar1 = exif_mn_tag_factory_create_tag_006x((uint32_t)(param_1),(int)(param_2));
    }
  }
  else {
    uVar1 = exif_mn_tag_factory_create_tag_005x((uint32_t)(param_1),(uint32_t)(param_2));
  }
  return uVar1;
}

/* @k10d virtual_slot3_forward_to_base @ 0x104a9508
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Forwards all arguments to the base class constructor/destructor body and returns its
 *   result.
 * summary:
 *   This is virtual method slot 3 of class cls_105b6ac8. It takes five parameters and
 *   immediately calls construct_object_with_vtable, passing 0x0 as the first argument
 *   (likely a null 'this' or mode flag) and forwarding the remaining four parameters. It
 *   returns the 16-bit result from the callee. The callee is identified as the
 *   constructor/destructor body of the parent class cls_105b6a30, suggesting this virtual
 *   method delegates its operation to the base class implementation.
 * @end */
uint32_t
exif_mn_tag_factory_create_tag_raw(uint32_t param_1,uint16_t param_2,uint16_t param_3,uint32_t param_4,
            uint32_t param_5)

{
  uint32_t uVar1;   /* holds exif_tag_entry_new\'s pointer */
  
  uVar1 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),param_2,param_3,param_4,param_5);
  return uVar1;
}

/* @k10d return_0_stub_104a9520 @ 0x104a9520
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 207_settings_registry (address-natural: after virtual_slot3_forward_to_base 0x104a9508)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_mn_tag_factory_is_subifd_tag(void)

{
  return 0;
}

/* @k10d return_0_stub_104a9524 @ 0x104a9524
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 207_settings_registry (address-natural: after virtual_slot3_forward_to_base 0x104a9508)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_mn_tag_factory_is_makernote_tag(void)

{
  return 0;
}

/* @k10d return_0xffffffff_stub_104a9528 @ 0x104a9528
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 207_settings_registry (address-natural: after virtual_slot3_forward_to_base 0x104a9508)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_mn_tag_factory_get_subifd_id(void)

{
  return 0xffffffff;
}

/* @k10d return_0_stub_104a952e @ 0x104a952e
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 207_settings_registry (address-natural: after virtual_slot3_forward_to_base 0x104a9508)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_mn_tag_factory_get_subifd_factory(void)

{
  return 0;
}

/* @k10d return_0_stub_104a9532 @ 0x104a9532
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 207_settings_registry (address-natural: after virtual_slot3_forward_to_base 0x104a9508)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_mn_tag_factory_set_subifd_factory(void)

{
  return 0;
}

/* @k10d dispatch_class_constructor_by_index @ 0x104a9536
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Maps a 16-case index to three small integer parameters and forwards them to a class
 *   constructor.
 * summary:
 *   The function uses a switch on param_2 to select one of 16 (or default) combinations of
 *   three small unsigned values (uVar3, uVar4, uVar5). It then calls
 *   construct_object_with_vtable, which is the verified constructor/destructor body of
 *   class cls_105b6a30, passing 0x0 as the first argument followed by the three selected
 *   values and a trailing 0. The return value of the callee is returned to the caller. The
 *   specific meaning of the index and the three parameters is not determinable from the
 *   pseudocode alone.
 * @end */
uint exif_mn_tag_factory_create_tag_000x(uint32_t param_1,uint32_t param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar3;
  uint16_t uVar4;
  uint32_t uVar5;
  
  uVar1 = 0;
  switch(param_2) {
  case 0:
    uVar3 = 0;
    uVar4 = 1;
    uVar5 = 4;
    break;
  case 1:
    uVar3 = 1;
    goto LAB_104a95a8;
  case 2:
    uVar3 = 2;
    goto LAB_104a9562;
  case 3:
    uVar3 = 3;
    goto LAB_104a9576;
  case 4:
    uVar3 = 4;
    goto LAB_104a9576;
  case 5:
    uVar3 = 5;
LAB_104a9576:
    uVar4 = 4;
    goto LAB_104a955c;
  case 6:
    uVar3 = 6;
    uVar4 = 7;
    uVar5 = 4;
    break;
  case 7:
    uVar3 = 7;
    uVar4 = 7;
    uVar5 = 3;
    break;
  case 8:
    uVar3 = 8;
    goto LAB_104a95a8;
  case 9:
    uVar3 = 9;
    goto LAB_104a9562;
  default:
    goto LAB_104a95b8;
  case 0xc:
    uVar3 = 0xc;
LAB_104a9562:
    uVar4 = 3;
    uVar5 = 2;
    break;
  case 0xd:
    uVar3 = 0xd;
    goto LAB_104a95a8;
  case 0xe:
    uVar3 = 0xe;
LAB_104a95a8:
    uVar4 = 3;
LAB_104a955c:
    uVar5 = 1;
  }
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar3,uVar4,uVar5,0);
  uVar1 = (uint)uVar2;
LAB_104a95b8:
  return uVar1;
}

/* @k10d dispatch_class_constructor_by_id_104a95be @ 0x104a95be
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Maps a 16-bit type ID to constructor parameters and invokes the cls_105b6a30
 *   constructor.
 * summary:
 *   The function switches on param_2 (values 0x10-0x1f) to determine a sub-type identifier
 *   (uVar3) and associated parameters (uVar4, uVar5). It then calls
 *   construct_object_with_vtable, which is the verified constructor/destructor body for
 *   class cls_105b6a30, passing the derived parameters. The return value of the constructor
 *   call is returned to the caller. This appears to be a factory method or virtual dispatch
 *   helper for creating specific instances of cls_105b6a30 based on the input ID.
 * @end */
uint exif_mn_tag_factory_create_tag_001x(uint32_t param_1,uint32_t param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar3;
  uint16_t uVar4;
  uint32_t uVar5;
  
  uVar1 = 0;
  switch(param_2) {
  case 0x10:
    uVar3 = 0x10;
    uVar4 = 8;
    goto LAB_104a95e0;
  default:
    goto LAB_104a963e;
  case 0x12:
    uVar3 = 0x12;
    uVar4 = 4;
    goto LAB_104a95e0;
  case 0x13:
    uVar3 = 0x13;
    break;
  case 0x14:
    uVar3 = 0x14;
    break;
  case 0x15:
    uVar3 = 0x15;
    break;
  case 0x16:
    uVar3 = 0x16;
    break;
  case 0x17:
    uVar3 = 0x17;
    break;
  case 0x18:
    uVar3 = 0x18;
    uVar4 = 3;
    uVar5 = 2;
    goto LAB_104a9636;
  case 0x19:
    uVar3 = 0x19;
    break;
  case 0x1a:
    uVar3 = 0x1a;
    break;
  case 0x1b:
    uVar3 = 0x1b;
    break;
  case 0x1c:
    uVar3 = 0x1c;
    break;
  case 0x1d:
    uVar3 = 0x1d;
    uVar4 = 4;
    goto LAB_104a95e0;
  case 0x1e:
    uVar3 = 0x1e;
    break;
  case 0x1f:
    uVar3 = 0x1f;
  }
  uVar4 = 3;
LAB_104a95e0:
  uVar5 = 1;
LAB_104a9636:
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar3,uVar4,uVar5,0);
  uVar1 = (uint)uVar2;
LAB_104a963e:
  return uVar1;
}

/* @k10d dispatch_class_constructor_by_id_104a9644 @ 0x104a9644
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Maps a 16-bit type ID to constructor parameters and invokes the cls_105b6a30
 *   constructor.
 * summary:
 *   The function switches on param_2 (values 0x20-0x2f) to determine a sub-type (uVar3), a
 *   size/flag (uVar4), and a mode (uVar5). It then calls construct_object_with_vtable,
 *   which is the constructor for class cls_105b6a30, passing these derived parameters. The
 *   return value is the result of the constructor call (likely a pointer or status).
 * @end */
uint exif_mn_tag_factory_create_tag_002x(uint32_t param_1,uint32_t param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar3;
  uint16_t uVar4;
  uint32_t uVar5;
  
  uVar1 = 0;
  switch(param_2) {
  case 0x20:
    uVar3 = 0x20;
    break;
  case 0x21:
    uVar3 = 0x21;
    break;
  case 0x22:
    uVar3 = 0x22;
    break;
  case 0x23:
    uVar3 = 0x23;
    break;
  case 0x24:
    uVar3 = 0x24;
    break;
  case 0x25:
    uVar3 = 0x25;
    break;
  case 0x26:
    uVar3 = 0x26;
    break;
  case 0x27:
    uVar3 = 0x27;
    uVar4 = 7;
    uVar5 = 4;
    goto LAB_104a96bc;
  case 0x28:
    uVar3 = 0x28;
    uVar4 = 7;
    uVar5 = 4;
    goto LAB_104a96bc;
  default:
    goto LAB_104a96c4;
  case 0x2a:
    uVar3 = 0x2a;
    goto LAB_104a96b4;
  case 0x2b:
    uVar3 = 0x2b;
    goto LAB_104a96b4;
  case 0x2c:
    uVar3 = 0x2c;
    goto LAB_104a96b4;
  case 0x2d:
    uVar3 = 0x2d;
    break;
  case 0x2e:
    uVar3 = 0x2e;
    goto LAB_104a96b4;
  case 0x2f:
    uVar3 = 0x2f;
LAB_104a96b4:
    uVar4 = 4;
    goto LAB_104a9664;
  }
  uVar4 = 3;
LAB_104a9664:
  uVar5 = 1;
LAB_104a96bc:
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar3,uVar4,uVar5,0);
  uVar1 = (uint)uVar2;
LAB_104a96c4:
  return uVar1;
}

/* @k10d dispatch_keycode_to_class_ctor @ 0x104a96ca
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Maps a 0x30-0x3f key code to constructor arguments and calls a class constructor.
 * summary:
 *   Switches on param_2 (values 0x30-0x3f) to select a second argument (uVar3) and two
 *   additional parameters (uVar4, uVar5) before calling construct_object_with_vtable.
 *   construct_object_with_vtable is the constructor/destructor body of class cls_105b6a30.
 *   The function returns the 16-bit result of that call. The specific meaning of the key
 *   codes and the class role are not determinable from the provided context.
 * @end */
uint exif_mn_tag_factory_create_tag_003x(uint32_t param_1,uint32_t param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar3;
  uint16_t uVar4;
  uint32_t uVar5;
  
  uVar1 = 0;
  switch(param_2) {
  case 0x30:
    uVar3 = 0x30;
    uVar4 = 4;
    goto LAB_104a96ee;
  case 0x31:
    uVar3 = 0x31;
    uVar4 = 4;
    goto LAB_104a96ee;
  case 0x32:
    uVar3 = 0x32;
    uVar4 = 7;
    goto LAB_104a9700;
  case 0x33:
    uVar3 = 0x33;
    uVar4 = 1;
    uVar5 = 3;
    goto LAB_104a9758;
  case 0x34:
    uVar3 = 0x34;
    uVar4 = 1;
    goto LAB_104a9700;
  case 0x35:
    uVar3 = 0x35;
    goto LAB_104a971c;
  case 0x36:
    uVar3 = 0x36;
    break;
  case 0x37:
    uVar3 = 0x37;
    break;
  case 0x38:
    uVar3 = 0x38;
    goto LAB_104a971c;
  case 0x39:
    uVar3 = 0x39;
LAB_104a971c:
    uVar4 = 3;
    uVar5 = 2;
    goto LAB_104a9758;
  case 0x3a:
    uVar3 = 0x3a;
    break;
  case 0x3b:
    uVar3 = 0x3b;
    break;
  default:
    goto LAB_104a9760;
  case 0x3d:
    uVar3 = 0x3d;
    break;
  case 0x3e:
    uVar3 = 0x3e;
    uVar4 = 1;
LAB_104a9700:
    uVar5 = 4;
    goto LAB_104a9758;
  case 0x3f:
    uVar3 = 0x3f;
    uVar4 = 1;
    uVar5 = 3;
    goto LAB_104a9758;
  }
  uVar4 = 3;
LAB_104a96ee:
  uVar5 = 1;
LAB_104a9758:
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar3,uVar4,uVar5,0);
  uVar1 = (uint)uVar2;
LAB_104a9760:
  return uVar1;
}

/* @k10d dispatch_class_constructor @ 0x104a9766
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Selects a constructor variant based on a type code and invokes the class constructor.
 * summary:
 *   The function switches on param_2 to determine a specific constructor variant (uVar3)
 *   and an argument count or mode (uVar4). It then calls construct_object_with_vtable,
 *   which is the constructor body for class cls_105b6a30, passing the selected variant and
 *   mode. The return value of the constructor call is returned to the caller.
 * @end */
uint exif_mn_tag_factory_create_tag_004x(uint32_t param_1,uint32_t param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar3;
  uint16_t uVar4;
  
  uVar1 = 0;
  switch(param_2) {
  case 0x40:
    uVar3 = 0x40;
    break;
  case 0x41:
    uVar3 = 0x41;
    break;
  default:
    goto LAB_104a97ba;
  case 0x47:
    uVar3 = 0x47;
    uVar4 = 6;
    goto LAB_104a97b0;
  case 0x48:
    uVar3 = 0x48;
    break;
  case 0x49:
    uVar3 = 0x49;
    break;
  case 0x4d:
    uVar3 = 0x4d;
    uVar4 = 9;
    goto LAB_104a97b0;
  case 0x4f:
    uVar3 = 0x4f;
  }
  uVar4 = 3;
LAB_104a97b0:
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar3,uVar4,1,0);
  uVar1 = (uint)uVar2;
LAB_104a97ba:
  return uVar1;
}

/* @k10d dispatch_key_code_to_class @ 0x104a97c0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Maps a key code (0x50-0x5d) to constructor arguments and invokes a class constructor.
 * summary:
 *   The function switches on param_2, which appears to be a key or event code in the range
 *   0x50-0x5d. For specific codes (0x50, 0x51, 0x5c, 0x5d), it sets up arguments (uVar3,
 *   uVar4, uVar5) and calls construct_object_with_vtable, which is the
 *   constructor/destructor body of class cls_105b6a30. The return value of the callee is
 *   returned. The caller is a virtual method of another class, suggesting this is part of
 *   an object-oriented event handling or state machine.
 * @end */
uint exif_mn_tag_factory_create_tag_005x(uint32_t param_1,uint32_t param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar3;
  uint16_t uVar4;
  uint32_t uVar5;
  
  uVar1 = 0;
  switch(param_2) {
  case 0x50:
    uVar3 = 0x50;
    uVar4 = 3;
    uVar5 = 1;
    goto LAB_104a982e;
  case 0x51:
    uVar3 = 0x51;
    uVar4 = 3;
    uVar5 = 1;
    goto LAB_104a982e;
  case 0x52:
    uVar3 = 0x52;
    break;
  case 0x53:
    uVar3 = 0x53;
    break;
  case 0x54:
    uVar3 = 0x54;
    break;
  case 0x55:
    uVar3 = 0x55;
    break;
  case 0x56:
    uVar3 = 0x56;
    break;
  case 0x57:
    uVar3 = 0x57;
    break;
  case 0x58:
    uVar3 = 0x58;
    break;
  case 0x59:
    uVar3 = 0x59;
    break;
  case 0x5a:
    uVar3 = 0x5a;
    break;
  default:
    goto LAB_104a9836;
  case 0x5c:
    uVar3 = 0x5c;
    uVar4 = 1;
    goto LAB_104a97f6;
  case 0x5d:
    uVar3 = 0x5d;
  }
  uVar4 = 7;
LAB_104a97f6:
  uVar5 = 4;
LAB_104a982e:
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar3,uVar4,uVar5,0);
  uVar1 = (uint)uVar2;
LAB_104a9836:
  return uVar1;
}

/* @k10d query_class_105b6a30_state @ 0x104a983c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns a status word from class cls_105b6a30 when param_2 is 0x62, otherwise returns
 *   0.
 * summary:
 *   The function checks if param_2 equals 0x62. If so, it calls
 *   construct_object_with_vtable (identified as a constructor/destructor body for
 *   cls_105b6a30) with arguments (0, 0x62, 3, 1, 0) and returns the result. Otherwise, it
 *   returns 0. The specific meaning of the 0x62 command and the returned value is not
 *   determinable from the provided context.
 * @end */
uint exif_mn_tag_factory_create_tag_006x(uint32_t param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  
  uVar1 = 0;
  if (param_2 == 0x62) {
    uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),0x62,3,1,0);
    uVar1 = (uint)uVar2;
  }
  return uVar1;
}

/* @k10d dispatch_event_to_class_constructor_104a9860 @ 0x104a9860
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Maps a 16-bit event code to a pair of parameters and invokes a class
 *   constructor/destructor routine.
 * summary:
 *   The function switches on param_2 (values 0x200-0x20f) to select a specific 16-bit code
 *   and two additional parameters (uVar4, uVar5). It then calls
 *   construct_object_with_vtable, which is identified as the constructor/destructor body of
 *   class cls_105b6a30, passing the selected code and parameters. The return value of the
 *   callee is returned to the caller. The specific meaning of the event codes and the class
 *   role are not determinable from the pseudocode alone.
 * @end */
uint exif_mn_tag_factory_create_tag_020x(uint32_t param_1,uint32_t param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar3;
  uint16_t uVar4;
  uint32_t uVar5;
  
  uVar1 = 0;
  switch(param_2) {
  case 0x200:
    uVar3 = 0x200;
    goto LAB_104a9884;
  case 0x201:
    uVar3 = 0x201;
    goto LAB_104a9884;
  case 0x202:
    uVar3 = 0x202;
    goto LAB_104a9884;
  case 0x203:
    uVar3 = 0x203;
    uVar4 = 8;
    uVar5 = 9;
    break;
  case 0x204:
    uVar3 = 0x204;
    uVar4 = 8;
    uVar5 = 9;
    break;
  case 0x205:
    uVar3 = 0x205;
    uVar4 = 7;
    uVar5 = 0x17;
    break;
  case 0x206:
    uVar3 = 0x206;
    goto LAB_104a98cc;
  case 0x207:
    uVar3 = 0x207;
    uVar4 = 7;
    uVar5 = 0x45;
    break;
  case 0x208:
    uVar3 = 0x208;
    uVar4 = 7;
    uVar5 = 0x1b;
    break;
  case 0x209:
    uVar3 = 0x209;
    goto LAB_104a98cc;
  case 0x20a:
    uVar3 = 0x20a;
    goto LAB_104a98cc;
  case 0x20b:
    uVar3 = 0x20b;
LAB_104a98cc:
    uVar4 = 7;
    uVar5 = 0x10;
    break;
  default:
    goto LAB_104a9928;
  case 0x20d:
    uVar3 = 0x20d;
    goto LAB_104a9884;
  case 0x20e:
    uVar3 = 0x20e;
    goto LAB_104a9884;
  case 0x20f:
    uVar3 = 0x20f;
LAB_104a9884:
    uVar4 = 3;
    uVar5 = 4;
  }
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar3,uVar4,uVar5,0);
  uVar1 = (uint)uVar2;
LAB_104a9928:
  return uVar1;
}

/* @k10d dispatch_event_to_class_constructor_104a992e @ 0x104a992e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Maps a 16-bit event code (0x210-0x21f) to constructor arguments and invokes a class
 *   constructor.
 * summary:
 *   The function switches on param_2 to select a specific event ID and two additional
 *   parameters (uVar4, uVar5). It then calls construct_object_with_vtable, which is the
 *   constructor/destructor body of class cls_105b6a30, passing the event ID and parameters.
 *   The return value of the callee is returned to the caller. The specific meaning of the
 *   event codes and the class role are not determinable from the pseudocode alone.
 * @end */
uint exif_mn_tag_factory_create_tag_021x(uint32_t param_1,uint32_t param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar3;
  uint16_t uVar4;
  uint32_t uVar5;
  
  uVar1 = 0;
  switch(param_2) {
  case 0x210:
    uVar3 = 0x210;
    goto LAB_104a9952;
  case 0x211:
    uVar3 = 0x211;
    goto LAB_104a9952;
  case 0x212:
    uVar3 = 0x212;
    goto LAB_104a9952;
  case 0x213:
    uVar3 = 0x213;
    goto LAB_104a9952;
  case 0x214:
    uVar3 = 0x214;
    goto LAB_104a9952;
  case 0x215:
    uVar3 = 0x215;
    uVar4 = 4;
    uVar5 = 5;
    break;
  case 0x216:
    uVar3 = 0x216;
    uVar4 = 7;
    uVar5 = 6;
    break;
  case 0x217:
    uVar3 = 0x217;
    goto LAB_104a9952;
  case 0x218:
    uVar3 = 0x218;
    uVar4 = 3;
    uVar5 = 3;
    break;
  case 0x219:
    uVar3 = 0x219;
LAB_104a9952:
    uVar4 = 3;
    uVar5 = 4;
    break;
  case 0x21a:
    uVar3 = 0x21a;
    uVar4 = 7;
    uVar5 = 0x26;
    break;
  case 0x21b:
    uVar3 = 0x21b;
    uVar4 = 7;
    uVar5 = 0x28;
    break;
  case 0x21c:
    uVar3 = 0x21c;
    uVar4 = 7;
    uVar5 = 0x12;
    break;
  case 0x21d:
    uVar3 = 0x21d;
    uVar4 = 7;
    uVar5 = 0x12;
    break;
  case 0x21e:
    uVar3 = 0x21e;
    uVar4 = 7;
    uVar5 = 8;
    break;
  case 0x21f:
    uVar3 = 0x21f;
    uVar4 = 7;
    uVar5 = 0xc;
    break;
  default:
    goto LAB_104a9a0e;
  }
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar3,uVar4,uVar5,0);
  uVar1 = (uint)uVar2;
LAB_104a9a0e:
  return uVar1;
}

/* @k10d dispatch_class_constructor_by_id_104a9a14 @ 0x104a9a14
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Selects a size and ID for one of five variants and invokes the cls_105b6a30
 *   constructor.
 * summary:
 *   Switches on param_2 (0x220-0x224) to set a local ID and a size value (0x8a, 0x12, 0xc6,
 *   8, or a computed value from return_constant_0x33). It then calls
 *   construct_object_with_vtable, the verified constructor/destructor body of class
 *   cls_105b6a30, passing the selected ID, a constant 7, the size, and a zeroed stack
 *   variable. Returns the result of the constructor call.
 * @end */
uint32_t exif_mn_tag_factory_create_tag_022x(uint32_t param_1,int param_2)

{
  uint32_t uVar1;   /* holds exif_tag_entry_new\'s pointer */
  int iVar2;
  uint32_t *puVar3;
  /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_14[1];
    uint8_t pad_0_[7];
    uint8_t uStack_9;
  } frame_;
  puVar3 = (uint32_t *)frame_.auStack_14;
  if (param_2 == 0x220) {
    iVar2 = return_constant_0x33((uint32_t)(&frame_.uStack_9));
    uVar1 = 0x220;
    iVar2 = iVar2 + 2;
  }
  else if (param_2 == 0x221) {
    uVar1 = 0x221;
    iVar2 = 0x8a;
    puVar3 = (uint32_t *)frame_.auStack_14;
  }
  else if (param_2 == 0x222) {
    uVar1 = 0x222;
    iVar2 = 0x12;
    puVar3 = (uint32_t *)frame_.auStack_14;
  }
  else if (param_2 == 0x223) {
    uVar1 = 0x223;
    iVar2 = 0xc6;
    puVar3 = (uint32_t *)frame_.auStack_14;
  }
  else {
    if (param_2 != 0x224) {
      return 0;
    }
    uVar1 = 0x224;
    iVar2 = 8;
    puVar3 = (uint32_t *)frame_.auStack_14;
  }
  *puVar3 = 0;
  uVar1 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar1,7,iVar2,*puVar3);
  return uVar1;
}

/* @k10d query_class_105b6a30_status @ 0x104a9a9a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns a status value from a class_105b6a30 instance when a specific condition is met.
 * summary:
 *   The function checks if param_2 equals 0x3ff. If true, it calls
 *   construct_object_with_vtable (identified as a constructor/destructor body for class
 *   cls_105b6a30) with specific arguments (0x0, 0x3ff, 7, 0x20, 0) and returns the result.
 *   Otherwise, it returns 0. The caller is a virtual method slot 4 of class cls_105b6ac8.
 * @end */
uint exif_mn_tag_factory_create_tag_03ff(uint32_t param_1,int param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  
  uVar1 = 0;
  if (param_2 == 0x3ff) {
    uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),0x3ff,7,0x20,0);
    uVar1 = (uint)uVar2;
  }
  return uVar1;
}

/* @k10d dispatch_class_105b6a30_ctor @ 0x104a9ac2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Selects and invokes the constructor of class cls_105b6a30 based on a type code (0x404
 *   or 0x405).
 * summary:
 *   Checks param_2 for values 0x404 or 0x405. If 0x404, it sets a size of 4 and passes the
 *   4-byte value at param_1+4 to the callee. If 0x405, it sets a size of 8 and passes the
 *   4-byte value at param_1+8. It calls construct_object_with_vtable (constructor of
 *   cls_105b6a30) with these parameters and returns the result. Returns 0 for other codes.
 * @end */
uint exif_mn_tag_factory_create_tag_040x(int param_1,int param_2)

{
  uint32_t uVar1;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar2;
  int iVar3;
  
  if (param_2 == 0x404) {
    uVar2 = 0x404;
    iVar3 = 4;
  }
  else {
    if (param_2 != 0x405) {
      return 0;
    }
    iVar3 = 8;
    uVar2 = 0x405;
  }
  uVar1 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar2,7,*(uint32_t *)(iVar3 + param_1),0);
  return (uint)uVar1;
}

/* @k10d cls_105b6ac8_new @ 0x104a9b00
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105b6ac8; returns param_1)
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b6ac8 (vtable 0x105b6ac8, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105b6ac8; returns param_1
 * @end */
cls_105b6a50 * exif_mn_tag_factory_new(cls_105b6ac8 *param_1)

{
  if ((param_1 != (cls_105b6ac8 *)0x0) ||
     (param_1 = (cls_105b6ac8 *)heap_alloc((void *)0xc), param_1 != (cls_105b6ac8 *)0x0)) {
    exif_tag_factory_base_new((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50));
    param_1->field_0x0 = (uintptr_t)((void *)0x105b6ac8/*ROM*/);
    param_1->field_0x4 = (uintptr_t)((void *)0x0);
    param_1->field_0x8 = (uintptr_t)((void *)0x0);
  }
  return (param_1 != (cls_105b6ac8 *)0x0) ? &param_1->base_105b6a50 : (cls_105b6a50 *)0x0;
}

/* @k10d cls_105b6ac8_delete @ 0x104a9b3e
 * name: verified (structural evidence: stores vtable 0x105b6ac8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 207_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b6ac8 (vtable 0x105b6ac8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b6ac8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_mn_tag_factory_delete(cls_105b6ac8 *param_1,uint param_2)

{
  if (param_1 != (cls_105b6ac8 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b6ac8/*ROM*/);
    exif_tag_factory_base_delete((ExifTagFactoryBase *)(uintptr_t)(&param_1->base_105b6a50),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
