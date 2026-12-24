#include "game/pad.h"
#include "game/name_entry.h"

extern "C" {
extern int CharTable_Get(void *table, char **character, unsigned int listIndex, unsigned int characterIndex);

char *NameEntry_GetPressedKanji(NameEntry *menu)
{
    if (menu->tableMode != 3) {
        return 0;
    }
    int listIndex = menu->kanjiRow;
    if (listIndex < 0) {
        return 0;
    }

    int column = menu->column;
    if (column == 0) {
        return 0;
    }

    int index = (int)(20u * ((unsigned int)menu->tab + menu->kanjiScroll) + column);
    if (index < 0) {
        return 0;
    }
    if ((unsigned char)(g_Pad.btn[9].pressed == 0) != 1) {
        return 0;
    }

    char *character = 0;
    CharTable_Get(menu->kanjiTable, &character, listIndex, index);
    return character;
}
}
