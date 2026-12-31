#include "game/pad.h"
#include "game/mem_funcs.h"
#include "game/pad_funcs.h"
#include "game/pad_repeat.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"
#ifdef CCC_PORT
#include "menu_pointer.h"
#include "photo_mode.h"
#include "reading.h"
#endif

extern "C" {
extern int sceCtrlSetSamplingMode(int);
extern int sceCtrlSetSamplingCycle(int);
extern int D_089BE7A8[16];
extern char D_08A29A38[];
extern void __record_needed_destruction(void *);
}

PadRepeat *Pad_Init(PadRepeat *padRepeat)
{
    unsigned char on = 1;
    sceCtrlSetSamplingMode(1);
    sceCtrlSetSamplingCycle(0);
    padRepeat->enabled = on;
    padRepeat->held = 0;
    padRepeat->masked = 0;
    Pad_Clear(padRepeat);
    Pad_SetEnabled(padRepeat, 1, 0);
    return padRepeat;
}

void Pad_Dtor(void *pad, int flag)
{
    if (pad && (flag & 1))
        Mem_Free(pad);
}

void Pad_Clear(PadRepeat *padRepeat)
{
    int i;
    for (i = 0; i < PAD_BUTTON_COUNT; i++) {
        padRepeat->buttons[i].state = PAD_IDLE;
        padRepeat->buttons[i].time = 0;
    }
    padRepeat->masked = 0xFFFF;
}

void Pad_SetEnabled(PadRepeat *padRepeat, unsigned char enabled, unsigned char preserveState)
{
    if (padRepeat->enabled != enabled) {
        padRepeat->enabled = enabled;
        if (!preserveState) {
            if (!enabled)
                Pad_Clear(padRepeat);
            else
                padRepeat->masked = 0xFFFF;
        }
    }
}

unsigned char Pad_IsRepeat(PadRepeat *padRepeat, int buttonIndex, int interval, unsigned int threshold)
{
    int result;
    int elapsed;
    if (padRepeat->buttons[buttonIndex].time == 1)
        return 1;
    if (padRepeat->buttons[buttonIndex].time < threshold)
        return 0;
    elapsed = padRepeat->buttons[buttonIndex].time - threshold;
    result = 0;
    if (elapsed == 0 || elapsed % interval == 0)
        result = 1;
    return result;
}

unsigned char Pad_IsFastRepeat(PadRepeat *padRepeat, int buttonIndex)
{
    if (padRepeat->buttons[buttonIndex].time < 0x20)
        return Pad_IsRepeat(padRepeat, buttonIndex, 2, 0x10);
    return Pad_IsRepeat(padRepeat, buttonIndex, 1, 0);
}

unsigned char Pad_IsMenuRepeat(PadRepeat *padRepeat, int buttonIndex)
{
    return Pad_IsRepeat(padRepeat, buttonIndex, 4, 8);
}

struct __attribute__((aligned(16))) V {
    float x, y, z, w;

    V() {}

    V(float a, float b, float c, float d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

enum {
    CTRL_HOME = 0x10000,
    CTRL_HOLD = 0x20000
};

struct Ctrl {
    unsigned int time;
    unsigned int buttons;
    unsigned char lx, ly;
    unsigned char rest[6];
};

struct UpdatePad {
    unsigned char enabled;
    int buttons;
    int masked;
    PadRepeatButton repeat[PAD_BUTTON_COUNT];
    int f8C;
    float x, y;
    V stick;
    Ctrl cur;
    Ctrl prev;
};

extern "C" {
int sceCtrlReadBufferPositive(Ctrl *, int);
}

static inline bool IsDown(UpdatePad *pad, int i)
{
    return pad->repeat[i].state == PAD_PRESSED || pad->repeat[i].state == PAD_HELD;
}

static inline bool IsUp(UpdatePad *pad, int i)
{
    return pad->repeat[i].state == PAD_RELEASED || pad->repeat[i].state == PAD_IDLE;
}

static inline int Abs(int v)
{
    return v < 0 ? -v : v;
}

static inline float AbsF(float v)
{
    return v < 0.0f ? -v : v;
}

static inline float MaxF(float a, float b)
{
    float r = b;
    if (!(a <= b))
        r = a;
    return r;
}

static inline int Center(int v)
{
    v -= v > 128;
    return v - 127;
}

static inline float Axis(int v)
{
    if (Abs(v) < 48)
        return 0.0f;
    return (float)(v - (v < 0 ? -48 : 48)) / 79.0f;
}

static inline V operator*(const V &a, float k)
{
    V r;
    Vfpu_Vec4Scale((Vec4A *)&r, (const Vec4A *)&a, k);
    return r;
}

void Pad_Update(Pad *padArg)
{
    UpdatePad *pad = (UpdatePad *)padArg;
    V unused, unused2;
    V *pu = &unused;
    V *pu2 = &unused2;
    pad->prev = pad->cur;
    sceCtrlReadBufferPositive(&pad->cur, 1);
    if ((pad->cur.buttons & CTRL_HOLD) || (pad->cur.buttons & CTRL_HOME)) {
        Pad_Clear((PadRepeat *)pad);
        pad->x = 0.0f;
        pad->y = 0.0f;
        pad->stick.x = 0.0f;
        pad->stick.y = 0.0f;
        pad->stick.z = 0.0f;
        pad->stick.w = 0.0f;
        return;
    }
    if (!pad->enabled)
        return;
    {
        int x = Center(pad->cur.lx);
        int y = Center(pad->cur.ly);
        pad->x = Axis(x);
        pad->y = Axis(y);
        float deadzone = 0.37795275f;
        float fx = (float)x / 127.0f;
        float fy = (float)-y / 127.0f;
        V dir;
        if (fx != 0.0f || fy != 0.0f) {
            V in;
            V r;
            V *out = &r;
            in.x = fx;
            in.y = 0.0f;
            in.z = fy;
            in.w = 0.0f;
            Vec3_GetNormalizedXZ(out, &in);
            dir = r;
        } else {
            dir = V(0.0f, 0.0f, 1.0f, 0.0f);
        }
        float maxAxis = MaxF(AbsF(fx), AbsF(fy));
        float magnitude;
        if (!(deadzone < maxAxis))
            magnitude = 0.0f;
        else
            magnitude = (maxAxis - deadzone) / (1.0f - deadzone);
        pad->stick = dir * magnitude;
        unsigned int buttons = pad->cur.buttons;
        buttons |= (pad->y > 0.0f) << 18;
        buttons |= (pad->x < 0.0f) << 19;
        int add = ((pad->y < 0.0f) << 16) | ((pad->x > 0.0f) << 17);
        buttons |= add;
        if (pad->masked) {
            pad->masked &= buttons;
            buttons &= ~pad->masked;
            // The stick has bits 16 to 19, so a masked stick direction is never cleared here.
            if (pad->masked & 0xF) {
                if ((pad->y < 0.0f && (pad->masked & 0xC)) || (pad->y > 0.0f && (pad->masked & 0xE))) {
                    pad->y = 0.0f;
                    pad->stick.z = 0.0f;
                }
                if (pad->x < 0.0f || (pad->x > 0.0f && (pad->masked & 0xD))) {
                    pad->x = 0.0f;
                    pad->stick.x = 0.0f;
                }
            }
        }
        pad->buttons = buttons;
        for (int i = 0; i < PAD_BUTTON_COUNT; i++) {
            if (buttons & D_089BE7A8[i]) {
                pad->repeat[i].state = IsDown(pad, i) ? PAD_HELD : PAD_PRESSED;
                pad->repeat[i].time++;
            } else {
                pad->repeat[i].state = IsUp(pad, i) ? PAD_IDLE : PAD_RELEASED;
                pad->repeat[i].time = 0;
            }
        }
#ifdef CCC_PORT
        MenuPointer_Update((PadRepeat *)pad);
        Reading_Update();
        PhotoMode_CheckButtons();
#endif
    }
}

void Pad_InitGlobal(void)
{
    Pad_Init((PadRepeat *)((char *)&g_Pad));
    __record_needed_destruction(D_08A29A38);
}
