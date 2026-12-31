#ifndef GAME_CHOICE_FUNCS_H
#define GAME_CHOICE_FUNCS_H

#include "game/addr.h"

typedef struct Choice Choice;

#ifdef __cplusplus
extern "C" {
#endif
int Choice_ClearBg(void);
void Choice_Close(void);
void Choice_Commit(int row);
Choice *Choice_Ctor(Choice *choice);
void Choice_Draw(Choice *s, int row);
void Choice_DrawAll(Choice *choice, int unused, int unused2, int unused3);
void Choice_DrawTask(Addr choice, int x, int y, int alpha);
void Choice_Dtor(Choice *t, int flags);
int Choice_IsActive(void);
int Choice_IsDone(void);
void Choice_LoadAssets(Choice *choice);
void Choice_Open(void);
void Choice_PositionCursor(Choice *choice);
void Choice_Prepare(int p0);
void Choice_SetItem(int row, char *text, unsigned char disabled);
void Choice_SetupParts(Choice *s0, int s1, int unused);
void Choice_Update(Choice *choice);
void Choice_UpdateInput(Choice *a0);
#ifdef __cplusplus
}
#endif

#endif
