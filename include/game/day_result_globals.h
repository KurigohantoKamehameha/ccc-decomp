#ifndef GAME_DAY_RESULT_GLOBALS_H
#define GAME_DAY_RESULT_GLOBALS_H

typedef struct DayResult DayResult;

#ifdef __cplusplus
extern "C" {
#endif
extern DayResult *g_DayResult;
extern int g_SurfaceAdditive;
extern const char *g_DayResultFaceParts[2];
extern char DayResult_vtable[];
#ifdef __cplusplus
}
#endif

#endif
