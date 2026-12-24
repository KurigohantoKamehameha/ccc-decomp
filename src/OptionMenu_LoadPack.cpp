#include "game/option_menu.h"
#include "game/state_prop.h"

extern "C" char s_pack_optionmenu[1];
extern "C" MethodPtr OptionMenu_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void OptionMenu_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void OptionMenu_SetState(void *, const MethodPtr *, bool);

extern "C" void OptionMenu_LoadPack(struct OptionMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_optionmenu, 0, -1, 0, 0);
        OptionMenu_SetPhase(((char *)&menu->state), 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            OptionMenu_SetState(((char *)&menu->state), &OptionMenu_LoadAssets_method, false);
        break;
    }
}
