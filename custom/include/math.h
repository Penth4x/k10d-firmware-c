#ifndef _K10D_MATH_H
#define _K10D_MATH_H
#define HUGE_VAL  (__builtin_huge_val())
#define HUGE_VALF (__builtin_huge_valf())
#define INFINITY  (__builtin_inff())
#define NAN       (__builtin_nanf(""))
#define isnan(x)  __builtin_isnan(x)
#define isinf(x)  __builtin_isinf(x)
float floorf(float x); float ceilf(float x); float fabsf(float x);
float fmodf(float x, float y); float frexpf(float x, int *exp); float ldexpf(float x, int exp);
float sqrtf(float x); float logf(float x); float log10f(float x); float log2f(float x);
float expf(float x); float powf(float a, float b);
float sinf(float x); float cosf(float x); float tanf(float x);
float atanf(float x); float atan2f(float y, float x);
float asinf(float x); float acosf(float x);
static inline double floor(double x) { return (double)floorf((float)x); }
static inline double ceil(double x) { return (double)ceilf((float)x); }
static inline double fabs(double x) { return (double)fabsf((float)x); }
static inline double fmod(double x, double y) { return (double)fmodf((float)x, (float)y); }
static inline double frexp(double x, int *e) { return (double)frexpf((float)x, e); }
static inline double ldexp(double x, int e) { return (double)ldexpf((float)x, e); }
static inline double sqrt(double x) { return (double)sqrtf((float)x); }
static inline double log(double x) { return (double)logf((float)x); }
static inline double log10(double x) { return (double)log10f((float)x); }
static inline double log2(double x) { return (double)log2f((float)x); }
static inline double exp(double x) { return (double)expf((float)x); }
static inline double pow(double a, double b) { return (double)powf((float)a, (float)b); }
static inline double sin(double x) { return (double)sinf((float)x); }
static inline double cos(double x) { return (double)cosf((float)x); }
static inline double tan(double x) { return (double)tanf((float)x); }
static inline double atan(double x) { return (double)atanf((float)x); }
static inline double atan2(double y, double x) { return (double)atan2f((float)y, (float)x); }
static inline double asin(double x) { return (double)asinf((float)x); }
static inline double acos(double x) { return (double)acosf((float)x); }
#endif
