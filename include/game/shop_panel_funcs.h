#ifndef GAME_SHOP_PANEL_FUNCS_H
#define GAME_SHOP_PANEL_FUNCS_H

typedef struct Shop Shop;

#ifdef __cplusplus
extern "C" {
#endif
void ShopPanel_SelectNext(Shop *shop);
void ShopPanel_SelectPrev(Shop *shop);
#ifdef __cplusplus
}
#endif

#endif
