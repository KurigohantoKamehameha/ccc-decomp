#ifndef GAME_BATTLE_FADE_FUNCS_H
#define GAME_BATTLE_FADE_FUNCS_H

struct BattleFade;
struct BattleFadeView;

extern "C" {
void *BattleFade_Ctor(BattleFade *fade);
void BattleFade_Draw(BattleFade *fade);
void BattleFade_Dtor(int arg0, int arg1);
void BattleFade_Update(BattleFadeView *view);
}

#endif
