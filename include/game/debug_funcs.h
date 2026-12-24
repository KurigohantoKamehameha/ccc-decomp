#ifndef GAME_DEBUG_FUNCS_H
#define GAME_DEBUG_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int Debug_CallPrintHook(int a, int b, void *c);
void Debug_SetPrintHook(void *f);
#ifdef __cplusplus
}
#endif

#endif
