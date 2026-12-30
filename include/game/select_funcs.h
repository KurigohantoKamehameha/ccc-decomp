#ifndef GAME_SELECT_FUNCS_H
#define GAME_SELECT_FUNCS_H

typedef struct Mob Mob;
typedef struct Select Select;

#ifdef __cplusplus
extern "C" {
#endif
void Select_Close(void);
void Select_CreateMob(Select *select);
Select *Select_Ctor(Select *select);
void Select_DrawTextAtPart(Select *select, Mob *o, int x, int y, const char *name, const char *text, int rgb);
void Select_Dtor(Select *t, int flags);
int Select_GetAreaId(Select *select, int row);
int Select_GetCurrentArea(Select *select);
int Select_GetEntryPoint(Select *o);
int Select_GetItemColor(Select *p, int id);
int Select_GetSelectedAreaId(Select *select);
void Select_JumpToArea(Select *select);
void Select_LoadAssets(void);
void Select_Open(void);
void Select_PositionCursor(Select *screen, int play);
int Select_Show(void);
void Select_Update(Select *s);
void Select_UpdateItemColors(Select *m);
void Select_UpdateLayout(Select *select);
#ifdef __cplusplus
}
#endif

#endif
