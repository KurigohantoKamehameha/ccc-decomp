#ifndef GAME_STRING_LIST_FUNCS_H
#define GAME_STRING_LIST_FUNCS_H

struct StringList;

extern "C" {
const char *StringList_Find(void *l, int k);
int StringList_Free(int ptr, int b, int c, int d);
char *StringList_Get(StringList *list, int index);
void StringList_Load(char *name);
}

#endif
