#ifndef GAME_INVENTORY_FUNCS_H
#define GAME_INVENTORY_FUNCS_H

typedef struct InvSlot InvSlot;

#ifdef __cplusplus
extern "C" {
#endif
int Inventory_Add(int kind, int item, int delta);
void Inventory_CarryOver(InvSlot *dst, const InvSlot *src);
int Inventory_GetFreeSpace(int arg0, int arg1);
void Inventory_SetCount(int kind, int id, int v);
#ifdef __cplusplus
}
#endif

#endif
