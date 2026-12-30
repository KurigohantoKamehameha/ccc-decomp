#ifndef GAME_MODE_SELECT_FUNCS_H
#define GAME_MODE_SELECT_FUNCS_H

typedef struct ModeSelect ModeSelect;

#ifdef __cplusplus
extern "C" {
#endif
int ModeSelect_Ctor(int menu);
void ModeSelect_Draw(ModeSelect *select);
void ModeSelect_DrawText(ModeSelect *select);
void ModeSelect_Dtor(ModeSelect *select, int flags);
int ModeSelect_IsOpen(void);
void ModeSelect_LoadAssets(ModeSelect *select);
void ModeSelect_Open(void);
void ModeSelect_Unload(ModeSelect *select);
void ModeSelect_Update(ModeSelect *modeSelect);
#ifdef __cplusplus
}
#endif

#endif
