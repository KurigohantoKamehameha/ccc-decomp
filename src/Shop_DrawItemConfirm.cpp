#include "game/save.h"
#include "game/shop_request.h"

struct ShopItem {
    int id, kind;
    char name[0x54];
    int buyPrice, sellPrice;
};

extern "C" void Item_FindOwned(int, int, ShopItem **, int *);

extern "C" void Shop_DrawItemConfirm(ShopMenu *menu)
{
    ShopRequest request = menu->request;
    ShopItem *entry = 0;
    int count = 0;
    Item_FindOwned(request.item, request.kind, &entry, &count);
    if (entry) {
        int total = 0;
        int balance = 0;
        int message = 0;
        if (request.selling == 0) {
            total = entry->buyPrice * request.quantity;
            balance = g_Save.money - total;
            message = 5;
        } else {
            total = entry->sellPrice * request.quantity;
            balance = g_Save.money + total;
            message = 6;
        }
        Shop_DrawConfirmText(menu, request.quantity, count, total, balance, message, entry->name);
    }
}
