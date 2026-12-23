#include "game/mob.h"
#include "game/selection_parts.h"
extern "C" char D_089BBAF8[1];
extern "C" char D_089BBAFC[1];
extern "C" char D_089BBAB0[1];
extern "C" int Mob_FindPart(void *, const char *);
extern "C" void Mob_SetPartImage(void *, int, int, int);

extern "C" void Shop_UpdateTabAndHelpIcons(SelectScreen *shop)
{
    int icon = -1;
    int frame = -1;
    int isNew = 0;
    switch (shop->fBC) {
    case 1:
        icon = 0x19009C;
        frame = 0x1900A8;
        isNew = shop->fC8;
        break;
    case 2:
        icon = 0x19009D;
        frame = 0x1900A9;
        isNew = shop->fE8;
        break;
    }
    int part = Mob_FindPart(((Mob *)shop->f48)->layout, D_089BBAF8);
    if (part != -1) Mob_SetPartImage(((Mob *)shop->f48)->layout, part, 0, icon);
    part = Mob_FindPart(((Mob *)shop->f48)->layout, D_089BBAFC);
    if (part != -1) Mob_SetPartImage(((Mob *)shop->f48)->layout, part, 0, frame);
    part = Mob_FindPart(((Mob *)shop->f48)->layout, D_089BBAB0);
    if (part != -1) {
        if (isNew) Mob_SetPartImage(((Mob *)shop->f48)->layout, part, 0, 0x1340011);
        else Mob_SetPartImage(((Mob *)shop->f48)->layout, part, 0, -1);
    }
}
