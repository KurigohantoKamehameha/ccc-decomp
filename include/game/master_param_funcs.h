#ifndef GAME_MASTER_PARAM_FUNCS_H
#define GAME_MASTER_PARAM_FUNCS_H

struct State;

extern "C" {
void MasterParam_CalcMaxMp(State *s, int arg1);
int MasterParam_Copy(void *arg0, int arg1);
}

#endif
