extern "C" {
#include "game/save.h"
#include "game/types.h"

struct SoundActor {
    char pad00[0x14];
    int kind;
    int f18;
    int sound;
    char pad20[0x20];
    unsigned int flags;
    char pad44[0x95C - 0x44];
    int channel;
    char pad960[0xC0];
    Vec3 position;
    char padA2C[0xAA0 - 0xA20 - sizeof(Vec3)];
    int mode;
};

extern int g_Sound;
void func_0891205C(int, int, Vec3 *, float, float, float, float);
int func_08826A4C(SoundActor *);
void func_0880BF08(int, int, int, Vec3 *);

void func_0880A74C(SoundActor *actor, unsigned char enabled)
{
    if (!enabled) return;
    if (actor->flags & 0x10000000) return;
    if (actor->kind == 20 && !actor->mode) {
        int sound = 49;
        if (actor->flags & 0x800000) sound = 50;
        func_0891205C(g_Sound, sound, &actor->position, 5.0f, 24.0f, 1.0f, 0.5f);
    } else {
        if ((g_GameState.flags & 0x40) && func_08826A4C(actor) == 2) return;
        func_0880BF08(actor->sound, 0, actor->channel, &actor->position);
    }
}
}
