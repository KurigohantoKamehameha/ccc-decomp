#ifndef GAME_DAY_RESULT_GLOBALS_H
#define GAME_DAY_RESULT_GLOBALS_H

#include "game/ref.h"

typedef struct DayResult DayResult;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(DayResult) g_DayResult;
extern int g_SurfaceAdditive;
extern REF(const char) g_DayResultFaceParts[2];
extern char DayResult_vtable[];
#ifdef __cplusplus
}
#endif

#endif
