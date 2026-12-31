#ifndef GAME_LIST_LINK_FUNCS_H
#define GAME_LIST_LINK_FUNCS_H

#include "game/addr.h"

typedef struct ListLink ListLink;
typedef struct ObjFileEntry ObjFileEntry;

#ifdef __cplusplus
extern "C" {
#endif
ListLink *ListLink_Ctor(ListLink *listLink);
void ListLink_Dtor(ListLink *listLink, int flag);
Addr ListLink_GetNext(void *link);
void *ListLink_Init(void *link);
void ListLink_InsertAfter(ListLink *listLink, ListLink *added);
void ListLink_Remove(ListLink *listLink);
#ifdef __cplusplus
}
#endif

#endif
