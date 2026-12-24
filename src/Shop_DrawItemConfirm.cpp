#include "game/save.h"
#include "game/shop_request.h"
#include "game/item_funcs.h"
#include "game/shop_funcs.h"

struct ShopItem {
    int id, kind;
    char name[0x54];
    int buyPrice, sellPrice;
};

void Shop_DrawItemConfirm(ShopMenu *menu)
{
    ShopRequest request = menu->request;
    ShopItem *entry = 0;
    int count = 0;
    Item_FindOwned(request.item, request.kind, (const ItemView **)&entry, &count);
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
        Shop_DrawConfirmText((Shop *)menu, request.quantity, count, total, balance, message, entry->name);
    }
}
