#ifndef GAME_GAME_FLAG_GUARD_FUNCS_H
#define GAME_GAME_FLAG_GUARD_FUNCS_H

struct GameFlagGuard;

extern "C" {
GameFlagGuard *GameFlagGuard_Ctor(GameFlagGuard *guard);
void GameFlagGuard_Dtor(void *p, int flag);
void GameFlagGuard_Restore(unsigned char *arg0);
void GameFlagGuard_Set(GameFlagGuard *guard);
}

#endif
