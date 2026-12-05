typedef struct { char pad[0x7CD]; unsigned char active; char gap7CE[0xA]; float time; } State;
extern unsigned char func_08833558(int);
extern void *g_Sound;
extern void Sound_PlaySeIndex(void *, int, int, void *, int, int);
int func_08833614(int *out, State *s)
{
    int done = 0;
    if (func_08833558(1)) {
        done = 1;
        *out = done;
        s->active = 0;
        s->time = 0.0f;
    } else if (func_08833558(2)) {
        *out = 2;
        s->active = 0;
        s->time = 0.0f;
        done = 1;
    } else if (func_08833558(3)) {
        *out = 3;
        s->active = 0;
        s->time = 0.0f;
        done = 1;
    }
    if (done) {
        void *sound = g_Sound;
        int priority = 1;
        Sound_PlaySeIndex(sound, 2, priority, 0, 127, 64);
    }
    return done;
}
