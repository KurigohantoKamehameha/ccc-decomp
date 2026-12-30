#ifndef GAME_BEGINNING_FUNCS_H
#define GAME_BEGINNING_FUNCS_H

typedef struct Beginning Beginning;

#ifdef __cplusplus
extern "C" {
#endif
Beginning *Beginning_Ctor(Beginning *beginning);
void Beginning_Draw(Beginning *s);
void Beginning_Dtor(Beginning *t, int flags);
int Beginning_GetRemainingCount(Beginning *self, int round);
int Beginning_GetRoundImage(Beginning *self, int round);
int Beginning_IsOpen(void);
void Beginning_LoadAssets(Beginning *o);
void Beginning_Open(void);
void Beginning_ReleasePack(Beginning *beginning);
void Beginning_RequestPack(Beginning *s);
void Beginning_Update(Beginning *a0);
#ifdef __cplusplus
}
#endif

#endif
