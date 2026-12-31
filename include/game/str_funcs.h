#ifndef GAME_STR_FUNCS_H
#define GAME_STR_FUNCS_H

#include "game/ref.h"

#ifdef __cplusplus
extern "C" {
#endif
char *Str_FindLast(const char *text, char wanted);
char *Str_FindLastChar(const char *text, char wanted);
int Str_InList(const char *text, REF(const char) *list, int count);
#ifdef __cplusplus
}
#endif

#endif
