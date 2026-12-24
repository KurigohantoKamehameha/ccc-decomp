#include "game/equip_menu.h"

extern struct EquipMenu *g_EquipMenu;
void EquipMenu_SetParam(void *, EquipMenuParams *);
void EquipMenu_Start(void){ if (g_EquipMenu) { EquipMenuParams p; struct EquipMenu *o = g_EquipMenu; p.f0 = o->params.f0; p.f4 = o->params.f4; p.f8 = o->params.f8; p.fC = o->params.fC; p.f10 = o->params.f10; p.f14 = o->params.f14; p.f18 = o->params.f18; p.f19 = o->params.f19; p.f18 = 1; p.f0 = 0; p.f4 = 0; EquipMenu_SetParam(((char *)&o->state), &p); } }
