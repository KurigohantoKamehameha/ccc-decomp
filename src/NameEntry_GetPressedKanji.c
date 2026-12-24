#include "game/pad.h"
#include "game/name_entry.h"
extern int CharTable_Get(void *table, char **character, unsigned int listIndex, unsigned int characterIndex);

char *NameEntry_GetPressedKanji(NameEntry *menu)
{
    if (menu->f33C != 3) {
        return 0;
    }
    int listIndex = menu->f298;
    if (listIndex < 0) {
        return 0;
    }

    int column = menu->f310;
    if (column == 0) {
        return 0;
    }

    int index = (int)(20u * ((unsigned int)menu->f314 + menu->f29C) + column);
    if (index < 0) {
        return 0;
    }
    if ((unsigned char)(g_Pad.btn[9].pressed == 0) != 1) {
        return 0;
    }

    char *character = 0;
    CharTable_Get(menu->f28C, &character, listIndex, index);
    return character;
}
