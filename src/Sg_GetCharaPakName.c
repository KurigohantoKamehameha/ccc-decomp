#include "game/save.h"

extern char D_089B99A4[1];
extern char D_089B99B4[1];
extern char D_089B99C4[1];
extern char D_089B99D4[1];
extern char D_089B99E4[1];
extern char D_089B99F4[1];
extern char D_089B9A04[1];
extern char D_089B9A14[1];
extern char D_089B9A24[1];
extern char D_089B9A34[1];
extern char D_089B9A44[1];
extern char D_089B9A54[1];
struct MenuState;
extern int Sg_IsUnlocked(struct MenuState *menu, int entry);

char *Sg_GetCharaPakName(struct MenuState *menu, int entry)
{
    if (Sg_IsUnlocked(menu, entry) != 0) {
        switch (entry) {
        case 8:
            return D_089B99A4;
        case 7:
            return D_089B99B4;
        case 6:
            switch (g_Save.f38) {
            case 17: return D_089B99C4;
            case 18: return D_089B99D4;
            case 19: return D_089B99E4;
            case 20: return D_089B99F4;
            }
            break;
        case 5:
            return D_089B9A04;
        case 4:
            return D_089B9A14;
        case 3:
            return D_089B9A24;
        case 2:
            return D_089B9A34;
        case 1:
            return D_089B9A44;
        case 0:
            return D_089B9A54;
        }
    }
    return 0;
}
