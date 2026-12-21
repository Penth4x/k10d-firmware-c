#ifndef _K10D_STDIO_H
#define _K10D_STDIO_H
#include <stddef.h>
#include <stdarg.h>
typedef struct _K10D_FILE FILE;
extern FILE *stdin;
extern FILE *stderr;
extern FILE *stdout;
#define EOF (-1)
#define BUFSIZ 256
#define L_tmpnam 32
int    vsnprintf(char *buf, size_t sz, const char *fmt, va_list ap);
int    snprintf(char *buf, size_t sz, const char *fmt, ...);
int    fprintf(FILE *f, const char *fmt, ...);
size_t fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream);
size_t fread(void *ptr, size_t size, size_t nmemb, FILE *stream);
int    fflush(FILE *stream);
int    getc(FILE *stream);
int    ungetc(int c, FILE *stream);
char  *fgets(char *s, int size, FILE *stream);
int    ferror(FILE *stream);
int    feof(FILE *stream);
FILE  *fopen(const char *path, const char *mode);
FILE  *freopen(const char *path, const char *mode, FILE *f);
int    fclose(FILE *f);
#endif
