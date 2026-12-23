typedef struct Vec { float x,y,z; int fC; } Vec;
typedef struct State {
    char pad00[0x48]; unsigned int flags;
    char pad4C[0x2E4]; Vec a, b;
    char pad350[0x190]; Vec c, d;
    int first, second; char pad508[8]; int type;
    char pad514[0x10]; unsigned char enabled;
} State;
extern "C" void GameCamera_HaltShake(State *s)
{
    if (s->first != -1 && s->type != 4) {
        s->b = s->c;
        s->a = s->d;
    }
    unsigned int flags = s->flags;
    s->first = -1;
    s->second = -1;
    ((volatile State *)s)->enabled = 0;
    s->flags = flags | 0x20;
}
