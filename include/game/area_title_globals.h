#ifndef GAME_AREA_TITLE_GLOBALS_H
#define GAME_AREA_TITLE_GLOBALS_H

#include "game/ref.h"

typedef struct AreaTitle AreaTitle;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(AreaTitle) g_AreaTitle;
extern char AreaTitle_vtable[];
#ifdef __cplusplus
}
#endif

#endif
