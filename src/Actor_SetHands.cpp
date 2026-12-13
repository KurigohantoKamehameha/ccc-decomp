extern "C" {

extern const char D_089A80A8[1];
extern const char D_089A80B8[1];
extern const char D_089A80C8[1];
extern const char D_089A80D8[1];
extern const char D_089A80E8[1];
extern const char D_089A80F8[1];
extern const char D_089A8108[1];
extern const char D_089A8118[1];
struct Actor {
    char pad00[0x3F0];
    struct {
        unsigned int flags;
        void *resource;
    } model;
};
extern void Model_ShowShape(void *, const char *, unsigned char);

void Actor_SetHands(Actor *actor, int side, int shape, unsigned char hide)
{
    const char *names[8] = {
        D_089A80A8, D_089A80B8, D_089A80C8, D_089A80D8,
        D_089A80E8, D_089A80F8, D_089A8108, D_089A8118
    };
    for (int i = 0; i < 4; ++i) {
        Model_ShowShape(&actor->model, names[i * 2 + side], 0);
    }
    if (!hide) {
        unsigned int doubled = (unsigned int)shape * 2;
        shape = (int)(doubled + (unsigned int)side);
        if (shape >= 0 && (unsigned int)shape < 8) {
            unsigned int rowBytes = (unsigned int)doubled * sizeof(*names);
            unsigned int sideBytes = (unsigned int)side * sizeof(*names);
            const char *const *row = (const char *const *)((unsigned char *)&names + rowBytes);
            const char *const *slot = (const char *const *)(sideBytes + (unsigned int)row);
            Model_ShowShape(&actor->model, *slot, 1);
        }
    }
}

}
