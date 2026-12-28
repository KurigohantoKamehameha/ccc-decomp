#ifndef GAME_GAME_UI_FUNCS_H
#define GAME_GAME_UI_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int GameUi_GetDialogFrameLayer(void);
int GameUi_GetNamePlateLayer(void);
void GameUi_SetDialogFrameLayer(int layer);
void GameUi_SetDialogTextLayer(int layer);
void GameUi_SetNamePlateLayer(int layer);
#ifdef __cplusplus
}
#endif

#endif
