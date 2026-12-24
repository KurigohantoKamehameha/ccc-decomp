#ifndef GAME_GAME_FLOW_H
#define GAME_GAME_FLOW_H

#include "game/vec.h"

typedef struct GameFlow {
    int scene;
    int phase;
    int onClose;
    int onOpened;
    int loadScene;
    int loadPhase;
} GameFlow;

#endif
