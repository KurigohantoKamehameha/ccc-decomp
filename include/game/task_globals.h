#ifndef GAME_TASK_GLOBALS_H
#define GAME_TASK_GLOBALS_H

typedef struct Task Task;

#ifdef __cplusplus
extern "C" {
#endif
extern Task *g_RootTask;
extern char Task_vtable[];
#ifdef __cplusplus
}
#endif

#endif
