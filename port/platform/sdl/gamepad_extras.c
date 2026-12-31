#include "gamepad_extras.h"

#include "../../settings.h"
#include "../platform.h"

#include <string.h>

// A message to the gamepad of the PlayStation 5: what it changes, and the places of the two triggers in it
#define MESSAGE_SIZE 47
#define CHANGES_TRIGGERS 0x0C
#define RIGHT_TRIGGER 10
#define LEFT_TRIGGER 21
#define TRIGGER_FREE 0x05
#define TRIGGER_CLICK 0x25
// The way of a trigger in tenths. It pushes back around the point where it counts as pressed.
#define CLICK_START 3
#define CLICK_END 5
#define CLICK_STRENGTH 3

#define DEGREES 57.29578f
// Hands are never quite still, and the sensor is never quite right. Degrees per second.
#define STILL 1.5f
// A pause this long belongs to no movement. In nanoseconds.
#define LONGEST_STEP 100000000

static SDL_Gamepad *s_Gamepad;
static int s_Light = -1;
static int s_LightSent;
static int s_TriggersSent;
static int s_IsMeasuring;
static Uint64 s_MeasureTime;
static float s_FingerX, s_FingerY;

void GamepadExtras_Open(SDL_Gamepad *gamepad)
{
    s_Gamepad = gamepad;
    s_LightSent = s_TriggersSent = -1;
    s_IsMeasuring = 0;
    s_MeasureTime = 0;
}

static void WriteTrigger(uint8_t *to, int isClick)
{
    const int places = 1 << CLICK_START | 1 << CLICK_END;
    to[0] = isClick ? TRIGGER_CLICK : TRIGGER_FREE;
    if (!isClick)
        return;
    to[1] = (uint8_t)places;
    to[2] = (uint8_t)(places >> 8);
    to[3] = CLICK_STRENGTH - 1;
}

static void SendTriggers(int wanted)
{
    uint8_t message[MESSAGE_SIZE] = {CHANGES_TRIGGERS};
    if (wanted == s_TriggersSent)
        return;
    s_TriggersSent = wanted;
    if (SDL_GetRealGamepadType(s_Gamepad) != SDL_GAMEPAD_TYPE_PS5)
        return;
    WriteTrigger(message + LEFT_TRIGGER, wanted & 1);
    WriteTrigger(message + RIGHT_TRIGGER, wanted & 2);
    SDL_SendGamepadEffect(s_Gamepad, message, sizeof(message));
}

// Only triggers that do something push back.
static int GetWantedTriggers(void)
{
    int wanted = 0;
    int i;
    for (i = 0; i < INPUT_BUTTON_COUNT && Settings_Get(SETTING_TRIGGERS); i++) {
        const int trigger = Settings_Get(SETTING_BUTTONS + i) - PLATFORM_FIRST_TRIGGER;
        if (trigger == 0 || trigger == 1)
            wanted |= 1 << trigger;
    }
    return wanted;
}

static void SendLight(int color)
{
    if (color == s_LightSent)
        return;
    s_LightSent = color;
    SDL_SetGamepadLED(s_Gamepad, (Uint8)(color >> 16), (Uint8)(color >> 8), (Uint8)color);
}

void Platform_SetLight(int color)
{
    s_Light = color;
}

void GamepadExtras_Update(void)
{
    const int measures = Settings_Get(SETTING_MOTION);
    if (!s_Gamepad)
        return;
    if (s_Light >= 0)
        SendLight(Settings_Get(SETTING_LIGHT) ? s_Light : 0);
    SendTriggers(GetWantedTriggers());
    if (measures != s_IsMeasuring && SDL_GamepadHasSensor(s_Gamepad, SDL_SENSOR_GYRO))
        SDL_SetGamepadSensorEnabled(s_Gamepad, SDL_SENSOR_GYRO, measures);
    s_IsMeasuring = measures;
}

void GamepadExtras_Close(void)
{
    if (s_Gamepad && s_TriggersSent > 0)
        SendTriggers(0);
}

int GamepadExtras_ReadFinger(const SDL_Event *event, float *x, float *y)
{
    const SDL_GamepadTouchpadEvent *touch = &event->gtouchpad;
    if ((event->type != SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN && event->type != SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION) || touch->finger ||
        !Settings_Get(SETTING_TOUCHPAD))
        return 0;
    *x = event->type == SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION ? touch->x - s_FingerX : 0;
    *y = event->type == SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION ? touch->y - s_FingerY : 0;
    s_FingerX = touch->x;
    s_FingerY = touch->y;
    return 1;
}

static float CutStill(float speed)
{
    speed *= DEGREES;
    return speed > STILL ? speed - STILL : speed < -STILL ? speed + STILL : 0;
}

// SDL is built with the system's usual places for 64-bit numbers, which on 32-bit Linux differ from those of the game.
static Uint64 GetMeasureTime(const SDL_GamepadSensorEvent *sensor)
{
#if defined(__i386__) && !defined(_WIN32)
    Uint64 time;
    memcpy(&time, (const char *)sensor->data + sizeof(sensor->data), sizeof(time));
    return time;
#else
    return sensor->sensor_timestamp;
#endif
}

int GamepadExtras_ReadTurn(const SDL_Event *event, float *x, float *y)
{
    const SDL_GamepadSensorEvent *sensor = &event->gsensor;
    Uint64 passed, time;
    if (event->type != SDL_EVENT_GAMEPAD_SENSOR_UPDATE || sensor->sensor != SDL_SENSOR_GYRO)
        return 0;
    time = GetMeasureTime(sensor);
    passed = time - s_MeasureTime;
    if (!s_MeasureTime || passed > LONGEST_STEP)
        passed = 0;
    s_MeasureTime = time;
    // The sensor counts turning left and leaning back as more than 0, in radians per second.
    *x = -CutStill(sensor->data[1]) * (float)passed / SDL_NS_PER_SECOND;
    *y = -CutStill(sensor->data[0]) * (float)passed / SDL_NS_PER_SECOND;
    return 1;
}
