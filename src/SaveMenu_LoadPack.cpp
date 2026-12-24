#include "game/save_menu.h"
#include "game/state_prop.h"

extern "C" char s_pack_savemenu[1];
extern "C" MethodPtr SaveMenu_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void SaveMenu_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void SaveMenu_SetState(void *, const MethodPtr *, bool);

extern "C" void SaveMenu_LoadPack(struct SaveMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_savemenu, 0, -1, 0, 0);
        SaveMenu_SetPhase(((char *)&menu->state), 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            SaveMenu_SetState(((char *)&menu->state), &SaveMenu_LoadAssets_method, false);
        break;
    }
}
