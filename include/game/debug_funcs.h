#ifndef GAME_DEBUG_FUNCS_H
#define GAME_DEBUG_FUNCS_H

extern "C" {
int Debug_CallPrintHook(int a, int b, void *c);
void Debug_SetPrintHook(void *f);
}

#endif
