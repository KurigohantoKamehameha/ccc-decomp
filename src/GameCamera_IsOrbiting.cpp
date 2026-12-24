#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int GameCamera_IsOrbiting(GameCamera *camera)
{
    if ((camera->orbitXFrames != 0) || (camera->orbitYFrames != 0) || (camera->dollyFrames != 0)) {
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
