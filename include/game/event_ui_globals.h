#ifndef GAME_EVENT_UI_GLOBALS_H
#define GAME_EVENT_UI_GLOBALS_H

#include "game/ref.h"

typedef struct EventUI EventUI;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(EventUI) g_EventUI;
extern char EventUI_vtable[];
#ifdef __cplusplus
}
#endif

#endif
