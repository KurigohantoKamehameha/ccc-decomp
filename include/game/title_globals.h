#ifndef GAME_TITLE_GLOBALS_H
#define GAME_TITLE_GLOBALS_H

#include "game/ref.h"

typedef struct Title Title;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(Title) g_Title;
extern int g_TitleEffectPack;
extern int g_TitleResult;
extern int g_TitleText;
extern unsigned int g_TitleTextSize;
extern char Title_vtable[];
#ifdef __cplusplus
}
#endif

#endif
