#ifndef GAME_CHOICE_FUNCS_H
#define GAME_CHOICE_FUNCS_H

typedef struct Card Card;
typedef struct Choice Choice;

#ifdef __cplusplus
extern "C" {
#endif
int Choice_ClearBg(void);
void Choice_Close(void);
void Choice_Commit(int p0);
int Choice_Ctor(int param_1);
void Choice_Draw(Choice *s, int i);
void Choice_DrawAll(Choice *o, int arg1, int arg2, int arg3);
void Choice_DrawTask(int a, int b, int c, int d);
void Choice_Dtor(Choice *t, int f);
int Choice_IsActive(void);
int Choice_IsDone(void);
void Choice_LoadAssets(int param_1);
void Choice_Open(void);
void Choice_PositionCursor(Choice *screen);
void Choice_Prepare(int p0);
void Choice_SetItem(int param_1, char *param_2, unsigned char param_3);
void Choice_SetupParts(Choice *s0, int s1, int arg2);
void Choice_Update(Card *card);
void Choice_UpdateInput(Choice *a0);
#ifdef __cplusplus
}
#endif

#endif
