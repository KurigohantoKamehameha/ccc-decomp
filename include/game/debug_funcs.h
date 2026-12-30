#ifndef GAME_DEBUG_FUNCS_H
#define GAME_DEBUG_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int Debug_CallPowerHook(int a, int b, void *c);
void Debug_SetPowerHook(void *hook);
#ifdef __cplusplus
}
#endif

#endif
