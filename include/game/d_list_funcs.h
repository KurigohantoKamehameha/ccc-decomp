#ifndef GAME_D_LIST_FUNCS_H
#define GAME_D_LIST_FUNCS_H

typedef struct DListNode DListNode;

#ifdef __cplusplus
extern "C" {
#endif
int DList_Count(DListNode *dListNode);
void DList_Init(DListNode *dListNode);
void DList_InsertAfter(DListNode *dListNode, DListNode *node);
void DList_InsertBefore(DListNode *dListNode, DListNode *node);
void DList_Remove(DListNode *dListNode);
#ifdef __cplusplus
}
#endif

#endif
