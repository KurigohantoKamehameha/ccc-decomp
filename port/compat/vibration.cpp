#include "vibration.h"

#include "../platform/platform.h"
#include "game/game_camera.h"

extern "C" float sqrtf(float value);

// A shake that moves the view by this part of the distance to what it looks at is as strong as the motors can be.
// The heaviest hits in battle reach it, a light trembling has about a third.
static const float STRONGEST = 0.15f;
// Weaker than this the motors only hum.
static const float WEAKEST = 0.15f;
// A little longer than a step of the game, so that it goes on without gaps, but stops by itself when the game is paused.
static const int LENGTH = 100;

static float GetLarger(float a, float b)
{
    a = a < 0 ? -a : a;
    b = b < 0 ? -b : b;
    return a > b ? a : b;
}

static float GetStrength(const GameCamera *camera)
{
    const float whole = GetLarger(camera->shakeX, camera->shakeY);
    const float along = camera->shakeFrames > 0 ? (float)camera->shakeFrame / camera->shakeFrames : 1.0f;
    if (camera->shakeMode == CAMERA_SHAKE_FADE_OUT)
        return whole * (1.0f - along);
    return camera->shakeMode == CAMERA_SHAKE_FADE_IN ? whole * along : whole;
}

void Vibration_FollowCamera(const GameCamera *camera)
{
    const float x = camera->target.x - camera->eye.x;
    const float y = camera->target.y - camera->eye.y;
    const float z = camera->target.z - camera->eye.z;
    const float distance = sqrtf(x * x + y * y + z * z);
    const float moved = GetStrength(camera);
    float strength;
    if (moved <= 0.0f || distance <= 0.0f)
        return;
    strength = moved / distance / STRONGEST;
    if (strength > 1.0f)
        strength = 1.0f;
    Platform_Vibrate(WEAKEST + (1.0f - WEAKEST) * strength, LENGTH);
}
