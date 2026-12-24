#ifndef GAME_EVENT_UI_GLOBALS_H
#define GAME_EVENT_UI_GLOBALS_H

typedef struct EventUI EventUI;

#ifdef __cplusplus
extern "C" {
#endif
extern EventUI *g_EventUI;
extern char EventUI_vtable[];
#ifdef __cplusplus
}
#endif

#endif
