typedef struct Actor Actor;

struct Actor {
    char pad00[0x1C];
    unsigned int flags;
    char pad20[0x3AC];
    unsigned int pending;
    char pad3D0[0x10];
    unsigned int phase;
    char pad3E4[0x550];
    Actor *helper;
    char pad938[0x1264];
    unsigned int lifetime;
    Actor *effect;
};

extern void func_088178F0(Actor *, int, int);

void func_08829D94(Actor *actor)
{
    unsigned int flags = actor->flags;
    if (!(flags & 0x80000000u))
        return;

    unsigned int lifetime = actor->lifetime;
    if (lifetime == 0)
        return;
    --lifetime;
    actor->lifetime = lifetime;
    if (lifetime != 0)
        return;

    unsigned int clear = 0x7FFFFFFFu;
    actor->flags = flags & clear;
    ++actor->phase;
    if (actor->helper)
        actor->helper->flags &= clear;

    actor->effect->flags &= clear;
    actor->effect->flags |= 0x80u;
    func_088178F0(actor->effect, 0x11, 0);
    actor->effect = 0;
    --actor->pending;
}
