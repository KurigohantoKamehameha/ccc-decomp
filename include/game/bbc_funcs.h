#ifndef GAME_BBC_FUNCS_H
#define GAME_BBC_FUNCS_H

typedef struct Advice Advice;

#ifdef __cplusplus
extern "C" {
#endif
void Bbc_LoadAssets(Advice *menu);
void Bbc_Unload(Advice *advice);
#ifdef __cplusplus
}
#endif

#endif
