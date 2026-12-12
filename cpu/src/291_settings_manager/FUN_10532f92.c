/* @k10d FUN_10532f92 @ 0x10532f92
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 291_settings_manager (address-natural: after FUN_10532f34 0x10532f34)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x10532fa4) overlaps instruction at (ram,0x10532fa2)
    */

uint32_t FUN_10532f92(uint32_t param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0x170c) {
    uVar1 = 0x2c;
  }
  else {
    uVar1 = 0xffffffff;
    if (param_2 < 0x170d) {
      if (param_2 == 0xf3c) {
        uVar1 = 0x15;
      }
      else if (param_2 < 0xf3d) {
        if (param_2 == 0xc3a) {
          uVar1 = 10;
        }
        else if (param_2 < 0xc3b) {
          if (param_2 == 0xadc) {
            uVar1 = 4;
          }
          else if (param_2 < 0xadd) {
            if (param_2 == 0x9c4) {
              uVar1 = 0;
            }
            else if (param_2 == 0xa28) {
              uVar1 = 1;
            }
            else if (param_2 == 0xa46) {
              uVar1 = 2;
            }
            else if (param_2 == 0xa8c) {
              uVar1 = 3;
            }
          }
          else if (param_2 == 0xb7c) {
            uVar1 = 7;
          }
          else if (param_2 < 0xb7d) {
            if (param_2 == 0xaf0) {
              uVar1 = 5;
            }
            else if (param_2 == 0xb54) {
              uVar1 = 6;
            }
          }
          else if (param_2 == 3000) {
            uVar1 = 8;
          }
          else if (param_2 == 0xc1c) {
            uVar1 = 9;
          }
        }
        else if (param_2 == 0xdac) {
          uVar1 = 0xf;
        }
        else if (param_2 < 0xdad) {
          if (param_2 == 0xc80) {
            uVar1 = 0xb;
          }
          else if (param_2 == 0xce4) {
            uVar1 = 0xc;
          }
          else if (param_2 == 0xd02) {
            uVar1 = 0xd;
          }
          else if (param_2 == 0xd48) {
            uVar1 = 0xe;
          }
        }
        else if (param_2 == 0xe74) {
          uVar1 = 0x12;
        }
        else if (param_2 < 0xe75) {
          if (param_2 == 0xdf2) {
            uVar1 = 0x10;
          }
          else if (param_2 == 0xe10) {
            uVar1 = 0x11;
          }
        }
        else if (param_2 == 0xed8) {
          uVar1 = 0x13;
        }
        else if (param_2 == 0xf0a) {
          uVar1 = 0x14;
        }
      }
      else if (param_2 == 0x12c0) {
        uVar1 = 0x20;
      }
      else if (param_2 < 0x12c1) {
        if (param_2 == 0x10cc) {
          uVar1 = 0x1a;
        }
        else if (param_2 < 0x10cd) {
          if (param_2 == 4000) {
            uVar1 = 0x16;
          }
          else if (param_2 == 0x1004) {
            uVar1 = 0x17;
          }
          else if (param_2 == 0x104a) {
            uVar1 = 0x18;
          }
          else if (param_2 == 0x1068) {
            uVar1 = 0x19;
          }
        }
        else if (param_2 == 0x11c6) {
          uVar1 = 0x1d;
        }
        else if (param_2 < 0x11c7) {
          if (param_2 == 0x1130) {
            uVar1 = 0x1b;
          }
          else if (param_2 == 0x1194) {
            uVar1 = 0x1c;
          }
        }
        else if (param_2 == 0x11f8) {
          uVar1 = 0x1e;
        }
        else if (param_2 == 0x125c) {
          uVar1 = 0x1f;
        }
      }
      else if (param_2 == 0x1518) {
        uVar1 = 0x26;
      }
      else if (param_2 < 0x1519) {
        if (param_2 == 0x13ec) {
          uVar1 = 0x23;
        }
        else if (param_2 < 0x13ed) {
          if (param_2 == 0x1324) {
            uVar1 = 0x21;
          }
          else if (param_2 == 5000) {
            uVar1 = 0x22;
          }
        }
        else if (param_2 == 0x1450) {
          uVar1 = 0x24;
        }
        else if (param_2 == 0x14b4) {
          uVar1 = 0x25;
        }
      }
      else if (param_2 == 0x15e0) {
        uVar1 = 0x29;
      }
      else if (param_2 < 0x15e1) {
        if (param_2 == 0x157c) {
          uVar1 = 0x27;
        }
        else if (param_2 == 0x15b8) {
          uVar1 = 0x28;
        }
      }
      else if (param_2 == 0x1644) {
        uVar1 = 0x2a;
      }
      else if (param_2 == 0x16a8) {
        uVar1 = 0x2b;
      }
    }
    else if (param_2 == 0x1edc) {
      uVar1 = 0x42;
    }
    else if (param_2 < 0x1edd) {
      if (param_2 == 0x1af4) {
        uVar1 = 0x37;
      }
      else if (param_2 < 0x1af5) {
        if (param_2 == 0x189c) {
          uVar1 = 0x31;
        }
        else if (param_2 < 0x189d) {
          if (param_2 == 6000) {
            uVar1 = 0x2d;
          }
          else if (param_2 == 0x17d4) {
            uVar1 = 0x2e;
          }
          else if (param_2 == 0x1838) {
            uVar1 = 0x2f;
          }
          else if (param_2 == 0x186a) {
            uVar1 = 0x30;
          }
        }
        else if (param_2 == 0x19c8) {
          uVar1 = 0x34;
        }
        else if (param_2 < 0x19c9) {
          if (param_2 == 0x1900) {
            uVar1 = 0x32;
          }
          else if (param_2 == 0x1964) {
            uVar1 = 0x33;
          }
        }
        else if (param_2 == 0x1a2c) {
          uVar1 = 0x35;
        }
        else if (param_2 == 0x1a90) {
          uVar1 = 0x36;
        }
      }
      else if (param_2 == 0x1c84) {
        uVar1 = 0x3c;
      }
      else if (param_2 < 0x1c85) {
        if (param_2 == 7000) {
          uVar1 = 0x38;
        }
        else if (param_2 == 0x1bbc) {
          uVar1 = 0x39;
        }
        else if (param_2 == 0x1be4) {
          uVar1 = 0x3a;
        }
        else if (param_2 == 0x1c20) {
          uVar1 = 0x3b;
        }
      }
      else if (param_2 == 0x1db0) {
        uVar1 = 0x3f;
      }
      else if (param_2 < 0x1db1) {
        if (param_2 == 0x1ce8) {
          uVar1 = 0x3d;
        }
        else if (param_2 == 0x1d4c) {
          uVar1 = 0x3e;
        }
      }
      else if (param_2 == 0x1e14) {
        uVar1 = 0x40;
      }
      else if (param_2 == 0x1e78) {
        uVar1 = 0x41;
      }
    }
    else if (param_2 == 0x22c4) {
      uVar1 = 0x4d;
    }
    else if (param_2 < 0x22c5) {
      if (param_2 == 0x208a) {
        uVar1 = 0x47;
      }
      else if (param_2 < 0x208b) {
        if (param_2 == 8000) {
          uVar1 = 0x43;
        }
        else if (param_2 == 0x1fa4) {
          uVar1 = 0x44;
        }
        else if (param_2 == 0x2008) {
          uVar1 = 0x45;
        }
        else if (param_2 == 0x206c) {
          uVar1 = 0x46;
        }
      }
      else if (param_2 == 0x2198) {
        uVar1 = 0x4a;
      }
      else if (param_2 < 0x2199) {
        if (param_2 == 0x20d0) {
          uVar1 = 0x48;
        }
        else if (param_2 == 0x2134) {
          uVar1 = 0x49;
        }
      }
      else if (param_2 == 0x21fc) {
        uVar1 = 0x4b;
      }
      else if (param_2 == 0x2260) {
        uVar1 = 0x4c;
      }
    }
    else if (param_2 == 0x251c) {
      uVar1 = 0x53;
    }
    else if (param_2 < 0x251d) {
      if (param_2 == 0x23f0) {
        uVar1 = 0x50;
      }
      else if (param_2 < 0x23f1) {
        if (param_2 == 9000) {
          uVar1 = 0x4e;
        }
        else if (param_2 == 0x238c) {
          uVar1 = 0x4f;
        }
      }
      else if (param_2 == 0x2454) {
        uVar1 = 0x51;
      }
      else if (param_2 == 0x24b8) {
        uVar1 = 0x52;
      }
    }
    else if (param_2 == 0x2648) {
      uVar1 = 0x56;
    }
    else if (param_2 < 0x2649) {
      if (param_2 == 0x2580) {
        uVar1 = 0x54;
      }
      else if (param_2 == 0x25e4) {
        uVar1 = 0x55;
      }
    }
    else if (param_2 == 0x26ac) {
      uVar1 = 0x57;
    }
    else if (param_2 == 10000) {
      uVar1 = 0x58;
    }
  }
  return uVar1;
}
