/* ram_flasher.h -- the RAM-run update flasher (cpu/src/000_ram_flasher, section FLASHER). */
#ifndef RAM_FLASHER_H
#define RAM_FLASHER_H
undefined4 ramflash_8000044a(int param_1,int param_2,uint param_3);
bool ramflash_8000046e(undefined4 param_1);
undefined4 ramflash_8000048e(int param_1,int param_2,uint param_3);
void ramflash_800004da(void);
void ramflash_800004e6(undefined2 *param_1);
void ramflash_80000508(undefined2 *param_1,undefined2 param_2);
undefined4 ramflash_80000524(volatile ushort *param_1,ushort param_2);
undefined2 ramflash_800005e4(void);
void ramflash_80000610(void);
void ramflash_80000646(void);
void ramflash_8000067e(int param_1,int param_2);
undefined2 ramflash_80000872(void);
undefined2 ramflash_8000087c(void);
int ramflash_80000886(int param_1);
int ramflash_80000bdc(int param_1,undefined4 param_2,int param_3);
void ramflash_80000cae(undefined2 param_1,undefined2 param_2);
void ramflash_80000cbc(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_80000ccc(int param_1,uint param_2,uint param_3,int param_4);
void ramflash_80001518(undefined2 col, undefined2 row, undefined4 glyph, undefined4 attr, ushort colour);
void ramflash_80001540(const char *s, undefined4 attr, undefined4 colour);
void ramflash_8000156c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                      ushort param_5);
void ramflash_8000158e(ushort param_1,int param_2,undefined4 param_3);
void ramflash_800015e4(void);
void ramflash_80001632(undefined4 param_1,uint param_2);
void ramflash_8000166a(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_80001698(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_800016c6(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_800016f4(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_80001722(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4);
void ramflash_80001760(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined2 param_4);
void ramflash_8000177a(undefined2 col, undefined2 row, undefined4 attr, ushort colour);
void ramflash_80001790(undefined4 param_1,int param_2,int param_3,undefined4 param_4);
void ramflash_80001828(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_80001844(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_80001860(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_8000187c(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_800018aa(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_80001940(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
void ramflash_80001978(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_80001994(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_800019b0(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void ramflash_800019cc(undefined4 param_1,undefined4 param_2,undefined4 param_3);
void __trap_call_kernel_service_at_0x1000d3ce(void);
#endif
