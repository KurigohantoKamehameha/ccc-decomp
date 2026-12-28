#ifndef GAME_HUNTING_FUNCS_H
#define GAME_HUNTING_FUNCS_H

typedef struct HuntingGet HuntingGet;

#ifdef __cplusplus
extern "C" {
#endif
void Hunting_LoadAssets(void);
void Hunting_LoadAssets2(HuntingGet *huntingGet);
void Hunting_RequestPack(int index);
#ifdef __cplusplus
}
#endif

#endif
