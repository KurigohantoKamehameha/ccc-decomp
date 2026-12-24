#ifndef GAME_STRING_LIST_FUNCS_H
#define GAME_STRING_LIST_FUNCS_H

typedef struct StringList StringList;

#ifdef __cplusplus
extern "C" {
#endif
const char *StringList_Find(void *l, int k);
int StringList_Free(int ptr, int b, int c, int d);
char *StringList_Get(StringList *list, int index);
void StringList_Load(char *name);
#ifdef __cplusplus
}
#endif

#endif
