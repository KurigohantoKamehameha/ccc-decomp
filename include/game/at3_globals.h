#ifndef GAME_AT3_GLOBALS_H
#define GAME_AT3_GLOBALS_H

#include "game/ref.h"

enum At3State {
    AT3_IDLE = 0,
    AT3_STARTED = 1,
    AT3_OPENED = 2,
    AT3_DECODING = 3
};

#ifdef __cplusplus
extern "C" {
#endif
extern int g_At3Delays[2];
extern unsigned char g_At3BlockDone[2];
extern REF(void) g_At3OutputBuffers[2];
extern unsigned char g_At3Playing[2];
extern int g_At3Positions[2];
extern int g_At3States[2];
extern unsigned char g_At3Stopping[2];
extern REF(void) g_At3StreamBuffers[2];
extern int g_At3Threads[2];
extern int g_At3Volumes[2];
#ifdef __cplusplus
}
#endif

#endif
