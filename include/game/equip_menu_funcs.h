#ifndef GAME_EQUIP_MENU_FUNCS_H
#define GAME_EQUIP_MENU_FUNCS_H

struct EquipMenu;
struct EquipMenuParams;
struct EquipParam;
struct MethodPtr;
struct Phase;
struct Vec2;

extern "C" {
void EquipMenu_BindMotionParts(char *s);
void EquipMenu_CallState(const void *f, void *o);
void EquipMenu_Close(void);
int EquipMenu_Ctor(EquipMenu *equipMenu, unsigned int param_2, unsigned int param_3);
void EquipMenu_DrawDetail(EquipMenu *equipMenu, EquipParam *equipParam);
void EquipMenu_DrawNumber(void *, const Vec2 *position, int number, int layer);
void EquipMenu_Dtor(EquipMenu *menu, int f);
void EquipMenu_Finish(EquipMenu *menu);
void EquipMenu_HideIcons(void *sArg);
int EquipMenu_IsDone(void);
int EquipMenu_IsFirstListSelected(EquipMenu *menu);
unsigned char EquipMenu_IsReady(void);
int EquipMenu_IsSecondListSelected(EquipMenu *menu);
void EquipMenu_LoadPack(EquipMenu *menu);
bool EquipMenu_Open(int a, int b);
int EquipMenu_ReleasePack(EquipMenu *menu);
void EquipMenu_SetParam(Phase *state, const EquipMenuParams *equipMenuParams);
int EquipMenu_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void EquipMenu_StaticInit(void);
void EquipMenu_Trap(void);
void EquipMenu_UpdateTab(EquipMenu *menu);
}

#endif
