#ifndef GAME_BACKLOG_GLOBALS_H
#define GAME_BACKLOG_GLOBALS_H

typedef struct Task Task;

#ifdef __cplusplus
extern "C" {
#endif
extern Task *g_Backlog;
extern char Backlog_vtable[];
#ifdef __cplusplus
}
#endif

#endif
