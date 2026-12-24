#include "game/item_menu.h"

struct PMF { short d; short i; void *f; };

extern "C" char s_pack_itemmenu[1];
extern "C" struct PMF ItemMenu_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void ItemMenu_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void ItemMenu_SetState(void *, const struct PMF *, bool);
extern "C" void ItemMenu_LoadPack(struct ItemMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_itemmenu, 0, -1, 0, 0);
        ItemMenu_SetPhase(((char *)&menu->state), 1);
        break;
    case 1:
        if (!Pak_PendingCount()) ItemMenu_SetState(((char *)&menu->state), &ItemMenu_LoadAssets_method, false);
        break;
    }
}
