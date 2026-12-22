struct Par { char p[0x24]; int f24, f28, f2C, f30; };
struct Actor { char p[0x1C]; int f1C; char p1[0x1C]; int f3C; char p2[0x24]; int f64; char p3[8]; int f70; char p4[0x1EC]; char scr[0xE4]; int f344; char p5[0x6C]; int f3B4, f3B8, f3BC, f3C0, f3C4, f3C8, f3CC, f3D0, f3D4; char p6[0x574]; Par *f94C; char p7[4]; int f954; };
struct GS { int f0, f4; };
extern "C" {
extern GS g_GameState;
int rand(void);
int func_08821E98(void);
void func_08807764(Actor *);
void func_0882A3C0(Actor *);
void func_0881BA84(Actor *, int, int);
int func_08805724(void);
void Script_Update(void *, int);
void func_0882A4A4(Actor *);
void func_0882A538(Actor *);
void func_0880A710(Actor *);
void func_0882A5C8(Actor *);
}
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline int Range(int hi, int lo) { int n = hi - lo; if (n == 0) return lo; return lo + rand() % n; }
extern "C" void func_0882AADC(Actor *s)
{
    if (!(g_GameState.f4 & 0x40))
        return;
    if (!(s->f1C & 0x1000) && (s->f70 == 5 || (s->f1C & 4)))
        return;
    if (s->f1C & 0x90000000)
        return;
    if (func_08821E98())
        return;
    if (s->f64)
        return;
    func_08807764(s);
    func_0882A3C0(s);
    func_0881BA84(s, s->f954, 1);
    if (func_08805724())
        return;
    if (s->f3C & 0x8080)
        return;
    Script_Update(s->scr, 0);
    if (!(s->f3C & 0x180)) {
        if (s->f3B4 && --s->f3B4 == 0) {
            int r = rand() % 100 + 1;
            if (r <= s->f94C->f24)
                s->f344 |= 8;
            else
                func_0882A4A4(s);
        }
        if (s->f3BC) {
            s->f3BC -= 0x100;
            if (s->f3BC <= 0) {
                s->f3BC = 0;
                func_0882A538(s);
            }
        } else if (s->f3B8 && --s->f3B8 == 0) {
            int r = rand() % 100 + 1;
            Par *p = s->f94C;
            if (r <= p->f28) {
                s->f3BC = Range(p->f30, p->f2C) << 8;
                func_0880A710(s);
            } else
                func_0882A538(s);
        }
        if (s->f1C & 0x1000) {
            if (s->f3C4) {
                if (--s->f3C4 == 0)
                    func_0882A5C8(s);
            } else if (s->f3C0 && --s->f3C0 == 0) {
                Rng g;
                s->f3C4 = g.next() % 90 + 60;
            }
        }
    }
    if (s->f3D0)
        s->f3D0--;
    if (s->f3D4)
        s->f3D4--;
}
