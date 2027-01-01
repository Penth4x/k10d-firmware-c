/*
 * Pentax K10D (Fujitsu FR30 / Milbeaut M-4) LVGL 9.2 configuration.
 * Self-contained freestanding build (built-in string/sprintf/malloc, zero libc).
 */
#if 1

#ifndef LV_CONF_H
#define LV_CONF_H

#define LV_COLOR_DEPTH 16
#define LV_BIG_ENDIAN_SYSTEM 1

/* Use K10D SDRAM heap (heap_alloc/heap_free) — zero static .bss pool bloat */
#define LV_USE_STDLIB_MALLOC    LV_STDLIB_CUSTOM
#define LV_USE_STDLIB_STRING    LV_STDLIB_CUSTOM
#define LV_USE_STDLIB_SPRINTF   LV_STDLIB_BUILTIN

#define LV_STDINT_INCLUDE       <stdint.h>
#define LV_STDDEF_INCLUDE       <stddef.h>
#define LV_STDBOOL_INCLUDE      <stdbool.h>
#define LV_INTTYPES_INCLUDE     <inttypes.h>
#define LV_LIMITS_INCLUDE       <limits.h>
#define LV_STDARG_INCLUDE       <stdarg.h>

#define LV_MEM_SIZE             (128 * 1024U)
#define LV_MEM_POOL_EXPAND_SIZE 0
#define LV_MEM_ADR              0

#define LV_DEF_REFR_PERIOD      33
#define LV_DPI_DEF              130

#define LV_USE_OS               LV_OS_NONE

#define LV_DRAW_BUF_STRIDE_ALIGN 4
#define LV_DRAW_BUF_ALIGN        4
#define LV_DRAW_LAYER_SIMPLE_BUF_SIZE (24 * 1024)
#define LV_USE_DRAW_SW          1
#define LV_DRAW_SW_SUPPORT_RGB565    1
#define LV_DRAW_SW_SUPPORT_RGB565A8  0
#define LV_DRAW_SW_SUPPORT_RGB888    0
#define LV_DRAW_SW_SUPPORT_XRGB8888  0
#define LV_DRAW_SW_SUPPORT_ARGB8888  0
#define LV_DRAW_SW_SUPPORT_L8        0
#define LV_DRAW_SW_SUPPORT_AL88      0
#define LV_DRAW_SW_SUPPORT_A8        1
#define LV_DRAW_SW_SUPPORT_I1        0
#define LV_DRAW_SW_DRAW_UNIT_CNT     1
#define LV_DRAW_SW_COMPLEX           1
#define LV_DRAW_SW_SHADOW_CACHE_SIZE 0
#define LV_DRAW_SW_CIRCLE_CACHE_SIZE 16
#define LV_DRAW_SW_ASM               LV_DRAW_SW_ASM_CUSTOM
#define LV_USE_DRAW_SW_ASM           LV_DRAW_SW_ASM_CUSTOM
#define LV_DRAW_SW_ASM_CUSTOM_INCLUDE "k10d_lvgl_blend_fr30.h"

#define LV_USE_LOG              0
#define LV_USE_ASSERT_NULL      0
#define LV_USE_ASSERT_MALLOC    1
#define LV_USE_ASSERT_STYLE     0
#define LV_USE_ASSERT_MEM_INTEGRITY 0
#define LV_USE_ASSERT_OBJ       0
#define LV_ASSERT_HANDLER_INCLUDE <stdint.h>
#define LV_ASSERT_HANDLER       while(1);

#define LV_USE_FLOAT            0
#define LV_USE_MATRIX           0
#define LV_USE_OBJ_ID           0
#define LV_USE_OBJ_PROPERTY     0

/* Fonts: high-legibility DSLR typography for physical 2.5" 320x240-stripe TFT (640x480 FB) */
#define LV_FONT_MONTSERRAT_16   1
#define LV_FONT_MONTSERRAT_18   1
#define LV_FONT_MONTSERRAT_20   1
#define LV_FONT_MONTSERRAT_24   1
#define LV_FONT_MONTSERRAT_28   1
#define LV_FONT_MONTSERRAT_36   1
#define LV_FONT_DEFAULT         &lv_font_montserrat_20

/* Layout engines */
#define LV_USE_FLEX             1
#define LV_USE_GRID             1

/* Core camera UI widgets */
#define LV_USE_ANIMIMG          0
#define LV_USE_ARC              0
#define LV_USE_BAR              1
#define LV_USE_BUTTON           1
#define LV_USE_BUTTONMATRIX     1
#define LV_USE_CALENDAR         0
#define LV_USE_CANVAS           0
#define LV_USE_CHART            0
#define LV_USE_CHECKBOX         1
#define LV_USE_DROPDOWN         1
#define LV_USE_IMAGE            1
#define LV_USE_IMAGEBUTTON      0
#define LV_USE_KEYBOARD         0
#define LV_USE_LABEL            1
#define LV_USE_LED              0
#define LV_USE_LINE             1
#define LV_USE_LIST             1
#define LV_USE_LOTTIE           0
#define LV_USE_MENU             0
#define LV_USE_MSGBOX           1
#define LV_USE_ROLLER           1
#define LV_USE_SCALE            0
#define LV_USE_SLIDER           1
#define LV_USE_SPAN             0
#define LV_USE_SPINBOX          0
#define LV_USE_SPINNER          0
#define LV_USE_SWITCH           1
#define LV_USE_TEXTAREA         0
#define LV_USE_TABLE            1
#define LV_USE_TABVIEW          0
#define LV_USE_TILEVIEW         0
#define LV_USE_WIN              0

/* Themes: disabled (custom K10D Lua UI sets explicit styles on every widget — avoids per-widget style cascade overhead) */
#define LV_USE_THEME_DEFAULT    0
#define LV_THEME_DEFAULT_DARK   1
#define LV_THEME_DEFAULT_GROW   0
#define LV_THEME_DEFAULT_TRANSITION_TIME 0
#define LV_USE_THEME_SIMPLE     0
#define LV_USE_THEME_MONO       0

/* Disable unused features/demos/drivers */
#define LV_USE_OBSERVER         0
#define LV_USE_SYSMON           0
#define LV_USE_PROFILER         0
#define LV_USE_MONKEY           0
#define LV_USE_SNAPSHOT         0
#define LV_USE_FRAGMENT         0
#define LV_USE_IMGFONT          0
#define LV_USE_BUILD_EXAMPLES   0
#define LV_USE_DEMO_WIDGETS     0
#define LV_USE_DEMO_BENCHMARK   0

#endif /* LV_CONF_H */
#endif
