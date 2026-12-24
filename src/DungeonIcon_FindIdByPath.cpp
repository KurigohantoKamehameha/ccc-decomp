#include "game/dungeon_icon_funcs.h"
#include "game/libc_funcs.h"
#include "game/path_funcs.h"

extern "C" {
typedef struct Asset
{
    int kind;
    int id;
    const char *filename;
    const char *name;
    unsigned int flags;
} Asset;

extern const Asset g_DungeonIcons[36];
extern const Asset g_DungeonIconsEx[4];

int DungeonIcon_FindIdByPath(const char *path)
{
    int result = -1;
    char name[255];

    memset(name, 0, 255);
    Path_StripExt(path, name);
    Path_GetFileName(name, name);

    unsigned int firstIndex = 0;
    do {
        const Asset *current = &g_DungeonIcons[firstIndex];
        if (strcmp(name, current->name) == 0) {
            result = current->id;
            break;
        }
        ++firstIndex;
    } while (firstIndex < 36);

    unsigned int secondIndex = 0;
    do {
        const Asset *current = &g_DungeonIconsEx[secondIndex];
        if (strcmp(name, current->name) == 0) {
            result = current->id;
            break;
        }
        ++secondIndex;
    } while (secondIndex < 4);
    return result;
}
}
