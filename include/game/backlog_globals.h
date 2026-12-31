#ifndef GAME_BACKLOG_GLOBALS_H
#define GAME_BACKLOG_GLOBALS_H

#include "game/ref.h"

typedef struct Task Task;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(Task) g_Backlog;
extern char Backlog_vtable[];
#ifdef __cplusplus
}
#endif

#endif
