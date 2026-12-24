#ifndef GAME_SHOP_SLOT_FUNCS_H
#define GAME_SHOP_SLOT_FUNCS_H

struct ShopSlot;

extern "C" {
ShopSlot *ShopSlot_Init(ShopSlot *slot);
void ShopSlot_Set(ShopSlot *slot, int money, int category, int id, int count);
}

#endif
