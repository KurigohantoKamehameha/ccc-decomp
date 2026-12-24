#ifndef GAME_SHOP_GLOBALS_H
#define GAME_SHOP_GLOBALS_H

#include "game/shop_files.h"

typedef struct Shop Shop;

#ifdef __cplusplus
extern "C" {
#endif
extern Shop *g_Shop;
extern int g_ShopDigitImages[10];
extern unsigned int g_ShopDisabledColor;
extern ShopFiles g_ShopFiles;
extern const char *g_ShopItemListSharCsr03Part;
extern const char *g_ShopShar32x3212Part;
extern const char *g_ShopSharCsr00Part;
extern const char *g_ShopSharCsr02Part;
extern const char *g_ShopShopCgr02Part;
extern const char *g_ShopShopHelp00Part;
extern const char *g_ShopSlot01Part;
extern const char *g_ShopSlot02Part;
extern const float D_089B85DC;
extern char Shop_vtable[];
#ifdef __cplusplus
}
#endif

#endif
