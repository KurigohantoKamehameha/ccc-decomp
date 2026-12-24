#ifndef GAME_SCREEN_BREAK_FUNCS_H
#define GAME_SCREEN_BREAK_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void ScreenBreak_BuildQuadMatrices(int arg0);
void ScreenBreak_BuildShardMatrices(int arg0);
void ScreenBreak_Draw(void);
void ScreenBreak_DrawQuads(int arg0);
void ScreenBreak_DrawShards(int arg0);
void ScreenBreak_FadeOut(void);
void ScreenBreak_InitQuads(void);
void ScreenBreak_InitShards(void);
int ScreenBreak_IsDone(void);
void ScreenBreak_Start(int kind);
void ScreenBreak_Update(void);
void ScreenBreak_UpdateMatrices(void);
void ScreenBreak_UpdateQuads(void);
void ScreenBreak_UpdateShards(void);
#ifdef __cplusplus
}
#endif

#endif
