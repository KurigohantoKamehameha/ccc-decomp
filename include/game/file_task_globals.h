#ifndef GAME_FILE_TASK_GLOBALS_H
#define GAME_FILE_TASK_GLOBALS_H

#include "game/dlist.h"

#ifdef __cplusplus
extern "C" {
#endif
extern DListNode g_FileTaskList;
extern int g_FileTaskLoader;
extern void *g_FileTaskPool;
#ifdef __cplusplus
}
#endif

#endif
