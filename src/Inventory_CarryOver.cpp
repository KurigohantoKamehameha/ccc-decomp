#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
typedef struct Item
{
    int flags, count;
} Item;

typedef struct Equip
{
    int count;
} Equip;

extern Equip *g_EquipTable;
extern const int g_CarryOverItems[48];

void Inventory_CarryOver(Item *dst, const Item *src)
{
    int count = Item_Count();
    int end = count + g_EquipTable->count;
    int i;
    int codes[48];
    for (i = count; i < end; i++)
        dst[i] = src[i];
    memcpy(codes, g_CarryOverItems, sizeof(codes));
    for (i = 0; i < 48; i++) {
        int index = ItemParam_IndexOf(codes[i] >> 16, codes[i] & 0xFFFF);
        if (src[index].count > 0) {
            dst[index] = src[index];
            dst[index].count = 1;
        }
    }
}
}
