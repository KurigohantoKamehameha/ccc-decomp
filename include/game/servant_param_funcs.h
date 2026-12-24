#ifndef GAME_SERVANT_PARAM_FUNCS_H
#define GAME_SERVANT_PARAM_FUNCS_H

typedef struct ServantParam ServantParam;

#ifdef __cplusplus
extern "C" {
#endif
unsigned int ServantParam_Copy(ServantParam *servantParam, unsigned int param_2, unsigned int level);
ServantParam *ServantParam_Ctor(ServantParam *param);
void ServantParam_SetLevel(int level, ServantParam *params);
void ServantParam_StaticInit(void);
#ifdef __cplusplus
}
#endif

#endif
