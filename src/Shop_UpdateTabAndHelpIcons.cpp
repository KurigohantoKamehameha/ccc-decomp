struct Mob {
    int f0;
    void *parts;
};
struct Shop {
    char pad0[0x48];
    Mob *mob;
    char pad4C[0x70];
    int mode;
    char padC0[0x8];
    int itemNew;
    char padCC[0x1C];
    int charaNew;
};
extern "C" char D_089BBAF8[1];
extern "C" char D_089BBAFC[1];
extern "C" char D_089BBAB0[1];
extern "C" int Mob_FindPart(void *, const char *);
extern "C" void Mob_SetPartImage(void *, int, int, int);

extern "C" void Shop_UpdateTabAndHelpIcons(Shop *shop)
{
    int icon = -1;
    int frame = -1;
    int isNew = 0;
    switch (shop->mode) {
    case 1:
        icon = 0x19009C;
        frame = 0x1900A8;
        isNew = shop->itemNew;
        break;
    case 2:
        icon = 0x19009D;
        frame = 0x1900A9;
        isNew = shop->charaNew;
        break;
    }
    int part = Mob_FindPart(shop->mob->parts, D_089BBAF8);
    if (part != -1) Mob_SetPartImage(shop->mob->parts, part, 0, icon);
    part = Mob_FindPart(shop->mob->parts, D_089BBAFC);
    if (part != -1) Mob_SetPartImage(shop->mob->parts, part, 0, frame);
    part = Mob_FindPart(shop->mob->parts, D_089BBAB0);
    if (part != -1) {
        if (isNew) Mob_SetPartImage(shop->mob->parts, part, 0, 0x1340011);
        else Mob_SetPartImage(shop->mob->parts, part, 0, -1);
    }
}
