#include "free_camera.h"

#include "../platform/platform.h"
#include "../settings.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/event_funcs.h"
#include "game/game_camera.h"
#include "game/camera_globals.h"
#include "game/game_flags.h"
#include "game/save.h"

extern "C" {
#include "../psp/kernel.h"
}

#include <math.h>
#include <string.h>

static const float PI = 3.14159265f;
static const float RADIANS = PI / 180.0f;
static const int STEPS_PER_SECOND = 30;
// Degrees per second with the stick at its edge and the usual sensitivity
static const float STICK_TURN = 130.0f;
static const float STICK_TILT = 60.0f;
// Degrees per point the mouse moves
static const float MOUSE_TURN = 0.1f;
static const float USUAL_SPEED = 5.0f;
// The part of the way to its new speed that the stick makes in a step
static const float STICK_START = 0.4f;
static const float STICK_STOP = 0.6f;
// How far the view may leave the angle the game gives it. Only dungeons have something to see above the horizon.
static const float MOST_DOWN = 10.0f;
static const float MOST_UP = 14.0f;
// The camera slows down in this last part before a limit.
static const float SOFT_PART = 6.0f;
// How long the hands have to be off before the game's own angle comes back while the player walks
static const int REST_STEPS = 60;
static const float RETURN_PART = 0.06f;
static const float SHAKE_LEFT = 0.15f;
static const float STEP_MICROSECONDS = 1000000.0f / STEPS_PER_SECOND;
static const float ROOM_WHILE_TURNING = 1.35f;

// All in degrees. A positive tilt lifts the camera.
static float s_Tilt;
static float s_TurnSpeed, s_TiltSpeed;
static int s_RestSteps;
static bool s_IsMoving;
// The sum of all turns, and what the last step added to the turn and the tilt other than by the mouse. That part spreads over the step.
static float s_Turned;
static float s_SlowTurn, s_SlowTilt;
static uint64_t s_StepTime;
static int s_Direction;
static bool s_IsFree;

static float Approach(float now, float wanted)
{
    const bool isStopping = wanted * wanted < now * now;
    return now + (wanted - now) * (isStopping ? STICK_STOP : STICK_START);
}

// Slow near the middle and fast at the edge
static void Curve(float *x, float *y)
{
    const float length = sqrtf(*x * *x + *y * *y);
    const float part = length > 1.0f ? 1.0f / length : length;
    *x *= part;
    *y *= part;
}

static float GetMostDown()
{
    return g_GameState.flags & GAME_DUNGEON ? MOST_DOWN : 0.0f;
}

float FreeCamera_LimitTilt(float tilt, float change)
{
    const float left = change > 0 ? MOST_UP - s_Tilt - tilt : s_Tilt + tilt + GetMostDown();
    if (left <= 0)
        return 0;
    if (left < SOFT_PART)
        change *= left / SOFT_PART;
    return change;
}

void FreeCamera_Rotate(float *eye, const float *target, float turn, float tilt)
{
    const float x = eye[0] - target[0];
    const float y = eye[1] - target[1];
    const float z = eye[2] - target[2];
    const float flat = sqrtf(x * x + z * z);
    const float length = sqrtf(flat * flat + y * y);
    if (flat <= 0.0f)
        return;
    const float yaw = atan2f(x, z) + turn * RADIANS;
    const float pitch = atan2f(y, flat) + tilt * RADIANS;
    eye[0] = target[0] + sinf(yaw) * cosf(pitch) * length;
    eye[1] = target[1] + sinf(pitch) * length;
    eye[2] = target[2] + cosf(yaw) * cosf(pitch) * length;
}

static void Return(GameCamera *camera)
{
    const Actor *actor = Actor_FindByKind(camera->actorKind);
    if (s_RestSteps <= REST_STEPS || !actor || (actor->stickX == 0.0f && actor->stickY == 0.0f && !(actor->buttons[0] & 15)))
        return;
    s_Tilt -= s_Tilt * RETURN_PART;
}

void FreeCamera_Read(float *turn, float *tilt)
{
    PlatformLook look;
    Platform_ReadLook(&look);
    Curve(&look.stickX, &look.stickY);
    if (Settings_Get(SETTING_CAMERA_UPSIDE_DOWN)) {
        look.stickY = -look.stickY;
        look.mouseY = -look.mouseY;
    }
    const float turnPart = Settings_Get(SETTING_CAMERA_TURN) / USUAL_SPEED;
    const float tiltPart = Settings_Get(SETTING_CAMERA_TILT) / USUAL_SPEED;
    s_TurnSpeed = Approach(s_TurnSpeed, look.stickX * STICK_TURN * turnPart);
    s_TiltSpeed = Approach(s_TiltSpeed, look.stickY * STICK_TILT * tiltPart);
    s_IsMoving = look.stickX || look.stickY || look.mouseX || look.mouseY;
    *turn = s_TurnSpeed / STEPS_PER_SECOND + look.mouseX * MOUSE_TURN * turnPart;
    *tilt = s_TiltSpeed / STEPS_PER_SECOND + look.mouseY * MOUSE_TURN * tiltPart;
}

void FreeCamera_Turn(GameCamera *camera, int direction)
{
    float turn, tilt;
    if (camera->flags & (CAMERA_JUMP | CAMERA_SNAP_BEHIND_ACTOR)) {
        s_Tilt = 0;
        s_TurnSpeed = s_TiltSpeed = 0;
    }
    s_IsFree = Settings_Get(SETTING_CAMERA) != 0;
    if (!s_IsFree)
        return;
    const float before = s_Tilt;
    FreeCamera_Read(&turn, &tilt);
    const float mouseTilt = FreeCamera_LimitTilt(0, tilt - s_TiltSpeed / STEPS_PER_SECOND);
    turn *= -direction;
    tilt = FreeCamera_LimitTilt(0, tilt);
    if (s_IsMoving) {
        s_RestSteps = 0;
        camera->flags &= ~CAMERA_TURNING_BEHIND_ACTOR;
        camera->flags |= CAMERA_TURNED_BY_PLAYER;
    } else
        s_RestSteps++;
    if (camera->flags & CAMERA_TURNING_BEHIND_ACTOR)
        s_Tilt *= 0.8f;
    Return(camera);
    s_Tilt += tilt;
    s_Tilt = s_Tilt > MOST_UP ? MOST_UP : s_Tilt < -GetMostDown() ? -GetMostDown() : s_Tilt;
    s_StepTime = Kernel_GetVblankTime();
    s_Direction = direction;
    s_Turned += turn;
    s_SlowTurn = -direction * s_TurnSpeed / STEPS_PER_SECOND;
    s_SlowTilt = s_Tilt - before - mouseTilt;
    camera->angles.y += turn * RADIANS;
    if (camera->angles.y >= 2 * PI)
        camera->angles.y -= 2 * PI;
    else if (camera->angles.y <= -2 * PI)
        camera->angles.y += 2 * PI;
    // The camera follows the player with a delay. The hand should not feel that, so what is there turns at once.
    FreeCamera_Rotate(&camera->camera.eye.x, &camera->camera.target.x, turn, tilt);
}

void FreeCamera_Tilt(const GameCamera *camera, float *eye, const float *target)
{
    if (camera->mode == CAMERA_MODE_FOLLOW_NO_TURNING || Event_IsActive() || !Settings_Get(SETTING_CAMERA))
        s_Tilt = 0;
    if (s_Tilt != 0.0f)
        FreeCamera_Rotate(eye, target, 0, s_Tilt);
}

void FreeCamera_GetView(CameraView *view)
{
    view->isFree = s_IsFree && g_Camera;
    s_IsFree = false;
    if (!view->isFree)
        return;
    memcpy(view->eye, &g_Camera->camera.eye, sizeof(view->eye));
    memcpy(view->target, &g_Camera->camera.target, sizeof(view->target));
    view->turn = s_Turned;
    view->tilt = s_Tilt;
}

void FreeCamera_GetHand(float *turn, float *tilt)
{
    PlatformLook look;
    // Goes below 0 when the next step is late. Then the movement goes on for a while.
    const float left = 1.0f - (float)(int64_t)(Kernel_GetPictureTime() - s_StepTime) / STEP_MICROSECONDS;
    const float rest = left < -1.0f ? -1.0f : left > 1.0f ? 1.0f : left;
    Platform_PeekLook(&look);
    if (Settings_Get(SETTING_CAMERA_UPSIDE_DOWN))
        look.mouseY = -look.mouseY;
    *turn = s_Turned - s_SlowTurn * rest - s_Direction * look.mouseX * MOUSE_TURN * Settings_Get(SETTING_CAMERA_TURN) / USUAL_SPEED;
    *tilt = s_Tilt - s_SlowTilt * rest + FreeCamera_LimitTilt(0, look.mouseY * MOUSE_TURN * Settings_Get(SETTING_CAMERA_TILT) / USUAL_SPEED);
}

float FreeCamera_GetRoom()
{
    return s_IsMoving && Settings_Get(SETTING_RATE) > STEPS_PER_SECOND ? ROOM_WHILE_TURNING : 1.0f;
}

void FreeCamera_CalmShake(const GameCamera *camera, float *eye, float *target)
{
    if (!Settings_Get(SETTING_CALMS_SHAKES))
        return;
    // These start from where the camera is and not from where it was when the shake began.
    const bool isLoose = !Event_Get() &&
        (camera->shakeMode == CAMERA_SHAKE_RANDOM || camera->shakeMode == CAMERA_SHAKE_RANDOM_NO_RETURN);
    const float *stillEye = isLoose ? &camera->eye.x : &camera->shakeEye.x;
    const float *stillTarget = isLoose ? &camera->target.x : &camera->shakeTarget.x;
    for (int i = 0; i < 3; i++) {
        eye[i] = stillEye[i] + (eye[i] - stillEye[i]) * SHAKE_LEFT;
        target[i] = stillTarget[i] + (target[i] - stillTarget[i]) * SHAKE_LEFT;
    }
}
