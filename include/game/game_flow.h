#ifndef GAME_GAME_FLOW_H
#define GAME_GAME_FLOW_H

#include "game/vec.h"

enum ScenePhase {
    SCENE_OPEN = 0,
    SCENE_OPENING = 1,
    SCENE_RUNNING = 2,
    SCENE_CLOSE = 3,
    SCENE_CLOSING = 4
};

typedef struct GameFlow {
    int scene;
    int phase;
    int onClose;
    int onOpened;
    int loadScene;
    int loadPhase;
} GameFlow;

#endif
