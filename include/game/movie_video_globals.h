#ifndef GAME_MOVIE_VIDEO_GLOBALS_H
#define GAME_MOVIE_VIDEO_GLOBALS_H

#include "game/ref.h"

typedef struct MovieVideo MovieVideo;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(MovieVideo) g_MovieVideo;
extern int g_MovieVideoThread;
#ifdef __cplusplus
}
#endif

#endif
