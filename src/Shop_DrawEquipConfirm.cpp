#include "game/save.h"
#include "game/shop_request.h"

struct ShopEquipment {
    int id, kind;
    char name[0x48];
    int buyPrice, sellPrice;
};

extern "C" void Equip_FindOwned(int, int, ShopEquipment **, int *);
extern "C" int Equip_IsEquipped(ShopEquipment *);

extern "C" void Shop_DrawEquipConfirm(ShopMenu *menu)
{
    ShopRequest request = menu->request;
    ShopEquipment *entry = 0;
    int count = 0;
    Equip_FindOwned(request.item, request.kind, &entry, &count);
    if (entry) {
        if (Equip_IsEquipped(entry) && request.selling == 1)
            --count;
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
