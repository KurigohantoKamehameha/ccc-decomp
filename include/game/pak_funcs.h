#ifndef GAME_PAK_FUNCS_H
#define GAME_PAK_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
int Pak_IsIdle(void);
Addr Pak_Open(const char *name, unsigned int flags, int heap, Addr create, Addr release);
int Pak_PendingCount(void);
void Pak_Release(Addr name);
void Pak_ReleaseByName(Addr name);
int Pak_Request(const char *name, unsigned int flags, int heap, void *(*create)(int, int), void (*release)(void *));
#ifdef __cplusplus
}
#endif

#endif
