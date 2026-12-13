#include "game/pad.h"

typedef struct {
    char pad[0x28C];
    char characters[0xC];
    int listIndex;
    int rowOffset;
    char pad2A0[0x70];
    int column;
    int row;
    char pad318[0x24];
    int state;
} NameEntry;

extern int func_089A2050(void *table, char **character, unsigned int listIndex, unsigned int characterIndex);

char *func_0888FD20(NameEntry *menu)
{
    if (menu->state != 3) {
        return 0;
    }
    int listIndex = menu->listIndex;
    if (listIndex < 0) {
        return 0;
    }

    int column = menu->column;
    if (column == 0) {
        return 0;
    }

    int index = (int)(20u * ((unsigned int)menu->row + menu->rowOffset) + column);
    if (index < 0) {
        return 0;
    }
    if ((unsigned char)(g_Pad.btn[9].pressed == 0) != 1) {
        return 0;
    }

    char *character = 0;
    func_089A2050(menu->characters, &character, listIndex, index);
    return character;
}
