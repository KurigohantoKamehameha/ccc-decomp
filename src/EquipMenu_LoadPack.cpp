#include "game/equip_menu.h"

struct PMF { short d; short i; void *f; };

extern "C" char s_pack_equip[1];
extern "C" struct PMF Equip_LoadAssets_method;
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void Task_SetPhase(void *, int);
extern "C" int Pak_PendingCount(void);
extern "C" void Task_SetState(void *, const struct PMF *, bool);
extern "C" void EquipMenu_LoadPack(struct EquipMenu *menu)
{
    switch (menu->state.phase) {
    case 0:
        Pak_Request(s_pack_equip, 0, -1, 0, 0);
        Task_SetPhase(((char *)&menu->state), 1);
        break;
    case 1:
        if (!Pak_PendingCount()) Task_SetState(((char *)&menu->state), &Equip_LoadAssets_method, false);
        break;
    }
}
