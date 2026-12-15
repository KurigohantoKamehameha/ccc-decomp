typedef struct Vec { float x, y, z; } Vec;
typedef struct T { char p[0x108]; Vec pos; char p114[0xC]; Vec scale; } T;
extern void *g_Sound;
extern int D_08A27468;
T *func_089566C4(int, int);
void func_088FCF98(void *, int, float *);
void func_0882DED4(int, int, int, float, float, float, float, float, float);
int Sound_PlaySeIndex(void *, int, unsigned char, int, int, int);
void func_088DDF40(char *o)
{
    T *t = func_089566C4(0x1001001, 1);
    unsigned char z;
    if (t) {
        float m[16];
        Vec p, s;
        func_088FCF98(o + 0x3F0, 0, m);
        p.x = m[12];
        p.z = m[14];
        p.y = m[13] + 1.5f;
        s.x = 1.5f;
        s.y = 1.5f;
        s.z = 1.5f;
        t->pos = p;
        t->scale = s;
    }
    func_0882DED4(D_08A27468, 4, 30, 0.0f, 0.6f, 0.75f, 0.75f, 140.0f, 140.0f);
    Sound_PlaySeIndex(g_Sound, 0x4E, z = 0, 0, 0x7F, 0x40);
}
