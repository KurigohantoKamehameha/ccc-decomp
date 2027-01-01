#ifndef GAME_LIBC_FUNCS_H
#define GAME_LIBC_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
int abs(int);
float acosf(float x);
float asinf(float x);
float atanf(float);
double atof(const char *s);
int atoi(const char *s);
void bzero(void *, int);
float ceilf(float x);
float cosf(float x);
int criFsBinder_Unbind(Addr);
void criFs_BeginGroup(char *name, int);
void criFs_EndGroup(void);
int criFs_FinalizeLibrary(void);
double fabs(double x);
double floor(double x);
double fmod(double x, double y);
void *memalign(int, int);
int memcmp(const void *a, const void *b, UAddr size);
void *memcpy(void *dst, const void *src, UAddr size);
void *memmove(void *dst, const void *src, UAddr size);
void *memset(void *dst, int value, UAddr size);
int rand(void);
float sinf(float x);
int sprintf(char *dst, const char *format, ...);
double sqrt(double x);
void srand(unsigned int seed);
int strcasecmp(const char *, const char *);
char *strcat(char *dst, const char *src);
char *strchr(const char *s, int c);
float sqrtf(float);
int strcmp(const char *a, const char *b);
char *strcpy(char *dst, const char *src);
unsigned int strlen(const char *s);
int strncasecmp(const char *, const char *, int);
char *strncat(char *dst, const char *src, unsigned int size);
int strncmp(const char *a, const char *b, unsigned int size);
char *strncpy(char *dst, const char *src, unsigned int size);
char *strrchr(const char *s, int c);
char *strstr(const char *s, const char *part);
float tanf(float);
#ifdef __cplusplus
}
#endif

#if defined(CCC_PORT) && defined(__cplusplus) && __SIZEOF_POINTER__ > 4
#include "../../port/compat/print64.h"
#endif

#endif
