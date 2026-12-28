#ifndef GAME_GAME_FLAG_GUARD_FUNCS_H
#define GAME_GAME_FLAG_GUARD_FUNCS_H

typedef struct GameFlagGuard GameFlagGuard;

#ifdef __cplusplus
extern "C" {
#endif
GameFlagGuard *GameFlagGuard_Ctor(GameFlagGuard *guard);
void GameFlagGuard_Dtor(void *guard, int flag);
void GameFlagGuard_Restore(unsigned char *wasSet);
void GameFlagGuard_Set(GameFlagGuard *guard);
#ifdef __cplusplus
}
#endif

#endif
