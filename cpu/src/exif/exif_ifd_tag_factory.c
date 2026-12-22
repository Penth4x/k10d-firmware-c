#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "exif_subifd_tag_entry.h"
#include "exif_tag_entry.h"
#include "exif_tag_factory_base.h"
#include "exif_ifd_tag_factory.h"
#include "exif_sr_meta_ops.h"

/* @k10d get_or_init_sram_object_104a7cf2 @ 0x104a7cf2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
ExifIfdTagFactory * exif_ifd_tag_factory_get_instance(void)

{
  if (iRam80049074 == 0) {
    iRam80049074 = 1;
    exif_ifd_tag_factory_new((ExifIfdTagFactory *)0x8004906c/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800105d8/*SDRAM*/);
  }
  return (ExifIfdTagFactory *)0x8004906c/*SDRAM*/;
}

/* @k10d return_one_stub_104a7d2a @ 0x104a7d2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_ifd_tag_factory_is_ready(void)

{
  return 1;
}

/* @k10d dispatch_virtual_slot_three_104a7d2e @ 0x104a7d2e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Calls virtual slots 5 and 6 of the object and branches to one of three helper functions
 *   based on their return values.
 * summary:
 *   This function is virtual method slot 3 of class cls_105b69b0. It first invokes virtual
 *   slot 5 (offset 0x2c) on the object. If that returns zero, it invokes virtual slot 6
 *   (offset 0x34) with param_2. Depending on the return value of slot 6, it calls either
 *   construct_cls_105fa778_object or construct_object_with_vtable. If slot 5 returns non-
 *   zero, it calls construct_cls_105b6d0c. All three callees are identified as
 *   constructor/destructor bodies for different classes, suggesting this function manages
 *   object lifecycle or state transitions based on internal object state.
 * @end */
void exif_ifd_tag_factory_create_tag_raw(ExifIfdTagFactory *self,uint32_t param_2,uint32_t param_3,int param_4,
                 uint32_t param_5)

{
  int iVar1;
  uint32_t *puVar2;
  uint32_t auStack_1c[1];
  
  puVar2 = (uint32_t *)auStack_1c;
  iVar1 = (((vtbl_entry*)(self->base.vtable))[5].fn)
                    ((int)self + (int)((vtbl_entry*)(self->base.vtable))[5].adj,param_2,param_3,param_4);
  if (iVar1 == 0) {
    iVar1 = (((vtbl_entry*)(self->base.vtable))[6].fn)
                      ((int)self + (int)((vtbl_entry*)(self->base.vtable))[6].adj,param_2
                      );
    if (iVar1 == 0) {
      *puVar2 = param_5;
      exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),(short)param_2,(short)param_3,param_4,*puVar2);
    }
    else {
      *puVar2 = param_5;
      construct_cls_105fa778_object(0,param_2,param_3,param_4);
    }
  }
  else {
    *puVar2 = param_5;
    exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)(uintptr_t)(0),param_2,param_3,param_4,*puVar2);
  }
  return;
}

/* @k10d dispatch_by_param_range @ 0x104a7dac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
uint32_t exif_ifd_tag_factory_create_tag(ExifIfdTagFactory *self,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_2 < 0x1000) {
    uVar1 = exif_ifd_tag_factory_create_interop_tag(self,param_2);
  }
  else if ((param_2 < 0x8000) || (0x8fff < param_2)) {
    if ((param_2 < 0x9000) || (0x9fff < param_2)) {
      if ((0x9fff < param_2) && (param_2 < 0xb000)) {
        uVar1 = exif_ifd_tag_factory_create_tag_axxx(self,param_2);
      }
    }
    else {
      uVar1 = exif_ifd_tag_factory_create_tag_9xxx(self,param_2);
    }
  }
  else {
    uVar1 = exif_ifd_tag_factory_create_tag_8xxx(self,param_2);
  }
  return uVar1;
}

/* @k10d FUN_104a7e04 @ 0x104a7e04
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 206_settings_registry (address-natural: after dispatch_by_param_range 0x104a7dac)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool exif_ifd_tag_factory_is_subifd_tag(ExifIfdTagFactory *self,int param_2)

{
  return param_2 == 0xa005;
}

/* @k10d FUN_104a7e12 @ 0x104a7e12
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 206_settings_registry (address-natural: after dispatch_by_param_range 0x104a7dac)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool exif_ifd_tag_factory_is_makernote_tag(ExifIfdTagFactory *self,int param_2)

{
  return param_2 == 0x927c;
}

/* @k10d FUN_104a7e20 @ 0x104a7e20
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 206_settings_registry (address-natural: after FUN_104a7e12 0x104a7e12)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_ifd_tag_factory_get_subifd_id(ExifIfdTagFactory *self,int param_2)

{
  uint32_t uVar1;
  
  uVar1 = 2;
  if (param_2 != 0xa005) {
    uVar1 = 0xffffffff;
  }
  return uVar1;
}

/* @k10d handle_message_0xa005_104a7e30 @ 0x104a7e30
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Checks if param_2 equals 0xa005 and, if so, stores param_3 at offset 4 of param_1.
 * summary:
 *   The function performs a simple comparison of the integer parameter param_2 against the
 *   constant 0xa005. If the values match, it writes the pointer param_3 to the memory
 *   location at offset 4 of the object pointed to by param_1. It returns true if the
 *   message ID matches, false otherwise. No other side effects or callees are present.
 * @end */
bool exif_ifd_tag_factory_set_subifd_factory(ExifIfdTagFactory *self,int param_2,void *param_3)

{
  if (param_2 == 0xa005) {
    self->interop_factory = param_3;
  }
  return param_2 == 0xa005;
}

/* @k10d FUN_104a7e44 @ 0x104a7e44
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 206_settings_registry (address-natural: after handle_message_0xa005_104a7e30 0x104a7e30)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t exif_ifd_tag_factory_get_subifd_factory(ExifIfdTagFactory *self,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0xa005) {
    uVar1 = (uint32_t)(uintptr_t)self->interop_factory;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

/* @k10d dispatch_class_constructor_by_id_104a7e56 @ 0x104a7e56
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Selects and invokes a constructor of class cls_105b6a30 based on a small integer
 *   selector.
 * summary:
 *   The function branches on param_2. If param_2 is 1, it calls
 *   construct_object_with_vtable (the constructor/destructor body of cls_105b6a30) with
 *   arguments (0, 1, 2, 4, 0). If param_2 is 2, it calls the same function with arguments
 *   (0, 2, 7, 4, 0). Otherwise, it returns 0. The return value is the 16-bit result from
 *   the callee, zero-extended.
 * @end */
uint exif_ifd_tag_factory_create_interop_tag(ExifIfdTagFactory *self,int param_2)

{
  uint uVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  
  uVar1 = 0;
  if (param_2 == 1) {
    uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),1,2,4,0);
    uVar1 = (uint)uVar2;
  }
  else if (param_2 == 2) {
    uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),2,7,4,0);
    uVar1 = (uint)uVar2;
  }
  return uVar1;
}

/* @k10d dispatch_event_by_code_104a7e90 @ 0x104a7e90
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Maps a 16-bit event code to a type/size pair and forwards it to a class constructor.
 * summary:
 *   Validates param_2 against a set of specific 16-bit codes (0x8822, 0x829a, 0x829d,
 *   0x8824, 0x8827, 0x8828). For each valid code, it sets a corresponding type identifier
 *   and size/flag values, then calls construct_object_with_vtable (constructor of
 *   cls_105b6a30) with these parameters. Returns 0 for unrecognized codes. The specific
 *   meaning of the codes and the cls_105b6a30 class is not determinable from the pseudocode
 *   alone.
 * @end */
uint exif_ifd_tag_factory_create_tag_8xxx(ExifIfdTagFactory *self,int param_2)

{
  uint32_t uVar1;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar2;
  uint16_t uVar3;
  uint32_t uVar4;
  
  if (param_2 == 0x8822) {
    uVar2 = 0x8822;
    uVar3 = 3;
  }
  else if (param_2 < 0x8823) {
    if (param_2 == 0x829a) {
      uVar2 = 0x829a;
      uVar3 = 5;
    }
    else {
      if (param_2 != 0x829d) {
        return 0;
      }
      uVar2 = 0x829d;
      uVar3 = 5;
    }
  }
  else {
    if (param_2 == 0x8824) {
      uVar2 = 0x8824;
      uVar3 = 2;
      uVar4 = 0;
      goto LAB_104a7f0e;
    }
    if (param_2 != 0x8827) {
      if (param_2 != 0x8828) {
        return 0;
      }
      uVar2 = 0x8828;
      uVar3 = 7;
      uVar4 = 0;
      goto LAB_104a7f0e;
    }
    uVar2 = 0x8827;
    uVar3 = 3;
  }
  uVar4 = 1;
LAB_104a7f0e:
  uVar1 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar2,uVar3,uVar4,0);
  return (uint)uVar1;
}

/* @k10d dispatch_event_to_object_ctor_104a7f1c @ 0x104a7f1c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Maps a 16-bit event code to parameters and invokes a class constructor.
 * summary:
 *   The function validates an input event code (param_2) against a set of known values
 *   (e.g., 0x9000, 0x9206, 0x927c). For most valid codes, it sets local variables (uVar3,
 *   uVar4, uVar5) and calls construct_object_with_vtable, which is the constructor for
 *   class cls_105b6a30. For code 0x927c, it directly calls construct_cls_105fa778_object,
 *   the constructor for class cls_105fa778. It returns 0 for unrecognized codes.
 * @end */
/* WARNING: Instruction at (ram,0x104a7f30) overlaps instruction at (ram,0x104a7f2e)
    */

uint exif_ifd_tag_factory_create_tag_9xxx(ExifIfdTagFactory *self,int param_2)

{
  int iVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar3;
  uint16_t uVar4;
  uint32_t uVar5;
  
  if (param_2 == 0x9206) {
    uVar3 = 0x9206;
code_r0x104a8174:
    uVar4 = 5;
  }
  else {
    if (param_2 < 0x9207) {
      if (param_2 == 0x9102) {
        uVar3 = 0x9102;
      }
      else {
        if (param_2 < 0x9103) {
          if (param_2 == 0x9000) {
            uVar3 = 0x9000;
            uVar4 = 7;
            uVar5 = 4;
          }
          else if (param_2 == 0x9003) {
            uVar3 = 0x9003;
            uVar4 = 2;
            uVar5 = 0x14;
          }
          else if (param_2 == 0x9004) {
            uVar3 = 0x9004;
            uVar4 = 2;
            uVar5 = 0x14;
          }
          else {
            if (param_2 != 0x9101) {
              return 0;
            }
            uVar3 = 0x9101;
            uVar4 = 7;
            uVar5 = 4;
          }
          goto code_r0x104a81d0;
        }
        if (param_2 == 0x9203) {
          uVar3 = 0x9203;
code_r0x104a8130:
          uVar4 = 10;
          goto code_r0x104a8102;
        }
        if (param_2 < 0x9204) {
          if (param_2 == 0x9201) {
            uVar3 = 0x9201;
            goto code_r0x104a8130;
          }
          if (param_2 != 0x9202) {
            return 0;
          }
          uVar3 = 0x9202;
        }
        else {
          if (param_2 == 0x9204) {
            uVar3 = 0x9204;
            goto code_r0x104a8130;
          }
          if (param_2 != 0x9205) {
            return 0;
          }
          uVar3 = 0x9205;
        }
      }
      goto code_r0x104a8174;
    }
    if (param_2 == 0x9214) {
      uVar3 = 0x9214;
      uVar4 = 3;
      uVar5 = 2;
      goto code_r0x104a81d0;
    }
    if (0x9214 < param_2) {
      if (param_2 == 0x9290) {
        uVar3 = 0x9290;
code_r0x104a81cc:
        uVar4 = 2;
      }
      else {
        if (0x9290 < param_2) {
          if (param_2 == 0x9291) {
            uVar3 = 0x9291;
          }
          else {
            if (param_2 != 0x9292) {
              return 0;
            }
            uVar3 = 0x9292;
          }
          goto code_r0x104a81cc;
        }
        if (param_2 == 0x927c) {
          iVar1 = construct_cls_105fa778_object(0,0x927c,7,0);
          return iVar1;
        }
        if (param_2 != 0x9286) {
          return 0;
        }
        uVar3 = 0x9286;
        uVar4 = 7;
      }
      uVar5 = 0;
      goto code_r0x104a81d0;
    }
    if (param_2 == 0x9207) {
      uVar3 = 0x9207;
    }
    else if (param_2 == 0x9208) {
      uVar3 = 0x9208;
    }
    else {
      if (param_2 != 0x9209) {
        if (param_2 != 0x920a) {
          return 0;
        }
        uVar3 = 0x920a;
        goto code_r0x104a8174;
      }
      uVar3 = 0x9209;
    }
    uVar4 = 3;
  }
code_r0x104a8102:
  uVar5 = 1;
code_r0x104a81d0:
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar3,uVar4,uVar5,0);
  return (uint)uVar2;
}

/* @k10d dispatch_event_to_object_ctor_104a81de @ 0x104a81de
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Maps an event code to parameters and invokes a class constructor.
 * summary:
 *   The function validates an event code (param_2) against a large set of constants
 *   (0xa000-0xa500). For valid codes, it sets up parameters (uVar3, uVar4, uVar5) and calls
 *   construct_object_with_vtable, which is the constructor for class cls_105b6a30. For code
 *   0xa005, it calls construct_cls_105b6d0c (constructor for cls_105b6d0c). It returns 0
 *   for invalid codes.
 * @end */
/* WARNING: Instruction at (ram,0x104a81f2) overlaps instruction at (ram,0x104a81f0)
    */

uint exif_ifd_tag_factory_create_tag_axxx(ExifIfdTagFactory *self,int param_2)

{
  int iVar1;
  uint32_t uVar2;   /* holds exif_tag_entry_new\'s pointer */
  uint16_t uVar3;
  uint16_t uVar4;
  uint32_t uVar5;
  
  if (param_2 == 0xa301) {
    uVar3 = 0xa301;
    uVar4 = 7;
  }
  else {
    if (0xa301 < param_2) {
      if (param_2 == 0xa407) {
        uVar3 = 0xa407;
      }
      else if (param_2 < 0xa408) {
        if (param_2 == 0xa403) {
          uVar3 = 0xa403;
        }
        else if (param_2 < 0xa404) {
          if (param_2 == 0xa302) {
            uVar3 = 0xa302;
            uVar4 = 7;
            uVar5 = 8;
            goto code_r0x104a8614;
          }
          if (param_2 == 0xa401) {
            uVar3 = 0xa401;
          }
          else {
            if (param_2 != 0xa402) {
              return 0;
            }
            uVar3 = 0xa402;
          }
        }
        else {
          if (param_2 == 0xa404) {
            uVar3 = 0xa404;
            goto code_r0x104a860a;
          }
          if (param_2 == 0xa405) {
            uVar3 = 0xa405;
          }
          else {
            if (param_2 != 0xa406) {
              return 0;
            }
            uVar3 = 0xa406;
          }
        }
      }
      else {
        if (param_2 == 0xa40b) {
          uVar3 = 0xa40b;
          uVar4 = 7;
          uVar5 = 0;
          goto code_r0x104a8614;
        }
        if (param_2 < 0xa40c) {
          if (param_2 == 0xa408) {
            uVar3 = 0xa408;
          }
          else if (param_2 == 0xa409) {
            uVar3 = 0xa409;
          }
          else {
            if (param_2 != 0xa40a) {
              return 0;
            }
            uVar3 = 0xa40a;
          }
        }
        else {
          if (param_2 != 0xa40c) {
            if (param_2 == 0xa420) {
              uVar3 = 0xa420;
              uVar4 = 2;
              uVar5 = 0x21;
              goto code_r0x104a8614;
            }
            if (param_2 != 0xa500) {
              return 0;
            }
            uVar3 = 0xa500;
            goto code_r0x104a860a;
          }
          uVar3 = 0xa40c;
        }
      }
      goto code_r0x104a85e6;
    }
    if (param_2 == 0xa20c) {
      uVar3 = 0xa20c;
      uVar4 = 7;
      uVar5 = 0;
      goto code_r0x104a8614;
    }
    if (param_2 < 0xa20d) {
      if (param_2 == 0xa003) {
        uVar3 = 0xa003;
        uVar4 = 4;
      }
      else {
        if (0xa003 < param_2) {
          if (param_2 == 0xa004) {
            uVar3 = 0xa004;
            uVar4 = 2;
            uVar5 = 0xd;
            goto code_r0x104a8614;
          }
          if (param_2 == 0xa005) {
            iVar1 = (uintptr_t)exif_subifd_tag_entry_new((ExifSubIfdTagEntry *)(uintptr_t)(0),0xa005,4,1,0);
            return iVar1;
          }
          if (param_2 != 0xa20b) {
            return 0;
          }
          uVar3 = 0xa20b;
          goto code_r0x104a860a;
        }
        if (param_2 == 0xa000) {
          uVar3 = 0xa000;
          uVar4 = 7;
          uVar5 = 4;
          goto code_r0x104a8614;
        }
        if (param_2 == 0xa001) {
          uVar3 = 0xa001;
          goto code_r0x104a85e6;
        }
        if (param_2 != 0xa002) {
          return 0;
        }
        uVar3 = 0xa002;
        uVar4 = 4;
      }
    }
    else {
      if (param_2 == 0xa214) {
        uVar3 = 0xa214;
        uVar4 = 3;
        uVar5 = 2;
        goto code_r0x104a8614;
      }
      if (param_2 < 0xa215) {
        if (param_2 == 0xa20e) {
          uVar3 = 0xa20e;
        }
        else {
          if (param_2 != 0xa20f) {
            if (param_2 != 0xa210) {
              return 0;
            }
            uVar3 = 0xa210;
            goto code_r0x104a85e6;
          }
          uVar3 = 0xa20f;
        }
      }
      else {
        if (param_2 != 0xa215) {
          if (param_2 != 0xa217) {
            if (param_2 != 0xa300) {
              return 0;
            }
            uVar3 = 0xa300;
            uVar4 = 7;
            goto code_r0x104a8460;
          }
          uVar3 = 0xa217;
code_r0x104a85e6:
          uVar4 = 3;
          goto code_r0x104a8460;
        }
        uVar3 = 0xa215;
      }
code_r0x104a860a:
      uVar4 = 5;
    }
  }
code_r0x104a8460:
  uVar5 = 1;
code_r0x104a8614:
  uVar2 = (uint32_t)exif_tag_entry_new((ExifTagEntry *)(uintptr_t)((uint16_t *)0x0),uVar3,uVar4,uVar5,0);
  return (uint)uVar2;
}

/* @k10d cls_105b69b0_new @ 0x104a8622
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105b69b0; returns param_1)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b69b0 (vtable 0x105b69b0, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105b69b0; returns param_1
 * @end */
ExifIfdTagFactory * exif_ifd_tag_factory_new(ExifIfdTagFactory *self)

{
  if ((self != (ExifIfdTagFactory *)0x0) ||
     (self = (ExifIfdTagFactory *)heap_alloc((void *)8), self != (ExifIfdTagFactory *)0x0)) {
    exif_tag_factory_base_new(&self->base);
    self->base.vtable = 0x105b69b0/*ROM*/;
    self->interop_factory = (void *)0x0;
  }
  return self;
}

/* @k10d cls_105b69b0_delete @ 0x104a865c
 * name: verified (structural evidence: stores vtable 0x105b69b0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b69b0 (vtable 0x105b69b0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b69b0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void exif_ifd_tag_factory_delete(ExifIfdTagFactory *self,uint param_2)

{
  if (self != (ExifIfdTagFactory *)0x0) {
    self->base.vtable = 0x105b69b0/*ROM*/;
    exif_tag_factory_base_delete(&self->base,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
