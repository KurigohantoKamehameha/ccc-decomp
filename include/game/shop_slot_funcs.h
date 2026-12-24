#ifndef GAME_SHOP_SLOT_FUNCS_H
#define GAME_SHOP_SLOT_FUNCS_H

typedef struct ShopSlot ShopSlot;

#ifdef __cplusplus
extern "C" {
#endif
ShopSlot *ShopSlot_Init(ShopSlot *slot);
void ShopSlot_Set(ShopSlot *slot, int money, int category, int id, int count);
#ifdef __cplusplus
}
#endif

#endif
