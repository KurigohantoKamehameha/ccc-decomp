#ifndef GAME_SHOP_SCREEN_FUNCS_H
#define GAME_SHOP_SCREEN_FUNCS_H

typedef struct Shop Shop;

#ifdef __cplusplus
extern "C" {
#endif
void ShopScreen_Dtor(Shop *screen, int flags);
#ifdef __cplusplus
}
#endif

#endif
