#include "game/equip_globals.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/item_param_funcs.h"
#include "game/libc_funcs.h"
#include "game/save.h"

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

typedef struct GE {
    int a;
    int b;
} GE;

typedef struct G {
    char p[0xC8];
    GE e[1];
} G;

void Inventory_SetCount(int kind, int id, int count)
{
    int index = ItemParam_IndexOf(kind, id);
    if (index != -1)
        ((G *)&g_Save)->e[index].a = count;
}

struct E8 {
    int a;
    int b;
};

struct GetFreeSpaceG {
    char pad[0xC8];
    E8 e[16];
};

int Inventory_GetFreeSpace(int kind, int id)
{
    int index = ItemParam_IndexOf(kind, id);
    if (index != -1)
        return 0x63 - ((GetFreeSpaceG *)&g_Save)->e[index].a;
    return 0;
}

typedef struct Item {
    int flags, count;
} Item;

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
