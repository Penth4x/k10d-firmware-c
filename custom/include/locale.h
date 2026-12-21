#ifndef _K10D_LOCALE_H
#define _K10D_LOCALE_H
struct lconv { const char *decimal_point; };
struct lconv *localeconv(void);
char *setlocale(int category, const char *locale);
#define LC_ALL 0
#define LC_COLLATE 1
#define LC_CTYPE 2
#define LC_MONETARY 3
#define LC_NUMERIC 4
#define LC_TIME 5
#endif
