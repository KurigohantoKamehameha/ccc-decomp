#include "game/equip_globals.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/item_param_funcs.h"
#include "game/libc_funcs.h"
#include "game/money_funcs.h"
#include "game/save.h"
#include "game/story_vars.h"
#include "game/var_funcs.h"

extern "C" {
extern const int g_CarryOverItems[48];
}

int Inventory_Add(int kind, int item, int delta)
{
    int index = ItemParam_IndexOf(kind, item);
    if (index != -1) {
        g_Save.inv[index].count = (int)((unsigned int)g_Save.inv[index].count + delta);
        int count = 0;
        if (g_Save.inv[index].count >= 0)
            count = g_Save.inv[index].count;
        g_Save.inv[index].count = count;
        if (count >= 100) {
            g_Save.inv[index].count = 99;
            if (delta)
                g_Save.inv[index].flags |= 1;
            return 2;
        }
        return 1;
    }
    return -1;
}

void Inventory_SetCount(int kind, int id, int count)
{
    int index = ItemParam_IndexOf(kind, id);
    if (index != -1)
        g_Save.inv[index].count = count;
}

int Inventory_GetFreeSpace(int kind, int id)
{
    int index = ItemParam_IndexOf(kind, id);
    if (index != -1)
        return 0x63 - g_Save.inv[index].count;
    return 0;
}

void Inventory_CarryOver(InvSlot *dst, const InvSlot *src)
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

void Money_Add(int add)
{
    int money = g_Save.money + add;
    g_Save.money = money;
    g_Save.money = money > 9999999 ? 9999999 : (money >= 0 ? money : 0);
    if (add > 0)
        Var_AddClamp(VAR_MONEY_EARNED, add, 0, 999999999);
}
