extern "C" {
struct Mob { int f0, f4; };
union Color { int word; unsigned char rgba[4]; };
struct __attribute__((aligned(16))) Pos { float x, y; Pos() {} Pos(float a, float b) { x = a; y = b; } };
struct S { char p[0x54]; int flags; char q[8]; Mob *f60, *f64; char chunk[4]; };
extern const char D_089BB4C8[1];
extern const float D_089BB8B0;
extern int D_08B64F60;
extern int D_08A29714;
void func_088E4C3C(int);
void func_088E4AC0(int, float, float, int);
void func_088E4C88(int);
void func_088BA104(Mob *, const char *, Pos *);
Color func_088BA054(Mob *, const char *);
const char *Chunk_Find(void *, int);
int Text_Measure(const char *, int, int);
int sprintf(char *, const char *, ...);
void func_088BA63C(Pos *, Pos *, int *, char *, unsigned int, int, int, int);
void func_088B53F4(S *);
void func_088B4FA8(S *s)
{
    if (s->flags & 1)
        return;
    func_088E4C3C(s->f64->f4);
    func_088E4AC0(s->f64->f4, 0, 0, 0);
    func_088E4C88(s->f64->f4);
    func_088E4AC0(s->f60->f4, 0, 0, 0);
    Pos pos(0.0f, 0.0f);
    func_088BA104(s->f60, D_089BB4C8, &pos);
    Color color = func_088BA054(s->f60, D_089BB4C8);
    Pos scale(1.0f, 1.0f);
    for (int i = 0; i < 5; i++) {
        char buf[0x200];
        const char *t = Chunk_Find(s->chunk, i);
        if (t) {
            float half = Text_Measure(t, (int)D_089BB8B0, 0) >> 1;
            if (i == 1)
                sprintf(buf, t, D_08A29714);
            else
                sprintf(buf, t);
            Pos p(pos.x - half, pos.y);
            func_088BA63C(&p, &scale, &D_08B64F60, buf, color.word, 0, 14, 0);
        }
        pos.y += 18.0f;
    }
    func_088B53F4(s);
}
}
