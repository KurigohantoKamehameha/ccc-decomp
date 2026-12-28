#ifndef GAME_INVENTORY_FUNCS_H
#define GAME_INVENTORY_FUNCS_H

typedef struct InvSlot InvSlot;

#ifdef __cplusplus
extern "C" {
#endif
int Inventory_Add(int kind, int item, int delta);
void Inventory_CarryOver(InvSlot *dst, const InvSlot *src);
int Inventory_GetFreeSpace(int kind, int id);
void Inventory_SetCount(int kind, int id, int count);
#ifdef __cplusplus
}
#endif

#endif
