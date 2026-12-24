#ifndef GAME_PAK_FUNCS_H
#define GAME_PAK_FUNCS_H

extern "C" {
int Pak_IsIdle(int a, int b, int c, int d);
int Pak_Open(const char *name, unsigned int flags, int mode, int a, int b);
void Pak_PendingCount(void);
void Pak_Release(int arg0);
int Pak_ReleaseByName(int x);
int Pak_Request(const char *name, unsigned int flags, int heap, void *(*create)(int, int), void (*release)(void *));
}

#endif
