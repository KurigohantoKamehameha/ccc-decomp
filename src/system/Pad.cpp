#include "game/pad.h"
#include "game/mem_funcs.h"
#include "game/pad_funcs.h"
#include "game/pad_repeat.h"
#include "game/vec3_funcs.h"
#include "game/vfpu_funcs.h"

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

void Pad_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void Pad_Clear(PadRepeat *padRepeat)
{
    int i;
    for (i = 0; i < 16; i++) {
        padRepeat->buttons[i].state = 3;
        padRepeat->buttons[i].time = 0;
    }
    padRepeat->masked = 0xFFFF;
}

void Pad_SetEnabled(PadRepeat *padRepeat, unsigned char a, unsigned char b)
{
    if (padRepeat->enabled != a) {
        padRepeat->enabled = a;
        if (!b) {
            if (!a)
                Pad_Clear(padRepeat);
            else
                padRepeat->masked = 0xFFFF;
        }
    }
}

unsigned char Pad_IsRepeat(PadRepeat *padRepeat, int i, int mod, unsigned int th)
{
    int r;
    int d;
    if (padRepeat->buttons[i].time == 1)
        return 1;
    if (padRepeat->buttons[i].time < th)
        return 0;
    d = padRepeat->buttons[i].time - th;
    r = 0;
    if (d == 0 || d % mod == 0)
        r = 1;
    return r;
}

unsigned char Pad_IsFastRepeat(PadRepeat *padRepeat, int i)
{
    if (padRepeat->buttons[i].time < 0x20)
        return Pad_IsRepeat(padRepeat, i, 2, 0x10);
    return Pad_IsRepeat(padRepeat, i, 1, 0);
}

unsigned char Pad_IsMenuRepeat(PadRepeat *padRepeat, int i)
{
    return Pad_IsRepeat(padRepeat, i, 4, 8);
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
    PadRepeatButton e[16];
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
    return pad->e[i].state == 0 || pad->e[i].state == 1;
}

static inline bool IsUp(UpdatePad *pad, int i)
{
    return pad->e[i].state == 2 || pad->e[i].state == 3;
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

void Pad_Update(Pad *pArg)
{
    UpdatePad *pad = (UpdatePad *)pArg;
    V unused, unused2;
    V *pu = &unused;
    V *pu2 = &unused2;
    pad->prev = pad->cur;
    sceCtrlReadBufferPositive(&pad->cur, 1);
    if ((pad->cur.buttons & 0x20000) || (pad->cur.buttons & 0x10000)) {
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
        float dead = 0.37795275f;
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
        float m = MaxF(AbsF(fx), AbsF(fy));
        float k;
        if (!(dead < m))
            k = 0.0f;
        else
            k = (m - dead) / (1.0f - dead);
        pad->stick = dir * k;
        unsigned int b = pad->cur.buttons;
        b |= (pad->y > 0.0f) << 18;
        b |= (pad->x < 0.0f) << 19;
        int add = ((pad->y < 0.0f) << 16) | ((pad->x > 0.0f) << 17);
        b |= add;
        if (pad->masked) {
            pad->masked &= b;
            b &= ~pad->masked;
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
        pad->buttons = b;
        for (int i = 0; i < 16; i++) {
            if (b & D_089BE7A8[i]) {
                pad->e[i].state = IsDown(pad, i) ? 1 : 0;
                pad->e[i].time++;
            } else {
                pad->e[i].state = IsUp(pad, i) ? 3 : 2;
                pad->e[i].time = 0;
            }
        }
    }
}

void Pad_InitGlobal(void)
{
    Pad_Init((PadRepeat *)((char *)&g_Pad));
    __record_needed_destruction(D_08A29A38);
}
