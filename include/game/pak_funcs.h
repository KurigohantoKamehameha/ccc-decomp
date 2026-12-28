#ifndef GAME_PAK_FUNCS_H
#define GAME_PAK_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int Pak_IsIdle(void);
int Pak_Open(const char *name, unsigned int flags, int heap, int create, int release);
int Pak_PendingCount(void);
void Pak_Release(int name);
void Pak_ReleaseByName(int name);
int Pak_Request(const char *name, unsigned int flags, int heap, void *(*create)(int, int), void (*release)(void *));
#ifdef __cplusplus
}
#endif

#endif
