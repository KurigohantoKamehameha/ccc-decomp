#include "photo_mode.h"

#include "../dialog/notice.h"
#include "../platform/platform.h"
#include "../settings.h"
#include "free_camera.h"
#include "game/battle_funcs.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/event_funcs.h"
#include "game/field_funcs.h"
#include "game/frame_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/save.h"
#include "game/screen_fx_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"

#include <math.h>

static const float MOST_ZOOM = 4.0f;
static const float ZOOM_STEP = 1.03f;
static const float ZOOM_WHEEL = 1.15f;
static const float DEGREES = 180.0f / 3.14159265f;
// The message goes away first, and the pictures between two steps need a moment.
static const int STEPS_BEFORE_PICTURE = 3;

static const char *const s_Help[LANGUAGE_COUNT] = {"フォトモード（試験的）　○撮影　Ｌ／Ｒズーム　×戻る", "Photo mode (experimental): × take, L/R zoom, ○ back", "拍照模式（试验）　○拍照　Ｌ／Ｒ缩放　×返回"};
static const char *const s_Saved[LANGUAGE_COUNT] = {"写真を保存しました", "Picture saved", "照片已保存"};
static const char *const s_NotHere[LANGUAGE_COUNT] = {"ここでは使えません", "Not possible here", "此处无法使用"};
static const char *const s_Hidden[LANGUAGE_COUNT] = {"表示 OFF", "Interface off", "界面 OFF"};
static const char *const s_Shown[LANGUAGE_COUNT] = {"表示 ON", "Interface on", "界面 ON"};

static bool s_IsHiding;
static bool s_IsOn;
static bool s_CanTurn;
static int s_StepsLeft;
static float s_Turn, s_Tilt, s_Zoom;

bool PhotoMode_HidesInterface()
{
    return s_IsHiding || s_IsOn;
}

static bool CanStart()
{
    return (Field_Get() || Battle_Get()) && g_Camera && !g_GameState.pauseMode && ScreenFx_IsFadeDone() &&
        ScreenFx_IsFieldFadeDone();
}

static bool IsPressed(int button)
{
    return g_Pad.btn[button].pressed == PAD_PRESSED;
}

static bool IsHeld(int button)
{
    return g_Pad.btn[button].pressed <= PAD_HELD;
}

static float Clamp(float value, float most)
{
    return value > most ? most : value < -most ? -most : value;
}

// A nearer view may be moved within what the game's own view shows. That never brings up anything unbuilt.
static float GetRoom(float side)
{
    return (atanf(side) - atanf(side / s_Zoom)) * DEGREES;
}

static void Move()
{
    const float side = tanf(g_Camera->camera.fov / 2);
    const float slow = 1 / s_Zoom;
    float turn, tilt;
    if (IsHeld(PAD_R) || IsHeld(PAD_UP))
        s_Zoom *= IsPressed(PAD_UP) ? ZOOM_WHEEL : ZOOM_STEP;
    if (IsHeld(PAD_L) || IsHeld(PAD_DOWN))
        s_Zoom /= IsPressed(PAD_DOWN) ? ZOOM_WHEEL : ZOOM_STEP;
    s_Zoom = s_Zoom < 1 ? 1 : s_Zoom > MOST_ZOOM ? MOST_ZOOM : s_Zoom;
    FreeCamera_Read(&turn, &tilt);
    if (s_CanTurn) {
        s_Turn += turn * slow;
        s_Tilt += FreeCamera_LimitTilt(s_Tilt, tilt * slow);
        return;
    }
    s_Turn = Clamp(s_Turn - turn * slow, GetRoom(side * g_Camera->camera.width / g_Camera->camera.height));
    s_Tilt = Clamp(s_Tilt - tilt * slow, GetRoom(side));
}

static void Draw()
{
    GameCamera *const game = g_Camera;
    Camera *const camera = &game->camera;
    const Vec3W eye = camera->eye;
    const Vec3W target = camera->target;
    const float fov = camera->fov;
    Vec3W moved = s_CanTurn ? eye : target;
    if (s_CanTurn) {
        FreeCamera_Rotate(&moved.x, &target.x, s_Turn, s_Tilt);
        Camera_SetEye(camera, &moved);
    } else {
        FreeCamera_Rotate(&moved.x, &eye.x, s_Turn, s_Tilt);
        Camera_SetTarget(camera, &moved);
    }
    Camera_SetFov(camera, 2 * atanf(tanf(fov / 2) / s_Zoom));
    GameCamera_ApplyViewport(game, 0);
    Task_RunAll(g_RootTask, TASK_DRAW);
    Frame_End();
    Camera_SetEye(camera, &eye);
    Camera_SetTarget(camera, &target);
    Camera_SetFov(camera, fov);
}

static void Start()
{
    s_IsOn = true;
    s_CanTurn = g_Camera->mode == CAMERA_MODE_FOLLOW && !Event_IsActive() && !Battle_Get();
    s_Turn = s_Tilt = 0;
    s_Zoom = 1;
    s_StepsLeft = 0;
    Notice_Show(s_Help);
}

bool PhotoMode_DrawFrame()
{
    const bool isAsked = Platform_TakeAction(INPUT_PHOTO) != 0;
    if (!s_IsOn && Platform_TakeAction(INPUT_HIDE)) {
        s_IsHiding = !s_IsHiding;
        Notice_Show(s_IsHiding ? s_Hidden : s_Shown);
    }
    if (isAsked && !s_IsOn) {
        if (!CanStart()) {
            Notice_Show(s_NotHere);
            return false;
        }
        Start();
    } else if (isAsked)
        s_IsOn = false;
    if (!s_IsOn)
        return false;
    Pad_Update(&g_Pad);
    if (s_StepsLeft) {
        if (--s_StepsLeft == 0) {
            Platform_TakePicture();
            Notice_Show(s_Saved);
        }
    } else if (IsPressed(PAD_CIRCLE)) {
        Notice_Show(0);
        s_StepsLeft = STEPS_BEFORE_PICTURE;
    } else if (IsPressed(PAD_CROSS)) {
        s_IsOn = false;
        return false;
    } else
        Move();
    Draw();
    return true;
}

void PhotoMode_CheckButtons()
{
    if (!s_IsHiding || s_IsOn || !Event_IsActive())
        return;
    for (int i = 0; i <= PAD_SQUARE; i++) {
        if (g_Pad.btn[i].pressed == PAD_PRESSED) {
            s_IsHiding = false;
            g_Pad.btn[i].pressed = PAD_HELD;
        }
    }
}
