#ifndef GAME_SHOP_PANEL_FUNCS_H
#define GAME_SHOP_PANEL_FUNCS_H

struct Shop;

extern "C" {
void ShopPanel_SelectNext(Shop *shop);
void ShopPanel_SelectPrev(Shop *shop);
}

#endif
