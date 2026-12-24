#ifndef GAME_INVENTORY_FUNCS_H
#define GAME_INVENTORY_FUNCS_H

struct Item;

extern "C" {
int Inventory_Add(int kind, int item, int delta);
void Inventory_CarryOver(Item *dst, const Item *src);
int Inventory_GetFreeSpace(int arg0, int arg1);
void Inventory_SetCount(int kind, int id, int v);
}

#endif
