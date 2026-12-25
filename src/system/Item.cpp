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

ItemParam *Item_Find(int category, int id)
{
    for (int i = 0; i < g_ItemTable->count; i++) {
        if (g_ItemTable->items[i].category == category && g_ItemTable->items[i].id == id)
            return &g_ItemTable->items[i];
    }
    return 0;
}

ItemParam *Item_GetByIndex(unsigned int index)
{
    unsigned int currentIndex = 0;
    int i;
    for (i = 0; i < g_ItemTable->count; i++) {
        if (currentIndex == index)
            return &g_ItemTable->items[i];
        currentIndex++;
    }
    return 0;
}

void *Item_GetInv(int kind, int id)
{
    int index = ItemParam_IndexOf(kind, id);
    if (index != -1)
        return &g_Save.inv[index];
    return 0;
}

int Item_CountOwnedInCategory(int category)
{
    int count = Item_Count();
    int i, ownedCount = 0;
    for (i = 0; i < count; i++) {
        ItemParam *itemParam;
        if (g_Save.inv[i].count && (itemParam = (ItemParam *)Item_GetByIndex(i)) &&
            UseScope_Matches(category, ((int *)itemParam)[0x15]))
            ownedCount++;
    }
    return ownedCount;
}

typedef struct Item {
    char p[0x54];
    int kind;
} Item;

void *Item_GetOwnedInCategory(int n, int category, int *count)
{
    int end = Item_Count();
    int i, matchIndex = 0;
    for (i = 0; i < end; i++) {
        if (g_Save.inv[i].count) {
            Item *item = (Item *)Item_GetByIndex(i);
            if (item && UseScope_Matches(category, item->kind)) {
                if (matchIndex == n) {
                    if (count)
                        *count = g_Save.inv[i].count;
                    return item;
                }
                matchIndex++;
            }
        }
    }
    return 0;
}

int Item_Count(void)
{
    return g_ItemTable->count;
}

int Item_GetScriptIndex(unsigned int category, int id)
{
    int new_var;
    new_var = category + category;
    return ((category + new_var) + (category + new_var)) + id;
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
    ItemParam *item = Item_Find(kind, id);
    void *equip = Equip_Find(kind, id);
    if (item) {
        switch (item->category << 16 | item->id) {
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
        return Rank(item);
    }
    if (equip)
        return 2;
    return 0;
}

int Item_GetIconImage(int kind, int id)
{
    int iconImage = -1;
    switch (Item_GetIconKind(kind, id)) {
    case 1:
        iconImage = 0x1340006;
        break;
    case 2:
        iconImage = 0x1340005;
        break;
    case 3:
        iconImage = 0x1340008;
        break;
    case 4:
        iconImage = 0x1340007;
        break;
    case 5:
        iconImage = 0x1340009;
        break;
    }
    return iconImage;
}

int Item_IsInFlag42List(int category, int id)
{
    int packedId = (category << 16) | id;
    for (unsigned i = 0; i < 23; i++)
        if (g_Flag42Items[i] == packedId)
            return 1;
    return 0;
}

int Item_IsPlayerCostume(int category, int id, int playerId)
{
    int packedId = (category << 16) | id;
    if (playerId == 0) {
        for (unsigned i = 0; i < 4; i++)
            if (g_PlayerCostumesMale[i] == packedId)
                return 1;
        return 0;
    }
    if (playerId == 1) {
        for (unsigned i = 0; i < 4; i++)
            if (g_PlayerCostumesFemale[i] == packedId)
                return 1;
    }
    return 0;
}

unsigned int Item_IsServantCostume(int category, unsigned int id, int servantId)
{
    unsigned int *entry;
    unsigned int i;

    id = category << 0x10 | id;
    if (servantId == 0x11) {
        i = 0;
        entry = (unsigned int *)&g_ServantCostumes0;
        do {
            i = i + 1;
            if (*entry == id) {
                return 1;
            }
            entry = entry + 1;
        } while (i < 5);
    } else if (servantId == 0x12) {
        i = 0;
        entry = (unsigned int *)&g_ServantCostumes1;
        do {
            i = i + 1;
            if (*entry == id) {
                return 1;
            }
            entry = entry + 1;
        } while (i < 5);
    } else if (servantId == 0x13) {
        i = 0;
        entry = (unsigned int *)&g_ServantCostumes2;
        do {
            i = i + 1;
            if (*entry == id) {
                return 1;
            }
            entry = entry + 1;
        } while (i < 5);
    } else if (servantId == 0x14) {
        i = 0;
        entry = (unsigned int *)&g_ServantCostumes3;
        do {
            i = i + 1;
            if (*entry == id) {
                return 1;
            }
            entry = entry + 1;
        } while (i < 5);
    }
    return 0;
}

int Item_IsRoomExtra(int category, int id, int playerId)
{
    int packedId = (category << 16) | id;
    if (playerId == 0) {
        for (unsigned i = 0; i < 1; i++)
            if (g_RoomExtraItem0[i] == packedId)
                return 1;
        return 0;
    }
    if (playerId == 1) {
        for (unsigned i = 0; i < 1; i++)
            if (g_RoomExtraItem1[i] == packedId)
                return 1;
    }
    return 0;
}

int Item_IsRoomCostume(int category, int id, int playerId)
{
    int *var_a1;
    int *var_a1_2;
    int packedId;
    unsigned int var_a2;
    unsigned int var_a2_2;

    packedId = (category << 0x10) | id;
    if (playerId == 0) {
        var_a2 = 0;
        var_a1 = &g_RoomCostumes0;
    loop_2:
        var_a2 += 1;
        if (*var_a1 != packedId) {
            var_a1 += 1;
            if (var_a2 >= 5U) {
                return 0;
            }
            goto loop_2;
        }
        return 1;
    }
    if (playerId == 1) {
        var_a2_2 = 0;
        var_a1_2 = &g_RoomCostumes1;
    loop_8:
        var_a2_2 += 1;
        if (*var_a1_2 != packedId) {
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

int Item_GetOwned(int index, const ItemParam **itemParam, int *outCount)
{
    S1 *outItem = (S1 *)itemParam;
    int result = (int)Item_GetOwnedInCategory(index, 2, outCount);
    if (result == 0) {
        return 0;
    }
    outItem->value = result;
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

unsigned int Item_IsOwned(int category, int id)
{
    int ownedCount;
    int *item;
    int i;
    unsigned int count;

    ownedCount = Item_CountOwnedInCategory(2);
    i = 0;
    if (i < ownedCount) {
        do {
            count = 0;
            item = (int *)Item_GetOwnedInCategory(i, 2, (int *)&count);
            if (((item != (int *)0x0) && (*item == category)) && (item[1] == id)) {
                return 1;
            }
            i = i + 1;
        } while (i < ownedCount);
    }
    return 0;
}
