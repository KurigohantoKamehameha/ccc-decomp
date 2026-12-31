#ifndef GAME_STRING_LIST_FUNCS_H
#define GAME_STRING_LIST_FUNCS_H

#include "game/addr.h"

typedef struct StringList StringList;

#ifdef __cplusplus
extern "C" {
#endif
const char *StringList_Find(void *list, int key);
void StringList_Free(Addr ptr);
char *StringList_Get(StringList *list, int index);
Addr StringList_Load(char *name);
#ifdef __cplusplus
}
#endif

#endif
