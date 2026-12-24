#ifndef GAME_LOAD_WAIT_GLOBALS_H
#define GAME_LOAD_WAIT_GLOBALS_H

typedef struct LoadWait LoadWait;

#ifdef __cplusplus
extern "C" {
#endif
extern LoadWait *g_LoadWait;
extern char LoadWait_vtable[];
#ifdef __cplusplus
}
#endif

#endif
