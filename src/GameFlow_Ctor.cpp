#include "game/game_flow.h"

extern "C" GameFlow* GameFlow_Ctor(GameFlow* p0){ p0->scene = 0; p0->phase = 0; p0->sceneFactory = 0; p0->phaseFactory = 0; p0->loadScene = 0; p0->loadPhase = 0; return p0; }
