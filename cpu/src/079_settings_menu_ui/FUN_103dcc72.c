/* @k10d FUN_103dcc72 @ 0x103dcc72
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 1440 bytes)
 * unit: 079_settings_menu_ui (address-natural: after dispatch_setup_event 0x103dc8fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103dcc72(int param_1,int param_2)

{
  uint8_t uVar1;
  int iVar2;
  
  *(int *)(param_1 + 0x18) = param_2;
  if (param_2 == 0x195005e) {
    iVar2 = 0x22;
    uVar1 = (*(volatile uint32_t *)0x105967bc);
  }
  else if (param_2 == 0x195005f) {
    iVar2 = 0x22;
    uVar1 = (*(volatile uint32_t *)0x105967bd);
  }
  else if (param_2 == 0x1950066) {
    uVar1 = 0;
    iVar2 = 0x20;
  }
  else if (param_2 == 0x1950068) {
    uVar1 = 1;
    iVar2 = 0x20;
  }
  else {
    if (param_2 == 0x1950013) {
      uVar1 = 0;
    }
    else if (param_2 == 0x1950014) {
      uVar1 = 1;
    }
    else if (param_2 == 0x1950015) {
      uVar1 = 2;
    }
    else if (param_2 == 0x1950016) {
      uVar1 = 3;
    }
    else if (param_2 == 0x1950017) {
      uVar1 = 4;
    }
    else if (param_2 == 0x1950018) {
      uVar1 = 5;
    }
    else if (param_2 == 0x1950019) {
      uVar1 = 6;
    }
    else if (param_2 == 0x195001a) {
      uVar1 = 7;
    }
    else if (param_2 == 0x195001b) {
      uVar1 = 8;
    }
    else if (param_2 == 0x195001c) {
      uVar1 = 9;
    }
    else if (param_2 == 0x195001d) {
      uVar1 = 10;
    }
    else if (param_2 == 0x195001e) {
      uVar1 = 0xb;
    }
    else if (param_2 == 0x195001f) {
      uVar1 = 0xc;
    }
    else if (param_2 == 0x1950020) {
      uVar1 = 0xd;
    }
    else if (param_2 == 0x1950021) {
      uVar1 = 0xe;
    }
    else if (param_2 == 0x1950022) {
      uVar1 = 0xf;
    }
    else if (param_2 == 0x1950023) {
      uVar1 = 0x10;
    }
    else if (param_2 == 0x1950024) {
      uVar1 = 0x11;
    }
    else if (param_2 == 0x1950025) {
      uVar1 = 0x12;
    }
    else if (param_2 == 0x1950026) {
      uVar1 = 0x13;
    }
    else if (param_2 == 0x1950027) {
      uVar1 = 0x14;
    }
    else if (param_2 == 0x1950028) {
      uVar1 = 0x15;
    }
    else {
      iVar2 = *(int *)(param_1 + 0x18);
      if (iVar2 == 0x1950029) {
        uVar1 = 0x16;
      }
      else if (iVar2 == 0x195002a) {
        uVar1 = 0x17;
      }
      else if (iVar2 == 0x195002b) {
        uVar1 = 0x18;
      }
      else if (iVar2 == 0x195002c) {
        uVar1 = 0x19;
      }
      else if (iVar2 == 0x195002d) {
        uVar1 = 0x1a;
      }
      else if (iVar2 == 0x195002e) {
        uVar1 = 0x1b;
      }
      else if (iVar2 == 0x195002f) {
        uVar1 = 0x1c;
      }
      else if (iVar2 == 0x1950030) {
        uVar1 = 0x1d;
      }
      else if (iVar2 == 0x1950031) {
        uVar1 = 0x1e;
      }
      else if (iVar2 == 0x1950032) {
        uVar1 = 0x1f;
      }
      else if (iVar2 == 0x1950033) {
        uVar1 = 0x20;
      }
      else if (iVar2 == 0x1950034) {
        uVar1 = 0x21;
      }
      else if (iVar2 == 0x1950035) {
        uVar1 = 0x22;
      }
      else if (iVar2 == 0x1950036) {
        uVar1 = 0x23;
      }
      else if (iVar2 == 0x1950037) {
        uVar1 = 0x24;
      }
      else if (iVar2 == 0x1950038) {
        uVar1 = 0x25;
      }
      else if (iVar2 == 0x1950039) {
        uVar1 = 0x26;
      }
      else if (iVar2 == 0x195003a) {
        uVar1 = 0x27;
      }
      else if (iVar2 == 0x195003b) {
        uVar1 = 0x28;
      }
      else if (iVar2 == 0x195003c) {
        uVar1 = 0x29;
      }
      else {
        if (iVar2 == 0x195003d) {
          *(uint8_t *)(param_1 + 0x24) = 0x2a;
          return;
        }
        if (iVar2 == 0x195003e) {
          uVar1 = 0x2b;
        }
        else if (iVar2 == 0x195003f) {
          uVar1 = 0x2c;
        }
        else if (iVar2 == 0x1950040) {
          uVar1 = 0x2d;
        }
        else if (iVar2 == 0x1950041) {
          uVar1 = 0x2e;
        }
        else if (iVar2 == 0x1950042) {
          uVar1 = 0x2f;
        }
        else {
          iVar2 = *(int *)(param_1 + 0x18);
          if (iVar2 == 0x1950043) {
            uVar1 = 0x30;
          }
          else if (iVar2 == 0x1950044) {
            uVar1 = 0x31;
          }
          else if (iVar2 == 0x1950045) {
            uVar1 = 0x32;
          }
          else if (iVar2 == 0x1950046) {
            uVar1 = 0x33;
          }
          else if (iVar2 == 0x1950047) {
            uVar1 = 0x34;
          }
          else if (iVar2 == 0x1950048) {
            uVar1 = 0x35;
          }
          else if (iVar2 == 0x1950049) {
            uVar1 = 0x36;
          }
          else if (iVar2 == 0x195004a) {
            uVar1 = 0x37;
          }
          else if (iVar2 == 0x195004b) {
            uVar1 = 0x38;
          }
          else if (iVar2 == 0x195004c) {
            uVar1 = 0x39;
          }
          else if (iVar2 == 0x195004d) {
            uVar1 = 0x3a;
          }
          else if (iVar2 == 0x195004e) {
            uVar1 = 0x3b;
          }
          else if (iVar2 == 0x195004f) {
            uVar1 = 0x3c;
          }
          else if (iVar2 == 0x1950050) {
            uVar1 = 0x3d;
          }
          else if (iVar2 == 0x1950051) {
            uVar1 = 0x3e;
          }
          else if (iVar2 == 0x1950052) {
            uVar1 = 0x3f;
          }
          else if (iVar2 == 0x1950053) {
            uVar1 = 0x40;
          }
          else if (iVar2 == 0x1950054) {
            uVar1 = 0x41;
          }
          else if (iVar2 == 0x1950055) {
            uVar1 = 0x42;
          }
          else if (iVar2 == 0x1950056) {
            uVar1 = 0x43;
          }
          else if (iVar2 == 0x1950057) {
            uVar1 = 0x44;
          }
          else if (iVar2 == 0x1950058) {
            uVar1 = 0x45;
          }
          else {
            if (iVar2 != 0x1950059) {
              return;
            }
            uVar1 = 0x46;
          }
        }
      }
    }
    iVar2 = 0x24;
  }
  *(uint8_t *)(iVar2 + param_1) = uVar1;
  return;
}
