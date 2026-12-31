#ifndef GAME_MOVIE_GLOBALS_H
#define GAME_MOVIE_GLOBALS_H

#include "game/ref.h"
#include "game/movie_playback.h"

enum MovieInitFlag {
    MOVIE_INIT_MPEG = 0x1,
    MOVIE_INIT_RING = 0x2,
    MOVIE_INIT_DECODER = 0x4,
    MOVIE_INIT_FILE = 0x8
};

#ifdef __cplusplus
extern "C" {
#endif
extern REF(void) g_MovieAccessUnits;
extern REF(void) g_MovieAtracEsBuffer;
extern REF(void) g_MovieAvcEsBuffer;
extern int g_MovieDecodeTarget;
extern int g_MovieFile;
extern int g_MovieFrameTicks;
extern int g_MovieHasAudio;
extern int g_MovieInitFlags;
extern int g_MovieMissedFrames;
extern int g_MovieMpeg;
extern int g_MovieMpegRing;
extern REF(void) g_MovieMpegWork;
extern MoviePlayback g_MoviePlayback;
extern int g_MovieReadThread;
extern int g_MovieShownFrames;
extern REF(void) g_MovieStreams[2];
extern int g_MovieBuffered;
#ifdef __cplusplus
}
#endif

#endif
