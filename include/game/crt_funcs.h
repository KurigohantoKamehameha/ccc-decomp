#ifndef GAME_CRT_FUNCS_H
#define GAME_CRT_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int Crt_CallHook(void);
void Crt_FreeHeap(void);
void *Crt_Sbrk(int incr);
int Crt_Start(int n, void *arg);
int Crt_UserMain(int, void *);
int Crt_Write(int fd, const void *buf, int n);
#ifdef __cplusplus
}
#endif

#endif
