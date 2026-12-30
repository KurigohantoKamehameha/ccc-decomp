#include "game/dungeon_icon.h"
#include "game/bust_tex_globals.h"
#include "game/chara_ids.h"
#include "game/dungeon_icon_entry_funcs.h"
#include "game/dungeon_icon_funcs.h"
#include "game/dungeon_icon_globals.h"
#include "game/libc_funcs.h"
#include "game/path_funcs.h"
#include "game/save.h"

struct S1 {
    int id;
    int f4;
    int f8;
    int fC;
    int f10;
};

void DungeonIconEntry_Ctor(void *entryArg)
{
    S1 *entry = (S1 *)entryArg;
    entry->id = -1;
    entry->f4 = -1;
    entry->f8 = 0;
    entry->fC = 0;
    entry->f10 = 0;
}

extern "C" {
DungeonIcon DungeonIcon_Find(int id, int key, bool alt, unsigned char unused)
{
    DungeonIcon icon;
    DungeonIconEntry_Ctor(&icon);
    if (alt) {
        for (unsigned int i = 0; i < 4; i++) {
            const DungeonIcon *dungeonIcon = &g_DungeonIconsEx[i];
            if (dungeonIcon->kind == id && (dungeonIcon->flags) == key) {
                icon = g_DungeonIconsEx[i];
                break;
            }
        }
    } else {
        for (unsigned int i = 0; i < 36; i++) {
            const DungeonIcon *dungeonIcon = &g_DungeonIcons[i];
            if (dungeonIcon->kind == id && (dungeonIcon->flags) == key) {
                icon = g_DungeonIcons[i];
                break;
            }
        }
    }
    return icon;
}
}

struct E {
    int f0, id;
    int value;
    int fC, f10;
};

int DungeonIcon_FindByChara(int id, bool isEx)
{
    if (isEx) {
        for (unsigned int i = 0; i < 4; i++) {
            E *icon = (E *)&g_DungeonIconsEx[i];
            if (icon->id == id)
                return icon->value;
        }
    } else {
        for (unsigned int i = 0; i < 36; i++) {
            E *icon = (E *)&g_DungeonIcons[i];
            if (icon->id == id)
                return icon->value;
        }
    }
    return 0;
}

int DungeonIcon_FindIdByPath(const char *path)
{
    int result = -1;
    char name[255];

    memset(name, 0, 255);
    Path_StripExt(path, name);
    Path_GetFileName(name, name);

    unsigned int firstIndex = 0;
    do {
        const DungeonIcon *current = &g_DungeonIcons[firstIndex];
        if (strcmp(name, current->name) == 0) {
            result = current->id;
            break;
        }
        ++firstIndex;
    } while (firstIndex < 36);

    unsigned int secondIndex = 0;
    do {
        const DungeonIcon *current = &g_DungeonIconsEx[secondIndex];
        if (strcmp(name, current->name) == 0) {
            result = current->id;
            break;
        }
        ++secondIndex;
    } while (secondIndex < 4);
    return result;
}

inline void WriteIconPath(char *out, int id)
{
    sprintf(out, "%s", DungeonIcon_FindByChara(id, 0));
}

void DungeonIcon_BuildFieldPath(char *out, int size, int kind)
{
    memset(out, 0, size);
    switch (kind) {
    case 1:
        WriteIconPath(out, 0x2d7);
        break;
    case 2:
    case 3:
    case 4:
        WriteIconPath(out, 0x2d5);
        break;
    case 5:
    case 6:
        WriteIconPath(out, 0x2d4);
        break;
    case 7:
    case 8:
        WriteIconPath(out, 0x2cb);
        break;
    case 9:
    case 10:
        WriteIconPath(out, 0x2d9);
        break;
    case 11:
        WriteIconPath(out, 0x2df);
        break;
    case 12:
        WriteIconPath(out, 0x2c9);
        break;
    case 13:
        WriteIconPath(out, 0x2c2);
        break;
    case 17:
        WriteIconPath(out, 0x2bc);
        break;
    case 18:
        WriteIconPath(out, 0x2ca);
        break;
    case 20:
        WriteIconPath(out, 0x2d3);
        break;
    case 21:
        WriteIconPath(out, 0x2cd);
        break;
    case 23:
        WriteIconPath(out, 0x2c3);
        break;
    case 25:
        WriteIconPath(out, 0x2d6);
        break;
    case 26:
        WriteIconPath(out, 0x2cc);
        break;
    case 27:
        WriteIconPath(out, 0x2d8);
        break;
    case 0: {
        int chosenServantId = g_Save.chosenServantId;
        if (chosenServantId == CHARA_SABER) {
            WriteIconPath(out, g_Save.chosenServantCostume + 0x2CE);
        } else if (chosenServantId == CHARA_ARCHER) {
            WriteIconPath(out, g_Save.chosenServantCostume + 0x2BD);
        } else if (chosenServantId == CHARA_CASTER) {
            WriteIconPath(out, g_Save.chosenServantCostume + 0x2DA);
        } else if (chosenServantId == CHARA_GILGAMESH) {
            WriteIconPath(out, g_Save.chosenServantCostume + 0x2C4);
        } else {
            WriteIconPath(out, g_Save.chosenServantCostume + 0x2CE);
        }
        break;
    }
    }
}
