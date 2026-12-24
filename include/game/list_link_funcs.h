#ifndef GAME_LIST_LINK_FUNCS_H
#define GAME_LIST_LINK_FUNCS_H

struct ListLink;
struct ObjFileEntry;

extern "C" {
ListLink *ListLink_Ctor(ListLink *listLink);
void ListLink_Dtor(ObjFileEntry *objFileEntry, int flag);
int ListLink_GetNext(void *sArg);
void *ListLink_Init(void *p0Arg);
void ListLink_InsertAfter(ListLink *listLink, ListLink *listLink2);
void ListLink_Remove(ListLink *listLink);
}

#endif
