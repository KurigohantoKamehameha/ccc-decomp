#ifndef GAME_SERVANT_PARAM_FUNCS_H
#define GAME_SERVANT_PARAM_FUNCS_H

struct ServantParam;

extern "C" {
unsigned int ServantParam_Copy(ServantParam *servantParam, unsigned int param_2, unsigned int level);
ServantParam *ServantParam_Ctor(ServantParam *param);
void ServantParam_SetLevel(int level, ServantParam *params);
void ServantParam_StaticInit(void);
}

#endif
