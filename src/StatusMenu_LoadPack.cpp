#include "game/status_menu.h"

struct PMF { short d; short i; void *f; };

extern "C" char s_pack_statusmenu[1];
extern "C" struct PMF StatusMenu_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void StatusMenu_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void StatusMenu_SetState(void *, const struct PMF *, bool);
extern "C" void StatusMenu_LoadPack(struct StatusMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_statusmenu, 0, -1, 0, 0);
        StatusMenu_SetPhase(((char *)&menu->state), 1);
        break;
    case 1:
        if (!Pak_PendingCount()) StatusMenu_SetState(((char *)&menu->state), &StatusMenu_LoadAssets_method, false);
        break;
    }
}
