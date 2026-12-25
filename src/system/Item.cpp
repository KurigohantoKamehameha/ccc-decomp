#include "game/day_funcs.h"
#include "game/equip_funcs.h"
#include "game/item_funcs.h"
#include "game/item_globals.h"
#include "game/item_param.h"
#include "game/item_param_funcs.h"
#include "game/libc_funcs.h"
#include "game/save.h"
#include "game/use_scope_funcs.h"

extern "C" {
extern int g_Flag42Items[1];
extern int g_PlayerCostumesMale[1];
extern int g_PlayerCostumesFemale[1];
extern int g_ServantCostumes0;
extern int g_ServantCostumes1;
extern int g_ServantCostumes2;
extern int g_ServantCostumes3;
extern int g_RoomExtraItem0[1];
extern int g_RoomExtraItem1[1];
extern int g_RoomCostumes0;
extern int g_RoomCostumes1;
extern const int g_RoundTriggerItems[7][2];
}

ItemParam *Item_Find(int a, int b)
{
    for (int i = 0; i < g_ItemTable->count; i++) {
        if (g_ItemTable->items[i].category == a && g_ItemTable->items[i].id == b)
            return &g_ItemTable->items[i];
    }
    return 0;
}

ItemParam *Item_GetByIndex(unsigned int id)
{
    unsigned int n = 0;
    int i;
    for (i = 0; i < g_ItemTable->count; i++) {
        if (n == id)
            return &g_ItemTable->items[i];
        n++;
    }
    return 0;
}

void *Item_GetInv(int kind, int id)
{
    int i = ItemParam_IndexOf(kind, id);
    if (i != -1)
        return &g_Save.inv[i];
    return 0;
}

int Item_CountOwnedInCategory(int cat)
{
    int n = Item_Count();
    int i, k = 0;
    for (i = 0; i < n; i++) {
        ItemParam *itemParam;
        if (g_Save.inv[i].count && (itemParam = (ItemParam *)Item_GetByIndex(i)) &&
            UseScope_Matches(cat, ((int *)itemParam)[0x15]))
            k++;
    }
    return k;
}

typedef struct Item {
    char p[0x54];
    int kind;
} Item;

void *Item_GetOwnedInCategory(int n, int category, int *count)
{
    int end = Item_Count();
    int i, k = 0;
    for (i = 0; i < end; i++) {
        if (g_Save.inv[i].count) {
            Item *item = (Item *)Item_GetByIndex(i);
            if (item && UseScope_Matches(category, item->kind)) {
                if (k == n) {
                    if (count)
                        *count = g_Save.inv[i].count;
                    return item;
                }
                k++;
            }
        }
    }
    return 0;
}

int Item_Count(void)
{
    return g_ItemTable->count;
}

int Item_GetScriptIndex(unsigned int p0, int p1)
{
    int new_var;
    new_var = p0 + p0;
    return ((p0 + new_var) + (p0 + new_var)) + p1;
}

inline int Rank(ItemParam *it)
{
    if (it->scope == 3 && it->rank == 0)
        return 3;
    int r = 1;
    if (it->scope == 3 && it->rank == 1)
        r = 4;
    return r;
}

int Item_GetIconKind(int kind, int id)
{
    ItemParam *it = Item_Find(kind, id);
    void *eq = Equip_Find(kind, id);
    if (it) {
        switch (it->category << 16 | it->id) {
        case 0x150000:
        case 0x150001:
        case 0x150002:
        case 0x150003:
        case 0x150004:
        case 0x150005:
        case 0x160000:
        case 0x160001:
        case 0x160002:
        case 0x160003:
        case 0x160004:
        case 0x160005:
        case 0x170000:
        case 0x170001:
        case 0x170002:
        case 0x170003:
        case 0x170004:
        case 0x170005:
        case 0x180000:
        case 0x180001:
        case 0x180002:
        case 0x180003:
        case 0x180004:
        case 0x180005:
        case 0x190000:
        case 0x190001:
        case 0x190002:
        case 0x190003:
        case 0x190004:
        case 0x190005:
        case 0x1A0000:
        case 0x1A0001:
        case 0x1A0002:
        case 0x1A0003:
        case 0x1A0004:
        case 0x1A0005:
            return 4;
        case 0x1C0000:
        case 0x1C0001:
        case 0x1D0000:
        case 0x1D0001:
        case 0x1D0002:
        case 0x1D0003:
        case 0x1D0004:
        case 0x1E0000:
        case 0x1E0001:
        case 0x1E0002:
        case 0x1E0003:
        case 0x1E0004:
            return 5;
        }
        return Rank(it);
    }
    if (eq)
        return 2;
    return 0;
}

int Item_GetIconImage(int arg0, int arg1)
{
    int r = -1;
    switch (Item_GetIconKind(arg0, arg1)) {
    case 1:
        r = 0x1340006;
        break;
    case 2:
        r = 0x1340005;
        break;
    case 3:
        r = 0x1340008;
        break;
    case 4:
        r = 0x1340007;
        break;
    case 5:
        r = 0x1340009;
        break;
    }
    return r;
}

int Item_IsInFlag42List(int a, int b)
{
    int k = (a << 16) | b;
    for (unsigned i = 0; i < 23; i++)
        if (g_Flag42Items[i] == k)
            return 1;
    return 0;
}

int Item_IsPlayerCostume(int a, int b, int w)
{
    int k = (a << 16) | b;
    if (w == 0) {
        for (unsigned i = 0; i < 4; i++)
            if (g_PlayerCostumesMale[i] == k)
                return 1;
        return 0;
    }
    if (w == 1) {
        for (unsigned i = 0; i < 4; i++)
            if (g_PlayerCostumesFemale[i] == k)
                return 1;
    }
    return 0;
}

unsigned int Item_IsServantCostume(int param_1, unsigned int param_2, int param_3)
{
    unsigned int *puVar1;
    unsigned int uVar2;

    param_2 = param_1 << 0x10 | param_2;
    if (param_3 == 0x11) {
        uVar2 = 0;
        puVar1 = (unsigned int *)&g_ServantCostumes0;
        do {
            uVar2 = uVar2 + 1;
            if (*puVar1 == param_2) {
                return 1;
            }
            puVar1 = puVar1 + 1;
        } while (uVar2 < 5);
    } else if (param_3 == 0x12) {
        uVar2 = 0;
        puVar1 = (unsigned int *)&g_ServantCostumes1;
        do {
            uVar2 = uVar2 + 1;
            if (*puVar1 == param_2) {
                return 1;
            }
            puVar1 = puVar1 + 1;
        } while (uVar2 < 5);
    } else if (param_3 == 0x13) {
        uVar2 = 0;
        puVar1 = (unsigned int *)&g_ServantCostumes2;
        do {
            uVar2 = uVar2 + 1;
            if (*puVar1 == param_2) {
                return 1;
            }
            puVar1 = puVar1 + 1;
        } while (uVar2 < 5);
    } else if (param_3 == 0x14) {
        uVar2 = 0;
        puVar1 = (unsigned int *)&g_ServantCostumes3;
        do {
            uVar2 = uVar2 + 1;
            if (*puVar1 == param_2) {
                return 1;
            }
            puVar1 = puVar1 + 1;
        } while (uVar2 < 5);
    }
    return 0;
}

int Item_IsRoomExtra(int a, int b, int w)
{
    int k = (a << 16) | b;
    if (w == 0) {
        for (unsigned i = 0; i < 1; i++)
            if (g_RoomExtraItem0[i] == k)
                return 1;
        return 0;
    }
    if (w == 1) {
        for (unsigned i = 0; i < 1; i++)
            if (g_RoomExtraItem1[i] == k)
                return 1;
    }
    return 0;
}

int Item_IsRoomCostume(int arg0, int arg1, int arg2)
{
    int *var_a1;
    int *var_a1_2;
    int temp_a0;
    unsigned int var_a2;
    unsigned int var_a2_2;

    temp_a0 = (arg0 << 0x10) | arg1;
    if (arg2 == 0) {
        var_a2 = 0;
        var_a1 = &g_RoomCostumes0;
    loop_2:
        var_a2 += 1;
        if (*var_a1 != temp_a0) {
            var_a1 += 1;
            if (var_a2 >= 5U) {
                return 0;
            }
            goto loop_2;
        }
        return 1;
    }
    if (arg2 == 1) {
        var_a2_2 = 0;
        var_a1_2 = &g_RoomCostumes1;
    loop_8:
        var_a2_2 += 1;
        if (*var_a1_2 != temp_a0) {
            var_a1_2 += 1;
            if (var_a2_2 >= 5U) {
                return 0;
            }
            goto loop_8;
        }
        return 1;
    }
    return 0;
}

static inline int RestrictIndex(const int &value, const int &low, const int &high)
{
    int result;
    if (value < low) {
        result = low;
    } else if (value > high) {
        result = high;
    } else {
        result = value;
    }
    return result;
}

int Item_HasRoundItem(int itemSlot)
{
    int packedItems[7][2];
    memcpy(packedItems, g_RoundTriggerItems, sizeof(packedItems));

    const int low = 0;
    int chapter = RestrictIndex(Day_GetRound() - 1, low, 6);
    int slot = RestrictIndex(itemSlot, low, 1);
    int packedId = packedItems[chapter][slot];
    InvSlot *entry = (InvSlot *)(Item_GetInv(packedId >> 16, (unsigned short)packedId));
    if (entry && entry->count) {
        return 1;
    }
    return 0;
}

int Item_CountOwned(void)
{
    return Item_CountOwnedInCategory(2);
}

struct S1 {
    int value;
};

int Item_GetOwned(int p0, const ItemParam **itemParam, int *arg2)
{
    S1 *p1 = (S1 *)itemParam;
    int result = (int)Item_GetOwnedInCategory(p0, 2, arg2);
    if (result == 0) {
        return 0;
    }
    p1->value = result;
    return 1;
}

typedef struct ItemView {
    int group;
    int id;
} ItemView;

int Item_FindOwned(int group, int id, const ItemView **entry, int *quantity)
{
    const ItemView *selected = (const ItemView *)Item_Find(group, id);
    if (selected == 0) {
        *((const ItemView **)entry) = selected;
        *quantity = 0;
        return 1;
    }

    const ItemView *owned = 0;
    int count = 0;
    int length = Item_CountOwned();
    int index = 0;
    if (index < length) {
        do {
            if (Item_GetOwned(index, (const ItemParam **)&owned, &count) && selected->group == owned->group &&
                selected->id == owned->id) {
                *((const ItemView **)entry) = owned;
                *quantity = count;
                return 1;
            }
            ++index;
        } while (index < length);
    }

    *((const ItemView **)entry) = selected;
    *quantity = 0;
    return 1;
}

unsigned int Item_IsOwned(int param_1, int param_2)
{
    int iVar1;
    int *piVar2;
    int iVar3;
    unsigned int local_20;

    iVar1 = Item_CountOwnedInCategory(2);
    iVar3 = 0;
    if (iVar3 < iVar1) {
        do {
            local_20 = 0;
            piVar2 = (int *)Item_GetOwnedInCategory(iVar3, 2, (int *)&local_20);
            if (((piVar2 != (int *)0x0) && (*piVar2 == param_1)) && (piVar2[1] == param_2)) {
                return 1;
            }
            iVar3 = iVar3 + 1;
        } while (iVar3 < iVar1);
    }
    return 0;
}
