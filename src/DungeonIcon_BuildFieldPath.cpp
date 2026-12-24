#include "game/save.h"
extern "C" {
extern Save g_Save;
extern const char D_08A1FC90[];
void *memset(void *, int, unsigned);
int sprintf(char *, const char *, ...);
const char *DungeonIcon_FindByChara(int, int);
}

inline void Put(char *o, int id)
{
    sprintf(o, D_08A1FC90, DungeonIcon_FindByChara(id, 0));
}

extern "C" void DungeonIcon_BuildFieldPath(char *out, int n, int kind)
{
    memset(out, 0, n);
    switch (kind) {
    case 1:
        Put(out, 0x2d7);
        break;
    case 2:
    case 3:
    case 4:
        Put(out, 0x2d5);
        break;
    case 5:
    case 6:
        Put(out, 0x2d4);
        break;
    case 7:
    case 8:
        Put(out, 0x2cb);
        break;
    case 9:
    case 10:
        Put(out, 0x2d9);
        break;
    case 11:
        Put(out, 0x2df);
        break;
    case 12:
        Put(out, 0x2c9);
        break;
    case 13:
        Put(out, 0x2c2);
        break;
    case 17:
        Put(out, 0x2bc);
        break;
    case 18:
        Put(out, 0x2ca);
        break;
    case 20:
        Put(out, 0x2d3);
        break;
    case 21:
        Put(out, 0x2cd);
        break;
    case 23:
        Put(out, 0x2c3);
        break;
    case 25:
        Put(out, 0x2d6);
        break;
    case 26:
        Put(out, 0x2cc);
        break;
    case 27:
        Put(out, 0x2d8);
        break;
    case 0: {
        int k = g_Save.chosenServantId;
        if (k == 0x11) {
            Put(out, g_Save.chosenServantCostume + 0x2CE);
        } else if (k == 0x12) {
            Put(out, g_Save.chosenServantCostume + 0x2BD);
        } else if (k == 0x13) {
            Put(out, g_Save.chosenServantCostume + 0x2DA);
        } else if (k == 0x14) {
            Put(out, g_Save.chosenServantCostume + 0x2C4);
        } else {
            Put(out, g_Save.chosenServantCostume + 0x2CE);
        }
        break;
    }
    }
}