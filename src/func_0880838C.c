typedef struct {
    char pad[0x145];
    unsigned char clearMask;
    char gap[0x6E];
    float time;
} Anim;

typedef struct {
    int f0;
    int id;
} Request;

extern unsigned int D_089BE5A8;
extern void *func_0880F794(void *owner, int id);
extern void func_0890AAE8(void *motion, unsigned int mask);
extern void func_0890AAD8(void *motion, unsigned int mask);
extern void func_088FB5B0(Anim *anim, void *motion);
extern void func_088FB5B8(Anim *anim);

void func_0880838C(char *owner, Anim *anim, Request *request)
{
    void *motion;
    unsigned int mask;
    unsigned char clearMask;

    if (!owner || !anim || !request) {
        return;
    }
    motion = func_0880F794(owner + 0x8D0, request->id);
    if (motion) {
        clearMask = anim->clearMask != 0;
        mask = D_089BE5A8;
        if (clearMask & 0xFF) {
            func_0890AAE8(motion, mask);
        } else {
            func_0890AAD8(motion, mask);
        }
        func_088FB5B0(anim, motion);
        anim->time = 0.0f;
    } else {
        func_088FB5B8(anim);
    }
}
