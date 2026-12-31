#ifndef GAME_TRIGGER_USE_GLOBALS_H
#define GAME_TRIGGER_USE_GLOBALS_H

#include "game/ref.h"

typedef struct TriggerUse TriggerUse;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(TriggerUse) g_TriggerUse;
extern char TriggerUse_vtable[];
#ifdef __cplusplus
}
#endif

#endif
