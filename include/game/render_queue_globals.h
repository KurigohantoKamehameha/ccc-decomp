#ifndef GAME_RENDER_QUEUE_GLOBALS_H
#define GAME_RENDER_QUEUE_GLOBALS_H

#include "game/ref.h"

#ifdef __cplusplus
extern "C" {
#endif
extern char g_MainDrawBuffer[];
extern REF(char) g_MainDrawQueue;
extern REF(char) g_OverlayDrawQueue;
extern REF(REF(char)) g_RenderQueue;
extern REF(char) D_08B672D4;
#ifdef __cplusplus
}
#endif

#endif
