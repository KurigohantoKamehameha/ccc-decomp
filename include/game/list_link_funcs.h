#ifndef GAME_LIST_LINK_FUNCS_H
#define GAME_LIST_LINK_FUNCS_H

typedef struct ListLink ListLink;
typedef struct ObjFileEntry ObjFileEntry;

#ifdef __cplusplus
extern "C" {
#endif
ListLink *ListLink_Ctor(ListLink *listLink);
void ListLink_Dtor(ObjFileEntry *objFileEntry, int flag);
int ListLink_GetNext(void *sArg);
void *ListLink_Init(void *p0Arg);
void ListLink_InsertAfter(ListLink *listLink, ListLink *listLink2);
void ListLink_Remove(ListLink *listLink);
#ifdef __cplusplus
}
#endif

#endif
