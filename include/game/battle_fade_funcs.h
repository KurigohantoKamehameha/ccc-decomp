#ifndef GAME_BATTLE_FADE_FUNCS_H
#define GAME_BATTLE_FADE_FUNCS_H

typedef struct BattleFade BattleFade;

#ifdef __cplusplus
extern "C" {
#endif
void *BattleFade_Ctor(BattleFade *fade);
void BattleFade_Draw(BattleFade *fade);
void BattleFade_Dtor(int arg0, int arg1);
void BattleFade_Update(BattleFade *view);
#ifdef __cplusplus
}
#endif

#endif
