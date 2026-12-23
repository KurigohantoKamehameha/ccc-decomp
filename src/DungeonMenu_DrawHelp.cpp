struct Item {
    char pad0[0x64];
    char name[1];
};
struct Mob {
    int f0;
    void *parts;
};
struct Shop {
    char pad0[0x48];
    Mob *mob;
    char pad4C[0x74];
    int mode;
    char padC4[0xC];
    int item;
    char padD4[0x1C];
    int chara;
};
extern "C" char D_089BBAEC[1];
extern "C" int Mob_FindPart(void *, const char *);
extern "C" Item *func_08804A78(int, int, int *);
extern "C" void *Actor_FindByKind(int);
extern "C" int func_088286D4(void *, int, int);
extern "C" const char *ChaData_Text4(int);
extern "C" void DungeonMenu_DrawTextAtPart(Shop *, Mob *, int, int, float, float, const char *, int, int);

extern "C" void DungeonMenu_DrawHelp(Shop *shop)
{
    int part = Mob_FindPart(shop->mob->parts, D_089BBAEC);
    if (part == -1) return;
    switch (shop->mode) {
    case 1: {
        Item *item = func_08804A78(shop->item, 1, 0);
        if (!item) return;
        DungeonMenu_DrawTextAtPart(shop, shop->mob, -1, part, 0.0f, 0.0f, item->name, -1, 0);
        break;
    }
    case 2: {
        int id = func_088286D4(Actor_FindByKind(0), shop->chara, 1);
        DungeonMenu_DrawTextAtPart(shop, shop->mob, -1, part, 0.0f, 0.0f, ChaData_Text4(id), -1, 0);
        break;
    }
    }
}
