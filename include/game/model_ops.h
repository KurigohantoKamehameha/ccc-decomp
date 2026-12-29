#ifndef GAME_MODEL_OPS_H
#define GAME_MODEL_OPS_H

#include "game/bool.h"
#include "game/model.h"

// The bool parameter keeps the original's 0/1 conversion.
inline void SetMotionPaused(Model *model, bool paused)
{
    model->motionPaused = paused;
}

inline void SetUvPaused(Model *model, bool paused)
{
    model->uvPaused = paused;
}

inline void SetColorPaused(Model *model, bool paused)
{
    model->colorPaused = paused;
}

inline void SetMaterialPaused(Model *model, bool paused)
{
    model->materialPaused = paused;
}

#endif
